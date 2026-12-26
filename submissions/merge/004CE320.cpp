#include <list>
#include <set>
#include <vector>

#include <ctype.h>
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
// cIGZString / cRZString copied from ep1/include (codegen-only (tested: the plain form is worse): cIGZString is novtable, the original stores only the cRZString vptr)
// cIGZString: the GZCOM string interface (method order as in Scion; MSVC lays
// out each overload group in reverse).

class __declspec(novtable) cIGZString : public cIGZUnknown
{
public:
	virtual void FromChar(const char *otherStr) = 0;
	virtual void FromChar(const char *otherStr, uint32_t length) = 0;
	virtual const char *ToChar() const = 0;
	virtual const char *Data() const = 0;
	virtual uint32_t Strlen() const = 0;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const = 0;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual cIGZString &operator=(const cIGZString &other) = 0;
	virtual void Copy(const cIGZString &src) = 0;
	virtual void Resize(uint32_t newLength) = 0;
	virtual cIGZString &Append(const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Append(const cIGZString &src) = 0;
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Erase(uint32_t position, uint32_t length) = 0;
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual void Sprintf(const char *format, ...) = 0;
};
// cRZString: the framework's cIGZString implementation over an STLport string.
// Layout (from the inline constructors in game code): cIGZString vptr
// (vtable 0x00A80810), the string at +4, the reference count at +0x10.

class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1)
		: std::string(src, position, count), refCount(0) {}   // inline (ix1, 26 Nov): out-of-line COMDAT copy at 0x408BE0
	// (inline, with an inline operator=: the original's temporaries built
	// from const char * drop the destructor's vptr store, which only an
	// inline body lets cl do; the game-code copies at 0x408480 and
	// 0x4D7ED0 are out-of-line copies of these)
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src);   // 0x00408B90
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src) : std::string(src.Data(), src.Strlen()), refCount(0) {}
	virtual ~cRZString() {}

	void MakeLower();

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};
// The development attempt log; only the member used here is named (the full class is with 004CE440).
class cSC4DevelopmentAttemptLog_004CDF80
{
public:
	virtual void vfn_0x00_004CDF80();
	char pad_0x04[0x34 - 0x04];
	std::vector<unsigned int> *outcomeCounts;                    // +0x34, one vector per column, indexed by outcome
};
void DebugPrintf_004CDF80(const char *format, ...);                       // 0x4C3750
#pragma code_seg(".text$004CDF80")
static void GetOutcomeText_004CDF80(int outcome, cRZString &outcomeText)
{
	switch (outcome)
	{
	case 27:
	{
		cRZString text("success");
		outcomeText = text;
		break;
	}
	case 20:
	{
		cRZString text("not enough construction resources");
		outcomeText = text;
		break;
	}
	case 5:
	{
		cRZString text("no lot configuration");
		outcomeText = text;
		break;
	}
	case 11:
	{
		cRZString text("no building big enough");
		outcomeText = text;
		break;
	}
	case 13:
	{
		cRZString text("all buildings too big");
		outcomeText = text;
		break;
	}
	case 12:
	{
		cRZString text("stage too small");
		outcomeText = text;
		break;
	}
	case 14:
	{
		cRZString text("stage too big");
		outcomeText = text;
		break;
	}
	case 22:
	{
		cRZString text("wrong land value");
		outcomeText = text;
		break;
	}
	case 6:
	{
		cRZString text("wrong zone");
		outcomeText = text;
		break;
	}
	case 7:
	{
		cRZString text("wrong purpose");
		outcomeText = text;
		break;
	}
	case 8:
	{
		cRZString text("wrong wealth");
		outcomeText = text;
		break;
	}
	case 9:
	{
		cRZString text("wrong style");
		outcomeText = text;
		break;
	}
	case 3:
	{
		cRZString text("no lot");
		outcomeText = text;
		break;
	}
	case 4:
	{
		cRZString text("lot not ready");
		outcomeText = text;
		break;
	}
	case 1:
	{
		cRZString text("nothing to reoccupy");
		outcomeText = text;
		break;
	}
	case 15:
	{
		cRZString text("resident has different purpose");
		outcomeText = text;
		break;
	}
	case 16:
	{
		cRZString text("resident has different wealth");
		outcomeText = text;
		break;
	}
	case 17:
	{
		cRZString text("not bigger than existing stage");
		outcomeText = text;
		break;
	}
	case 19:
	{
		cRZString text("just built recently");
		outcomeText = text;
		break;
	}
	case 18:
	{
		cRZString text("historical");
		outcomeText = text;
		break;
	}
	case 26:
	{
		cRZString text("no power");
		outcomeText = text;
		break;
	}
	case 25:
	{
		cRZString text("no water");
		outcomeText = text;
		break;
	}
	case 23:
	{
		cRZString text("no fire coverage");
		outcomeText = text;
		break;
	}
	case 24:
	{
		cRZString text("no park");
		outcomeText = text;
		break;
	}
	case 21:
	{
		cRZString text("poor roads");
		outcomeText = text;
		break;
	}
	case 10:
	{
		cRZString text("too steep");
		outcomeText = text;
		break;
	}
	case 2:
	{
		cRZString text("monopoly piece");
		outcomeText = text;
		break;
	}
	case 0:
	{
		cRZString text("unknown failure");
		outcomeText = text;
		break;
	}
	}
}
#pragma code_seg()

#pragma code_seg(".text$004CE320")
void PrintCapEffects_004CDF80(cSC4DevelopmentAttemptLog_004CDF80 *log)
{
	enum { kOutcomeCount = 28, kColumnCount = 13 };
	cRZString prefix("|   ");
	DebugPrintf_004CDF80("%s\n", prefix.c_str());
	DebugPrintf_004CDF80("%s%33s _Grow_ _TOA__ _LPLC_ _LCLE_ _LCLA_ _LCLS_ _Bld__ _ILCS_ _ILS__ _IAL__ __PB__ _ILCC_ _IBC__\n", prefix.c_str(), "");
	for (int outcome = 0; outcome < kOutcomeCount; ++outcome)
	{
		cRZString outcomeText;
		GetOutcomeText_004CDF80(outcome, outcomeText);
		DebugPrintf_004CDF80("%s%33s ", prefix.c_str(), outcomeText.c_str());
		for (int column = 0; column < kColumnCount; ++column)
		{
			unsigned int count = log->outcomeCounts[column][outcome];
			if (count > 0)
				DebugPrintf_004CDF80("%6d ", count);
			else
				DebugPrintf_004CDF80("     . ");
		}
		DebugPrintf_004CDF80("\n");
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// merge-into: src/game/cSC4ViewInputControlQuery/SUB12220616_004CE440_MU.cpp
// merge-vas: 004CE320
