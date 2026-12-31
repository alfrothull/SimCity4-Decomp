// flags: o1
// cRZTextFile (inferred name, vtable 0x00AD1E58): see the class comment below.
#define NOMINMAX
#include <windows.h>
#include <vector>
#include <string>
#include <algorithm>
#include <string.h>
#include "cRZFile.h"

template <class T> inline const T &MinRef(const T &a, const T &b) { return a < b ? a : b; }

// cRZTextFile (inferred name): a cRZFile that recognises a UTF-16 byte order
// mark when opened and reads and writes whole lines.
class cRZTextFile : public cRZFile
{
public:
	cRZTextFile();
	cRZTextFile(const cIGZString &pathStr);
	cRZTextFile(const char *pathCStr);
	virtual ~cRZTextFile();

	virtual bool Open(uint32_t accessFlags, uint32_t createMode, uint32_t shareFlags);

	bool WriteLine(const void *data, uint32_t byteCount);
	bool ReadLine(cIGZString &line);
	bool ReadLine(void *buffer, uint32_t *size);

protected:
	int32_t encoding;                           // +0x80 (2 = UTF-16)
	bool hasByteOrderMark;                      // +0x84
	std::string narrowLine;                     // +0x88
	std::basic_string<unsigned short> wideLine; // +0x94
	cRZString lineString;                       // +0xA0
};

#pragma code_seg(".text$0093072D")
cRZTextFile::cRZTextFile()
	: cRZFile(), encoding(0), hasByteOrderMark(false)
{
}

#pragma code_seg(".text$0093076E")
cRZTextFile::cRZTextFile(const cIGZString &pathStr)
	: cRZFile(pathStr), encoding(0), hasByteOrderMark(false)
{
}

#pragma code_seg(".text$009307B5")
cRZTextFile::cRZTextFile(const char *pathCStr)
	: cRZFile(pathCStr), encoding(0), hasByteOrderMark(false)
{
}

#pragma code_seg(".text$0093066E")
bool cRZTextFile::Open(uint32_t access, uint32_t create, uint32_t share)
{
	if (cRZFile::Open(access, create, share))
	{
		uint32_t bom = 0;
		if ((uint32_t)Length() >= 2 && Read(&bom, 2))
		{
			if ((uint16_t)bom == 0xFFFE || (uint16_t)bom == 0xFEFF)
			{
				encoding = 2;
				hasByteOrderMark = true;
			}
			else
				SeekToPosition(0);
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$009306DE")
bool cRZTextFile::WriteLine(const void *data, uint32_t byteCount)
{
	if (Write(data, byteCount))
	{
		if (encoding == 2)
		{
			uint16_t *wide = (uint16_t *)&byteCount;
			wide[0] = 0xD;
			wide[1] = 0xA;
			return Write(wide, 4);
		}
		char *narrow = (char *)&byteCount + 2;
		narrow[0] = 0xD;
		narrow[1] = 0xA;
		return Write(narrow, 2);
	}
	return false;
}

#pragma code_seg(".text$00930A23")
bool cRZTextFile::ReadLine(void *buffer, uint32_t *size)
{
	cRZString line;
	if (ReadLine(line))
	{
		uint32_t n = line.length();
		uint32_t capacity = *size;
		uint32_t n2 = MinRef(n, capacity);
		*size = n2;
		memcpy(buffer, line.data(), n2);
		return true;
	}
	return false;
}
#pragma code_seg()
