// flags: o1
// cRZCmdLine_00914174::ConvertStringArrayToString: joins the arguments with blanks and puts those that contain white space in quotes.
#include <vector>
#include <string.h>
#include <string>
#include "cRZString.h"
#include "cIGZCmdLine.h"

class cRZCmdLine_00914174 : public cIGZCmdLine
{
public:
	cRZCmdLine_00914174(const char *cmdLine);
	cRZCmdLine_00914174(const cIGZCmdLine &cmdLine);
	virtual ~cRZCmdLine_00914174();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual uint32_t argc() const;
	virtual const char *const argv(int32_t index) const;
	virtual bool GetCommandLineText(cIGZString &value) const;
	virtual int Find(const cIGZString &searchTerm, bool caseSensitive) const;
	virtual int32_t FindSubString(const cIGZString &value, bool caseSensitive) const;
	virtual bool IsSwitchPresent(char argument, cIGZString &value, bool escapeQuotedValues) const;
	virtual int32_t GetIndexOfSwitch(char argument, int32_t startIndex) const;
	virtual bool IsSwitchPresent(const cIGZString &argument) const;
	virtual bool IsSwitchPresent(const cIGZString &argument, cIGZString &value, bool escapeQuotedValues) const;
	virtual int32_t GetIndexOfSwitch(const cIGZString &argument, int32_t startIndex) const;
	virtual bool InsertArgument(const cIGZString &argument, int32_t index);
	virtual bool EraseArgument(int32_t index);
	virtual const cRZString &operator[](int index) const;

protected:
	void ConvertStringArrayToString(const std::vector<cRZString> &array, cRZString &str);

	uint32_t refCount;
	std::vector<cRZString> arguments;
	cRZString fullText;
	cRZString emptyStr;
};

// codegen-only: __forceinline. The same helper as in the integrated ConvertStringToStringArray (0x00914C70), where it is needed
// too: with plain inline /O1 calls it, and 179 rows differ there and 85 here.
__forceinline bool IsSpace_00914174(char c) { return c == '\n' || c == '\t' || c == ' '; }
#pragma code_seg(".text$00914174")
void cRZCmdLine_00914174::ConvertStringArrayToString(const std::vector<cRZString> &array, cRZString &str)
{
	str.erase();
	for (uint32_t i = 0, count = array.size(); i < count; i++)
	{
		bool quoted = false;
		for (uint32_t j = 0, length = array[i].length(); j < length; j++)
		{
			if (IsSpace_00914174(array[i][j]))
			{
				quoted = true;
				break;
			}
		}
		if (quoted)
		{
			str.push_back('"');
		}
		str.append(array[i]);
		if (quoted)
		{
			str.push_back('"');
		}
		if (i + 1 < count)
		{
			str.push_back(' ');
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
