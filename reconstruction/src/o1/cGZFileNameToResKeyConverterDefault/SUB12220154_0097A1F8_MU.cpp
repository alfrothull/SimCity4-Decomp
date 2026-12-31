// flags: o1
// cGZFileNameToResKeyConverterDefault_0097A1F8 (vtable 0x00AD8FA4): recognises file names
// that carry resource ids as 8 or 16 hex digits at the start or end of the stem_0097A1F8.
#include <stddef.h>
#include <string>
#include <ctype.h>
#include <stdlib.h>
#include "gzcom.h"
#include "cRZString.h"
#include "cGZPersistResourceKey.h"

unsigned long __cdecl RZHexToULong_0097A1F8(const char *hex);   // 0x0090FCEF

class cGZFileNameToResKeyConverterDefault_0097A1F8
{
public:
	cGZFileNameToResKeyConverterDefault_0097A1F8();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_0097A1F8(cIGZString *name);
	virtual bool FileNameToKey(const cIGZString &fileName, cGZPersistResourceKey &key);
	virtual bool vfn_0x14_0097A1F8(uint32_t);
	virtual void vfn_0x18_0097A1F8(uint32_t);
	virtual ~cGZFileNameToResKeyConverterDefault_0097A1F8();

private:
	bool ParseStem(const cRZString &stem_0097A1F8, uint32_t length);

	uint32_t value_0x04;
	bool idAtStart;        // +0x08
	bool idAtEnd;          // +0x09
	uint32_t value_0x0c;
};

__forceinline uint32_t ParseHex8_0097A1F8(const char *digits)
{
	cRZString text(digits, 8);
	return strtoul(text.ToChar(), 0, 16);
}

__forceinline int CountLeadingHexDigits_0097A1F8(const char *text, int limit)
{
	int count = 0;
	while (count < limit)
	{
		if (!(isxdigit)(text[count]))
			break;
		count++;
	}
	return count;
}

// The original parses the ids but never stores them in the key, and never
// reports success.
__forceinline bool cGZFileNameToResKeyConverterDefault_0097A1F8::ParseStem(const cRZString &stem_0097A1F8, uint32_t length)
{
	if (length >= 8)
	{
		if (idAtStart)
		{
			const char *text = stem_0097A1F8.cRZString::ToChar();
			int limit = 16;
			if (length < 16)
				limit = length;
			int digitCount = CountLeadingHexDigits_0097A1F8(text, limit);
			if (digitCount >= 8)
			{
				ParseHex8_0097A1F8(text);
				if (length >= 16 && digitCount >= 16)
					ParseHex8_0097A1F8(text + 8);
				return false;
			}
		}
		if (idAtEnd)
		{
			int last = length - 1;
			int stop = length < 16 ? 0 : length - 16;
			const char *text = stem_0097A1F8.cRZString::ToChar();
			while (last >= stop)
			{
				if (!(isxdigit)(text[last]))
					break;
				last--;
			}
			uint32_t digitCount = length - last - 1;
			if (digitCount >= 8)
			{
				if (digitCount >= 16)
				{
					cRZString low(text + length - 8, 8);
					RZHexToULong_0097A1F8(low.ToChar());
					cRZString high(text + length - 16, 8);
					RZHexToULong_0097A1F8(high.ToChar());
				}
				else
				{
					cRZString digits(text + length - 8, 8);
					RZHexToULong_0097A1F8(digits.ToChar());
				}
			}
		}
	}
	return false;
}

#pragma code_seg(".text$0097A1F8")
bool cGZFileNameToResKeyConverterDefault_0097A1F8::FileNameToKey(const cIGZString &fileName, cGZPersistResourceKey &key)
{
	uint32_t length = fileName.Strlen();
	uint32_t dot = fileName.RFind(".", 0, true);
	if (dot < length)
	{
		cRZString stem_0097A1F8(fileName.Data(), dot);
		cRZString extension(fileName.Data() + dot + 1, dot);
		return ParseStem(stem_0097A1F8, dot);
	}
	return false;
}

#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
