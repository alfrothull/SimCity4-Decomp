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
#include "cRZCriticalSection.h"
#include "cRZFile.h"
#include "cIGZDBSegmentPackedFile.h"
#include "cIGZPersistDBRecord.h"
#include "cIGZPersistResourceKeyList.h"

typedef void *HANDLE;
struct cGZPersistResourceKey;

struct cGZPersistResourceKey
{
	// (the comparisons are bodies cl sees and does not inline: the key structs of
	// the callers are packed as if their address did not escape through them)
	bool operator==(const cGZPersistResourceKey &other) const   // 0x00431180
	{
		return type == other.type && group == other.group && instance == other.instance;
	}
	bool operator<(const cGZPersistResourceKey &other) const    // 0x00662810, not byte-verified
	{
		if (type != other.type)
			return type < other.type;
		if (group != other.group)
			return group < other.group;
		return instance < other.instance;
	}
	cGZPersistResourceKey() {}
	cGZPersistResourceKey(const cGZPersistResourceKey &other) { type = other.type; group = other.group; instance = other.instance; }
	bool IsEqual(const cGZPersistResourceKey &other) const;   // 0x00431180
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

class cIGZPersistResourceKeyFilter_00971B1D;

class cIGZPersistDBSegment_00971B1D : public cIGZUnknown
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
	virtual uint32_t GetSegmentID_00971B1D() const = 0;
	virtual bool SetSegmentID_00971B1D(uint32_t const &id) = 0;
	virtual uint32_t GetRecordCount_00971B1D(cIGZPersistResourceKeyFilter_00971B1D *filter) = 0;
	virtual uint32_t GetResourceKeyList_00971B1D(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter_00971B1D *filter) = 0;
	virtual uint32_t GetResourceKeyList_00971B1D(cIGZPersistResourceKeyList &list) = 0;
	virtual bool TestForRecord_00971B1D(cGZPersistResourceKey const &key) = 0;
	virtual int32_t GetRecordSize_00971B1D(cGZPersistResourceKey const &key) = 0;
	virtual bool OpenRecord_00971B1D(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out, uint32_t flags) = 0;
	virtual bool CreateNewRecord_00971B1D(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out) = 0;
	virtual bool CloseRecord_00971B1D(cIGZPersistDBRecord *record) = 0;
	virtual bool CloseRecord_00971B1D(cIGZPersistDBRecord **record) = 0;
	virtual bool AbortRecord_00971B1D(cIGZPersistDBRecord *record) = 0;
	virtual bool AbortRecord_00971B1D(cIGZPersistDBRecord **record) = 0;
	virtual bool DeleteRecord_00971B1D(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t ReadRecord_00971B1D(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool WriteRecord_00971B1D(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen) = 0;
};

class cGZPersistDBSegment_00971B1D : public cIGZPersistDBSegment_00971B1D
{
public:
	cGZPersistDBSegment_00971B1D();
	virtual ~cGZPersistDBSegment_00971B1D();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Lock();
	virtual bool Unlock();

	virtual uint32_t GetResourceKeyList_00971B1D(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter_00971B1D *filter);
	virtual uint32_t GetResourceKeyList_00971B1D(cIGZPersistResourceKeyList &list);

	virtual bool TestForRecord_00971B1D(cGZPersistResourceKey const &key);
	virtual int32_t GetRecordSize_00971B1D(cGZPersistResourceKey const &key);
	virtual bool OpenRecord_00971B1D(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out, uint32_t flags);
	virtual bool CreateNewRecord_00971B1D(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out);
	virtual bool CloseRecord_00971B1D(cIGZPersistDBRecord *record);
	virtual bool CloseRecord_00971B1D(cIGZPersistDBRecord **recordPtr);
	virtual bool AbortRecord_00971B1D(cIGZPersistDBRecord *record);
	virtual bool AbortRecord_00971B1D(cIGZPersistDBRecord **recordPtr);
	virtual bool DeleteRecord_00971B1D(cGZPersistResourceKey const &key);
	virtual uint32_t ReadRecord_00971B1D(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool WriteRecord_00971B1D(cGZPersistResourceKey const &key, void *data, uint32_t length);

	virtual void FinalRelease_00971B1D();

	virtual bool DoTestForRecord_00971B1D(cGZPersistResourceKey const &key) = 0;
	virtual int32_t DoGetRecordSize_00971B1D(cGZPersistResourceKey const &key) = 0;
	virtual bool DoOpenRecord_00971B1D(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags) = 0;
	virtual bool DoCreateNewRecord_00971B1D(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr) = 0;
	virtual bool DoCloseRecord_00971B1D(cIGZPersistDBRecord *record) = 0;
	virtual bool DoAbortRecord_00971B1D(cIGZPersistDBRecord *record) = 0;
	virtual bool DoDeleteRecord_00971B1D(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t DoReadRecord_00971B1D(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool DoWriteRecord(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;

protected:
	uint32_t refCount;                    // +0x04
	cRZCriticalSection criticalSection;   // +0x08
};

// the key as the record index stores it
struct KeyTGI_00971B1D
{
	KeyTGI_00971B1D() {}
	bool operator==(const KeyTGI_00971B1D &other) const   // 0x0096D895
	{
		return type == other.type && group == other.group && instance == other.instance;
	}
	KeyTGI_00971B1D(const cGZPersistResourceKey &key) : type(key.type), group(key.group), instance(key.instance) {}
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

struct tRecordSpan_00971B1D
{
	tRecordSpan_00971B1D(uint32_t position, uint32_t size) : position(position), size(size) {}
	uint32_t position;
	uint32_t size;
};

// pool the record objects come from (the global at 0x00B17A14)
class tRecPool_00971B1D
{
public:
	void *Allocate();   // 0x005A6290
};
extern tRecPool_00971B1D gRecPool_00971B1D;   // 0x00B17A14

// non-abstract stand-ins for the record classes (only their constructors are
// called; the objects are used through the first base's vtable)
class tRecShellA_00971B1D
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

class tRecShell_00971B1D : public tRecShellA_00971B1D, public cIGZPersistDBRecord
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void GetKey_00971B1D(cGZPersistResourceKey &key);
	virtual uint32_t GetAccessFlags_00971B1D();
	virtual bool Close();
	static void *operator new(size_t) { return gRecPool_00971B1D.Allocate(); }
};

class cGZDBSegmentPackedFile;

// (buckets by instance)
struct ResourceKeyHash_00971B1D
{
	size_t operator()(cGZPersistResourceKey const key) const { return key.instance; }
};
struct KeyTGIHash_00971B1D
{
	size_t operator()(KeyTGI_00971B1D const key) const { return key.instance; }
};
typedef std::hash_map<cGZPersistResourceKey, uint32_t, ResourceKeyHash_00971B1D> tCompressedValueTable_00971B1D;
typedef std::hash_map<KeyTGI_00971B1D, tRecordSpan_00971B1D, KeyTGIHash_00971B1D> tRecordIndex_00971B1D;
typedef std::multimap<cGZPersistResourceKey, tRecShell_00971B1D *> tOpenRecordMap_00971B1D;

struct tU32Set_00971B1D
{
	tU32Set_00971B1D();                                              // 0x0060EE30
	~tU32Set_00971B1D();                                             // 0x0058F3A0
	void Clear();                                           // 0x008EBA60
	uint32_t storage[5];
};

struct tHoleSetD_00971B1D
{
	tHoleSetD_00971B1D();                                            // 0x0092E6C9
	~tHoleSetD_00971B1D();                                           // 0x0096F116
	void Clear();                                           // 0x0096ED93
	uint32_t storage[3];
};

struct tDBPFHeader_00971B1D
{
	tDBPFHeader_00971B1D();   // 0x0096D8BC
	uint32_t signature, majorVersion, minorVersion, currentUserVersionMajor, currentUserVersionMinor;
	uint32_t reserved0, timestampCreated, timestampModified, indexMajorVersion;
	uint32_t indexEntryCount, indexRecordOffset, indexTableSize;
	uint32_t holeEntryCount, holeRecordOffset, holeRecordSize;
	uint32_t indexMinorVersion, indexTableOffset;
	char reserved1[28];
};

class cGZDBSegmentPackedFile : public cIGZDBSegmentPackedFile, public cGZPersistDBSegment_00971B1D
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

	// the cGZPersistDBSegment_00971B1D base's methods that are overridden
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen);
	virtual bool Open(bool readable, bool writable);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual bool Flush();
	virtual uint32_t GetSegmentID_00971B1D() const;
	virtual bool SetSegmentID_00971B1D(uint32_t const &id);
	virtual uint32_t GetRecordCount_00971B1D(cIGZPersistResourceKeyFilter_00971B1D *filter);
	virtual uint32_t GetResourceKeyList_00971B1D(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter_00971B1D *filter);
	virtual void FinalRelease_00971B1D();
	virtual bool DoTestForRecord_00971B1D(cGZPersistResourceKey const &key);
	virtual int32_t DoGetRecordSize_00971B1D(cGZPersistResourceKey const &key);
	virtual bool DoOpenRecord_00971B1D(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags);
	virtual bool DoCreateNewRecord_00971B1D(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoCloseRecord_00971B1D(cIGZPersistDBRecord *record);
	virtual bool DoAbortRecord_00971B1D(cIGZPersistDBRecord *record);
	virtual bool DoDeleteRecord_00971B1D(cGZPersistResourceKey const &key);
	virtual uint32_t DoReadRecord_00971B1D(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool DoWriteRecord(cGZPersistResourceKey const &key, void *data, uint32_t length);

	// the packed file's own additions
	virtual bool DoOpenRecordForWrite_00971B1D(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoReadRecord_00971B1D(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool DoWriteRecord(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool GetModificationTime_00971B1D(uint32_t &creationTime, uint32_t &modificationTime);
	virtual bool SeekAbsolute_00971B1D(int32_t position);
	virtual bool ReadFileSpan_00971B1D(void *data, uint32_t offset, uint32_t length);
	virtual bool ReadFileSpanWithCount_00971B1D(void *data, uint32_t offset, uint32_t &length);
	virtual bool WriteFileSpan_00971B1D(const void *data, uint32_t offset, uint32_t length);

public:
	bool ShouldRecordBeCompressed_00971B1D(const cGZPersistResourceKey &key, uint32_t size);   // 0x0096FF01
	bool ShouldRecordBeCompressed_00971B1D(uint8_t *data, uint32_t size, uint8_t *&compressedData, uint32_t &compressedSize);   // 0x0096EA47
	bool WriteHeaderRecord_00971B1D();                 // 0x0096E37B
	bool FlushStep1_00971B1D();                        // 0x0096FE20 (inferred)
	bool FlushStep2_00971B1D();                        // 0x0096EF02
	bool FlushStep3_00971B1D();                        // 0x0096FB0F
	bool FlushStep4_00971B1D();                        // 0x0096EF83
	bool CloseOpenRecords_00971B1D();                  // 0x0096FA6B
	uint32_t CopyDatabaseRecordsFrom_00971B1D(cIGZPersistDBSegment_00971B1D *segment, cIGZPersistResourceKeyFilter_00971B1D *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);
	bool CopyDatabaseRecord_00971B1D(cIGZPersistDBSegment_00971B1D *segment, const cGZPersistResourceKey &key, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);   // 0x009708BE
	void AdjustUsedCounts_00971B1D(uint32_t type, uint32_t group, bool add);   // 0x0097139C
	uint32_t GetCompressedValue_00971B1D(const cGZPersistResourceKey &key);    // 0x00970030
	void WriteOpenRecord_00971B1D(tRecShell_00971B1D *rec, const cGZPersistResourceKey &key);   // 0x00971617
	void ReleaseOpenRecord_00971B1D(cIGZPersistDBRecord *rec);                        // 0x0096E363
	bool VerifyHeaderRecordIntegrity_00971B1D();
	bool DecompressRecord_00971B1D(uint32_t offset, uint32_t size, uint8_t *&data, uint32_t &decompressedSize);   // 0x0096E6F4
	bool VerifyIndexRecordIntegrity_00971B1D();        // 0x0096FC95
	bool ReadHoleRecord_00971B1D();                    // 0x0096FCE8
	bool ReadCompressedSetRecord_00971B1D();           // 0x009718B9
	bool WriteEmptyHeaderRecord_00971B1D();            // 0x0096E99A
	uint32_t FindHeaderRecord_00971B1D();              // 0x009725FB
	bool ReadIndexRecord_00971B1D();                   // 0x00972761 (inferred)
	bool ReadHeaderRecord_00971B1D();                  // 0x00972999
	bool VerifyHoleRecordIntegrity_00971B1D();
	// enters a record in the table of open records, which holds a reference to it
	inline void AddOpenRecord_00971B1D(const cGZPersistResourceKey &key, tRecShell_00971B1D *record)
	{
		tOpenRecordMap_00971B1D::value_type entry(key, record);
		record->AddRef();
		openRecords.insert(entry);
	}
protected:
	bool isInitialized;                   // +0x14
	uint32_t segmentID;                   // +0x18
	uint32_t openFlags;                   // +0x1C (1 readable, 2 writable)
	uint32_t unknown20;                   // +0x20
	tRecordIndex_00971B1D *recordIndex;            // +0x24
	bool recordsChanged;                  // +0x28
	cRZString path;                       // +0x2C
	cRZFile file;                         // +0x40
	uint32_t fileStartingOffset;          // +0xC0
	uint32_t readBufferSize;              // +0xC4
	uint32_t writeBufferSize;             // +0xC8
	uint32_t nextUserVersionMajor;        // +0xCC
	uint32_t nextUserVersionMinor;        // +0xD0
	uint32_t unknownD4;                   // +0xD4
	tOpenRecordMap_00971B1D openRecords;          // +0xD8
	tDBPFHeader_00971B1D header;                   // +0xE4
	int32_t holeUseFlags;                 // +0x144
	float holeCompactionMinimumRatio;     // +0x148
	tHoleSetD_00971B1D holes;                      // +0x14C
	bool holesChanged;                    // +0x158
	uint8_t unknown159;                   // +0x159
	bool countingEnabled;                 // +0x15A
	uint8_t unknown15B;                   // +0x15B
	tU32Set_00971B1D usedTypes;                    // +0x15C
	tU32Set_00971B1D usedGroups;                   // +0x170
	bool compressedRecordsChanged;        // +0x184
	bool compressAllRecords;              // +0x185
	uint8_t unknown186[2];                // +0x186
	tU32Set_00971B1D compressedTypes;              // +0x188
	tU32Set_00971B1D compressedGroups;             // +0x19C
	tCompressedValueTable_00971B1D compressedRecords;   // +0x1B0
	void *buffer1C4;                      // +0x1C4
};

#pragma code_seg(".text$00971B1D")
bool cGZDBSegmentPackedFile::DoWriteRecord(cGZPersistResourceKey const &key, void *data, uint32_t length)
{
	bool result = false;
	if ((openFlags & 3) && (openFlags & 2))
	{
		tOpenRecordMap_00971B1D::iterator openRecord = openRecords.find(key);
		if (openRecord == openRecords.end())
		{
			KeyTGI_00971B1D recordKey_00971B1D(key);
			tRecordIndex_00971B1D::iterator info = recordIndex->find(recordKey_00971B1D);
			if (info != recordIndex->end())
			{
				tRecordSpan_00971B1D oldSpan = info->second;
				AdjustUsedCounts_00971B1D(key.type, key.group, false);
				SetRecordCompressed(key, false, 0);
				recordIndex->erase(info);
				FreeSpace(oldSpan.position, oldSpan.size);
				recordsChanged = true;
			}
			bool compressed = false;
			if (ShouldRecordBeCompressed_00971B1D(key, length))
			{
				uint8_t *compressedData = NULL;
				uint32_t compressedSize = 0;
				if (ShouldRecordBeCompressed_00971B1D(static_cast<uint8_t *>(data), length, compressedData, compressedSize))
				{
					SetRecordCompressed(key, true, length);
					data = compressedData;
					length = compressedSize;
					compressed = true;
				}
			}
			uint32_t offset = 0;
			if (AllocateSpace(offset, length))
			{
				tRecordIndex_00971B1D::value_type entry(recordKey_00971B1D, tRecordSpan_00971B1D(offset, length));
				if (WriteFileSpan_00971B1D(data, offset, length))
				{
					recordIndex->insert(entry);
					AdjustUsedCounts_00971B1D(key.type, key.group, true);
					recordsChanged = true;
					result = true;
				}
				else
					FreeSpace(offset, length);
			}
			if (compressed)
				delete[] static_cast<uint8_t *>(data);
		}
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
