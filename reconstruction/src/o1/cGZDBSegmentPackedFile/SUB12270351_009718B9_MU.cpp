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
#include "cIGZPersistDBSegment.h"
#include "cIGZPersistResourceKeyList.h"

typedef void *HANDLE;

class cIGZPersistResourceKeyFilter;

class cGZPersistDBSegment_009718B9 : public cIGZPersistDBSegment
{
public:
	cGZPersistDBSegment_009718B9();
	virtual ~cGZPersistDBSegment_009718B9();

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

	virtual void FinalRelease_009718B9();

	virtual bool DoTestForRecord_009718B9(cGZPersistResourceKey const &key) = 0;
	virtual int32_t DoGetRecordSize_009718B9(cGZPersistResourceKey const &key) = 0;
	virtual bool DoOpenRecord_009718B9(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags) = 0;
	virtual bool DoCreateNewRecord_009718B9(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr) = 0;
	virtual bool DoCloseRecord_009718B9(cIGZPersistDBRecord *record) = 0;
	virtual bool DoAbortRecord_009718B9(cIGZPersistDBRecord *record) = 0;
	virtual bool DoDeleteRecord_009718B9(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t DoReadRecord_009718B9(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool DoWriteRecord_009718B9(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;

protected:
	uint32_t refCount;                    // +0x04
	cRZCriticalSection criticalSection;   // +0x08
};

// the key as the record index stores it
struct KeyTGI_009718B9
{
	KeyTGI_009718B9() {}
	bool operator==(const KeyTGI_009718B9 &other) const   // 0x0096D895
	{
		return type == other.type && group == other.group && instance == other.instance;
	}
	KeyTGI_009718B9(const cGZPersistResourceKey &key) : type(key.type), group(key.group), instance(key.instance) {}
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

struct tRecordSpan_009718B9
{
	tRecordSpan_009718B9(uint32_t position, uint32_t size) : position(position), size(size) {}
	uint32_t position;
	uint32_t size;
};

// pool the record objects come from (the global at 0x00B17A14)
class tRecPool_009718B9
{
public:
	void *Allocate();   // 0x005A6290
};
extern tRecPool_009718B9 gRecPool_009718B9;    // 0x00B17A14

// non-abstract stand-ins for the record classes (only their constructors are
// called; the objects are used through the first base's vtable)
class tRecShellA_009718B9
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

class tRecShell_009718B9 : public tRecShellA_009718B9, public cIGZPersistDBRecord
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void GetKey_009718B9(cGZPersistResourceKey &key);
	virtual uint32_t GetAccessFlags_009718B9();
	virtual bool Close();
	static void *operator new(size_t) { return gRecPool_009718B9.Allocate(); }
	uint8_t unknown08[0x38];
	uint32_t mode;       // +0x40 (1 in the file, 2 in memory)
	uint32_t position;   // +0x44 (file position, or the shared buffer)
	uint32_t unknown48;
	uint32_t size;       // +0x4C
};

class cGZDBSegmentPackedFile;

// (buckets by instance)
struct ResourceKeyHash_009718B9
{
	size_t operator()(cGZPersistResourceKey const key) const { return key.instance; }
};
struct KeyTGIHash_009718B9
{
	size_t operator()(KeyTGI_009718B9 const key) const { return key.instance; }
};
typedef std::hash_map<cGZPersistResourceKey, uint32_t, ResourceKeyHash_009718B9> tCompressedValueTable_009718B9;
typedef std::hash_map<KeyTGI_009718B9, tRecordSpan_009718B9, KeyTGIHash_009718B9> tRecordIndex_009718B9;
typedef std::multimap<cGZPersistResourceKey, tRecShell_009718B9 *> tOpenRecordMap_009718B9;

struct tU32Set_009718B9
{
	tU32Set_009718B9();                                              // 0x0060EE30
	~tU32Set_009718B9();                                             // 0x0058F3A0
	void Clear();                                           // 0x008EBA60
	uint32_t storage[5];
};

struct tHoleSetD_009718B9
{
	tHoleSetD_009718B9();                                            // 0x0092E6C9
	~tHoleSetD_009718B9();                                           // 0x0096F116
	void Clear();                                           // 0x0096ED93
	uint32_t storage[3];
};

struct tDBPFHeader_009718B9
{
	tDBPFHeader_009718B9();   // 0x0096D8BC
	uint32_t signature, majorVersion, minorVersion, currentUserVersionMajor, currentUserVersionMinor;
	uint32_t reserved0, timestampCreated, timestampModified, indexMajorVersion;
	uint32_t indexEntryCount, indexRecordOffset, indexTableSize;
	uint32_t holeEntryCount, holeRecordOffset, holeRecordSize;
	uint32_t indexMinorVersion, indexTableOffset;
	char reserved1[28];
};

class cGZDBSegmentPackedFile : public cIGZDBSegmentPackedFile, public cGZPersistDBSegment_009718B9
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

	// the cGZPersistDBSegment_009718B9 base's methods that are overridden
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen);
	virtual bool Open(bool readable, bool writable);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual bool Flush();
	virtual uint32_t GetSegmentID_009718B9() const;
	virtual bool SetSegmentID_009718B9(uint32_t const &id);
	virtual uint32_t GetRecordCount_009718B9(cIGZPersistResourceKeyFilter *filter);
	virtual uint32_t GetResourceKeyList_009718B9(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);
	virtual void FinalRelease_009718B9();
	virtual bool DoTestForRecord_009718B9(cGZPersistResourceKey const &key);
	virtual int32_t DoGetRecordSize_009718B9(cGZPersistResourceKey const &key);
	virtual bool DoOpenRecord_009718B9(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags);
	virtual bool DoCreateNewRecord_009718B9(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoCloseRecord_009718B9(cIGZPersistDBRecord *record);
	virtual bool DoAbortRecord_009718B9(cIGZPersistDBRecord *record);
	virtual bool DoDeleteRecord_009718B9(cGZPersistResourceKey const &key);
	virtual uint32_t DoReadRecord_009718B9(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool DoWriteRecord_009718B9(cGZPersistResourceKey const &key, void *data, uint32_t length);

	// the packed file's own additions
	virtual bool DoOpenRecordForWrite_009718B9(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoReadRecord_009718B9(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool DoWriteRecord_009718B9(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool GetModificationTime_009718B9(uint32_t &creationTime, uint32_t &modificationTime);
	virtual bool SeekAbsolute_009718B9(int32_t position);
	virtual bool ReadFileSpan_009718B9(void *data, uint32_t offset, uint32_t length);
	virtual bool ReadFileSpanWithCount_009718B9(void *data, uint32_t offset, uint32_t &length);
	virtual bool WriteFileSpan_009718B9(const void *data, uint32_t offset, uint32_t length);

public:
	bool ShouldRecordBeCompressed_009718B9(const cGZPersistResourceKey &key, uint32_t size);   // 0x0096FF01
	bool ShouldRecordBeCompressed_009718B9(uint8_t *data, uint32_t size, uint8_t *&compressedData, uint32_t &compressedSize);   // 0x0096EA47
	bool WriteHeaderRecord_009718B9();                 // 0x0096E37B
	bool FlushStep1_009718B9();                        // 0x0096FE20 (inferred)
	bool FlushStep2_009718B9();                        // 0x0096EF02
	bool FlushStep3_009718B9();                        // 0x0096FB0F
	bool FlushStep4_009718B9();                        // 0x0096EF83
	bool CloseOpenRecords_009718B9();                  // 0x0096FA6B
	uint32_t CopyDatabaseRecordsFrom_009718B9(cIGZPersistDBSegment *segment, cIGZPersistResourceKeyFilter *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);
	bool CopyDatabaseRecord_009718B9(cIGZPersistDBSegment *segment, const cGZPersistResourceKey &key, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);   // 0x009708BE
	void AdjustUsedCounts_009718B9(uint32_t type, uint32_t group, bool add);   // 0x0097139C
	uint32_t GetCompressedValue_009718B9(const cGZPersistResourceKey &key);    // 0x00970030
	void WriteOpenRecord_009718B9(tRecShell_009718B9 *rec, const cGZPersistResourceKey &key);   // 0x00971617
	void ReleaseOpenRecord_009718B9(cIGZPersistDBRecord *rec);                        // 0x0096E363
	bool VerifyHeaderRecordIntegrity_009718B9();
	bool DecompressRecord_009718B9(uint32_t offset, uint32_t size, uint8_t *&data, uint32_t &decompressedSize);   // 0x0096E6F4
	bool DecompressRecord_009718B9(const cGZPersistResourceKey &key, uint8_t *&data, uint32_t &length);   // 0x0096FF7E
	bool VerifyIndexRecordIntegrity_009718B9();        // 0x0096FC95
	bool ReadHoleRecord_009718B9();                    // 0x0096FCE8
	bool ReadCompressedSetRecord();           // 0x009718B9
	bool WriteEmptyHeaderRecord_009718B9();            // 0x0096E99A
	uint32_t FindHeaderRecord_009718B9();              // 0x009725FB
	bool ReadIndexRecord_009718B9();                   // 0x00972761 (inferred)
	bool ReadHeaderRecord_009718B9();                  // 0x00972999
	bool VerifyHoleRecordIntegrity_009718B9();
protected:
	bool isInitialized;                   // +0x14
	uint32_t segmentID;                   // +0x18
	uint32_t openFlags;                   // +0x1C (1 readable, 2 writable)
	uint32_t unknown20;                   // +0x20
	tRecordIndex_009718B9 *recordIndex;            // +0x24
	bool recordsChanged;                  // +0x28
	cRZString path;                       // +0x2C
	cRZFile file;                         // +0x40
	uint32_t fileStartingOffset;          // +0xC0
	uint32_t readBufferSize;              // +0xC4
	uint32_t writeBufferSize;             // +0xC8
	uint32_t nextUserVersionMajor;        // +0xCC
	uint32_t nextUserVersionMinor;        // +0xD0
	uint32_t unknownD4;                   // +0xD4
	tOpenRecordMap_009718B9 openRecords;          // +0xD8
	tDBPFHeader_009718B9 header;                   // +0xE4
	int32_t holeUseFlags;                 // +0x144
	float holeCompactionMinimumRatio;     // +0x148
	tHoleSetD_009718B9 holes;                      // +0x14C
	bool holesChanged;                    // +0x158
	uint8_t unknown159;                   // +0x159
	bool countingEnabled;                 // +0x15A
	uint8_t unknown15B;                   // +0x15B
	tU32Set_009718B9 usedTypes;                    // +0x15C
	tU32Set_009718B9 usedGroups;                   // +0x170
	bool compressedRecordsChanged;        // +0x184
	bool compressAllRecords;              // +0x185
	uint8_t unknown186[2];                // +0x186
	tU32Set_009718B9 compressedTypes;              // +0x188
	tU32Set_009718B9 compressedGroups;             // +0x19C
	tCompressedValueTable_009718B9 compressedRecords;   // +0x1B0
	void *buffer1C4;                      // +0x1C4
};

// one entry of the compressed set as stored in the file
struct tPackedCompressedRecord_009718B9
{
	uint32_t type;
	uint32_t group;
	uint32_t instance;
	uint32_t size;
};

#pragma code_seg(".text$009718B9")
bool cGZDBSegmentPackedFile::ReadCompressedSetRecord()
{
	bool result = false;
	compressedRecords.clear();
	cGZPersistResourceKey key;
	key.type = 0xE86B1EEF;
	key.group = 0xE86B1EEF;
	key.instance = 0x286B1F03;
	uint32_t size = 0;
	size = DoReadRecord_009718B9(key, NULL, size);
	if (size != (uint32_t)-1)
	{
		uint8_t *data = new uint8_t[size + 4];
		if (DoReadRecord_009718B9(key, data, size))
		{
			const tPackedCompressedRecord_009718B9 *records = reinterpret_cast<const tPackedCompressedRecord_009718B9 *>(data);
			uint32_t count = size / sizeof(tPackedCompressedRecord_009718B9);
			for (uint32_t i = 0; i < count; ++i)
				compressedRecords.insert(tCompressedValueTable_009718B9::value_type(cGZPersistResourceKey(records[i].type, records[i].group, records[i].instance), records[i].size));
			result = true;
		}
		delete[] data;
	}
	else
		result = true;
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
