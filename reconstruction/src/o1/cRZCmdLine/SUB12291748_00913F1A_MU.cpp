// flags: o1
// cRZCmdLine::GetIndexOfSwitch for a single-letter switch.
#include <vector>
#include <string>
#include "cRZString.h"
#include "cIGZCmdLine.h"

class cRZCmdLine_00913F1A : public cIGZCmdLine
{
public:
	cRZCmdLine_00913F1A(const char *cmdLine);
	cRZCmdLine_00913F1A(const cIGZCmdLine &cmdLine);
	virtual ~cRZCmdLine_00913F1A();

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

#pragma code_seg(".text$00913F1A")
// Index of the first argument from startIndex on that is a switch character followed by the
// given option letter (in either case) and nothing else, or -1.
int cRZCmdLine_00913F1A::GetIndexOfSwitch(char option, int startIndex) const
{
	if (startIndex < 0)
		startIndex = 0;
	if (startIndex < (int)arguments.size())
	{
		cRZString delimiters("/-\\");
		char lower, upper;
		uint32_t count;   // (set in both arms: found by trial; with one assignment behind them the registers differ)
		if (option >= 'A' && option <= 'Z')
		{
			upper = option;
			lower = option + ('a' - 'A');
			count = arguments.size();
		}
		else
		{
			if (option >= 'a' && option <= 'z')
			{
				lower = option;
				upper = option - ('a' - 'A');
			}
			else
			{
				upper = option;
				lower = option;
			}
			count = arguments.size();
		}
		for (uint32_t i = startIndex; i < count; i++)
		{
			const cRZString &arg = arguments[i];
			if (arg.size() == 2)
			{
				char letter = arg[1];
				if (delimiters.find(arg[0]) < delimiters.size() && (letter == lower || letter == upper))
					return i;
			}
		}
	}
	return -1;
}

#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
