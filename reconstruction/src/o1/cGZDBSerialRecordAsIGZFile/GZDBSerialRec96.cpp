// flags: o1
#include "cRZFile.h"
#include "cIGZDBSerialRecordAsIGZFile.h"
#include "cIGZPersistDBSerialRecord.h"
// cGZDBSerialRecordAsIGZFile: presents a serial database record as a
// cIGZFile (vtables 0x00AD8468, cIGZFile part 0x00AD83E8). Layout and method
// set follow Scion; methods Scion's sources reproduce exactly are linked from
// Scion and only declared here. Unlike Scion, the file methods call the
// serial record's own size and position methods.

class cGZDBSerialRecordAsIGZFile : public cIGZDBSerialRecordAsIGZFile, public cIGZFile
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual ~cGZDBSerialRecordAsIGZFile();

	virtual bool SetDBSerialRecord(cIGZPersistDBSerialRecord *record);
	virtual cIGZPersistDBSerialRecord *GetDBSerialRecord();
	virtual cIGZFile *AsIGZFile();

	virtual bool Open(uint32_t accessFlags, uint32_t createMode, uint32_t shareFlags);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual uint32_t Position();
	virtual uint32_t Length();
	virtual bool SetLength(uint32_t length);
	virtual uint32_t SeekToBegin();
	virtual uint32_t SeekToEnd();
	virtual uint32_t SeekToRelativePosition(int32_t offset);
	virtual uint32_t SeekToPosition(int32_t position);
	virtual uint32_t Seek(int32_t offset, int32_t mode);
	virtual bool Read(void *data, uint32_t byteCount);
	virtual bool ReadWithCount(void *data, uint32_t &byteCount);
	virtual bool Write(const void *data, uint32_t byteCount);
	virtual bool WriteWithCount(const void *data, uint32_t &byteCount);
	virtual bool Flush();
	virtual bool Remove();
	virtual bool Rename(const cIGZString &newName);
	virtual bool Exists();
	virtual bool Copy(const cIGZString &srcName, bool overwrite);
	virtual bool Copy(const cIGZFile &srcFile, bool overwrite);
	virtual void GetPath(cIGZString &path) const;
	virtual const cIGZString &GetPath() const;
	virtual const char *GetPathCStr() const;
	virtual void SetPath(const cIGZString &path);
	virtual void SetPath(const char *path);
	virtual bool GetOpenModes(uint32_t &accessFlags, uint32_t &createMode, uint32_t &shareFlags);
	virtual void GetBuffering(uint32_t &readBufferSize, uint32_t &writeBufferSize);
	virtual bool SetBuffering(uint32_t readBufferSize, uint32_t writeBufferSize);

protected:
	uint32_t refCount;                    // +0x08
	cIGZPersistDBSerialRecord *record;    // +0x0C
};

// (0x8A32C0AC: GZIID_cIGZDBSerialRecordAsIGZFile)

#pragma code_seg(".text$0096E93A")
cGZDBSerialRecordAsIGZFile::~cGZDBSerialRecordAsIGZFile()
{
	if (record)
		Close();
}

#pragma code_seg()

// @place 0096ECAD ??_GcGZDBSerialRecordAsIGZFile@@UAEPAXI@Z
