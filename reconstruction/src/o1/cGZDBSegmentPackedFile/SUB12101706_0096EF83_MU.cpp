// flags: o1
// cGZDBSegmentPackedFile: a database segment stored in one packed file (a
// cRZFile member), guarded by a critical section. Method set follows Scion;
// the class is declared here only as far as these methods need, with the
// original's layout.
#include <vector>
#include <deque>
#include <set>
#include <utility>
#include <algorithm>
#include <string.h>
#include "cRZString.h"
#include "cIGZDBSegmentPackedFile.h"
#include "cIGZPersistDBRecord.h"
#include "cIGZPersistDBSerialRecord.h"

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

class cIGZPersistResourceKeyFilter_0096EF83;
class cIGZPersistResourceKeyList_0096EF83 : public cIGZUnknown
{
};

class cIGZPersistDBSegment_0096EF83 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool Open(bool readable, bool writable) = 0;
	virtual bool IsOpen() const = 0;
	virtual bool Close() = 0;
	virtual bool Flush() = 0;
	virtual void GetPath(cIGZString &out) const = 0;
	virtual bool SetPath(cIGZString const &path) = 0;
	virtual bool Lock() = 0;
	virtual bool Unlock() = 0;
	virtual uint32_t GetSegmentID_0096EF83() const = 0;
	virtual bool SetSegmentID_0096EF83(uint32_t const &id) = 0;
	virtual uint32_t GetRecordCount_0096EF83(cIGZPersistResourceKeyFilter_0096EF83 *filter) = 0;
	virtual uint32_t GetResourceKeyList_0096EF83(cIGZPersistResourceKeyList_0096EF83 *list, cIGZPersistResourceKeyFilter_0096EF83 *filter) = 0;
	virtual uint32_t GetResourceKeyList_0096EF83(cIGZPersistResourceKeyList_0096EF83 &list) = 0;
	virtual bool TestForRecord_0096EF83(cGZPersistResourceKey const &key) = 0;
	virtual int32_t GetRecordSize_0096EF83(cGZPersistResourceKey const &key) = 0;
	virtual bool OpenRecord_0096EF83(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out, uint32_t flags) = 0;
	virtual bool CreateNewRecord_0096EF83(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out) = 0;
	virtual bool CloseRecord_0096EF83(cIGZPersistDBRecord *record) = 0;
	virtual bool CloseRecord_0096EF83(cIGZPersistDBRecord **record) = 0;
	virtual bool AbortRecord_0096EF83(cIGZPersistDBRecord *record) = 0;
	virtual bool AbortRecord_0096EF83(cIGZPersistDBRecord **record) = 0;
	virtual bool DeleteRecord_0096EF83(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t ReadRecord_0096EF83(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool WriteRecord_0096EF83(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen) = 0;
};

class cGZPersistDBSegment_0096EF83 : public cIGZPersistDBSegment_0096EF83
{
public:
	cGZPersistDBSegment_0096EF83();
	virtual ~cGZPersistDBSegment_0096EF83();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Lock();
	virtual bool Unlock();

	virtual uint32_t GetResourceKeyList_0096EF83(cIGZPersistResourceKeyList_0096EF83 *list, cIGZPersistResourceKeyFilter_0096EF83 *filter);
	virtual uint32_t GetResourceKeyList_0096EF83(cIGZPersistResourceKeyList_0096EF83 &list);

	virtual bool TestForRecord_0096EF83(cGZPersistResourceKey const &key);
	virtual int32_t GetRecordSize_0096EF83(cGZPersistResourceKey const &key);
	virtual bool OpenRecord_0096EF83(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out, uint32_t flags);
	virtual bool CreateNewRecord_0096EF83(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out);
	virtual bool CloseRecord_0096EF83(cIGZPersistDBRecord *record);
	virtual bool CloseRecord_0096EF83(cIGZPersistDBRecord **recordPtr);
	virtual bool AbortRecord_0096EF83(cIGZPersistDBRecord *record);
	virtual bool AbortRecord_0096EF83(cIGZPersistDBRecord **recordPtr);
	virtual bool DeleteRecord_0096EF83(cGZPersistResourceKey const &key);
	virtual uint32_t ReadRecord_0096EF83(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool WriteRecord_0096EF83(cGZPersistResourceKey const &key, void *data, uint32_t length);

	virtual void FinalRelease_0096EF83();

	virtual bool DoTestForRecord_0096EF83(cGZPersistResourceKey const &key) = 0;
	virtual int32_t DoGetRecordSize_0096EF83(cGZPersistResourceKey const &key) = 0;
	virtual bool DoOpenRecord_0096EF83(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags) = 0;
	virtual bool DoCreateNewRecord_0096EF83(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr) = 0;
	virtual bool DoCloseRecord_0096EF83(cIGZPersistDBRecord *record) = 0;
	virtual bool DoAbortRecord_0096EF83(cIGZPersistDBRecord *record) = 0;
	virtual bool DoDeleteRecord_0096EF83(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t DoReadRecord_0096EF83(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool DoWriteRecord_0096EF83(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;

protected:
	uint32_t refCount;                    // +0x04
	cRZCriticalSection criticalSection;   // +0x08
};

// (the containers are stood in for where only out-of-line members of their
// STLport instantiations are called)
struct KeyTGI_0096EF83
{
	KeyTGI_0096EF83() {}
	KeyTGI_0096EF83(const cGZPersistResourceKey &key) : type(key.type), group(key.group), instance(key.instance) {}
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

struct tMapInsRes_0096EF83
{
	tMapInsRes_0096EF83();
	void *node;
};

struct tInsertResult_0096EF83
{
	tInsertResult_0096EF83();
	void *node;
	bool inserted;
};

struct tSpan_0096EF83
{
	uint32_t position;
	uint32_t size;
};

struct tRecordDataInfo_0096EF83
{
	uint32_t unknown[4];
	uint32_t position;   // +0x10
	uint32_t size;       // +0x14
};

// the record's entry in the table of open records (cGZDBSerialRecord based)
class tOpenRec_0096EF83 : public cIGZPersistDBSerialRecord, public cIGZPersistDBRecord
{
public:
	uint8_t unknown08[0x38];
	uint32_t mode;       // +0x40
	uint32_t unknown44;  // +0x44
	uint32_t unknown48;
	uint32_t unknown4C;  // +0x4C
};

struct tOpenPairIns_0096EF83
{
	tOpenPairIns_0096EF83() {}
	tOpenPairIns_0096EF83(const cGZPersistResourceKey &k, tOpenRec_0096EF83 *r) : first(k), second(r) {}
	void Set(const cGZPersistResourceKey &k, tOpenRec_0096EF83 *r) { first.type = k.type; first.group = k.group; first.instance = k.instance; second = r; }
	KeyTGI_0096EF83 first;
	tOpenRec_0096EF83 *second;
};

struct tPairResult_0096EF83
{
	tPairResult_0096EF83();
	void *node;
	void *table;
	bool inserted;
};

struct tRecordPair_0096EF83
{
	tRecordPair_0096EF83() {}
	tRecordPair_0096EF83(const tRecordPair_0096EF83 &o) : key(o.key), position(o.position), size(o.size) {}
	tRecordPair_0096EF83(const KeyTGI_0096EF83 &k, uint32_t s, uint32_t p) : key(k), position(p), size(s) {}
	KeyTGI_0096EF83 key;
	uint32_t position;
	uint32_t size;
};

struct tHashIterator_0096EF83
{
	tHashIterator_0096EF83 &operator++();   // 0x0096F5B7
	tHashIterator_0096EF83() {}
	tHashIterator_0096EF83(void *node, void *table) : node(node), table(table) {}
	tHashIterator_0096EF83(const tHashIterator_0096EF83 &o) : node(o.node), table(o.table) {}
	void *node;
	void *table;
};

inline bool operator!=(const tHashIterator_0096EF83 &a, const tHashIterator_0096EF83 &b)
{
	return a.node != b.node;
}

class tRecordIndex_0096EF83
{
public:
	tRecordIndex_0096EF83();                                         // 0x00969AD5
	~tRecordIndex_0096EF83();                                        // 0x0099784E
	tRecordDataInfo_0096EF83 *FindNode_0096EF83(const KeyTGI_0096EF83 &key);           // 0x0096EEA9
	tHashIterator_0096EF83 begin();                                  // 0x0097C081
	tHashIterator_0096EF83 find(const KeyTGI_0096EF83 &key) { return tHashIterator_0096EF83(FindNode_0096EF83(key), this); }
	tHashIterator_0096EF83 end() { return tHashIterator_0096EF83(NULL, this); }
	tPairResult_0096EF83 Insert(const tRecordPair_0096EF83 &value);           // 0x0097005C
	void Erase(tHashIterator_0096EF83 it);                           // 0x0097C221
	uint32_t storage[5];
};

struct tMapIterator_0096EF83
{
	void *node;
};

inline bool operator!=(const tMapIterator_0096EF83 &a, const tMapIterator_0096EF83 &b)
{
	return a.node != b.node;
}

inline bool operator==(const tMapIterator_0096EF83 &a, const tMapIterator_0096EF83 &b)
{
	return a.node == b.node;
}

class tOpenRecordMapD_0096EF83
{
public:
	tMapInsRes_0096EF83 Insert(const struct tOpenPairIns_0096EF83 &value); // 0x0096F5CD
	tOpenRecordMapD_0096EF83();                                       // 0x0096F57B
	~tOpenRecordMapD_0096EF83();                                      // 0x0096F0FF
	void *FindNode_0096EF83(const cGZPersistResourceKey &key);       // 0x0097989F (_M_find)
	void Erase(tMapIterator_0096EF83 it);                            // 0x00927CF8
	tMapIterator_0096EF83 find(const cGZPersistResourceKey &key) { tMapIterator_0096EF83 it; it.node = FindNode_0096EF83(key); return it; }
	tMapIterator_0096EF83 end() { tMapIterator_0096EF83 it; it.node = header; return it; }
	void *header;
	uint32_t unknown[2];
};

struct tCompressedPair_0096EF83
{
	tCompressedPair_0096EF83(const cGZPersistResourceKey &k, uint32_t s) : key(k), size(s) {}
	KeyTGI_0096EF83 key;
	uint32_t size;
};

struct tCompressedValueTable_0096EF83
{
	tPairResult_0096EF83 Insert(const tCompressedPair_0096EF83 &value);       // 0x0097C51A
	void EraseKey_0096EF83(const cGZPersistResourceKey &key);        // 0x0097E4B6
	tCompressedValueTable_0096EF83();                                // 0x00969AD5
	~tCompressedValueTable_0096EF83();                               // 0x0099784E
	void Clear();                                           // 0x0097C1A2
	tHashIterator_0096EF83 begin();                                  // 0x0097C081
	tHashIterator_0096EF83 find(const cGZPersistResourceKey &key);   // 0x0096F290
	tHashIterator_0096EF83 end() { return tHashIterator_0096EF83(NULL, this); }
	uint32_t storage[5];
};

struct tU32Pair_0096EF83
{
	uint32_t key;
	uint32_t count;
};

struct tU32Set_0096EF83
{
	void *FindNode_0096EF83(const uint32_t &key);                    // 0x0058EFE0
	tHashIterator_0096EF83 find(const uint32_t &key);                // 0x006F1530
	tPairResult_0096EF83 Insert(const tU32Pair_0096EF83 &value);              // 0x005E06D0
	void Erase(tHashIterator_0096EF83 it);                           // 0x0092DC3A
	tU32Set_0096EF83();                                              // 0x0060EE30
	~tU32Set_0096EF83();                                             // 0x0058F3A0
	void Clear();                                           // 0x008EBA60
	uint32_t storage[5];
};

struct tHoleSetD_0096EF83
{
	tInsertResult_0096EF83 Insert(const tSpan_0096EF83 &value);               // 0x0096F594
	tHoleSetD_0096EF83();                                            // 0x0092E6C9
	~tHoleSetD_0096EF83();                                           // 0x0096F116
	void Clear();                                           // 0x0096ED93
	uint32_t storage[3];
};

struct tDBPFHeader_0096EF83
{
	tDBPFHeader_0096EF83();   // 0x0096D8BC
	uint32_t signature, majorVersion, minorVersion, currentUserVersionMajor, currentUserVersionMinor;
	uint32_t reserved0, timestampCreated, timestampModified, indexMajorVersion;
	uint32_t indexEntryCount, indexRecordOffset, indexTableSize;
	uint32_t holeEntryCount, holeRecordOffset, holeRecordSize;
	uint32_t indexMinorVersion, indexTableOffset;
	char reserved1[28];
};

class cGZDBSegmentPackedFile : public cIGZDBSegmentPackedFile, public cGZPersistDBSegment_0096EF83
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

	// the cGZPersistDBSegment_0096EF83 base's methods that are overridden
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen);
	virtual bool Open(bool readable, bool writable);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual bool Flush();
	virtual uint32_t GetSegmentID_0096EF83() const;
	virtual bool SetSegmentID_0096EF83(uint32_t const &id);
	virtual uint32_t GetRecordCount_0096EF83(cIGZPersistResourceKeyFilter_0096EF83 *filter);
	virtual uint32_t GetResourceKeyList_0096EF83(cIGZPersistResourceKeyList_0096EF83 *list, cIGZPersistResourceKeyFilter_0096EF83 *filter);
	virtual void FinalRelease_0096EF83();
	virtual bool DoTestForRecord_0096EF83(cGZPersistResourceKey const &key);
	virtual int32_t DoGetRecordSize_0096EF83(cGZPersistResourceKey const &key);
	virtual bool DoOpenRecord_0096EF83(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags);
	virtual bool DoCreateNewRecord_0096EF83(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoCloseRecord_0096EF83(cIGZPersistDBRecord *record);
	virtual bool DoAbortRecord_0096EF83(cIGZPersistDBRecord *record);
	virtual bool DoDeleteRecord_0096EF83(cGZPersistResourceKey const &key);
	virtual uint32_t DoReadRecord_0096EF83(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool DoWriteRecord_0096EF83(cGZPersistResourceKey const &key, void *data, uint32_t length);

	// the packed file's own additions
	virtual bool DoOpenRecordForWrite_0096EF83(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoReadRecordFile_0096EF83(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool DoWriteRecordFile_0096EF83(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool GetModificationTime_0096EF83(uint32_t &creationTime, uint32_t &modificationTime);
	virtual bool SeekAbsolute_0096EF83(int32_t position);
	virtual bool ReadFileSpan_0096EF83(void *data, uint32_t offset, uint32_t length);
	virtual bool ReadFileSpanWithCount_0096EF83(void *data, uint32_t offset, uint32_t &length);
	virtual bool WriteFileSpan_0096EF83(const void *data, uint32_t offset, uint32_t length);

public:
	bool WriteHeaderRecord_0096EF83();                 // 0x0096E37B
	bool WriteIndexRecord_0096EF83();                  // 0x0096FB0F
	bool WriteHoleRecord();                   // 0x0096EF83
	bool WriteCompressedSetRecord_0096EF83();          // 0x0096FE20
	bool ShouldCompactDatabase_0096EF83();             // 0x0096EF02
	bool CloseOpenRecords_0096EF83();                  // 0x0096FA6B
	uint32_t CopyDatabaseRecordsFrom_0096EF83(cIGZPersistDBSegment_0096EF83 *segment, cIGZPersistResourceKeyFilter_0096EF83 *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);
	bool CopyDatabaseRecord_0096EF83(cIGZPersistDBSegment_0096EF83 *segment, const cGZPersistResourceKey &key, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);   // 0x009708BE
	void AdjustUsedCounts_0096EF83(uint32_t type, uint32_t group, bool add);   // 0x0097139C
	uint32_t GetCompressedValue_0096EF83(const cGZPersistResourceKey &key);    // 0x00970030
	bool WriteOpenRecord_0096EF83(tOpenRec_0096EF83 *rec, const cGZPersistResourceKey &key);   // 0x00971617
	void ReleaseOpenRecord_0096EF83(cIGZPersistDBRecord *rec);                        // 0x0096E363
	bool VerifyHeaderRecordIntegrity_0096EF83();
	bool DecompressRecord_0096EF83(const cGZPersistResourceKey &key, uint8_t *&data, uint32_t &decompressedSize);   // 0x0096FF7E
	bool DecompressRecord_0096EF83(uint32_t offset, uint32_t size, uint8_t *&data, uint32_t &decompressedSize);   // 0x0096E6F4
	bool VerifyIndexRecordIntegrity_0096EF83();        // 0x0096FC95
	bool ReadHoleRecord_0096EF83();                    // 0x0096FCE8
	bool ReadCompressedSetRecord_0096EF83();           // 0x009718B9
	void WriteEmptyHeaderRecord_0096EF83();            // 0x0096E99A
	uint32_t FindHeaderRecord_0096EF83();              // 0x009725FB
	bool ReadIndexRecord_0096EF83();                   // 0x00972761 (inferred)
	bool ReadHeaderRecord_0096EF83();                  // 0x00972999
	bool VerifyHoleRecordIntegrity_0096EF83();
	bool ShouldRecordBeCompressed_0096EF83(const cGZPersistResourceKey &key, uint32_t size);   // 0x0096FF01
	static bool __stdcall CompressData_0096EF83(uint8_t *data, uint32_t size, uint8_t *&compressedData, uint32_t &compressedSize);   // 0x0096E4DC
	bool DecompressData_0096EF83(uint8_t *data, uint32_t size, uint8_t *&decompressedData, uint32_t &decompressedSize);   // 0x0096E617
	bool ShouldRecordBeCompressed_0096EF83(uint8_t *data, uint32_t size, uint8_t *&compressedData, uint32_t &compressedSize);   // 0x0096EA47
protected:
	bool isInitialized;                   // +0x14
	uint32_t segmentID;                   // +0x18
	uint32_t openFlags;                   // +0x1C (1 readable, 2 writable)
	uint32_t unknown20;                   // +0x20
	tRecordIndex_0096EF83 *recordIndex;            // +0x24
	bool recordsChanged;                  // +0x28
	cRZString path;                       // +0x2C
	cRZFile file;                         // +0x40
	uint32_t fileStartingOffset;          // +0xC0
	uint32_t readBufferSize;              // +0xC4
	uint32_t writeBufferSize;             // +0xC8
	uint32_t nextUserVersionMajor;        // +0xCC
	uint32_t nextUserVersionMinor;        // +0xD0
	uint32_t unknownD4;                   // +0xD4
	tOpenRecordMapD_0096EF83 openRecords;           // +0xD8
	tDBPFHeader_0096EF83 header;                   // +0xE4
	int32_t holeUseFlags;                 // +0x144
	float holeCompactionMinimumRatio;     // +0x148
	tHoleSetD_0096EF83 holes;                      // +0x14C
	bool holesChanged;                    // +0x158
	uint8_t unknown159;                   // +0x159
	bool countingEnabled;                 // +0x15A
	uint8_t unknown15B;                   // +0x15B
	tU32Set_0096EF83 usedTypes;                    // +0x15C
	tU32Set_0096EF83 usedGroups;                   // +0x170
	uint8_t unknown184;                   // +0x184
	bool compressAllRecords;              // +0x185
	uint8_t unknown186[2];                // +0x186
	tU32Set_0096EF83 compressedTypes;              // +0x188
	tU32Set_0096EF83 compressedGroups;             // +0x19C
	tCompressedValueTable_0096EF83 compressedRecords;   // +0x1B0
	void *buffer1C4;                      // +0x1C4
};

struct tHoleNode_0096EF83
{
	uint32_t unknown00;
	uint32_t unknown04;
	tHoleNode_0096EF83 *left;      // +0x08
	uint32_t unknown0C;
	uint32_t position;    // +0x10
	uint32_t size;        // +0x14
};
void *NextNodeD_0096EF83(void *node);   // 0x0040D4C0 (cdecl)

struct tHoleRec_0096EF83
{
	uint32_t position, size;
	tHoleRec_0096EF83() {}   // 0x0096D8B9 (empty)
};

#pragma code_seg(".text$0096EF83")
bool cGZDBSegmentPackedFile::WriteHoleRecord()
{
	bool result = true;
	if ((openFlags & 3) && (openFlags & 2) && holesChanged)
	{
		if (holes.storage[1] != header.holeEntryCount)
		{
			result = FreeSpace(header.holeRecordOffset, header.holeRecordSize);
			if (result && holes.storage[1] != 0)
			{
				header.holeRecordSize = holes.storage[1] * 8;
				result = AllocateSpace(header.holeRecordOffset, header.holeRecordSize);
			}
		}
		if (result)
		{
			uint32_t count = holes.storage[1];
			if (count == 0)
			{
				header.holeRecordOffset = 0;
				header.holeEntryCount = 0;
				header.holeRecordSize = 0;
			}
			else
			{
				header.holeRecordSize = holes.storage[1] * 8;
				header.holeEntryCount = holes.storage[1];
				tHoleRec_0096EF83 *table = new tHoleRec_0096EF83[holes.storage[1]];
				tHoleNode_0096EF83 *head = *(tHoleNode_0096EF83 **)&holes;
				tHoleNode_0096EF83 *node = head->left;
				if (node != head)
				{
					tHoleRec_0096EF83 *cursor = table;
					do
					{
						cursor->position = node->position;
						cursor->size = node->size;
						node = (tHoleNode_0096EF83 *)NextNodeD_0096EF83(node);
						cursor++;
					} while (node != head);
				}
				result = WriteFileSpan_0096EF83(table, header.holeRecordOffset, header.holeRecordSize);
				delete table;
			}
		}
		else
		{
			header.holeRecordOffset = 0;
			header.holeEntryCount = 0;
			header.holeRecordSize = 0;
		}
		holesChanged = false;
	}
	return result;
}




#pragma code_seg()
// submitted: e7-a; model claude-fable-5-2
