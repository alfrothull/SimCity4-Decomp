// flags: o1
// cRZFile: the framework's cIGZFile over a Win32 file handle, with read and
// write buffering (vtable 0x00ABFED0). Interface order follows Scion; the
// layout is the original's, which has 0x14 more bytes than Scion's before
// the position (assumed here to be a second string).
#include <windows.h>
#include <vector>
#include <string>
#include "cRZFile.h"

#pragma code_seg(".text$009192A9")
bool cRZFile::ReadWithCount(void *data, uint32_t &byteCount)
{
    if (isOpen)
    {
        if (byteCount != 0)
        {
            if (writeBytesBuffered != 0)
            {
                FlushWriteBuffer();
            }
            if (readBufferSize != 0)
            {
                uint8_t *dest = (uint8_t *)data;
                int32_t remaining = byteCount;
                bool result = true;
                int32_t count;
                if (position >= bufferedReadFilePosition)
                {
                    if (position < bufferedReadFilePosition + readBytesBuffered)
                    {
                        int32_t offset = position - bufferedReadFilePosition;
                        count = readBytesBuffered - offset < remaining ? readBytesBuffered - offset : remaining;
                        memcpy(dest, &readBuffer[0] + offset, count);
                        dest += count;
                        remaining -= count;
                        position += count;
                    }
                }
                while (remaining != 0)
                {
                    bufferedReadFilePosition = 0;
                    readBytesBuffered = 0;
                    if (filePointer != position)
                    {
                        result = SeekToPosition(position) == position;
                    }
                    if (!result)
                    {
                        break;
                    }
                    result = FillReadBuffer();
                    if (!result || readBytesBuffered == 0)
                    {
                        break;
                    }
                    count = readBytesBuffered < remaining ? readBytesBuffered : remaining;
                    memcpy(dest, &readBuffer[0], count);
                    dest += count;
                    remaining -= count;
                    position += count;
                }
                byteCount -= remaining;
                return result;
            }
            BOOL ok = ReadFile(fileHandle, data, byteCount, (DWORD *)&byteCount, NULL);
            if (ok)
            {
                filePointer += byteCount;
            }
            else
            {
                filePointer = SetFilePointer(fileHandle, 0, NULL, FILE_CURRENT);
                UpdateErrorCode();
            }
            position = filePointer;
            return ok != 0;
        }
        return true;
    }
    return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
