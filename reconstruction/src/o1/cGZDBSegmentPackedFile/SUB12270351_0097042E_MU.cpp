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
#include "cIGZPersistDBRecord.h"
#include "cGZPersistResourceKey.h"
#include "cRZCriticalSection.h"
#include "cRZFile.h"
#include "cIGZDBSegmentPackedFile.h"
#include "cIGZPersistDBSegment.h"
#include "cIGZPersistResourceKeyFilter.h"
#include "cIGZPersistResourceKeyList.h"

typedef void *HANDLE;

class cIGZPersistDBRecord_0097042E : public cIGZUnknown
{
public:
	virtual void GetKey_0097042E(cGZPersistResourceKey &key) = 0;
	virtual uint32_t GetAccessFlags_0097042E() = 0;
	virtual bool Close() = 0;
};

class cGZPersistDBSegment_0097042E : public cIGZPersistDBSegment
{
public:
	cGZPersistDBSegment_0097042E();
	virtual ~cGZPersistDBSegment_0097042E();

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

	virtual void FinalRelease_0097042E();

	virtual bool DoTestForRecord_0097042E(cGZPersistResourceKey const &key) = 0;
	virtual int32_t DoGetRecordSize(cGZPersistResourceKey const &key) = 0;
	virtual bool DoOpenRecord_0097042E(cGZPersistResourceKey const &key, cIGZPersistDBRecord_0097042E **outPtr, uint32_t flags) = 0;
	virtual bool DoCreateNewRecord_0097042E(cGZPersistResourceKey const &key, cIGZPersistDBRecord_0097042E **outPtr) = 0;
	virtual bool DoCloseRecord_0097042E(cIGZPersistDBRecord_0097042E *record) = 0;
	virtual bool DoAbortRecord_0097042E(cIGZPersistDBRecord_0097042E *record) = 0;
	virtual bool DoDeleteRecord_0097042E(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t DoReadRecord_0097042E(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool DoWriteRecord_0097042E(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;

protected:
	uint32_t refCount;                    // +0x04
	cRZCriticalSection criticalSection;   // +0x08
};

// the key as the record index stores it
struct KeyTGI_0097042E
{
	KeyTGI_0097042E() {}
	bool operator==(const KeyTGI_0097042E &other) const   // 0x0096D895
	{
		return type == other.type && group == other.group && instance == other.instance;
	}
	KeyTGI_0097042E(const cGZPersistResourceKey &key) : type(key.type), group(key.group), instance(key.instance) {}
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

struct tRecordSpan_0097042E
{
	tRecordSpan_0097042E(uint32_t position, uint32_t size) : position(position), size(size) {}
	uint32_t position;
	uint32_t size;
};

// pool the record objects come from (the global at 0x00B17A14)
class tRecPool_0097042E
{
public:
	void *Allocate();   // 0x005A6290
};
extern tRecPool_0097042E gRecPool_0097042E;   // 0x00B17A14

// non-abstract stand-ins for the record classes (only their constructors are
// called; the objects are used through the first base's vtable)
class tRecShellA_0097042E
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

// slot 52 of the record's first interface
class tRecShellSized_0097042E : public tRecShellA_0097042E
{
public:
	virtual void vfn_0x0c_0097042E();
	virtual void vfn_0x10_0097042E();
	virtual void vfn_0x14_0097042E();
	virtual void vfn_0x18_0097042E();
	virtual void vfn_0x1c_0097042E();
	virtual void vfn_0x20_0097042E();
	virtual void vfn_0x24_0097042E();
	virtual void vfn_0x28_0097042E();
	virtual void vfn_0x2c_0097042E();
	virtual void vfn_0x30_0097042E();
	virtual void vfn_0x34_0097042E();
	virtual void vfn_0x38_0097042E();
	virtual void vfn_0x3c_0097042E();
	virtual void vfn_0x40_0097042E();
	virtual void vfn_0x44_0097042E();
	virtual void vfn_0x48_0097042E();
	virtual void vfn_0x4c_0097042E();
	virtual void vfn_0x50_0097042E();
	virtual void vfn_0x54_0097042E();
	virtual void vfn_0x58_0097042E();
	virtual void vfn_0x5c_0097042E();
	virtual void vfn_0x60_0097042E();
	virtual void vfn_0x64_0097042E();
	virtual void vfn_0x68_0097042E();
	virtual void vfn_0x6c_0097042E();
	virtual void vfn_0x70_0097042E();
	virtual void vfn_0x74_0097042E();
	virtual void vfn_0x78_0097042E();
	virtual void vfn_0x7c_0097042E();
	virtual void vfn_0x80_0097042E();
	virtual void vfn_0x84_0097042E();
	virtual void vfn_0x88_0097042E();
	virtual void vfn_0x8c_0097042E();
	virtual void vfn_0x90_0097042E();
	virtual void vfn_0x94_0097042E();
	virtual void vfn_0x98_0097042E();
	virtual void vfn_0x9c_0097042E();
	virtual void vfn_0xa0_0097042E();
	virtual void vfn_0xa4_0097042E();
	virtual void vfn_0xa8_0097042E();
	virtual void vfn_0xac_0097042E();
	virtual void vfn_0xb0_0097042E();
	virtual void vfn_0xb4_0097042E();
	virtual void vfn_0xb8_0097042E();
	virtual void vfn_0xbc_0097042E();
	virtual void vfn_0xc0_0097042E();
	virtual void vfn_0xc4_0097042E();
	virtual void vfn_0xc8_0097042E();
	virtual void vfn_0xcc_0097042E();
	virtual int32_t GetSize();
};

class tRecShell_0097042E : public tRecShellSized_0097042E, public cIGZPersistDBRecord_0097042E
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void GetKey_0097042E(cGZPersistResourceKey &key);
	virtual uint32_t GetAccessFlags_0097042E();
	virtual bool Close();
	static void *operator new(size_t) { return gRecPool_0097042E.Allocate(); }
	uint8_t unknown08[0x38];
	uint32_t mode;       // +0x40 (1 in the file, 2 in memory)
	uint32_t position;   // +0x44 (file position, or the shared buffer)
	uint32_t unknown48;
	uint32_t size;       // +0x4C
};

class cGZDBSegmentPackedFile;

// (buckets by instance)
struct ResourceKeyHash_0097042E
{
	size_t operator()(cGZPersistResourceKey const key) const { return key.instance; }
};
struct KeyTGIHash_0097042E
{
	size_t operator()(KeyTGI_0097042E const key) const { return key.instance; }
};
typedef std::hash_map<cGZPersistResourceKey, uint32_t, ResourceKeyHash_0097042E> tCompressedValueTable_0097042E;
typedef std::hash_map<KeyTGI_0097042E, tRecordSpan_0097042E, KeyTGIHash_0097042E> tRecordIndex_0097042E;
typedef std::multimap<cGZPersistResourceKey, tRecShell_0097042E *> tOpenRecordMap_0097042E;

struct tU32Set_0097042E
{
	tU32Set_0097042E();                                              // 0x0060EE30
	~tU32Set_0097042E();                                             // 0x0058F3A0
	void Clear();                                           // 0x008EBA60
	uint32_t storage[5];
};

struct tHoleSetD_0097042E
{
	tHoleSetD_0097042E();                                            // 0x0092E6C9
	~tHoleSetD_0097042E();                                           // 0x0096F116
	void Clear();                                           // 0x0096ED93
	uint32_t storage[3];
};

struct tDBPFHeader_0097042E
{
	tDBPFHeader_0097042E();   // 0x0096D8BC
	uint32_t signature, majorVersion, minorVersion, currentUserVersionMajor, currentUserVersionMinor;
	uint32_t reserved0, timestampCreated, timestampModified, indexMajorVersion;
	uint32_t indexEntryCount, indexRecordOffset, indexTableSize;
	uint32_t holeEntryCount, holeRecordOffset, holeRecordSize;
	uint32_t indexMinorVersion, indexTableOffset;
	char reserved1[28];
};

class cGZDBSegmentPackedFile : public cIGZDBSegmentPackedFile, public cGZPersistDBSegment_0097042E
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

	// the cGZPersistDBSegment_0097042E base's methods that are overridden
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen);
	virtual bool Open(bool readable, bool writable);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual bool Flush();
	virtual uint32_t GetSegmentID_0097042E() const;
	virtual bool SetSegmentID_0097042E(uint32_t const &id);
	virtual uint32_t GetRecordCount_0097042E(cIGZPersistResourceKeyFilter *filter);
	virtual uint32_t GetResourceKeyList_0097042E(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);
	virtual void FinalRelease_0097042E();
	virtual bool DoTestForRecord_0097042E(cGZPersistResourceKey const &key);
	virtual int32_t DoGetRecordSize(cGZPersistResourceKey const &key);
	virtual bool DoOpenRecord_0097042E(cGZPersistResourceKey const &key, cIGZPersistDBRecord_0097042E **outPtr, uint32_t flags);
	virtual bool DoCreateNewRecord_0097042E(cGZPersistResourceKey const &key, cIGZPersistDBRecord_0097042E **outPtr);
	virtual bool DoCloseRecord_0097042E(cIGZPersistDBRecord_0097042E *record);
	virtual bool DoAbortRecord_0097042E(cIGZPersistDBRecord_0097042E *record);
	virtual bool DoDeleteRecord_0097042E(cGZPersistResourceKey const &key);
	virtual uint32_t DoReadRecord_0097042E(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool DoWriteRecord_0097042E(cGZPersistResourceKey const &key, void *data, uint32_t length);

	// the packed file's own additions
	virtual bool DoOpenRecordForWrite_0097042E(cGZPersistResourceKey const &key, cIGZPersistDBRecord_0097042E **outPtr);
	virtual bool DoReadRecord_0097042E(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool DoWriteRecord_0097042E(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool GetModificationTime_0097042E(uint32_t &creationTime, uint32_t &modificationTime);
	virtual bool SeekAbsolute_0097042E(int32_t position);
	virtual bool ReadFileSpan_0097042E(void *data, uint32_t offset, uint32_t length);
	virtual bool ReadFileSpanWithCount_0097042E(void *data, uint32_t offset, uint32_t &length);
	virtual bool WriteFileSpan_0097042E(const void *data, uint32_t offset, uint32_t length);

public:
	bool ShouldRecordBeCompressed_0097042E(const cGZPersistResourceKey &key, uint32_t size);   // 0x0096FF01
	bool ShouldRecordBeCompressed_0097042E(uint8_t *data, uint32_t size, uint8_t *&compressedData, uint32_t &compressedSize);   // 0x0096EA47
	bool WriteHeaderRecord_0097042E();                 // 0x0096E37B
	bool FlushStep1_0097042E();                        // 0x0096FE20 (inferred)
	bool FlushStep2_0097042E();                        // 0x0096EF02
	bool FlushStep3_0097042E();                        // 0x0096FB0F
	bool FlushStep4_0097042E();                        // 0x0096EF83
	bool CloseOpenRecords_0097042E();                  // 0x0096FA6B
	uint32_t CopyDatabaseRecordsFrom_0097042E(cIGZPersistDBSegment *segment, cIGZPersistResourceKeyFilter *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);
	bool CopyDatabaseRecord_0097042E(cIGZPersistDBSegment *segment, const cGZPersistResourceKey &key, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);   // 0x009708BE
	void AdjustUsedCounts_0097042E(uint32_t type, uint32_t group, bool add);   // 0x0097139C
	uint32_t GetCompressedValue_0097042E(const cGZPersistResourceKey &key);    // 0x00970030
	void WriteOpenRecord_0097042E(tRecShell_0097042E *rec, const cGZPersistResourceKey &key);   // 0x00971617
	void ReleaseOpenRecord_0097042E(cIGZPersistDBRecord_0097042E *rec);                        // 0x0096E363
	bool VerifyHeaderRecordIntegrity_0097042E();
	bool DecompressRecord_0097042E(uint32_t offset, uint32_t size, uint8_t *&data, uint32_t &decompressedSize);   // 0x0096E6F4
	bool VerifyIndexRecordIntegrity_0097042E();        // 0x0096FC95
	bool ReadHoleRecord_0097042E();                    // 0x0096FCE8
	bool ReadCompressedSetRecord_0097042E();           // 0x009718B9
	bool WriteEmptyHeaderRecord_0097042E();            // 0x0096E99A
	uint32_t FindHeaderRecord_0097042E();              // 0x009725FB
	bool ReadIndexRecord_0097042E();                   // 0x00972761 (inferred)
	bool ReadHeaderRecord_0097042E();                  // 0x00972999
	bool VerifyHoleRecordIntegrity_0097042E();
protected:
	bool isInitialized;                   // +0x14
	uint32_t segmentID;                   // +0x18
	uint32_t openFlags;                   // +0x1C (1 readable, 2 writable)
	uint32_t unknown20;                   // +0x20
	tRecordIndex_0097042E *recordIndex;            // +0x24
	bool recordsChanged;                  // +0x28
	cRZString path;                       // +0x2C
	cRZFile file;                         // +0x40
	uint32_t fileStartingOffset;          // +0xC0
	uint32_t readBufferSize;              // +0xC4
	uint32_t writeBufferSize;             // +0xC8
	uint32_t nextUserVersionMajor;        // +0xCC
	uint32_t nextUserVersionMinor;        // +0xD0
	uint32_t unknownD4;                   // +0xD4
	tOpenRecordMap_0097042E openRecords;          // +0xD8
	tDBPFHeader_0097042E header;                   // +0xE4
	int32_t holeUseFlags;                 // +0x144
	float holeCompactionMinimumRatio;     // +0x148
	tHoleSetD_0097042E holes;                      // +0x14C
	bool holesChanged;                    // +0x158
	uint8_t unknown159;                   // +0x159
	bool countingEnabled;                 // +0x15A
	uint8_t unknown15B;                   // +0x15B
	tU32Set_0097042E usedTypes;                    // +0x15C
	tU32Set_0097042E usedGroups;                   // +0x170
	bool compressedRecordsChanged;        // +0x184
	bool compressAllRecords;              // +0x185
	uint8_t unknown186[2];                // +0x186
	tU32Set_0097042E compressedTypes;              // +0x188
	tU32Set_0097042E compressedGroups;             // +0x19C
	tCompressedValueTable_0097042E compressedRecords;   // +0x1B0
	void *buffer1C4;                      // +0x1C4
};

#pragma code_seg(".text$0097042E")
int32_t cGZDBSegmentPackedFile::DoGetRecordSize(cGZPersistResourceKey const &key)
{
	int32_t result = -1;
	if (openFlags & 3)
	{
		if (openFlags & 2)
		{
			tOpenRecordMap_0097042E::iterator it = openRecords.find(key);
			if (it != openRecords.end())
				result = it->second->GetSize();
		}
		if (result == -1)
		{
			if (GetRecordCompressed(key))
				result = GetCompressedValue_0097042E(key);
			else
			{
				tRecordIndex_0097042E::iterator info = recordIndex->find(key);
				if (info != recordIndex->end())
					result = info->second.size;
			}
		}
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
