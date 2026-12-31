// flags: o1
// cRZCmdLine (009143CB), continued: see the sibling 00914174. A switch is a "/", "-" or "\" followed by its name;
// a value follows a named switch after a ':' and a single-letter switch directly.
#include <vector>
#include <string.h>
#include <string>
#include "cRZString.h"
#include "cIGZCmdLine.h"

class cRZCmdLine_009143CB : public cIGZCmdLine
{
public:
	cRZCmdLine_009143CB(const char *cmdLine);
	cRZCmdLine_009143CB(const cIGZCmdLine &cmdLine);
	virtual ~cRZCmdLine_009143CB();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual uint32_t argc() const;
	virtual const char *const argv(int index) const;
	virtual bool GetCommandLineText(cIGZString &out) const;
	virtual int Find(const cIGZString &searchTerm, bool caseSensitive) const;
	virtual int FindSubString(const cIGZString &searchTerm, bool caseSensitive) const;
	virtual bool IsSwitchPresent(char option, cIGZString &valueOut, bool unknown) const;
	virtual int GetIndexOfSwitch(char option, int startIndex) const;
	virtual bool IsSwitchPresent(const cIGZString &searchTerm) const;
	virtual bool IsSwitchPresent(const cIGZString &searchTerm, cIGZString &valueOut, bool unknown) const;
	virtual int GetIndexOfSwitch(const cIGZString &searchTerm, int startIndex) const;
	virtual bool InsertArgument(const cIGZString &arg, int index);
	virtual bool EraseArgument(int index);
	virtual const cRZString &operator[](int index) const;

protected:
	void ConvertStringArrayToString(const std::vector<cRZString> &array, cRZString &str);

	uint32_t refCount;
	std::vector<cRZString> arguments;
	cRZString fullText;
	cRZString emptyStr;
};
#pragma code_seg(".text$009143CB")
bool cRZCmdLine_009143CB::IsSwitchPresent(const cIGZString &searchTerm, cIGZString &valueOut, bool unknown) const
{
	if (searchTerm.Strlen() != 0)
	{
		cRZString term(searchTerm);
		term.MakeLower();
		cRZString delimiters("/-\\");

		for (const cRZString *it = arguments.begin(); it != arguments.end(); ++it)
		{
			// One counter for both loops, as in the matched 0096FCE8, 00911D4A and
			// 00746AD0; with a counter for each, cl swaps two operands of the second.
			uint32_t i;
			for (i = 0; i < delimiters.length(); i++)
				if ((*it)[0] == delimiters[i])
					break;
			if (i == delimiters.length())
				continue;
			if (it->length() < term.length() + 3 || (*it)[term.length() + 1] != ':')
				continue;

			cRZString name(*it);
			name.MakeLower();
			i = 0;
			const uint32_t termLength = term.length();
			while (i < termLength && term[i] == name[i + 1])
				i++;
			if (i == termLength)
			{
				cRZString value;
				value.assign(*it, term.length() + 2, (uint32_t)-1);
				if (unknown && (value[0] == '"' || value[0] == '\'')
					&& (value[value.length() - 1] == '"' || value[value.length() - 1] == '\''))
				{
					value.erase(0, 1);
					value.erase(value.length() - 1, 1);
				}
				valueOut.Copy(value);
				return true;
			}
		}
	}
	return false;
}

#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
