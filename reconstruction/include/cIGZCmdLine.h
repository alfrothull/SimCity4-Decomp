#ifndef SC4_CIGZCMDLINE_H
#define SC4_CIGZCMDLINE_H
// cIGZCmdLine: 15 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZString;

class cIGZCmdLine : public cIGZUnknown
{
public:
	virtual uint32_t argc() const = 0;   // slot 3
	virtual const char *const argv(int32_t index) const = 0;
	virtual bool GetCommandLineText(cIGZString &value) const = 0;
	virtual int32_t Find(const cIGZString &value, bool caseSensitive) const = 0;
	virtual int32_t FindSubString(const cIGZString &value, bool caseSensitive) const = 0;
	virtual bool IsSwitchPresent(char argument, cIGZString &value, bool escapeQuotedValues) const = 0;   // slot 10
	virtual int32_t GetIndexOfSwitch(char argument, int32_t startIndex) const = 0;   // slot 12
	virtual bool IsSwitchPresent(const cIGZString &argument) const = 0;   // slot 9
	virtual bool IsSwitchPresent(const cIGZString &argument, cIGZString &value, bool escapeQuotedValues) const = 0;   // slot 8
	virtual int32_t GetIndexOfSwitch(const cIGZString &argument, int32_t startIndex) const = 0;   // slot 11
	virtual bool InsertArgument(const cIGZString &argument, int32_t index) = 0;
	virtual bool EraseArgument(int32_t index) = 0;
};

#endif
