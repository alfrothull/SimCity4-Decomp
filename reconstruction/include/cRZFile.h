#ifndef SC4_CRZFILE_H
#define SC4_CRZFILE_H
// cIGZFile (GZCOM file interface) and cRZFile, the file of the framework.
// Positions and lengths are unsigned: 0x0091CBB3, 0x0091D168 and 0x0091D91C compare the results with jb.
#include <vector>
#include "cRZString.h"

class cIGZFile : public cIGZUnknown
{
public:
	virtual bool Open(uint32_t accessFlags, uint32_t createMode, uint32_t shareFlags) = 0;
	virtual bool IsOpen() const = 0;
	virtual bool Close() = 0;
	virtual uint32_t Position() = 0;
	virtual uint32_t Length() = 0;
	virtual bool SetLength(uint32_t length) = 0;
	virtual uint32_t SeekToBegin() = 0;
	virtual uint32_t SeekToEnd() = 0;
	virtual uint32_t SeekToRelativePosition(int32_t offset) = 0;
	virtual uint32_t SeekToPosition(int32_t position) = 0;
	virtual uint32_t Seek(int32_t offset, int32_t mode) = 0;
	virtual bool Read(void *data, uint32_t byteCount) = 0;
	virtual bool ReadWithCount(void *data, uint32_t &byteCount) = 0;
	virtual bool Write(const void *data, uint32_t byteCount) = 0;
	virtual bool WriteWithCount(const void *data, uint32_t &byteCount) = 0;
	virtual bool Flush() = 0;
	virtual bool Remove() = 0;
	virtual bool Rename(const cIGZString &newName) = 0;
	virtual bool Exists() = 0;
	virtual bool Copy(const cIGZString &srcName, bool overwrite) = 0;
	virtual bool Copy(const cIGZFile &srcFile, bool overwrite) = 0;
	virtual void GetPath(cIGZString &path) const = 0;
	virtual const cIGZString &GetPath() const = 0;
	virtual const char *GetPathCStr() const = 0;
	virtual void SetPath(const cIGZString &path) = 0;
	virtual void SetPath(const char *path) = 0;
	virtual bool GetOpenModes(uint32_t &accessFlags, uint32_t &createMode, uint32_t &shareFlags) = 0;
	virtual void GetBuffering(uint32_t &readBufferSize, uint32_t &writeBufferSize) = 0;
	virtual bool SetBuffering(uint32_t readBufferSize, uint32_t writeBufferSize) = 0;
};

// The buffers' resize(n) is an out-of-line STLport instantiation in the
// original (0x00478AA0); this STLport would expand it inline, so it is
// called through a non-inline declaration with the same signature.
class tRZFileBuffer : public std::vector<uint8_t>
{
public:
	void ResizeNotInline(size_type newSize);
};

class cRZFile : public cIGZFile
{
public:
	cRZFile();   // 0x00918B96
	cRZFile(const char *path);   // 0x00919A60
	cRZFile(const cIGZString &path);   // 0x00918C00

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Open(uint32_t accessFlags, uint32_t createMode, uint32_t shareFlags);   // 0x00919B00
	virtual bool IsOpen() const;
	virtual bool Close();   // 0x009188A5
	virtual uint32_t Position();
	virtual uint32_t Length();   // 0x009186F5
	virtual bool SetLength(uint32_t length);   // 0x009188F1
	virtual uint32_t SeekToBegin();
	virtual uint32_t SeekToEnd();
	virtual uint32_t SeekToRelativePosition(int32_t offset);
	virtual uint32_t SeekToPosition(int32_t position);   // 0x00918374
	virtual uint32_t Seek(int32_t offset, int32_t mode);
	virtual bool Read(void *data, uint32_t byteCount);   // 0x00918382
	virtual bool ReadWithCount(void *data, uint32_t &byteCount);   // 0x009192A9
	virtual bool Write(const void *data, uint32_t byteCount);   // 0x009183AD
	virtual bool WriteWithCount(const void *data, uint32_t &byteCount);
	virtual bool Flush();
	virtual bool Remove();
	virtual bool Rename(const cIGZString &newName);
	virtual bool Exists();
	virtual bool Copy(const cIGZString &srcName, bool overwrite);
	virtual bool Copy(const cIGZFile &srcFile, bool overwrite);
	virtual void GetPath(cIGZString &path) const;
	virtual const cIGZString &GetPath() const;   // 0x0091C570
	virtual const char *GetPathCStr() const;
	virtual void SetPath(const cIGZString &path);   // 0x00919474
	virtual void SetPath(const char *path);
	virtual bool GetOpenModes(uint32_t &accessFlags, uint32_t &createMode, uint32_t &shareFlags);
	virtual void GetBuffering(uint32_t &readBufferSize, uint32_t &writeBufferSize);
	virtual bool SetBuffering(uint32_t readBufferSize, uint32_t writeBufferSize);
	virtual ~cRZFile();   // 0x00918C70

	static bool MakeTempPathName(cIGZString &name, const cIGZString *suffix);   // 0x0091A497
	static bool Remove(const cIGZString &name);                                 // 0x0091A1A6
	static bool FileExists(const cIGZString &name);                             // 0x00919E96
	static bool Rename(const cIGZString &oldName, const cIGZString &newName);   // 0x0091A225
	static bool Copy(const cIGZString &srcName, const cIGZString &destName, bool overwrite);   // 0x0091A2F9
	static bool SetAttribute(const cIGZString &name, uint32_t attributes, bool set);   // 0x0091A035

protected:
	void UpdateErrorCode();
	bool FillReadBuffer();
	bool FillWriteBuffer(const uint8_t *data, int size);
	bool FlushWriteBuffer();

	cRZString path;                     // +0x04
	bool isOpen;                        // +0x18
	void *fileHandle;                   // +0x1C
	uint32_t accessFlags;               // +0x20
	uint32_t createMode;                // +0x24
	uint32_t shareFlags;                // +0x28
	uint32_t refCount;                  // +0x2C
	uint32_t lastError;                 // +0x30
	cRZString unknown34;                // +0x34
	int32_t position;                   // +0x48 (as the caller sees it)
	uint32_t filePointer;               // +0x4C (the handle's)
	uint32_t readBufferSize;            // +0x50
	tRZFileBuffer readBuffer;           // +0x54
	int32_t bufferedReadFilePosition;   // +0x60
	int32_t readBytesBuffered;          // +0x64
	uint32_t writeBufferSize;           // +0x68
	tRZFileBuffer writeBuffer;          // +0x6C
	uint32_t bufferedWriteFilePosition; // +0x78
	int32_t writeBytesBuffered;         // +0x7C
};

#endif
