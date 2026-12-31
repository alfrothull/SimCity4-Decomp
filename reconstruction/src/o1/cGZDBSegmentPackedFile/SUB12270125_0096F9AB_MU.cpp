// flags: o1
// cGZDBSegmentPackedFile: a database segment stored in one packed file (a
// cRZFile member), guarded by a critical section. Method set follows Scion;
// the class is declared here only as far as these methods need, with the
// original's layout.
#include <vector>
#include <deque>
#include <hash_map>
#include <set>
#include <map>
#include <utility>
#include "cGZPersistResourceKey.h"
#include "cRZCriticalSection.h"
#include "cRZFile.h"
#include "cIGZDBSegmentPackedFile.h"
#include "cIGZPersistDBRecord.h"
#include "cIGZPersistResourceKeyFilter.h"

typedef void *HANDLE;

class cIGZPersistResourceKeyList_0096F9AB : public cIGZUnknown
{
public:
	virtual bool vfn_0x0C_0096F9AB(const cGZPersistResourceKey &key) = 0;
	virtual bool Insert(const cGZPersistResourceKey &key) = 0;
};

class cIGZPersistDBSegment_0096F9AB : public cIGZUnknown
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
	virtual uint32_t GetSegmentID_0096F9AB() const = 0;
	virtual bool SetSegmentID_0096F9AB(uint32_t const &id) = 0;
	virtual uint32_t GetRecordCount_0096F9AB(cIGZPersistResourceKeyFilter *filter) = 0;
	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList_0096F9AB *list, cIGZPersistResourceKeyFilter *filter) = 0;
	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList_0096F9AB &list) = 0;
	virtual bool TestForRecord_0096F9AB(cGZPersistResourceKey const &key) = 0;
	virtual int32_t GetRecordSize_0096F9AB(cGZPersistResourceKey const &key) = 0;
	virtual bool OpenRecord_0096F9AB(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out, uint32_t flags) = 0;
	virtual bool CreateNewRecord_0096F9AB(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out) = 0;
	virtual bool CloseRecord_0096F9AB(cIGZPersistDBRecord *record) = 0;
	virtual bool CloseRecord_0096F9AB(cIGZPersistDBRecord **record) = 0;
	virtual bool AbortRecord_0096F9AB(cIGZPersistDBRecord *record) = 0;
	virtual bool AbortRecord_0096F9AB(cIGZPersistDBRecord **record) = 0;
	virtual bool DeleteRecord_0096F9AB(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t ReadRecord_0096F9AB(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool WriteRecord_0096F9AB(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen) = 0;
};

class cGZPersistDBSegment_0096F9AB : public cIGZPersistDBSegment_0096F9AB
{
public:
	cGZPersistDBSegment_0096F9AB();
	virtual ~cGZPersistDBSegment_0096F9AB();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Lock();
	virtual bool Unlock();

	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList_0096F9AB *list, cIGZPersistResourceKeyFilter *filter);
	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList_0096F9AB &list);

	virtual bool TestForRecord_0096F9AB(cGZPersistResourceKey const &key);
	virtual int32_t GetRecordSize_0096F9AB(cGZPersistResourceKey const &key);
	virtual bool OpenRecord_0096F9AB(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out, uint32_t flags);
	virtual bool CreateNewRecord_0096F9AB(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out);
	virtual bool CloseRecord_0096F9AB(cIGZPersistDBRecord *record);
	virtual bool CloseRecord_0096F9AB(cIGZPersistDBRecord **recordPtr);
	virtual bool AbortRecord_0096F9AB(cIGZPersistDBRecord *record);
	virtual bool AbortRecord_0096F9AB(cIGZPersistDBRecord **recordPtr);
	virtual bool DeleteRecord_0096F9AB(cGZPersistResourceKey const &key);
	virtual uint32_t ReadRecord_0096F9AB(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool WriteRecord_0096F9AB(cGZPersistResourceKey const &key, void *data, uint32_t length);

	virtual void FinalRelease_0096F9AB();

	virtual bool DoTestForRecord_0096F9AB(cGZPersistResourceKey const &key) = 0;
	virtual int32_t DoGetRecordSize_0096F9AB(cGZPersistResourceKey const &key) = 0;
	virtual bool DoOpenRecord_0096F9AB(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags) = 0;
	virtual bool DoCreateNewRecord_0096F9AB(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr) = 0;
	virtual bool DoCloseRecord_0096F9AB(cIGZPersistDBRecord *record) = 0;
	virtual bool DoAbortRecord_0096F9AB(cIGZPersistDBRecord *record) = 0;
	virtual bool DoDeleteRecord_0096F9AB(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t DoReadRecord_0096F9AB(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool DoWriteRecord_0096F9AB(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;

protected:
	uint32_t refCount;                    // +0x04
	cRZCriticalSection criticalSection;   // +0x08
};

// the key as the record index stores it
struct KeyTGI_0096F9AB
{
	KeyTGI_0096F9AB() {}
	bool operator==(const KeyTGI_0096F9AB &other) const   // 0x0096D895
	{
		return type == other.type && group == other.group && instance == other.instance;
	}
	KeyTGI_0096F9AB(const cGZPersistResourceKey &key) : type(key.type), group(key.group), instance(key.instance) {}
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

struct tRecordSpan_0096F9AB
{
	tRecordSpan_0096F9AB(uint32_t position, uint32_t size) : position(position), size(size) {}
	uint32_t position;
	uint32_t size;
};

// pool the record objects come from (the global at 0x00B17A14)
class tRecPool_0096F9AB
{
public:
	void *Allocate();   // 0x005A6290
};
extern tRecPool_0096F9AB gRecPool_0096F9AB;   // 0x00B17A14

// non-abstract stand-ins for the record classes (only their constructors are
// called; the objects are used through the first base's vtable)
class tRecShellA_0096F9AB
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

class tRecShell_0096F9AB : public tRecShellA_0096F9AB, public cIGZPersistDBRecord
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void GetKey_0096F9AB(cGZPersistResourceKey &key);
	virtual uint32_t GetAccessFlags_0096F9AB();
	virtual bool Close();
	static void *operator new(size_t) { return gRecPool_0096F9AB.Allocate(); }
	uint8_t unknown08[0x38];
	uint32_t mode;       // +0x40 (1 in the file, 2 in memory)
	uint32_t position;   // +0x44 (file position, or the shared buffer)
	uint32_t unknown48;
	uint32_t size;       // +0x4C
};

class cGZDBSegmentPackedFile;

// (buckets by instance)
struct ResourceKeyHash_0096F9AB
{
	size_t operator()(cGZPersistResourceKey const key) const { return key.instance; }
};
struct KeyTGIHash_0096F9AB
{
	size_t operator()(KeyTGI_0096F9AB const key) const { return key.instance; }
};
typedef std::hash_map<cGZPersistResourceKey, uint32_t, ResourceKeyHash_0096F9AB> tCompressedValueTable_0096F9AB;
typedef std::hash_map<KeyTGI_0096F9AB, tRecordSpan_0096F9AB, KeyTGIHash_0096F9AB> tRecordIndex_0096F9AB;
typedef std::multimap<cGZPersistResourceKey, tRecShell_0096F9AB *> tOpenRecordMap_0096F9AB;

struct tU32Set_0096F9AB
{
	tU32Set_0096F9AB();                                              // 0x0060EE30
	~tU32Set_0096F9AB();                                             // 0x0058F3A0
	void Clear();                                           // 0x008EBA60
	uint32_t storage[5];
};

struct tHoleSetD_0096F9AB
{
	tHoleSetD_0096F9AB();                                            // 0x0092E6C9
	~tHoleSetD_0096F9AB();                                           // 0x0096F116
	void Clear();                                           // 0x0096ED93
	uint32_t storage[3];
};

struct tDBPFHeader_0096F9AB
{
	tDBPFHeader_0096F9AB();   // 0x0096D8BC
	uint32_t signature, majorVersion, minorVersion, currentUserVersionMajor, currentUserVersionMinor;
	uint32_t reserved0, timestampCreated, timestampModified, indexMajorVersion;
	uint32_t indexEntryCount, indexRecordOffset, indexTableSize;
	uint32_t holeEntryCount, holeRecordOffset, holeRecordSize;
	uint32_t indexMinorVersion, indexTableOffset;
	char reserved1[28];
};

class cGZDBSegmentPackedFile : public cIGZDBSegmentPackedFile, public cGZPersistDBSegment_0096F9AB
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

	// the cGZPersistDBSegment_0096F9AB base's methods that are overridden
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen);
	virtual bool Open(bool readable, bool writable);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual bool Flush();
	virtual uint32_t GetSegmentID_0096F9AB() const;
	virtual bool SetSegmentID_0096F9AB(uint32_t const &id);
	virtual uint32_t GetRecordCount_0096F9AB(cIGZPersistResourceKeyFilter *filter);
	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList_0096F9AB *list, cIGZPersistResourceKeyFilter *filter);
	virtual void FinalRelease_0096F9AB();
	virtual bool DoTestForRecord_0096F9AB(cGZPersistResourceKey const &key);
	virtual int32_t DoGetRecordSize_0096F9AB(cGZPersistResourceKey const &key);
	virtual bool DoOpenRecord_0096F9AB(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags);
	virtual bool DoCreateNewRecord_0096F9AB(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoCloseRecord_0096F9AB(cIGZPersistDBRecord *record);
	virtual bool DoAbortRecord_0096F9AB(cIGZPersistDBRecord *record);
	virtual bool DoDeleteRecord_0096F9AB(cGZPersistResourceKey const &key);
	virtual uint32_t DoReadRecord_0096F9AB(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool DoWriteRecord_0096F9AB(cGZPersistResourceKey const &key, void *data, uint32_t length);

	// the packed file's own additions
	virtual bool DoOpenRecordForWrite_0096F9AB(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoReadRecord_0096F9AB(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool DoWriteRecord_0096F9AB(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool GetModificationTime_0096F9AB(uint32_t &creationTime, uint32_t &modificationTime);
	virtual bool SeekAbsolute_0096F9AB(int32_t position);
	virtual bool ReadFileSpan_0096F9AB(void *data, uint32_t offset, uint32_t length);
	virtual bool ReadFileSpanWithCount_0096F9AB(void *data, uint32_t offset, uint32_t &length);
	virtual bool WriteFileSpan_0096F9AB(const void *data, uint32_t offset, uint32_t length);

public:
	bool ShouldRecordBeCompressed_0096F9AB(const cGZPersistResourceKey &key, uint32_t size);   // 0x0096FF01
	bool ShouldRecordBeCompressed_0096F9AB(uint8_t *data, uint32_t size, uint8_t *&compressedData, uint32_t &compressedSize);   // 0x0096EA47
	bool WriteHeaderRecord_0096F9AB();                 // 0x0096E37B
	bool FlushStep1_0096F9AB();                        // 0x0096FE20 (inferred)
	bool FlushStep2_0096F9AB();                        // 0x0096EF02
	bool FlushStep3_0096F9AB();                        // 0x0096FB0F
	bool FlushStep4_0096F9AB();                        // 0x0096EF83
	bool CloseOpenRecords_0096F9AB();                  // 0x0096FA6B
	uint32_t CopyDatabaseRecordsFrom_0096F9AB(cIGZPersistDBSegment_0096F9AB *segment, cIGZPersistResourceKeyFilter *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);
	bool CopyDatabaseRecord_0096F9AB(cIGZPersistDBSegment_0096F9AB *segment, const cGZPersistResourceKey &key, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);   // 0x009708BE
	void AdjustUsedCounts_0096F9AB(uint32_t type, uint32_t group, bool add);   // 0x0097139C
	uint32_t GetCompressedValue_0096F9AB(const cGZPersistResourceKey &key);    // 0x00970030
	void WriteOpenRecord_0096F9AB(tRecShell_0096F9AB *rec, const cGZPersistResourceKey &key);   // 0x00971617
	void ReleaseOpenRecord_0096F9AB(cIGZPersistDBRecord *rec);                        // 0x0096E363
	bool VerifyHeaderRecordIntegrity_0096F9AB();
	bool DecompressRecord_0096F9AB(uint32_t offset, uint32_t size, uint8_t *&data, uint32_t &decompressedSize);   // 0x0096E6F4
	bool VerifyIndexRecordIntegrity_0096F9AB();        // 0x0096FC95
	bool ReadHoleRecord_0096F9AB();                    // 0x0096FCE8
	bool ReadCompressedSetRecord_0096F9AB();           // 0x009718B9
	bool WriteEmptyHeaderRecord_0096F9AB();            // 0x0096E99A
	uint32_t FindHeaderRecord_0096F9AB();              // 0x009725FB
	bool ReadIndexRecord_0096F9AB();                   // 0x00972761 (inferred)
	bool ReadHeaderRecord_0096F9AB();                  // 0x00972999
	bool VerifyHoleRecordIntegrity_0096F9AB();
protected:
	bool isInitialized;                   // +0x14
	uint32_t segmentID;                   // +0x18
	uint32_t openFlags;                   // +0x1C (1 readable, 2 writable)
	uint32_t unknown20;                   // +0x20
	tRecordIndex_0096F9AB *recordIndex;            // +0x24
	bool recordsChanged;                  // +0x28
	cRZString path;                       // +0x2C
	cRZFile file;                         // +0x40
	uint32_t fileStartingOffset;          // +0xC0
	uint32_t readBufferSize;              // +0xC4
	uint32_t writeBufferSize;             // +0xC8
	uint32_t nextUserVersionMajor;        // +0xCC
	uint32_t nextUserVersionMinor;        // +0xD0
	uint32_t unknownD4;                   // +0xD4
	tOpenRecordMap_0096F9AB openRecords;          // +0xD8
	tDBPFHeader_0096F9AB header;                   // +0xE4
	int32_t holeUseFlags;                 // +0x144
	float holeCompactionMinimumRatio;     // +0x148
	tHoleSetD_0096F9AB holes;                      // +0x14C
	bool holesChanged;                    // +0x158
	uint8_t unknown159;                   // +0x159
	bool countingEnabled;                 // +0x15A
	uint8_t unknown15B;                   // +0x15B
	tU32Set_0096F9AB usedTypes;                    // +0x15C
	tU32Set_0096F9AB usedGroups;                   // +0x170
	bool compressedRecordsChanged;        // +0x184
	bool compressAllRecords;              // +0x185
	uint8_t unknown186[2];                // +0x186
	tU32Set_0096F9AB compressedTypes;              // +0x188
	tU32Set_0096F9AB compressedGroups;             // +0x19C
	tCompressedValueTable_0096F9AB compressedRecords;   // +0x1B0
	void *buffer1C4;                      // +0x1C4
};

#pragma code_seg(".text$0096F9AB")
uint32_t cGZDBSegmentPackedFile::GetResourceKeyList(cIGZPersistResourceKeyList_0096F9AB *list, cIGZPersistResourceKeyFilter *filter)
{
	uint32_t count = 0;
	if (openFlags & 3)
	{
		for (tRecordIndex_0096F9AB::iterator it = recordIndex->begin(); it != recordIndex->end(); ++it)
		{
			cGZPersistResourceKey key(it->first.type, it->first.group, it->first.instance);
			if (it->first.type != 0xe86b1eef)
			{
				if (!filter)
				{
					if (list)
						list->Insert(key);
					++count;
				}
				else if (filter->IsKeyIncluded(key))
				{
					if (list)
						list->Insert(key);
					++count;
				}
			}
		}
	}
	return count;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
