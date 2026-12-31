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
#include "cIGZPersistDBSegment.h"
#include "cIGZPersistResourceKeyList.h"

typedef void *HANDLE;

class cIGZPersistDBRecord_009712D7 : public cIGZUnknown
{
public:
	virtual void GetKey_009712D7(cGZPersistResourceKey &key) = 0;
	virtual uint32_t GetAccessFlags_009712D7() = 0;
	virtual bool Close() = 0;
};

class cIGZPersistResourceKeyFilter;

class cGZPersistDBSegment_009712D7 : public cIGZPersistDBSegment
{
public:
	cGZPersistDBSegment_009712D7();
	virtual ~cGZPersistDBSegment_009712D7();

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

	virtual void FinalRelease_009712D7();

	virtual bool DoTestForRecord_009712D7(cGZPersistResourceKey const &key) = 0;
	virtual int32_t DoGetRecordSize_009712D7(cGZPersistResourceKey const &key) = 0;
	virtual bool DoOpenRecord_009712D7(cGZPersistResourceKey const &key, cIGZPersistDBRecord_009712D7 **outPtr, uint32_t flags) = 0;
	virtual bool DoCreateNewRecord(cGZPersistResourceKey const &key, cIGZPersistDBRecord_009712D7 **outPtr) = 0;
	virtual bool DoCloseRecord_009712D7(cIGZPersistDBRecord_009712D7 *record) = 0;
	virtual bool DoAbortRecord_009712D7(cIGZPersistDBRecord_009712D7 *record) = 0;
	virtual bool DoDeleteRecord_009712D7(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t DoReadRecord_009712D7(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool DoWriteRecord_009712D7(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;

protected:
	uint32_t refCount;                    // +0x04
	cRZCriticalSection criticalSection;   // +0x08
};

// the key as the record index stores it
struct KeyTGI_009712D7
{
	KeyTGI_009712D7() {}
	bool operator==(const KeyTGI_009712D7 &other) const;   // 0x0096D895
	KeyTGI_009712D7(const cGZPersistResourceKey &key) : type(key.type), group(key.group), instance(key.instance) {}
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

struct tRecordSpan_009712D7
{
	tRecordSpan_009712D7(uint32_t position, uint32_t size) : position(position), size(size) {}
	uint32_t position;
	uint32_t size;
};

// pool the record objects come from (the global at 0x00B17A14)
class tRecPool_009712D7
{
public:
	void *Allocate();   // 0x005A6290
};
extern tRecPool_009712D7 gRecPool_009712D7;   // 0x00B17A14

// non-abstract stand-ins for the record classes (only their constructors are
// called; the objects are used through the first base's vtable)
class tRecShellA_009712D7
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

class tRecShell_009712D7 : public tRecShellA_009712D7, public cIGZPersistDBRecord_009712D7
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void GetKey_009712D7(cGZPersistResourceKey &key);
	virtual uint32_t GetAccessFlags_009712D7();
	virtual bool Close();
	static void *operator new(size_t) { return gRecPool_009712D7.Allocate(); }
};

class cGZDBSegmentPackedFile;

class tWriteRecFile_009712D7 : public tRecShell_009712D7
{
public:
	tWriteRecFile_009712D7(uint32_t position, uint32_t size, const cGZPersistResourceKey &key, cGZDBSegmentPackedFile *segment, bool flag);   // 0x00970C4D
};

// (buckets by instance)
struct ResourceKeyHash_009712D7
{
	size_t operator()(cGZPersistResourceKey const key) const { return key.instance; }
};
struct KeyTGIHash_009712D7
{
	size_t operator()(KeyTGI_009712D7 const key) const { return key.instance; }
};
typedef std::hash_map<cGZPersistResourceKey, uint32_t, ResourceKeyHash_009712D7> tCompressedValueTable_009712D7;
typedef std::hash_map<KeyTGI_009712D7, tRecordSpan_009712D7, KeyTGIHash_009712D7> tRecordIndex_009712D7;
typedef std::multimap<cGZPersistResourceKey, tRecShell_009712D7 *> tOpenRecordMap_009712D7;

struct tU32Set_009712D7
{
	tU32Set_009712D7();                                              // 0x0060EE30
	~tU32Set_009712D7();                                             // 0x0058F3A0
	void Clear();                                           // 0x008EBA60
	uint32_t storage[5];
};

struct tHoleSetD_009712D7
{
	tHoleSetD_009712D7();                                            // 0x0092E6C9
	~tHoleSetD_009712D7();                                           // 0x0096F116
	void Clear();                                           // 0x0096ED93
	uint32_t storage[3];
};

struct tDBPFHeader_009712D7
{
	tDBPFHeader_009712D7();   // 0x0096D8BC
	uint32_t signature, majorVersion, minorVersion, currentUserVersionMajor, currentUserVersionMinor;
	uint32_t reserved0, timestampCreated, timestampModified, indexMajorVersion;
	uint32_t indexEntryCount, indexRecordOffset, indexTableSize;
	uint32_t holeEntryCount, holeRecordOffset, holeRecordSize;
	uint32_t indexMinorVersion, indexTableOffset;
	char reserved1[28];
};

class cGZDBSegmentPackedFile : public cIGZDBSegmentPackedFile, public cGZPersistDBSegment_009712D7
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

	// the cGZPersistDBSegment_009712D7 base's methods that are overridden
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen);
	virtual bool Open(bool readable, bool writable);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual bool Flush();
	virtual uint32_t GetSegmentID_009712D7() const;
	virtual bool SetSegmentID_009712D7(uint32_t const &id);
	virtual uint32_t GetRecordCount_009712D7(cIGZPersistResourceKeyFilter *filter);
	virtual uint32_t GetResourceKeyList_009712D7(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);
	virtual void FinalRelease_009712D7();
	virtual bool DoTestForRecord_009712D7(cGZPersistResourceKey const &key);
	virtual int32_t DoGetRecordSize_009712D7(cGZPersistResourceKey const &key);
	virtual bool DoOpenRecord_009712D7(cGZPersistResourceKey const &key, cIGZPersistDBRecord_009712D7 **outPtr, uint32_t flags);
	virtual bool DoCreateNewRecord(cGZPersistResourceKey const &key, cIGZPersistDBRecord_009712D7 **outPtr);
	virtual bool DoCloseRecord_009712D7(cIGZPersistDBRecord_009712D7 *record);
	virtual bool DoAbortRecord_009712D7(cIGZPersistDBRecord_009712D7 *record);
	virtual bool DoDeleteRecord_009712D7(cGZPersistResourceKey const &key);
	virtual uint32_t DoReadRecord_009712D7(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool DoWriteRecord_009712D7(cGZPersistResourceKey const &key, void *data, uint32_t length);

	// the packed file's own additions
	virtual bool DoOpenRecordForWrite_009712D7(cGZPersistResourceKey const &key, cIGZPersistDBRecord_009712D7 **outPtr);
	virtual bool DoReadRecord_009712D7(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool DoWriteRecord_009712D7(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool GetModificationTime_009712D7(uint32_t &creationTime, uint32_t &modificationTime);
	virtual bool SeekAbsolute_009712D7(int32_t position);
	virtual bool ReadFileSpan_009712D7(void *data, uint32_t offset, uint32_t length);
	virtual bool ReadFileSpanWithCount_009712D7(void *data, uint32_t offset, uint32_t &length);
	virtual bool WriteFileSpan_009712D7(const void *data, uint32_t offset, uint32_t length);

public:
	bool ShouldRecordBeCompressed_009712D7(const cGZPersistResourceKey &key, uint32_t size);   // 0x0096FF01
	bool ShouldRecordBeCompressed_009712D7(uint8_t *data, uint32_t size, uint8_t *&compressedData, uint32_t &compressedSize);   // 0x0096EA47
	bool WriteHeaderRecord_009712D7();                 // 0x0096E37B
	bool FlushStep1_009712D7();                        // 0x0096FE20 (inferred)
	bool FlushStep2_009712D7();                        // 0x0096EF02
	bool FlushStep3_009712D7();                        // 0x0096FB0F
	bool FlushStep4_009712D7();                        // 0x0096EF83
	bool CloseOpenRecords_009712D7();                  // 0x0096FA6B
	uint32_t CopyDatabaseRecordsFrom_009712D7(cIGZPersistDBSegment *segment, cIGZPersistResourceKeyFilter *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);
	bool CopyDatabaseRecord_009712D7(cIGZPersistDBSegment *segment, const cGZPersistResourceKey &key, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);   // 0x009708BE
	void AdjustUsedCounts_009712D7(uint32_t type, uint32_t group, bool add);   // 0x0097139C
	uint32_t GetCompressedValue_009712D7(const cGZPersistResourceKey &key);    // 0x00970030
	void WriteOpenRecord_009712D7(tRecShell_009712D7 *rec, const cGZPersistResourceKey &key);   // 0x00971617
	void ReleaseOpenRecord_009712D7(cIGZPersistDBRecord_009712D7 *rec);                        // 0x0096E363
	bool VerifyHeaderRecordIntegrity_009712D7();
	bool DecompressRecord_009712D7(uint32_t offset, uint32_t size, uint8_t *&data, uint32_t &decompressedSize);   // 0x0096E6F4
	bool VerifyIndexRecordIntegrity_009712D7();        // 0x0096FC95
	bool ReadHoleRecord_009712D7();                    // 0x0096FCE8
	bool ReadCompressedSetRecord_009712D7();           // 0x009718B9
	bool WriteEmptyHeaderRecord_009712D7();            // 0x0096E99A
	uint32_t FindHeaderRecord_009712D7();              // 0x009725FB
	bool ReadIndexRecord_009712D7();                   // 0x00972761 (inferred)
	bool ReadHeaderRecord_009712D7();                  // 0x00972999
	bool VerifyHoleRecordIntegrity_009712D7();
	// enters a record in the table of open records, which holds a reference to it
	__forceinline void AddOpenRecord_009712D7(const cGZPersistResourceKey &key, tRecShell_009712D7 *record)
	{
		tOpenRecordMap_009712D7::value_type entry(key, record);
		record->AddRef();
		openRecords.insert(entry);
	}
protected:
	bool isInitialized;                   // +0x14
	uint32_t segmentID;                   // +0x18
	uint32_t openFlags;                   // +0x1C (1 readable, 2 writable)
	uint32_t unknown20;                   // +0x20
	tRecordIndex_009712D7 *recordIndex;            // +0x24
	bool recordsChanged;                  // +0x28
	cRZString path;                       // +0x2C
	cRZFile file;                         // +0x40
	uint32_t fileStartingOffset;          // +0xC0
	uint32_t readBufferSize;              // +0xC4
	uint32_t writeBufferSize;             // +0xC8
	uint32_t nextUserVersionMajor;        // +0xCC
	uint32_t nextUserVersionMinor;        // +0xD0
	uint32_t unknownD4;                   // +0xD4
	tOpenRecordMap_009712D7 openRecords;          // +0xD8
	tDBPFHeader_009712D7 header;                   // +0xE4
	int32_t holeUseFlags;                 // +0x144
	float holeCompactionMinimumRatio;     // +0x148
	tHoleSetD_009712D7 holes;                      // +0x14C
	bool holesChanged;                    // +0x158
	uint8_t unknown159;                   // +0x159
	bool countingEnabled;                 // +0x15A
	uint8_t unknown15B;                   // +0x15B
	tU32Set_009712D7 usedTypes;                    // +0x15C
	tU32Set_009712D7 usedGroups;                   // +0x170
	bool compressedRecordsChanged;        // +0x184
	bool compressAllRecords;              // +0x185
	uint8_t unknown186[2];                // +0x186
	tU32Set_009712D7 compressedTypes;              // +0x188
	tU32Set_009712D7 compressedGroups;             // +0x19C
	tCompressedValueTable_009712D7 compressedRecords;   // +0x1B0
	void *buffer1C4;                      // +0x1C4
};

#pragma code_seg(".text$009712D7")
bool cGZDBSegmentPackedFile::DoCreateNewRecord(cGZPersistResourceKey const &key, cIGZPersistDBRecord_009712D7 **outPtr)
{
	bool result = false;
	if ((openFlags & 3) && (openFlags & 2))
	{
		tRecordIndex_009712D7::iterator info = recordIndex->find(key);
		if (info == recordIndex->end())
		{
			tOpenRecordMap_009712D7::iterator openRecord = openRecords.find(key);
			if (openRecord == openRecords.end())
			{
				tRecShell_009712D7 *record = new tWriteRecFile_009712D7(0, 0, key, this, true);
				record->AddRef();
				*outPtr = record;
				AddOpenRecord_009712D7(key, record);
				result = true;
			}
		}
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
