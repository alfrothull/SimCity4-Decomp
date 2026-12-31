#include <string>
#include <vector>
// codegen-only: novtable on both interface bases: the string constructors at 0x00443544 and 0x004435D9
// store only the cRZString vtable, no interface vtable before it.
#define GZ_UNKNOWN_NOVTABLE
#include "gzcom.h"
#include "cRZString.h"
#include "cRZVariant.h"
#include "cRZAutoRefCount.h"
#include "cIGZWin.h"
#include "cIGZWinGen.h"

uint32_t __cdecl RZHexToULong_00443410(const char *text);   // 0x0090FCEF

// Smart pointer that releases a GZCOM interface when it goes out of scope.
class cSC4TutorialUIWinProc_00443410
{
public:
	void DoSpecialDocumentProcessing(cRZString &doc);
private:
	char pad_0x00[0x10];
	cRZAutoRefCount<cIGZWinGen> mpWindow;   // +0x10
};

#pragma code_seg(".text$00443410")
// Runs the commands in the comments of a tutorial text: <!-- legacy id=.. winflag_visible=.. winflag_enabled=.. href=".." -->
// (*(s.end() - 1) for the last character as in the matched 0x008F7966 and 0x00914C70)
void cSC4TutorialUIWinProc_00443410::DoSpecialDocumentProcessing(cRZString &doc)
{
	if (!mpWindow)
		return;
	uint32_t start = doc.find("<!--");
	uint32_t end = 0;
	while (start != std::string::npos && end != std::string::npos)
	{
		end = doc.find("-->");
		if (end != std::string::npos)
		{
			cRZAutoRefCount<cIGZWin> win;
			cRZString comment(doc, start, end - 1);
			cRZString token;
			int count = 0;
			comment.Trim();
			while (comment.SplitTokenSeparated(' ', token))
			{
				cRZString key;
				if (token == "<!--" || token == "-->")
					continue;
				if (count == 0)
				{
					token.MakeLower();
					if (!(token == "legacy"))   // != gives 4 other rows
						break;
					count++;
				}
				else if (token.SplitTokenSeparated('=', key))
				{
					key.Trim();
					key.MakeLower();
					token.Trim();
					token.MakeLower();
					if (key == "id")
					{
						uint32_t id = RZHexToULong_00443410(token.c_str());
						win = mpWindow->AsIGZWin()->GetChildWindowFromIDRecursive(id);
					}
					else if (key == "winflag_visible")
					{
						if (win)
							win->SetFlag(1, token == "yes");
					}
					else if (key == "winflag_enabled")
					{
						if (win)
							win->SetFlag(2, token == "yes");
					}
					else if (key == "href")
					{
						if (win)
						{
							if (token.size() != 0 && token[0] == '"')
								token.erase(0, 1);
							if (token.size() != 0 && *(token.end() - 1) == '"')
								token.resize(token.size() - 1, '\0');
							if (token.size() != 0)
							{
								cRZAutoRefCount<cIGZVariant> value(new cRZVariant(token));
								win->SetParam(0x0a8fe6cb, value);   // the link text, read by DoMessage (0x00444160)
							}
						}
					}
					count++;
				}
			}
			start = doc.find("<!--", end);
		}
	}
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
