// flags: o1
// NM 00971CC7 cGZDBSegmentPackedFile::DoWriteRecordFile_0096FA6B: orig 795 B, ours 792 B, 24 diff lines; register/slot order
// NM 00972233 cGZDBSegmentPackedFile::CompactDatabase_0096FA6B: orig 783 B, ours 783 B, 4 diff lines; push order of CopyDatabaseRecords_0096FA6B args
// NM 0096F3ED cGZDBSegmentPackedFile::DoCloseRecord_0096FA6B: orig 167 B, ours 152 B, 26 diff lines
// NM 0096FA6B cGZDBSegmentPackedFile::CloseOpenRecords: orig 164 B, ours 162 B, 21 diff lines
// cGZDBSegmentPackedFile: a database segment stored in one packed file (a
// cRZFile member), guarded by a critical section. Method set follows Scion;
// the class is declared here only as far as these methods need, with the
// original's layout.
#include <vector>
#include <list>
#include <deque>
#include <set>
#include <utility>
#include <algorithm>
#include <string.h>
#include "cRZString.h"
#include "cIGZDBSegmentPackedFile.h"
#include "cIGZPersistDBRecord.h"
#include "cIGZPersistDBSegment.h"
#include "cIGZPersistDBSerialRecord.h"
#include "cIGZPersistResourceKeyList.h"

typedef void *HANDLE;
struct cGZPersistResourceKey;

class cIGZFile : public cIGZUnknown
{
public:
	virtual bool Open(uint32_t accessFlags, uint32_t createMode, uint32_t shareFlags) = 0;
	virtual bool IsOpen() const = 0;
	virtual bool Close() = 0;
	virtual int32_t Position() = 0;
	virtual int32_t Length() = 0;
	virtual bool SetLength(uint32_t length) = 0;
	virtual int32_t SeekToBegin() = 0;
	virtual int32_t SeekToEnd() = 0;
	virtual int32_t SeekToRelativePosition(int32_t offset) = 0;
	virtual int32_t SeekToPosition(int32_t position) = 0;
	virtual int32_t Seek(int32_t offset, int32_t mode) = 0;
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
	cRZFile(const cIGZString &pathStr);

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Open(uint32_t accessFlags, uint32_t createMode, uint32_t shareFlags);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual int32_t Position();
	virtual int32_t Length();
	virtual bool SetLength(uint32_t length);
	virtual int32_t SeekToBegin();
	virtual int32_t SeekToEnd();
	virtual int32_t SeekToRelativePosition(int32_t offset);
	virtual int32_t SeekToPosition(int32_t position);
	virtual int32_t Seek(int32_t offset, int32_t mode);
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
	virtual ~cRZFile();

	static bool MakeTempPathName(cIGZString &name, const cIGZString *suffix);   // 0x0091A497
	static bool Remove(const cIGZString &name);                                 // 0x0091A1A6

protected:
	static bool FileExists(const cIGZString &name);
	static bool Rename(const cIGZString &oldName, const cIGZString &newName);
	static bool Copy(const cIGZString &srcName, const cIGZString &destName, bool overwrite);

protected:
	void UpdateErrorCode();
	bool FillReadBuffer();
	bool FillWriteBuffer(const uint8_t *data, int size);
	bool FlushWriteBuffer();

	cRZString path;                     // +0x04
	bool isOpen;                        // +0x18
	HANDLE fileHandle;                  // +0x1C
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

class cIGZCriticalSection
{
public:
	virtual uint32_t Release() = 0;
	virtual uint32_t Lock() = 0;
	virtual uint32_t Unlock() = 0;
	virtual uint32_t TryLock() = 0;
	virtual uint32_t IsValid() = 0;
	virtual uint32_t IsLocked() = 0;
};

class cRZCriticalSection : public cIGZCriticalSection
{
public:
	cRZCriticalSection();
	virtual ~cRZCriticalSection();
	virtual uint32_t Release();
	virtual uint32_t Lock();
	virtual uint32_t Unlock();
	virtual uint32_t TryLock();
	virtual uint32_t IsValid();
	virtual uint32_t IsLocked();
protected:
	virtual uint32_t GetCriticalSectionHandle(void *handleOut);
private:
	void *data;
};

struct cGZPersistResourceKey
{
	bool IsEqual(const cGZPersistResourceKey &other) const;   // 0x00431180
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

class cIGZPersistResourceKeyFilter;

class cGZPersistDBSegment_0096FA6B : public cIGZPersistDBSegment
{
public:
	cGZPersistDBSegment_0096FA6B();
	virtual ~cGZPersistDBSegment_0096FA6B();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Lock();
	virtual bool Unlock();

	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);
	virtual bool GetResourceKeyList(cIGZPersistResourceKeyList &list);

