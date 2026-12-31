// flags: o1
// cRZFile: the framework's cIGZFile over a Win32 file handle, with read and
// write buffering (vtable 0x00ABFED0). Interface order follows Scion except
// for the Copy overloads, which the vtable has the other way round; the
// layout is the original's, which has 0x14 more bytes than Scion's before
// the position (assumed here to be a second string).
#include <windows.h>
#include <vector>
#include <string>
#include "cRZFile.h"

#pragma code_seg(".text$009182FF")
bool cRZFile::QueryInterface(uint32_t iid, void **outPtr)
{
	// (GZIID_cIGZFile, GZIID_cIGZUnknown; the goto reproduces the block order)
	if (iid == 0xE0203645)
		goto found;
	if (iid == 1)
	{
found:
		*outPtr = this;
		AddRef();
		return true;
	}
	return false;
}

#pragma code_seg(".text$0091832B")
uint32_t cRZFile::Release()
{
	if (refCount > 1)
		return --refCount;
	delete this;
	return 0;
}

#pragma code_seg(".text$00918345")
uint32_t cRZFile::Position()
{
	int32_t result = -1;
	if (isOpen)
		result = position;
	return result;
}

#pragma code_seg(".text$00918382")
bool cRZFile::Read(void *data, uint32_t byteCount)
{
	uint32_t count = byteCount;
	if (ReadWithCount(data, count))
		return byteCount == count;
	return false;
}

#pragma code_seg(".text$009183AD")
bool cRZFile::Write(const void *data, uint32_t byteCount)
{
	uint32_t count = byteCount;
	if (WriteWithCount(data, count))
		return byteCount == count;
	return false;
}

#pragma code_seg(".text$009183D8")
bool cRZFile::GetOpenModes(uint32_t &accessFlagsOut, uint32_t &createModeOut, uint32_t &shareFlagsOut)
{
	if (isOpen)
	{
		accessFlagsOut = accessFlags;
		createModeOut = createMode;
		shareFlagsOut = shareFlags;
		return true;
	}
	return false;
}

#pragma code_seg(".text$00918402")
void cRZFile::GetBuffering(uint32_t &readBufferSizeOut, uint32_t &writeBufferSizeOut)
{
	readBufferSizeOut = readBufferSize;
	writeBufferSizeOut = writeBufferSize;
}

// (0x20000001 and 0x20000002: GZFileErrorAccessDenied, GZFileErrorAlreadyExists
// in Scion's naming, which this mapping contradicts)
#pragma code_seg(".text$00918577")
void cRZFile::UpdateErrorCode()
{
	DWORD error = GetLastError();
	switch (error)
	{
	case ERROR_ACCESS_DENIED:
		lastError = 0x20000002;
		break;
	case ERROR_ALREADY_EXISTS:
		lastError = 0x20000001;
		break;
	default:
		lastError = error;
	}
}

#pragma code_seg(".text$009186F5")
uint32_t cRZFile::Length()
{
	uint32_t length = (uint32_t)-1;
	if (isOpen)
	{
		length = GetFileSize(fileHandle, NULL);
		if (length == (uint32_t)-1)
			UpdateErrorCode();
		else if (writeBytesBuffered != 0 && length < position)
			length = position;
	}
	return length;
}

#pragma code_seg(".text$009187B1")
bool cRZFile::FlushWriteBuffer()
{
	bool result = true;
	if (writeBytesBuffered != 0)
	{
		DWORD written = writeBytesBuffered;
		if (WriteFile(fileHandle, &writeBuffer[0], written, &written, NULL))
		{
			filePointer += written;
			bufferedWriteFilePosition = filePointer;
		}
		else
		{
			filePointer = SetFilePointer(fileHandle, 0, NULL, FILE_CURRENT);
			result = false;
			bufferedWriteFilePosition = filePointer;
		}
		writeBytesBuffered = 0;
	}
	return result;
}

#pragma code_seg(".text$0091880E")
void cRZFile::GetPath(cIGZString &out) const
{
	out.FromChar(path.data(), path.length());
}

