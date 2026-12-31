// flags: o1
#include <vector>
#include <list>
#include <map>
#include <utility>
#include <deque>
#include <string.h>
#include <string>

#include <windows.h>
#include <algorithm>
#undef min
#undef max
#include <new>
#include "cRZString.h"

class cRZTime
{
public:
	cRZTime();   // 0x00470B50
	uint32_t Hour() const;     // 0x00417870
	uint32_t Minute() const;   // 0x004178B0
	uint32_t mTime;
};

// (a text file the reporter writes: the object at +0x64 of the reporter, 0xB4 bytes)
class cRZTextFileX
{
public:
	cRZTextFileX(const char *path);                       // 0x009307B5
	~cRZTextFileX();                                      // 0x00472DC0
	bool Open(int access, int create, int share);         // 0x0093066E
	bool Close();                                         // 0x009188A5
	bool ReadLine(char *buffer, uint32_t *length);        // 0x00930A23
	void Write(const char *text, uint32_t length);        // 0x009306DE
	uint8_t pad0[0x18];
	bool isOpen;
	uint8_t pad1[0xB4 - 0x19];
};

class cRZCrashReporterX
{
public:
	void WriteHexDump(uint32_t address, const uint8_t *data, uint32_t length, int groupsPerLine, int bytesPerGroup, int align);   // 0x0091EA04
	void WriteInstructionData(CONTEXT *context);    // 0x0091EC61

	cRZString name0;             // +0x00
	cRZString name1;             // +0x14
	cRZString name2;             // +0x28
	cRZString name3;             // +0x3C
	cRZString dumpFileName;      // +0x50
	cRZTextFileX sub;            // +0x64
};

// (the byte buffer: a vector of bytes, built and destroyed out of line)
class tGZDBWriteBuffer : public std::vector<unsigned char>
{
public:
	tGZDBWriteBuffer(const std::allocator<unsigned char> &a = std::allocator<unsigned char>());   // 0x0045BB10
	~tGZDBWriteBuffer();                                        // 0x00676DA0
	void PushBackNotInline(const unsigned char &value);         // 0x00478890
};

// extern, not literals: with its own string sections in the file, tools/objplace.c does not find the SEH scope table
// (section ".rdata~4" after the strings were renamed)
extern const char kInstructionDataHeader[];       // 0x00ACF5B4, Instruction data: (EIP is 0x%08x)
extern const char kInstructionDataUnreadable[];   // 0x00ACF574, Instruction data is not readable -- Unable to get the EIP.

#pragma code_seg(".text$0091EC61")
void cRZCrashReporterX::WriteInstructionData(CONTEXT *context)
{
	cRZString line;
	tGZDBWriteBuffer data;
	DWORD eip = context->Eip;
	DWORD start = eip - 0x80;
	DWORD end = eip + 0x80;
	bool any = false;
	if (!IsBadReadPtr((const void *)eip, 1))
	{
		line.Sprintf(kInstructionDataHeader, eip);
		sub.Write(line.c_str(), line.size());
		for (DWORD p = start; p < end; p++)
		{
			__try
			{
				data.PushBackNotInline(*(unsigned char *)p);
				any = true;
			}
			__except (EXCEPTION_EXECUTE_HANDLER)
			{
				if (!any)
					start++;
			}
		}
		WriteHexDump(start, &data[0], data.size(), 0x20, 1, 1);
	}
	else
	{
		line.Sprintf(kInstructionDataUnreadable);
		sub.Write(line.c_str(), line.size());
	}
}

#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