	virtual bool TestForRecord(const cGZPersistResourceKey &key);
	virtual uint32_t GetRecordSize(const cGZPersistResourceKey &key);
	virtual bool OpenRecord(const cGZPersistResourceKey &key, cIGZPersistDBRecord **record, int32_t accessMode);
	virtual bool CreateNewRecord(const cGZPersistResourceKey &key, cIGZPersistDBRecord **record);
	virtual bool CloseRecord(cIGZPersistDBRecord *record);
	virtual bool CloseRecord(cIGZPersistDBRecord **record);
	virtual bool AbortRecord(cIGZPersistDBRecord *record);
	virtual bool AbortRecord(cIGZPersistDBRecord **record);
	virtual bool DeleteRecord(const cGZPersistResourceKey &key);
	virtual uint32_t ReadRecord(const cGZPersistResourceKey &key, void *buffer, uint32_t &recordSize);
	virtual bool WriteRecord(const cGZPersistResourceKey &key, void *buffer, uint32_t recordSize);

	virtual void FinalRelease_0096FA6B();

	virtual bool DoTestForRecord_0096FA6B(cGZPersistResourceKey const &key) = 0;
	virtual int32_t DoGetRecordSize_0096FA6B(cGZPersistResourceKey const &key) = 0;
	virtual bool DoOpenRecord_0096FA6B(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags) = 0;
	virtual bool DoCreateNewRecord_0096FA6B(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr) = 0;
	virtual bool DoCloseRecord_0096FA6B(cIGZPersistDBRecord *record) = 0;
	virtual bool DoAbortRecord_0096FA6B(cIGZPersistDBRecord *record) = 0;
	virtual bool DoDeleteRecord_0096FA6B(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t DoReadRecord_0096FA6B(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool DoWriteRecord_0096FA6B(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;

protected:
	uint32_t refCount;                    // +0x04
	cRZCriticalSection criticalSection;   // +0x08
};

// (the containers are stood in for where only out-of-line members of their
// STLport instantiations are called)
struct KeyTGI_0096FA6B
{
	KeyTGI_0096FA6B() {}
	KeyTGI_0096FA6B(const cGZPersistResourceKey &key) : type(key.type), group(key.group), instance(key.instance) {}
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

struct tMapInsRes_0096FA6B
{
	tMapInsRes_0096FA6B();
	void *node;
};

struct tInsertResult_0096FA6B
{
	tInsertResult_0096FA6B();
	void *node;
	bool inserted;
};

struct tSpan_0096FA6B
{
	uint32_t position;
	uint32_t size;
};

struct tRecordDataInfo_0096FA6B
{
	uint32_t unknown[4];
	uint32_t position;   // +0x10
	uint32_t size;       // +0x14
};

// the record's entry in the table of open records (cGZDBSerialRecord based)
class tOpenRec_0096FA6B : public cIGZPersistDBSerialRecord, public cIGZPersistDBRecord
{
public:
	uint8_t unknown08[0x38];
	uint32_t mode;       // +0x40
	uint32_t unknown44;  // +0x44
	uint32_t unknown48;
	uint32_t unknown4C;  // +0x4C
};

struct tOpenPairIns_0096FA6B
{
	tOpenPairIns_0096FA6B() {}
	tOpenPairIns_0096FA6B(const cGZPersistResourceKey &k, tOpenRec_0096FA6B *r) : first(k), second(r) {}
	void Set(const cGZPersistResourceKey &k, tOpenRec_0096FA6B *r) { first.type = k.type; first.group = k.group; first.instance = k.instance; second = r; }
	KeyTGI_0096FA6B first;
	tOpenRec_0096FA6B *second;
};

struct tOpenRecordNode_0096FA6B
{
	uint8_t unknown[0x1C];
	tOpenRec_0096FA6B *record;
};

struct tPairResult_0096FA6B
{
	tPairResult_0096FA6B();
	void *node;
	void *table;
	bool inserted;
};

struct tRecordPair_0096FA6B
{
	tRecordPair_0096FA6B() {}
	tRecordPair_0096FA6B(const tRecordPair_0096FA6B &o) : key(o.key), position(o.position), size(o.size) {}
	tRecordPair_0096FA6B(const KeyTGI_0096FA6B &k, uint32_t s, uint32_t p) : key(k), position(p), size(s) {}
	KeyTGI_0096FA6B key;
	uint32_t position;
	uint32_t size;
};

struct tHashIterator_0096FA6B
{
	tHashIterator_0096FA6B &operator++();   // 0x0096F5B7
	tHashIterator_0096FA6B() {}
	tHashIterator_0096FA6B(void *node, void *table) : node(node), table(table) {}
	tHashIterator_0096FA6B(const tHashIterator_0096FA6B &o) : node(o.node), table(o.table) {}
	void *node;
	void *table;
};

inline bool operator!=(const tHashIterator_0096FA6B &a, const tHashIterator_0096FA6B &b)
{
	return a.node != b.node;
}

class tRecordIndex_0096FA6B
{
public:
	tRecordIndex_0096FA6B();                                         // 0x00969AD5
	~tRecordIndex_0096FA6B();                                        // 0x0099784E
	tRecordDataInfo_0096FA6B *FindNode_0096FA6B(const KeyTGI_0096FA6B &key);           // 0x0096EEA9
	tHashIterator_0096FA6B begin();                                  // 0x0097C081
	tHashIterator_0096FA6B find(const KeyTGI_0096FA6B &key) { return tHashIterator_0096FA6B(FindNode_0096FA6B(key), this); }
	tHashIterator_0096FA6B end() { return tHashIterator_0096FA6B(NULL, this); }
	tPairResult_0096FA6B Insert(const tRecordPair_0096FA6B &value);           // 0x0097005C
	void Erase(tHashIterator_0096FA6B it);                           // 0x0097C221
	uint32_t storage[5];
};

struct tMapIterator_0096FA6B
{
	void *node;
};

inline bool operator!=(const tMapIterator_0096FA6B &a, const tMapIterator_0096FA6B &b)
{
	return a.node != b.node;
}

inline bool operator==(const tMapIterator_0096FA6B &a, const tMapIterator_0096FA6B &b)
{
	return a.node == b.node;
}

class tOpenRecordMapD_0096FA6B
{
public:
	tMapInsRes_0096FA6B Insert(const struct tOpenPairIns_0096FA6B &value); // 0x0096F5CD
	tOpenRecordMapD_0096FA6B();                                       // 0x0096F57B
	~tOpenRecordMapD_0096FA6B();                                      // 0x0096F0FF
	void *FindNode_0096FA6B(const cGZPersistResourceKey &key);       // 0x0097989F (_M_find)
	void Erase(tMapIterator_0096FA6B it);                            // 0x00927CF8
	tMapIterator_0096FA6B find(const cGZPersistResourceKey &key) { tMapIterator_0096FA6B it; it.node = FindNode_0096FA6B(key); return it; }
	tMapIterator_0096FA6B end() { tMapIterator_0096FA6B it; it.node = header; return it; }
	void *header;
	uint32_t unknown[2];
};

struct tCompressedPair_0096FA6B
{
	tCompressedPair_0096FA6B(const cGZPersistResourceKey &k, uint32_t s) : key(k), size(s) {}
	KeyTGI_0096FA6B key;
	uint32_t size;
};

struct tCompressedValueTable_0096FA6B
{
	tPairResult_0096FA6B Insert(const tCompressedPair_0096FA6B &value);       // 0x0097C51A
	void EraseKey_0096FA6B(const cGZPersistResourceKey &key);        // 0x0097E4B6
	tCompressedValueTable_0096FA6B();                                // 0x00969AD5
	~tCompressedValueTable_0096FA6B();                               // 0x0099784E
	void Clear();                                           // 0x0097C1A2
	tHashIterator_0096FA6B begin();                                  // 0x0097C081
	tHashIterator_0096FA6B find(const cGZPersistResourceKey &key);   // 0x0096F290
	tHashIterator_0096FA6B end() { return tHashIterator_0096FA6B(NULL, this); }
	uint32_t storage[5];
};

struct tU32Pair_0096FA6B
{
	uint32_t key;
	uint32_t count;
};

struct tU32Set_0096FA6B
{
	void *FindNode_0096FA6B(const uint32_t &key);                    // 0x0058EFE0
	tHashIterator_0096FA6B find(const uint32_t &key);                // 0x006F1530
	tPairResult_0096FA6B Insert(const tU32Pair_0096FA6B &value);              // 0x005E06D0
	void Erase(tHashIterator_0096FA6B it);                           // 0x0092DC3A
	tU32Set_0096FA6B();                                              // 0x0060EE30
	~tU32Set_0096FA6B();                                             // 0x0058F3A0
	void Clear();                                           // 0x008EBA60
	uint32_t storage[5];
};

struct tHoleSetD_0096FA6B
{
	tInsertResult_0096FA6B Insert(const tSpan_0096FA6B &value);               // 0x0096F594
	tHoleSetD_0096FA6B();                                            // 0x0092E6C9
	~tHoleSetD_0096FA6B();                                           // 0x0096F116
	void Clear();                                           // 0x0096ED93
	uint32_t storage[3];
};

struct tDBPFHeader_0096FA6B
{
	tDBPFHeader_0096FA6B();   // 0x0096D8BC
	uint32_t signature, majorVersion, minorVersion, currentUserVersionMajor, currentUserVersionMinor;
	uint32_t reserved0, timestampCreated, timestampModified, indexMajorVersion;
	uint32_t indexEntryCount, indexRecordOffset, indexTableSize;
	uint32_t holeEntryCount, holeRecordOffset, holeRecordSize;
	uint32_t indexMinorVersion, indexTableOffset;
	char reserved1[28];
};

class cGZDBSegmentPackedFile : public cIGZDBSegmentPackedFile, public cGZPersistDBSegment_0096FA6B
{
public:
	cGZDBSegmentPackedFile();   // 0x0097212D
	cGZDBSegmentPackedFile *Construct();   // (the constructor, called under another name)
	virtual ~cGZDBSegmentPackedFile();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual cIGZPersistDBSegment *AsIGZPersistDBSegment();
	virtual bool Init();
	virtual bool Shutdown();
	virtual uint32_t GetFileStartingOffset();
	virtual bool SetFileStartingOffset(uint32_t offset);
	virtual void GetPath(cIGZString &path);
	virtual bool SetPath(cIGZString const &path);
	virtual void GetCurrentUserVersion(uint32_t &majorVersion, uint32_t &minorVersion);
	virtual void GetNextUserVersion(uint32_t &majorVersion, uint32_t &minorVersion);
	virtual void SetNextUserVersion(uint32_t majorVersion, uint32_t minorVersion);
	virtual bool SetFileBuffering(uint32_t readBufferSize, uint32_t writeBufferSize);
	virtual bool SetHoleUseFlags(int32_t flags);
	virtual void SetHoleCompactionMinimumRatio(float minRatio);
	virtual bool IsRecordOpen(const cGZPersistResourceKey &key);
	virtual bool GetRecordAsIGZFile(cIGZPersistDBRecord *record, cIGZFile **outFile);
	virtual uint32_t GetRecordSizeRaw(const cGZPersistResourceKey &key);
	virtual uint32_t ReadRecordRaw(const cGZPersistResourceKey &key, void *buffer, uint32_t &recordSize);
	virtual bool WriteRecordRaw(const cGZPersistResourceKey &key, void *buffer, uint32_t recordSize);
	virtual uint32_t GetRecordPosition(const cGZPersistResourceKey &key);
	virtual uint32_t GetUsedTypeCount();
	virtual uint32_t GetUsedGroupCount();
	virtual void EnableUsedTypeAndGroupCounting(bool enabled);
	virtual uint32_t CopyDatabaseRecords(cIGZPersistDBSegment *targetSegment, cIGZPersistResourceKeyFilter *filter, bool unknown3, bool keepOriginalRecords);
	virtual uint32_t CopyDatabaseRecords(const cIGZString &targetPath, cIGZPersistResourceKeyFilter *filter, bool unknown3, bool keepOriginalRecords);
	virtual bool CompactDatabase();
	virtual bool VerifyDatabase();
	virtual bool EnableCompressionForAllRecords(bool value);
	virtual bool EnableCompressionByType(uint32_t type, bool value);
	virtual bool EnableCompressionByGroup(uint32_t group, bool value);
	virtual bool GetRecordCompressed(const cGZPersistResourceKey &key);
	virtual void SetRecordCompressed(const cGZPersistResourceKey &key, bool compress, uint32_t uncompresedSize);
	virtual uint32_t GetCompressedRecordLength(const cGZPersistResourceKey &key);
	virtual bool AllocateSpace(uint32_t &unknown1, uint32_t unknown2);
	virtual bool FreeSpace(uint32_t unknown1, uint32_t unknown2);
	virtual bool ReallocateSpace(const cGZPersistResourceKey &key, uint32_t &unknown2, uint32_t unknown3);
	virtual bool GetFreeSpaceMetrics(uint32_t &unknown1, uint32_t &unknown2);

	// the cGZPersistDBSegment_0096FA6B base's methods that are overridden
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen);
	virtual bool Open(bool readable, bool writable);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual bool Flush();
	virtual uint32_t GetSegmentID_0096FA6B() const;
	virtual bool SetSegmentID_0096FA6B(uint32_t const &id);
	virtual uint32_t GetRecordCount_0096FA6B(cIGZPersistResourceKeyFilter *filter);
	virtual uint32_t GetResourceKeyList_0096FA6B(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);
	virtual void FinalRelease_0096FA6B();
	virtual bool DoTestForRecord_0096FA6B(cGZPersistResourceKey const &key);
	virtual int32_t DoGetRecordSize_0096FA6B(cGZPersistResourceKey const &key);
	virtual bool DoOpenRecord_0096FA6B(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags);
	virtual bool DoCreateNewRecord_0096FA6B(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoCloseRecord_0096FA6B(cIGZPersistDBRecord *record);
	virtual bool DoAbortRecord_0096FA6B(cIGZPersistDBRecord *record);
	virtual bool DoDeleteRecord_0096FA6B(cGZPersistResourceKey const &key);
	virtual uint32_t DoReadRecord_0096FA6B(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool DoWriteRecord_0096FA6B(cGZPersistResourceKey const &key, void *data, uint32_t length);

	// the packed file's own additions
	virtual bool DoOpenRecordForWrite_0096FA6B(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoReadRecordFile_0096FA6B(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool DoWriteRecordFile_0096FA6B(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool GetModificationTime_0096FA6B(uint32_t &creationTime, uint32_t &modificationTime);
	virtual bool SeekAbsolute_0096FA6B(int32_t position);
	virtual bool ReadFileSpan_0096FA6B(void *data, uint32_t offset, uint32_t length);
	virtual bool ReadFileSpanWithCount_0096FA6B(void *data, uint32_t offset, uint32_t &length);
	virtual bool WriteFileSpan_0096FA6B(const void *data, uint32_t offset, uint32_t length);

public:
	bool WriteHeaderRecord_0096FA6B();                 // 0x0096E37B
	bool WriteIndexRecord_0096FA6B();                  // 0x0096FB0F
	bool WriteHoleRecord_0096FA6B();                   // 0x0096EF83
	bool WriteCompressedSetRecord_0096FA6B();          // 0x0096FE20
	bool ShouldCompactDatabase_0096FA6B();             // 0x0096EF02
	bool CloseOpenRecords();                  // 0x0096FA6B
	uint32_t CopyDatabaseRecordsFrom_0096FA6B(cIGZPersistDBSegment *segment, cIGZPersistResourceKeyFilter *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);
	bool CopyDatabaseRecord_0096FA6B(cIGZPersistDBSegment *segment, const cGZPersistResourceKey &key, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);   // 0x009708BE
	char AdjustUsedCounts_0096FA6B(uint32_t type, uint32_t group, bool add);   // 0x0097139C
	uint32_t GetCompressedValue_0096FA6B(const cGZPersistResourceKey &key);    // 0x00970030
	void WriteOpenRecord_0096FA6B(tOpenRec_0096FA6B *rec, const cGZPersistResourceKey &key);   // 0x00971617
	void ReleaseOpenRecord_0096FA6B(cIGZPersistDBRecord *rec);                        // 0x0096E363
	bool VerifyHeaderRecordIntegrity_0096FA6B();
	bool DecompressRecord_0096FA6B(const cGZPersistResourceKey &key, uint8_t *&data, uint32_t &decompressedSize);   // 0x0096FF7E
	bool DecompressRecord_0096FA6B(uint32_t offset, uint32_t size, uint8_t *&data, uint32_t &decompressedSize);   // 0x0096E6F4
	bool VerifyIndexRecordIntegrity_0096FA6B();        // 0x0096FC95
	bool ReadHoleRecord_0096FA6B();                    // 0x0096FCE8
	bool ReadCompressedSetRecord_0096FA6B();           // 0x009718B9
	void WriteEmptyHeaderRecord_0096FA6B();            // 0x0096E99A
	uint32_t FindHeaderRecord_0096FA6B();              // 0x009725FB
	bool ReadIndexRecord_0096FA6B();                   // 0x00972761 (inferred)
	bool ReadHeaderRecord_0096FA6B();                  // 0x00972999
	bool VerifyHoleRecordIntegrity_0096FA6B();
	bool ShouldRecordBeCompressed_0096FA6B(const cGZPersistResourceKey &key, uint32_t size);   // 0x0096FF01
	static bool __fastcall CompressData_0096FA6B(uint8_t *data, uint32_t size, uint8_t *&compressedData, uint32_t &compressedSize);   // 0x0096E4DC
	bool DecompressData_0096FA6B(uint8_t *data, uint32_t size, uint8_t *&decompressedData, uint32_t &decompressedSize);   // 0x0096E617
	bool ShouldRecordBeCompressed_0096FA6B(uint8_t *data, uint32_t size, uint8_t *&compressedData, uint32_t &compressedSize);   // 0x0096EA47
protected:
	bool isInitialized;                   // +0x14
	uint32_t segmentID;                   // +0x18
	uint32_t openFlags;                   // +0x1C (1 readable, 2 writable)
	uint32_t unknown20;                   // +0x20
	tRecordIndex_0096FA6B *recordIndex;            // +0x24
	bool recordsChanged;                  // +0x28
	cRZString path;                       // +0x2C
	cRZFile file;                         // +0x40
	uint32_t fileStartingOffset;          // +0xC0
	uint32_t readBufferSize;              // +0xC4
	uint32_t writeBufferSize;             // +0xC8
	uint32_t nextUserVersionMajor;        // +0xCC
	uint32_t nextUserVersionMinor;        // +0xD0
	uint32_t unknownD4;                   // +0xD4
	tOpenRecordMapD_0096FA6B openRecords;           // +0xD8
	tDBPFHeader_0096FA6B header;                   // +0xE4
	int32_t holeUseFlags;                 // +0x144
	float holeCompactionMinimumRatio;     // +0x148
	tHoleSetD_0096FA6B holes;                      // +0x14C
	bool holesChanged;                    // +0x158
	uint8_t unknown159;                   // +0x159
	bool countingEnabled;                 // +0x15A
	uint8_t unknown15B;                   // +0x15B
	tU32Set_0096FA6B usedTypes;                    // +0x15C
	tU32Set_0096FA6B usedGroups;                   // +0x170
	uint8_t unknown184;                   // +0x184
	bool compressAllRecords;              // +0x185
	uint8_t unknown186[2];                // +0x186
	tU32Set_0096FA6B compressedTypes;              // +0x188
	tU32Set_0096FA6B compressedGroups;             // +0x19C
	tCompressedValueTable_0096FA6B compressedRecords;   // +0x1B0
	void *buffer1C4;                      // +0x1C4
};

void *__cdecl TreeIncD6_0096FA6B(void *node);   // 0x0040D4C0

#pragma code_seg(".text$0096FA6B")
bool cGZDBSegmentPackedFile::CloseOpenRecords()
{
    bool result = false;
    if (openFlags & 3)
    {
        if (((uint32_t *)&openRecords)[1])
        {
            std::list<cIGZPersistDBRecord *> pending;
            void *header = openRecords.header;
            for (void *node = *(void **)((char *)header + 8); node != header; node = TreeIncD6_0096FA6B(node))
            {
                cIGZPersistDBRecord *base = ((tOpenRecordNode_0096FA6B *)node)->record;
                base->AddRef();
                pending.push_back(base);
            }
            for (std::list<cIGZPersistDBRecord *>::iterator i = pending.begin(); i != pending.end(); ++i)
            {
                cIGZPersistDBRecord *rec = *i;
                CloseRecord(&rec);
            }
        }
        result = true;
    }
    return result;
}
#pragma code_seg()
// submitted: noratheexplora
