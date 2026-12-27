// flags: game
// Constructor of an input control with one interface pointer, a block of plain state and a caption string (names inferred).
// codegen-only: novtable on cIGZUnknown and cIGZString; without it cl stores a vtable of the base before the string is built.
#define GZ_UNKNOWN_NOVTABLE 1
#include <string.h>
#include <string>
#include "gzcom.h"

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
	cRZString(const std::string &src) : std::string(src), refCount(0) {}   // out-of-line copy 0x00408B90
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src);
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


class cSC4BaseViewInputControl_004BC310
{
public:
	cSC4BaseViewInputControl_004BC310();                      // 0x005FB320
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
protected:
	int field_0x04;
	int field_0x08;
	uint32_t mID;                                    // +0x0c
	int mCursor;                                     // +0x10
	char pad_0x14[0x28 - 0x14];
};

class cIGZListener_004BC310 : public cIGZUnknown
{
public:
	virtual bool DoMessage(void *message) = 0;
};
#include "cRZAutoRefCount.h"

class cCaptionViewInputControl_004BC310 : public cSC4BaseViewInputControl_004BC310, public cIGZListener_004BC310
{
public:
	cCaptionViewInputControl_004BC310();
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(void *message);
private:
	cRZAutoRefCount<cIGZUnknown> mObject;                 // +0x2c
	float field_0x30_004BC310;
	float field_0x34_004BC310;
	int field_0x38_004BC310;
	int field_0x3c_004BC310;
	bool field_0x40_004BC310;
	int field_0x44_004BC310, field_0x48_004BC310, field_0x4c_004BC310, field_0x50_004BC310, field_0x54_004BC310, field_0x58_004BC310;
	int field_0x5c_004BC310, field_0x60_004BC310, field_0x64_004BC310, field_0x68_004BC310, field_0x6c_004BC310, field_0x70_004BC310;
	cRZString mText;                                 // +0x74
};

#pragma code_seg(".text$004BC310")
cCaptionViewInputControl_004BC310::cCaptionViewInputControl_004BC310()
	: field_0x30_004BC310(1.0f), field_0x34_004BC310(1.0f), field_0x38_004BC310(-1), field_0x3c_004BC310(-1), field_0x40_004BC310(false),
	  field_0x44_004BC310(0), field_0x48_004BC310(0), field_0x4c_004BC310(0), field_0x50_004BC310(0), field_0x54_004BC310(0), field_0x58_004BC310(0),
	  field_0x5c_004BC310(0), field_0x60_004BC310(0), field_0x64_004BC310(0), field_0x68_004BC310(0), field_0x6c_004BC310(0), field_0x70_004BC310(0)
{
	mCursor = 0;
	mID = 0x69701127;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
