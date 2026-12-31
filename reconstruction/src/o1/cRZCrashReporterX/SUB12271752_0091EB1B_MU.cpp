// flags: o1
// cRZCrashReporter: writes the stack around the exception's ESP (see also WriteInstructionData, 0x0091EC61).
#include <vector>
#include <string.h>
#include <string>

#include <windows.h>
#include <algorithm>
#undef min
#undef max
#include <new>
#include "cRZString.h"

// reads the thread information block: +4 is the stack base, +8 the stack limit
extern "C" unsigned long __readfsdword(unsigned long offset);
#pragma intrinsic(__readfsdword)

// (a text file the reporter writes: the object at +0x64 of the reporter, 0xB4 bytes)
class cRZTextFileX_0091EB1B
{
public:
	cRZTextFileX_0091EB1B(const char *path);                       // 0x009307B5
	~cRZTextFileX_0091EB1B();                                      // 0x00472DC0
	bool Open(int access, int create, int share);         // 0x0093066E
	bool Close();                                         // 0x009188A5
	bool ReadLine(char *buffer, uint32_t *length);        // 0x00930A23
	void Write(const char *text, uint32_t length);        // 0x009306DE
	uint8_t pad0[0x18];
	bool isOpen;
	uint8_t pad1[0xB4 - 0x19];
};

class cRZCrashReporterX_0091EB1B
{
public:
	void WriteHexDump(uint32_t address, const uint8_t *data, uint32_t length, int groupsPerLine, int bytesPerGroup, int align);   // 0x0091EA04
	void WriteStackData(CONTEXT *context);          // 0x0091EB1B

	cRZString name0;             // +0x00
	cRZString name1;             // +0x14
	cRZString name2;             // +0x28
	cRZString name3;             // +0x3C
	cRZString dumpFileName;      // +0x50
	cRZTextFileX_0091EB1B sub;            // +0x64
};

// (the byte buffer: a vector of bytes, built and destroyed out of line)
class tGZDBWriteBuffer_0091EB1B : public std::vector<unsigned char>
{
public:
	tGZDBWriteBuffer_0091EB1B(const std::allocator<unsigned char> &a = std::allocator<unsigned char>());   // 0x0045BB10
	~tGZDBWriteBuffer_0091EB1B();                                        // 0x00676DA0
	void PushBackNotInline(const unsigned char &value);         // 0x00478890
};

// extern, not literals: with its own string sections in the file, tools/objplace.c does not find the SEH scope table
extern const char kStackDataHeader_0091EB1B[];         // 0x00ACF548, Stack data: (ESP is 0x%08x)
extern const char kStackDataInvalidRange_0091EB1B[];   // 0x00ACF518, Stack data is not readable -- invalid range.
extern const char kStackDataException_0091EB1B[];      // 0x00ACF4E0, Stack data is not readable -- exception during read.

#pragma code_seg(".text$0091EB1B")
void cRZCrashReporterX_0091EB1B::WriteStackData(CONTEXT *context)
{
	DWORD limit = 0;
	DWORD base = 0;
	DWORD esp = context->Esp;
	tGZDBWriteBuffer_0091EB1B data;
	cRZString line;
	base = __readfsdword(4);
	limit = __readfsdword(8);
	line.Sprintf(kStackDataHeader_0091EB1B, esp);
	sub.Write(line.c_str(), line.size());
	__try
	{
		if (esp >= limit && esp < base)
		{
			DWORD start = std::max(limit, esp - 0x180);
			DWORD end = std::min(base, esp + 0x180);
			for (DWORD p = start; p < end; p++)
				data.PushBackNotInline(*(unsigned char *)p);
			WriteHexDump(start, &data[0], data.size(), 8, 4, 4);
		}
		else
		{
			line.Sprintf(kStackDataInvalidRange_0091EB1B);
			sub.Write(line.c_str(), line.size());
		}
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
		line.Sprintf(kStackDataException_0091EB1B);
		sub.Write(line.c_str(), line.size());
	}
}

#pragma code_seg()
