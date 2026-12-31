// flags: o1
// cRZTextFile_00930833::ReadLine (0x00930833)
#define NOMINMAX
#include <windows.h>
#include <vector>
#include <string>
#include <algorithm>
#include <string.h>
#include "cRZFile.h"

// the conversions of the line buffers to a cRZString (shared template code)
void ConvertWideToRZString_00930833(const std::basic_string<unsigned short> &src, cRZString &dest);   // 0x0090E901
void ConvertToRZString_00930833(const std::string &src, cRZString &dest);                              // 0x0090FBE5

// cRZTextFile_00930833 (inferred name): a cRZFile that recognises a UTF-16 byte order
// mark when opened and reads and writes whole lines.
class cRZTextFile_00930833 : public cRZFile
{
public:
	cRZTextFile_00930833();
	cRZTextFile_00930833(const cIGZString &pathStr);
	cRZTextFile_00930833(const char *pathCStr);
	virtual ~cRZTextFile_00930833();

	virtual bool Open(uint32_t accessFlags, uint32_t createMode, uint32_t shareFlags);

	bool WriteLine_00930833(const void *data, uint32_t byteCount);
	bool ReadLine(cIGZString &line);
	bool ReadLine(void *buffer, uint32_t *size);

protected:
	int32_t encoding;                           // +0x80 (2 = UTF-16)
	bool hasByteOrderMark;                      // +0x84
	std::string narrowLine;                     // +0x88
	std::basic_string<unsigned short> wideLine; // +0x94
	cRZString lineString;                       // +0xA0
};
#pragma code_seg(".text$00930833")
bool cRZTextFile_00930833::ReadLine(cIGZString &line)
{
	bool gotAny = false;
	bool wasOpen = IsOpen();
	line.Resize(0);
	if (wasOpen || Open(1, 2, 1))
	{
		int32_t pos = Position();
		int32_t length = Length();
		if (length > pos)
		{
			int32_t charSize = (encoding == 2) + 1;
			int32_t remaining = length - pos;
			bool endOfLine = false;
			if (encoding == 2)
				wideLine.clear();
			else
				narrowLine.clear();
			lineString.Resize(0);
			while (remaining != 0)
			{
				// At most 0x80 bytes are read at a time. The binary leaves 4 more bytes behind them in an otherwise packed
				// frame, so the buffer is a little larger; room for one terminating character is a guess (1 to 4 bytes fit).
				char buffer[0x80 + sizeof(uint16_t)];
				int32_t chunk = remaining > 0x80 ? 0x80 : remaining;
				if (!Read(buffer, chunk))
					break;
				remaining -= chunk;
				int32_t i = 0;
				for (; i < chunk; i += charSize)
				{
					int32_t ch = (charSize == 1) ? (uint8_t)buffer[i] : ((uint16_t *)buffer)[i / 2];
					if (ch == '\r' || ch == '\n')
					{
						endOfLine = true;
						SeekToPosition(pos + i + charSize);
						uint16_t nextChar;
						if (Read(&nextChar, charSize))
						{
							int32_t next = (charSize == 1) ? (uint8_t)nextChar : (uint16_t)nextChar;
							if (!((next == '\r' || next == '\n') && next != ch))
								SeekToRelativePosition(-charSize);
						}
						break;
					}
				}
				if (encoding == 2)
					wideLine.append((unsigned short *)buffer, i);
				else
					narrowLine.append(buffer, i);
				gotAny = true;
				if (endOfLine)
					break;
				pos = Position();
			}
			if (encoding == 2)
				ConvertWideToRZString_00930833(wideLine, lineString);
			else
				ConvertToRZString_00930833(narrowLine, lineString);
			line.FromChar(lineString.data(), lineString.length());
		}
	}
	return gotAny;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
