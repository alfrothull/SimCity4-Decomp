// flags: o1
// cGZDBSegmentPackedFile: a database segment stored in one packed file (a
// cRZFile member), guarded by a critical section. Method set follows Scion;
// the class is declared here only as far as these methods need, with the
// original's layout.
#include <vector>
#include <hash_map>
#include <map>
#include <utility>
#include "cGZPersistResourceKey.h"
#include "cRZCriticalSection.h"
#include "cRZFile.h"
#include "cIGZPersistResourceKeyList.h"

typedef void *HANDLE;

class cIGZPersistDBRecord_00971178 : public cIGZUnknown
{
public:
	virtual void GetKey(cGZPersistResourceKey &key) = 0;
	virtual uint32_t GetAccessFlags() = 0;
	virtual bool Close() = 0;
};

class cIGZPersistResourceKeyFilter_00971178;

class cIGZPersistDBSegment_00971178 : public cIGZUnknown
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
	virtual uint32_t GetSegmentID() const = 0;
	virtual bool SetSegmentID(uint32_t const &id) = 0;
	virtual uint32_t GetRecordCount(cIGZPersistResourceKeyFilter_00971178 *filter) = 0;
	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter_00971178 *filter) = 0;
	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList &list) = 0;
	virtual bool TestForRecord(cGZPersistResourceKey const &key) = 0;
	virtual int32_t GetRecordSize(cGZPersistResourceKey const &key) = 0;
	virtual bool OpenRecord(cGZPersistResourceKey const &key, cIGZPersistDBRecord_00971178 **out, uint32_t flags) = 0;
	virtual bool CreateNewRecord(cGZPersistResourceKey const &key, cIGZPersistDBRecord_00971178 **out) = 0;
	virtual bool CloseRecord(cIGZPersistDBRecord_00971178 *record) = 0;
	virtual bool CloseRecord(cIGZPersistDBRecord_00971178 **record) = 0;
	virtual bool AbortRecord(cIGZPersistDBRecord_00971178 *record) = 0;
	virtual bool AbortRecord(cIGZPersistDBRecord_00971178 **record) = 0;
	virtual bool DeleteRecord(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t ReadRecord(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool WriteRecord(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen) = 0;
};

class cGZPersistDBSegment_00971178 : public cIGZPersistDBSegment_00971178
{
public:
	cGZPersistDBSegment_00971178();
	virtual ~cGZPersistDBSegment_00971178();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Lock();
	virtual bool Unlock();

	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter_00971178 *filter);
	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList &list);

	virtual bool TestForRecord(cGZPersistResourceKey const &key);
	virtual int32_t GetRecordSize(cGZPersistResourceKey const &key);
	virtual bool OpenRecord(cGZPersistResourceKey const &key, cIGZPersistDBRecord_00971178 **out, uint32_t flags);
	virtual bool CreateNewRecord(cGZPersistResourceKey const &key, cIGZPersistDBRecord_00971178 **out);
	virtual bool CloseRecord(cIGZPersistDBRecord_00971178 *record);
	virtual bool CloseRecord(cIGZPersistDBRecord_00971178 **recordPtr);
	virtual bool AbortRecord(cIGZPersistDBRecord_00971178 *record);
	virtual bool AbortRecord(cIGZPersistDBRecord_00971178 **recordPtr);
	virtual bool DeleteRecord(cGZPersistResourceKey const &key);
	virtual uint32_t ReadRecord(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool WriteRecord(cGZPersistResourceKey const &key, void *data, uint32_t length);

	virtual void FinalRelease();

	virtual bool DoTestForRecord(cGZPersistResourceKey const &key) = 0;
	virtual int32_t DoGetRecordSize(cGZPersistResourceKey const &key) = 0;
	virtual bool DoOpenRecord(cGZPersistResourceKey const &key, cIGZPersistDBRecord_00971178 **outPtr, uint32_t flags) = 0;
	virtual bool DoCreateNewRecord(cGZPersistResourceKey const &key, cIGZPersistDBRecord_00971178 **outPtr) = 0;
	virtual bool DoCloseRecord(cIGZPersistDBRecord_00971178 *record) = 0;
	virtual bool DoAbortRecord(cIGZPersistDBRecord_00971178 *record) = 0;
	virtual bool DoDeleteRecord(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t DoReadRecord(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool DoWriteRecord(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;

protected:
	uint32_t refCount;                    // +0x04
	cRZCriticalSection criticalSection;   // +0x08
};

// the key as the record index stores it
struct KeyTGI_00971178
{
	KeyTGI_00971178() {}
	bool operator==(const KeyTGI_00971178 &other) const;   // 0x0096D895
	KeyTGI_00971178(const cGZPersistResourceKey &key) : type(key.type), group(key.group), instance(key.instance) {}
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

struct tRecordSpan_00971178
{
	uint32_t position;
	uint32_t size;
};

// pool the record objects come from (the global at 0x00B17A14)
class tRecPool_00971178
{
public:
	void *Allocate();   // 0x005A6290
};
extern tRecPool_00971178 gRecPool_00971178;   // 0x00B17A14

// non-abstract stand-ins for the record classes (only their constructors are
// called; the objects are used through the first base's vtable)
class tRecShellA_00971178
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

class tRecShell_00971178 : public tRecShellA_00971178, public cIGZPersistDBRecord_00971178
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void GetKey(cGZPersistResourceKey &key);
	virtual uint32_t GetAccessFlags();
	virtual bool Close();
	static void *operator new(size_t) { return gRecPool_00971178.Allocate(); }
};

class cGZDBSegmentPackedFile;

class tWriteRecFile_00971178 : public tRecShell_00971178
{
public:
	tWriteRecFile_00971178(uint32_t position, uint32_t size, const cGZPersistResourceKey &key, cGZDBSegmentPackedFile *segment, bool flag);   // 0x00970C4D
};

class tWriteRecRAM_00971178 : public tRecShell_00971178
{
public:
	tWriteRecRAM_00971178(uint8_t *data, uint32_t size, const cGZPersistResourceKey &key, cGZDBSegmentPackedFile *segment, bool flag);   // 0x00970E67
};

// (buckets by instance)
struct ResourceKeyHash_00971178
{
	size_t operator()(cGZPersistResourceKey const key) const { return key.instance; }
};
struct KeyTGIHash_00971178
{
	size_t operator()(KeyTGI_00971178 const key) const { return key.instance; }
};
typedef std::hash_map<cGZPersistResourceKey, uint32_t, ResourceKeyHash_00971178> tCompressedValueTable_00971178;
typedef std::hash_map<KeyTGI_00971178, tRecordSpan_00971178, KeyTGIHash_00971178> tRecordIndex_00971178;
typedef std::multimap<cGZPersistResourceKey, tRecShell_00971178 *> tOpenRecordMap_00971178;

struct tU32Set_00971178
{
	tU32Set_00971178();                                              // 0x0060EE30
	~tU32Set_00971178();                                             // 0x0058F3A0
	void Clear();                                           // 0x008EBA60
	uint32_t storage[5];
};

struct tHoleSetD_00971178
{
	tHoleSetD_00971178();                                            // 0x0092E6C9
	~tHoleSetD_00971178();                                           // 0x0096F116
	void Clear();                                           // 0x0096ED93
	uint32_t storage[3];
};

// the primary interface, slot for slot as the vtable (0x00AD87D0) has it
class cIGZDBSegmentPackedFile_00971178 : public cIGZUnknown
{
public:
	virtual cIGZPersistDBSegment_00971178 *AsIGZPersistDBSegment() = 0;
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual uint32_t GetFileStartingOffset() const = 0;
	virtual bool SetFileStartingOffset(uint32_t offset) = 0;
	virtual void GetPath(cIGZString &path) const = 0;
	virtual bool SetPath(cIGZString const &path) = 0;
	virtual void GetCurrentUserVersion(uint32_t &major, uint32_t &minor) = 0;
	virtual void GetNextUserVersion(uint32_t &major, uint32_t &minor) = 0;
	virtual void SetNextUserVersion(uint32_t major, uint32_t minor) = 0;
	virtual bool SetFileBuffering(uint32_t readBufferSize, uint32_t writeBufferSize) = 0;
	virtual bool SetHoleUseFlags(int32_t flags) = 0;
	virtual void SetHoleCompactionMinimumRatio(float ratio) = 0;
	virtual bool IsRecordOpen(const cGZPersistResourceKey &key) = 0;
	virtual bool GetRecordAsIGZFile(cIGZPersistDBRecord_00971178 *record, cIGZFile **fileOut) = 0;
	virtual uint32_t GetRecordSizeRaw(const cGZPersistResourceKey &key) = 0;
	virtual uint32_t ReadRecordRaw(const cGZPersistResourceKey &key, void *data, uint32_t &bytesRead) = 0;
	virtual uint32_t WriteRecordRaw(const cGZPersistResourceKey &key, void *data, uint32_t size) = 0;
	virtual uint32_t GetRecordPosition(const cGZPersistResourceKey &key) = 0;
	virtual uint32_t GetUsedTypeCount() = 0;
	virtual uint32_t GetUsedGroupCount() = 0;
	virtual void EnableUsedTypeAndGroupCounting(bool enabled) = 0;
	virtual uint32_t CopyDatabaseRecords(cIGZPersistDBSegment_00971178 *segment, cIGZPersistResourceKeyFilter_00971178 *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord) = 0;
	virtual uint32_t CopyDatabaseRecords(cIGZString const &path, cIGZPersistResourceKeyFilter_00971178 *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord) = 0;
	virtual bool CompactDatabase() = 0;
	virtual bool VerifyDatabase() = 0;
	virtual bool EnableCompressionForAllRecords(bool flag) = 0;
	virtual bool EnableCompressionByType(uint32_t type, bool flag) = 0;
	virtual bool EnableCompressionByGroup(uint32_t group, bool flag) = 0;
	virtual bool GetRecordCompressed(const cGZPersistResourceKey &key) = 0;
	virtual void SetRecordCompressed(const cGZPersistResourceKey &key, bool flag, uint32_t size) = 0;
	virtual uint32_t GetCompressedRecordLength(const cGZPersistResourceKey &key) = 0;
	virtual bool AllocateSpace(uint32_t &offset, uint32_t size) = 0;
	virtual bool FreeSpace(uint32_t holeStart, uint32_t holeSize) = 0;
	virtual bool ReallocateSpace(const cGZPersistResourceKey &key, uint32_t &offset, uint32_t size) = 0;
	virtual bool GetFreeSpaceMetrics(uint32_t &holeCount, uint32_t &totalHoleSize) = 0;
};

struct tDBPFHeader_00971178
{
	tDBPFHeader_00971178();   // 0x0096D8BC
	uint32_t signature, majorVersion, minorVersion, currentUserVersionMajor, currentUserVersionMinor;
	uint32_t reserved0, timestampCreated, timestampModified, indexMajorVersion;
	uint32_t indexEntryCount, indexRecordOffset, indexTableSize;
	uint32_t holeEntryCount, holeRecordOffset, holeRecordSize;
	uint32_t indexMinorVersion, indexTableOffset;
	char reserved1[28];
};

class cGZDBSegmentPackedFile : public cIGZDBSegmentPackedFile_00971178, public cGZPersistDBSegment_00971178
{
public:
	cGZDBSegmentPackedFile();   // 0x0097212D
	virtual ~cGZDBSegmentPackedFile();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual cIGZPersistDBSegment_00971178 *AsIGZPersistDBSegment();
	virtual bool Init();
	virtual bool Shutdown();
	virtual uint32_t GetFileStartingOffset() const;
	virtual bool SetFileStartingOffset(uint32_t offset);
	virtual void GetPath(cIGZString &path) const;
	virtual bool SetPath(cIGZString const &path);
	virtual void GetCurrentUserVersion(uint32_t &major, uint32_t &minor);
	virtual void GetNextUserVersion(uint32_t &major, uint32_t &minor);
	virtual void SetNextUserVersion(uint32_t major, uint32_t minor);
	virtual bool SetFileBuffering(uint32_t readBufferSize, uint32_t writeBufferSize);
	virtual bool SetHoleUseFlags(int32_t flags);
	virtual void SetHoleCompactionMinimumRatio(float ratio);
	virtual bool IsRecordOpen(const cGZPersistResourceKey &key);
	virtual bool GetRecordAsIGZFile(cIGZPersistDBRecord_00971178 *record, cIGZFile **fileOut);
	virtual uint32_t GetRecordSizeRaw(const cGZPersistResourceKey &key);
	virtual uint32_t ReadRecordRaw(const cGZPersistResourceKey &key, void *data, uint32_t &bytesRead);
	virtual uint32_t WriteRecordRaw(const cGZPersistResourceKey &key, void *data, uint32_t size);
	virtual uint32_t GetRecordPosition(const cGZPersistResourceKey &key);
	virtual uint32_t GetUsedTypeCount();
	virtual uint32_t GetUsedGroupCount();
	virtual void EnableUsedTypeAndGroupCounting(bool enabled);
	virtual uint32_t CopyDatabaseRecords(cIGZPersistDBSegment_00971178 *segment, cIGZPersistResourceKeyFilter_00971178 *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);
	virtual uint32_t CopyDatabaseRecords(cIGZString const &path, cIGZPersistResourceKeyFilter_00971178 *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);
	virtual bool CompactDatabase();
	virtual bool VerifyDatabase();
	virtual bool EnableCompressionForAllRecords(bool flag);
	virtual bool EnableCompressionByType(uint32_t type, bool flag);
	virtual bool EnableCompressionByGroup(uint32_t group, bool flag);
	virtual bool GetRecordCompressed(const cGZPersistResourceKey &key);
	virtual void SetRecordCompressed(const cGZPersistResourceKey &key, bool flag, uint32_t size);
	virtual uint32_t GetCompressedRecordLength(const cGZPersistResourceKey &key);
	virtual bool AllocateSpace(uint32_t &offset, uint32_t size);
	virtual bool FreeSpace(uint32_t holeStart, uint32_t holeSize);
	virtual bool ReallocateSpace(const cGZPersistResourceKey &key, uint32_t &offset, uint32_t size);
	virtual bool GetFreeSpaceMetrics(uint32_t &holeCount, uint32_t &totalHoleSize);

	// the cGZPersistDBSegment base's methods that are overridden
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen);
	virtual bool Open(bool readable, bool writable);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual bool Flush();
	virtual uint32_t GetSegmentID() const;
	virtual bool SetSegmentID(uint32_t const &id);
	virtual uint32_t GetRecordCount(cIGZPersistResourceKeyFilter_00971178 *filter);
	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter_00971178 *filter);
	virtual void FinalRelease();
	virtual bool DoTestForRecord(cGZPersistResourceKey const &key);
	virtual int32_t DoGetRecordSize(cGZPersistResourceKey const &key);
	virtual bool DoOpenRecord(cGZPersistResourceKey const &key, cIGZPersistDBRecord_00971178 **outPtr, uint32_t flags);
	virtual bool DoCreateNewRecord(cGZPersistResourceKey const &key, cIGZPersistDBRecord_00971178 **outPtr);
	virtual bool DoCloseRecord(cIGZPersistDBRecord_00971178 *record);
	virtual bool DoAbortRecord(cIGZPersistDBRecord_00971178 *record);
	virtual bool DoDeleteRecord(cGZPersistResourceKey const &key);
	virtual uint32_t DoReadRecord(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool DoWriteRecord(cGZPersistResourceKey const &key, void *data, uint32_t length);

	// the packed file's own additions
	virtual bool DoOpenRecordForWrite(cGZPersistResourceKey const &key, cIGZPersistDBRecord_00971178 **outPtr);
	virtual bool DoReadRecord(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool DoWriteRecord(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool GetModificationTime(uint32_t &creationTime, uint32_t &modificationTime);
	virtual bool SeekAbsolute(int32_t position);
	virtual bool ReadFileSpan(void *data, uint32_t offset, uint32_t length);
	virtual bool ReadFileSpanWithCount(void *data, uint32_t offset, uint32_t &length);
	virtual bool WriteFileSpan(const void *data, uint32_t offset, uint32_t length);

public:
	bool WriteHeaderRecord();                 // 0x0096E37B
	bool FlushStep1();                        // 0x0096FE20 (inferred)
	bool FlushStep2();                        // 0x0096EF02
	bool FlushStep3();                        // 0x0096FB0F
	bool FlushStep4();                        // 0x0096EF83
	bool CloseOpenRecords();                  // 0x0096FA6B
	uint32_t CopyDatabaseRecordsFrom(cIGZPersistDBSegment_00971178 *segment, cIGZPersistResourceKeyFilter_00971178 *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);
	bool CopyDatabaseRecord(cIGZPersistDBSegment_00971178 *segment, const cGZPersistResourceKey &key, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);   // 0x009708BE
	void AdjustUsedCounts(uint32_t type, uint32_t group, bool add);   // 0x0097139C
	uint32_t GetCompressedValue(const cGZPersistResourceKey &key);    // 0x00970030
	void WriteOpenRecord(tRecShell_00971178 *rec, const cGZPersistResourceKey &key);   // 0x00971617
	void ReleaseOpenRecord(cIGZPersistDBRecord_00971178 *rec);                        // 0x0096E363
	bool VerifyHeaderRecordIntegrity();
	bool DecompressRecord(uint32_t offset, uint32_t size, uint8_t *&data, uint32_t &decompressedSize);   // 0x0096E6F4
	bool VerifyIndexRecordIntegrity();        // 0x0096FC95
	bool ReadHoleRecord();                    // 0x0096FCE8
	bool ReadCompressedSetRecord();           // 0x009718B9
	bool WriteEmptyHeaderRecord();            // 0x0096E99A
	uint32_t FindHeaderRecord();              // 0x009725FB
	bool ReadIndexRecord();                   // 0x00972761 (inferred)
	bool ReadHeaderRecord();                  // 0x00972999
	bool VerifyHoleRecordIntegrity();
	// enters a record in the table of open records, which holds a reference to it
	__forceinline void AddOpenRecord(const cGZPersistResourceKey &key, tRecShell_00971178 *record)
	{
		tOpenRecordMap_00971178::value_type entry(key, record);
		record->AddRef();
		openRecords.insert(entry);
	}
protected:
	bool isInitialized;                   // +0x14
	uint32_t segmentID;                   // +0x18
	uint32_t openFlags;                   // +0x1C (1 readable, 2 writable)
	uint32_t unknown20;                   // +0x20
	tRecordIndex_00971178 *recordIndex;            // +0x24
	bool recordsChanged;                  // +0x28
	cRZString path;                       // +0x2C
	cRZFile file;                         // +0x40
	uint32_t fileStartingOffset;          // +0xC0
	uint32_t readBufferSize;              // +0xC4
	uint32_t writeBufferSize;             // +0xC8
	uint32_t nextUserVersionMajor;        // +0xCC
	uint32_t nextUserVersionMinor;        // +0xD0
	uint32_t unknownD4;                   // +0xD4
	tOpenRecordMap_00971178 openRecords;          // +0xD8
	tDBPFHeader_00971178 header;                   // +0xE4
	int32_t holeUseFlags;                 // +0x144
	float holeCompactionMinimumRatio;     // +0x148
	tHoleSetD_00971178 holes;                      // +0x14C
	bool holesChanged;                    // +0x158
	uint8_t unknown159;                   // +0x159
	bool countingEnabled;                 // +0x15A
	uint8_t unknown15B;                   // +0x15B
	tU32Set_00971178 usedTypes;                    // +0x15C
	tU32Set_00971178 usedGroups;                   // +0x170
	bool compressedRecordsChanged;        // +0x184
	bool compressAllRecords;              // +0x185
	uint8_t unknown186[2];                // +0x186
	tU32Set_00971178 compressedTypes;              // +0x188
	tU32Set_00971178 compressedGroups;             // +0x19C
	tCompressedValueTable_00971178 compressedRecords;   // +0x1B0
	void *buffer1C4;                      // +0x1C4
};

#pragma code_seg(".text$00971178")
// Opens an existing record for writing: a compressed one is unpacked into memory, any other is
// written in place in the file. A key without a record gets a new one.
bool cGZDBSegmentPackedFile::DoOpenRecordForWrite(cGZPersistResourceKey const &key, cIGZPersistDBRecord_00971178 **outPtr)
{
	bool result = false;
	if ((openFlags & 3) && (openFlags & 2))
	{
		tOpenRecordMap_00971178::iterator openRecord = openRecords.find(key);
		if (openRecord == openRecords.end())
		{
			tRecordIndex_00971178::iterator info = recordIndex->find(key);
			if (info != recordIndex->end())
			{
				tRecShell_00971178 *record;
				if (compressedRecords.find(key) != compressedRecords.end())
				{
					uint8_t *data = NULL;
					uint32_t size = 0;
					if (DecompressRecord(info->second.position, info->second.size, data, size))
					{
						record = new tWriteRecRAM_00971178(data, size, key, this, true);
						record->AddRef();
						*outPtr = record;
						operator delete(data);
						result = true;
					}
				}
				else
				{
					record = new tWriteRecFile_00971178(info->second.position, info->second.size, key, this, true);
					record->AddRef();
					*outPtr = record;
					result = true;
				}
				if (result)
					AddOpenRecord(key, record);
			}
			else
				result = DoCreateNewRecord(key, outPtr);
		}
	}
	return result;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