#pragma code_seg(".text$009188A5")
bool cRZFile::Close()
{
	if (isOpen)
	{
		FlushWriteBuffer();
		bufferedReadFilePosition = 0;
		readBytesBuffered = 0;
		bufferedWriteFilePosition = 0;
		writeBytesBuffered = 0;
		if (!CloseHandle(fileHandle))
			UpdateErrorCode();
		fileHandle = INVALID_HANDLE_VALUE;
		accessFlags = 0;
		createMode = 0;
		shareFlags = 0;
		filePointer = 0;
		isOpen = false;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009188F1")
bool cRZFile::SetLength(uint32_t length)
{
	bool result = false;
	if (isOpen)
	{
		bufferedReadFilePosition = 0;
		readBytesBuffered = 0;
		FlushWriteBuffer();
		if (SetFilePointer(fileHandle, length, NULL, FILE_BEGIN) == INVALID_SET_FILE_POINTER)
		{
			UpdateErrorCode();
			result = false;
		}
		else if (!SetEndOfFile(fileHandle))
		{
			UpdateErrorCode();
			result = false;
		}
		else
			result = true;
		position = filePointer = SetFilePointer(fileHandle, 0, NULL, FILE_CURRENT);
	}
	return result;
}

#pragma code_seg(".text$0091895A")
uint32_t cRZFile::Seek(int32_t offset, int32_t mode)
{
	if (isOpen)
	{
		DWORD method;
		switch (mode)
		{
		case 0:
			method = FILE_BEGIN;
			break;
		case 1:
			method = FILE_CURRENT;
			if (filePointer != position)
			{
				method = FILE_BEGIN;
				offset += position;
			}
			break;
		case 2:
			method = FILE_END;
			break;
		default:
			return Position();
		}

		FlushWriteBuffer();
		int32_t result = SetFilePointer(fileHandle, offset, NULL, method);
		if (result == -1)
		{
			position = filePointer = SetFilePointer(fileHandle, 0, NULL, FILE_CURRENT);
			UpdateErrorCode();
		}
		else
			position = filePointer = result;
		return result;
	}
	return -1;
}

#pragma code_seg(".text$009189E2")
bool cRZFile::Flush()
{
	if (isOpen)
	{
		bool buffered = writeBytesBuffered > 0;
		FlushWriteBuffer();
		BOOL ok = TRUE;
		if (buffered)
		{
			ok = FlushFileBuffers(fileHandle);
			if (!ok)
				UpdateErrorCode();
		}
		return ok != 0;
	}
	return false;
}

#pragma code_seg(".text$00918B96")
cRZFile::cRZFile()
	: isOpen(false), fileHandle(INVALID_HANDLE_VALUE), accessFlags(0), createMode(0), shareFlags(0),
	  refCount(0), lastError(0x20000000), position(0), filePointer(0), readBufferSize(0x200),
	  bufferedReadFilePosition(0), readBytesBuffered(0), writeBufferSize(0x200),
	  bufferedWriteFilePosition(0), writeBytesBuffered(0)
{
}

#pragma code_seg(".text$00918C00")
cRZFile::cRZFile(const cIGZString &pathStr)
	: path(pathStr),isOpen(false), fileHandle(INVALID_HANDLE_VALUE), accessFlags(0), createMode(0), shareFlags(0),
	  refCount(0), lastError(0x20000000), position(0), filePointer(0), readBufferSize(0x200),
	  bufferedReadFilePosition(0), readBytesBuffered(0), writeBufferSize(0x200),
	  bufferedWriteFilePosition(0), writeBytesBuffered(0)
{
}

#pragma code_seg(".text$00918C70")
cRZFile::~cRZFile()
{
	if (isOpen)
		Close();
}

#pragma code_seg(".text$00918F67")
bool cRZFile::FillReadBuffer()
{
	bool result = false;
	if (readBuffer.empty())
		readBuffer.ResizeNotInline(readBufferSize);
	DWORD bytesRead = readBufferSize;
	if (ReadFile(fileHandle, &readBuffer[0], bytesRead, &bytesRead, NULL))
	{
		bufferedReadFilePosition = filePointer;
		filePointer += bytesRead;
		readBytesBuffered = bytesRead;
		result = true;
	}
	else
	{
		filePointer = SetFilePointer(fileHandle, 0, NULL, FILE_CURRENT);
		bufferedReadFilePosition = 0;
		readBytesBuffered = 0;
	}
	return result;
}

#pragma code_seg(".text$00918FD8")
bool cRZFile::FillWriteBuffer(const uint8_t *data, int size)
{
	bool result = true;
	if (size > 0)
	{
		if (writeBuffer.empty())
			writeBuffer.ResizeNotInline(writeBufferSize);
		if (writeBytesBuffered == 0)
			bufferedWriteFilePosition = filePointer;
		if (writeBytesBuffered + size <= (int)writeBufferSize)
		{
			memcpy(&writeBuffer[0] + writeBytesBuffered, data, size);
			writeBytesBuffered += size;
		}
		else
		{
			do
			{
				if (!result)
					break;
				int count = writeBufferSize - writeBytesBuffered;
				if (count >= size)
					count = size;
				if (count != 0)
				{
					memcpy(&writeBuffer[0] + writeBytesBuffered, data, count);
					writeBytesBuffered += count;
					data += count;
					size -= count;
				}
				if (writeBytesBuffered == (int)writeBufferSize)
					result = FlushWriteBuffer();
			} while (size != 0);
		}
	}
	return result;
}

#pragma code_seg(".text$00919081")
bool cRZFile::SetBuffering(uint32_t newReadBufferSize, uint32_t newWriteBufferSize)
{
	if (newReadBufferSize == (uint32_t)-1)
		newReadBufferSize = 0x200;
	newReadBufferSize &= ~1;
	if (newReadBufferSize > 0 && newReadBufferSize < 4)
		newReadBufferSize = 4;
	if (newReadBufferSize > 0x1F4000)
		newReadBufferSize = 0x1F4000;
	if (newReadBufferSize < readBufferSize)
	{
		bufferedReadFilePosition = 0;
		readBytesBuffered = 0;
	}
	readBufferSize = newReadBufferSize;
	if (!readBuffer.empty())
		readBuffer.ResizeNotInline(newReadBufferSize);

	if (newWriteBufferSize == (uint32_t)-1)
		newWriteBufferSize = 0x200;
	newWriteBufferSize &= ~1;
	if (newWriteBufferSize > 0 && newWriteBufferSize < 4)
		newWriteBufferSize = 4;
	if (newWriteBufferSize > 0x1F4000)
		newWriteBufferSize = 0x1F4000;
	if (newWriteBufferSize < writeBufferSize)
		FlushWriteBuffer();
	writeBufferSize = newWriteBufferSize;
	if (!writeBuffer.empty())
		writeBuffer.ResizeNotInline(newWriteBufferSize);
	return true;
}

#pragma code_seg(".text$009193E3")
bool cRZFile::WriteWithCount(const void *data, uint32_t &byteCount)
{
	if (isOpen)
	{
		if (readBytesBuffered != 0)
		{
			bufferedReadFilePosition = 0;
			readBytesBuffered = 0;
			if (position != filePointer)
				SeekToPosition(position);
		}
		if (writeBufferSize != 0)
		{
			bool result = FillWriteBuffer((const uint8_t *)data, byteCount);
			position += byteCount;
			return result;
		}

		BOOL ok = WriteFile(fileHandle, data, byteCount, (DWORD *)&byteCount, NULL);
		if (ok)
			filePointer += byteCount;
		else
		{
			filePointer = SetFilePointer(fileHandle, 0, NULL, FILE_CURRENT);
			UpdateErrorCode();
		}
		position = filePointer;
		return ok != 0;
	}
	return false;
}

#pragma code_seg(".text$00919474")
void cRZFile::SetPath(const cIGZString &newPath)
{
	path.assign(newPath.Data(), newPath.Strlen());
}

#pragma code_seg(".text$00919A60")
cRZFile::cRZFile(const char *pathCStr)
	: isOpen(false), fileHandle(INVALID_HANDLE_VALUE), accessFlags(0), createMode(0), shareFlags(0),
	  refCount(0), lastError(0x20000000), position(0), filePointer(0), readBufferSize(0x200),
	  bufferedReadFilePosition(0), readBytesBuffered(0), writeBufferSize(0x200),
	  bufferedWriteFilePosition(0), writeBytesBuffered(0)
{
	if (pathCStr)
	{
		cRZString value(pathCStr);
		path = value;
	}
}

#pragma code_seg(".text$00919D88")
void cRZFile::SetPath(const char *newPath)
{
	if (newPath)
	{
		cRZString value(newPath);
		path = value;
	}
}

#pragma code_seg(".text$0091AB4E")
bool cRZFile::Rename(const cIGZString &newName)
{
	if (IsOpen())
		Close();
	bool result = Rename(path, newName);
	if (!result)
		UpdateErrorCode();
	path = newName;
	return result;
}

#pragma code_seg(".text$0091AB92")
bool cRZFile::Exists()
{
	bool result = FileExists(path);
	if (!result)
		UpdateErrorCode();
	return result;
}

#pragma code_seg(".text$0091ABB2")
bool cRZFile::Copy(const cIGZString &srcName, bool overwrite)
{
	bool result = Copy(srcName, path, overwrite);
	if (!result)
		UpdateErrorCode();
	return result;
}

#pragma code_seg(".text$0091ABDE")
bool cRZFile::Copy(const cIGZFile &srcFile, bool overwrite)
{
	bool result = Copy(cRZString(srcFile.GetPath()), path, overwrite);
	if (!result)
		UpdateErrorCode();
	return result;
}

#pragma code_seg()
