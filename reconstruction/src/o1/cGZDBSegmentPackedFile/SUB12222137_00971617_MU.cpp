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
#include "cIGZPersistDBSerialRecord.h"
#include "cIGZPersistResourceKeyList.h"

typedef void *HANDLE;

class cIGZPersistDBRecord_00971617 : public cIGZUnknown
{
public:
	virtual void GetKey_00971617(cGZPersistResourceKey &key) = 0;
	virtual uint32_t GetAccessFlags_00971617() = 0;
	virtual bool Close() = 0;
};

class cIGZPersistResourceKeyFilter_00971617;

class cIGZPersistDBSegment_00971617 : public cIGZUnknown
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
	virtual uint32_t GetSegmentID_00971617() const = 0;
	virtual bool SetSegmentID_00971617(uint32_t const &id) = 0;
	virtual uint32_t GetRecordCount_00971617(cIGZPersistResourceKeyFilter_00971617 *filter) = 0;
	virtual uint32_t GetResourceKeyList_00971617(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter_00971617 *filter) = 0;
	virtual uint32_t GetResourceKeyList_00971617(cIGZPersistResourceKeyList &list) = 0;
	virtual bool TestForRecord_00971617(cGZPersistResourceKey const &key) = 0;
	virtual int32_t GetRecordSize_00971617(cGZPersistResourceKey const &key) = 0;
	virtual bool OpenRecord_00971617(cGZPersistResourceKey const &key, cIGZPersistDBRecord_00971617 **out, uint32_t flags) = 0;
	virtual bool CreateNewRecord_00971617(cGZPersistResourceKey const &key, cIGZPersistDBRecord_00971617 **out) = 0;
	virtual bool CloseRecord_00971617(cIGZPersistDBRecord_00971617 *record) = 0;
	virtual bool CloseRecord_00971617(cIGZPersistDBRecord_00971617 **record) = 0;
	virtual bool AbortRecord_00971617(cIGZPersistDBRecord_00971617 *record) = 0;
	virtual bool AbortRecord_00971617(cIGZPersistDBRecord_00971617 **record) = 0;
	virtual bool DeleteRecord_00971617(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t ReadRecord_00971617(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool WriteRecord_00971617(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen) = 0;
};

class cGZPersistDBSegment_00971617 : public cIGZPersistDBSegment_00971617
{
public:
	cGZPersistDBSegment_00971617();
	virtual ~cGZPersistDBSegment_00971617();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Lock();
	virtual bool Unlock();

	virtual uint32_t GetResourceKeyList_00971617(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter_00971617 *filter);
	virtual uint32_t GetResourceKeyList_00971617(cIGZPersistResourceKeyList &list);

	virtual bool TestForRecord_00971617(cGZPersistResourceKey const &key);
	virtual int32_t GetRecordSize_00971617(cGZPersistResourceKey const &key);
	virtual bool OpenRecord_00971617(cGZPersistResourceKey const &key, cIGZPersistDBRecord_00971617 **out, uint32_t flags);
	virtual bool CreateNewRecord_00971617(cGZPersistResourceKey const &key, cIGZPersistDBRecord_00971617 **out);
	virtual bool CloseRecord_00971617(cIGZPersistDBRecord_00971617 *record);
	virtual bool CloseRecord_00971617(cIGZPersistDBRecord_00971617 **recordPtr);
	virtual bool AbortRecord_00971617(cIGZPersistDBRecord_00971617 *record);
	virtual bool AbortRecord_00971617(cIGZPersistDBRecord_00971617 **recordPtr);
	virtual bool DeleteRecord_00971617(cGZPersistResourceKey const &key);
	virtual uint32_t ReadRecord_00971617(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool WriteRecord_00971617(cGZPersistResourceKey const &key, void *data, uint32_t length);

	virtual void FinalRelease_00971617();

	virtual bool DoTestForRecord_00971617(cGZPersistResourceKey const &key) = 0;
	virtual int32_t DoGetRecordSize_00971617(cGZPersistResourceKey const &key) = 0;
	virtual bool DoOpenRecord_00971617(cGZPersistResourceKey const &key, cIGZPersistDBRecord_00971617 **outPtr, uint32_t flags) = 0;
	virtual bool DoCreateNewRecord_00971617(cGZPersistResourceKey const &key, cIGZPersistDBRecord_00971617 **outPtr) = 0;
	virtual bool DoCloseRecord_00971617(cIGZPersistDBRecord_00971617 *record) = 0;
	virtual bool DoAbortRecord_00971617(cIGZPersistDBRecord_00971617 *record) = 0;
	virtual bool DoDeleteRecord_00971617(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t DoReadRecord_00971617(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool DoWriteRecord_00971617(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;

protected:
	uint32_t refCount;                    // +0x04
	cRZCriticalSection criticalSection;   // +0x08
};

// a record of the segment (the interfaces' many methods are declared only as
// far as they are called here, at their slots)
class cGZDBRecordBase_00971617 : public cIGZPersistDBSerialRecord, public cIGZPersistDBRecord_00971617
{
public:
	virtual bool GetFieldVoid(void *data, uint32_t size, uint32_t unknown) = 0;
	virtual bool SetFieldVoid_00971617(const void *data, uint32_t size, uint32_t unknown) = 0;
	virtual void vfn_0xec_00971617() = 0;
	virtual void vfn_0xf0_00971617() = 0;
	virtual void vfn_0xf4_00971617() = 0;
	virtual void DoPostClose_00971617() = 0;
	using cIGZPersistDBSerialRecord::GetFieldVoid;
	uint8_t unknown08[0x38];
	uint32_t type;       // +0x40 (3 = write record)
};

class cGZDBWriteRecordPackedFile_00971617 : public cGZDBRecordBase_00971617
{
public:
	virtual bool WriteRecordToParent(uint32_t parentOffset, uint32_t size) = 0;
};

// the key as the record index stores it
struct KeyTGI_00971617
{
	KeyTGI_00971617() {}
	bool operator==(const KeyTGI_00971617 &other) const   // 0x0096D895
	{
		return type == other.type && group == other.group && instance == other.instance;
	}
	KeyTGI_00971617(const cGZPersistResourceKey &key) : type(key.type), group(key.group), instance(key.instance) {}
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

struct tRecordSpan_00971617
{
	tRecordSpan_00971617(uint32_t position, uint32_t size) : position(position), size(size) {}
	uint32_t position;
	uint32_t size;
};

// pool the record objects come from (the global at 0x00B17A14)
class tRecPool_00971617
{
public:
	void *Allocate();   // 0x005A6290
};
extern tRecPool_00971617 gRecPool_00971617;   // 0x00B17A14

// non-abstract stand-ins for the record classes (only their constructors are
// called; the objects are used through the first base's vtable)
class tRecShellA_00971617
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

class tRecShell_00971617 : public tRecShellA_00971617, public cIGZPersistDBRecord_00971617
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void GetKey_00971617(cGZPersistResourceKey &key);
	virtual uint32_t GetAccessFlags_00971617();
	virtual bool Close();
	static void *operator new(size_t) { return gRecPool_00971617.Allocate(); }
};

class cGZDBSegmentPackedFile;

// (buckets by instance)
struct ResourceKeyHash_00971617
{
	size_t operator()(cGZPersistResourceKey const key) const { return key.instance; }
};
struct KeyTGIHash_00971617
{
	size_t operator()(KeyTGI_00971617 const key) const { return key.instance; }
};
typedef std::hash_map<cGZPersistResourceKey, uint32_t, ResourceKeyHash_00971617> tCompressedValueTable_00971617;
typedef std::hash_map<KeyTGI_00971617, tRecordSpan_00971617, KeyTGIHash_00971617> tRecordIndex_00971617;
typedef std::multimap<cGZPersistResourceKey, tRecShell_00971617 *> tOpenRecordMap_00971617;

struct tU32Set_00971617
{
	tU32Set_00971617();                                              // 0x0060EE30
	~tU32Set_00971617();                                             // 0x0058F3A0
	void Clear();                                           // 0x008EBA60
	uint32_t storage[5];
};

struct tHoleSetD_00971617
{
	tHoleSetD_00971617();                                            // 0x0092E6C9
	~tHoleSetD_00971617();                                           // 0x0096F116
	void Clear();                                           // 0x0096ED93
	uint32_t storage[3];
};

struct tDBPFHeader_00971617
{
	tDBPFHeader_00971617();   // 0x0096D8BC
	uint32_t signature, majorVersion, minorVersion, currentUserVersionMajor, currentUserVersionMinor;
	uint32_t reserved0, timestampCreated, timestampModified, indexMajorVersion;
	uint32_t indexEntryCount, indexRecordOffset, indexTableSize;
	uint32_t holeEntryCount, holeRecordOffset, holeRecordSize;
	uint32_t indexMinorVersion, indexTableOffset;
	char reserved1[28];
};

class cGZDBSegmentPackedFile : public cIGZDBSegmentPackedFile, public cGZPersistDBSegment_00971617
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

	// the cGZPersistDBSegment_00971617 base's methods that are overridden
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen);
	virtual bool Open(bool readable, bool writable);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual bool Flush();
	virtual uint32_t GetSegmentID_00971617() const;
	virtual bool SetSegmentID_00971617(uint32_t const &id);
	virtual uint32_t GetRecordCount_00971617(cIGZPersistResourceKeyFilter_00971617 *filter);
	virtual uint32_t GetResourceKeyList_00971617(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter_00971617 *filter);
	virtual void FinalRelease_00971617();
	virtual bool DoTestForRecord_00971617(cGZPersistResourceKey const &key);
	virtual int32_t DoGetRecordSize_00971617(cGZPersistResourceKey const &key);
	virtual bool DoOpenRecord_00971617(cGZPersistResourceKey const &key, cIGZPersistDBRecord_00971617 **outPtr, uint32_t flags);
	virtual bool DoCreateNewRecord_00971617(cGZPersistResourceKey const &key, cIGZPersistDBRecord_00971617 **outPtr);
	virtual bool DoCloseRecord_00971617(cIGZPersistDBRecord_00971617 *record);
	virtual bool DoAbortRecord_00971617(cIGZPersistDBRecord_00971617 *record);
	virtual bool DoDeleteRecord_00971617(cGZPersistResourceKey const &key);
	virtual uint32_t DoReadRecord_00971617(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool DoWriteRecord_00971617(cGZPersistResourceKey const &key, void *data, uint32_t length);

	// the packed file's own additions
	virtual bool DoOpenRecordForWrite_00971617(cGZPersistResourceKey const &key, cIGZPersistDBRecord_00971617 **outPtr);
	virtual bool DoReadRecord_00971617(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool DoWriteRecord_00971617(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool GetModificationTime_00971617(uint32_t &creationTime, uint32_t &modificationTime);
	virtual bool SeekAbsolute(int32_t position);
	virtual bool ReadFileSpan_00971617(void *data, uint32_t offset, uint32_t length);
	virtual bool ReadFileSpanWithCount_00971617(void *data, uint32_t offset, uint32_t &length);
	virtual bool WriteFileSpan_00971617(const void *data, uint32_t offset, uint32_t length);

public:
	bool ShouldRecordBeCompressed_00971617(const cGZPersistResourceKey &key, uint32_t size);   // 0x0096FF01
	bool ShouldRecordBeCompressed_00971617(uint8_t *data, uint32_t size, uint8_t *&compressedData, uint32_t &compressedSize);   // 0x0096EA47
	bool WriteHeaderRecord_00971617();                 // 0x0096E37B
	bool FlushStep1_00971617();                        // 0x0096FE20 (inferred)
	bool FlushStep2_00971617();                        // 0x0096EF02
	bool FlushStep3_00971617();                        // 0x0096FB0F
	bool FlushStep4_00971617();                        // 0x0096EF83
	bool CloseOpenRecords_00971617();                  // 0x0096FA6B
	uint32_t CopyDatabaseRecordsFrom_00971617(cIGZPersistDBSegment_00971617 *segment, cIGZPersistResourceKeyFilter_00971617 *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);
	bool CopyDatabaseRecord_00971617(cIGZPersistDBSegment_00971617 *segment, const cGZPersistResourceKey &key, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);   // 0x009708BE
	void AdjustUsedCounts_00971617(uint32_t type, uint32_t group, bool add);   // 0x0097139C
	uint32_t GetCompressedValue_00971617(const cGZPersistResourceKey &key);    // 0x00970030
	bool WriteOpenRecord(cGZDBRecordBase_00971617 *record, const cGZPersistResourceKey &key);   // 0x00971617
	void ReleaseOpenRecord_00971617(cIGZPersistDBRecord_00971617 *rec);                        // 0x0096E363
	bool VerifyHeaderRecordIntegrity_00971617();
	bool DecompressRecord_00971617(uint32_t offset, uint32_t size, uint8_t *&data, uint32_t &decompressedSize);   // 0x0096E6F4
	bool DecompressRecord_00971617(const cGZPersistResourceKey &key, uint8_t *&data, uint32_t &length);   // 0x0096FF7E
	bool VerifyIndexRecordIntegrity_00971617();        // 0x0096FC95
	bool ReadHoleRecord_00971617();                    // 0x0096FCE8
	bool ReadCompressedSetRecord_00971617();           // 0x009718B9
	bool WriteEmptyHeaderRecord_00971617();            // 0x0096E99A
	uint32_t FindHeaderRecord_00971617();              // 0x009725FB
	bool ReadIndexRecord_00971617();                   // 0x00972761 (inferred)
	bool ReadHeaderRecord_00971617();                  // 0x00972999
	bool VerifyHoleRecordIntegrity_00971617();
	// enters a record in the table of open records, which holds a reference to it
	inline void AddOpenRecord_00971617(const cGZPersistResourceKey &key, tRecShell_00971617 *record)
	{
		tOpenRecordMap_00971617::value_type entry(key, record);
		record->AddRef();
		openRecords.insert(entry);
	}
protected:
	bool isInitialized;                   // +0x14
	uint32_t segmentID;                   // +0x18
	uint32_t openFlags;                   // +0x1C (1 readable, 2 writable)
	uint32_t unknown20;                   // +0x20
	tRecordIndex_00971617 *recordIndex;            // +0x24
	bool recordsChanged;                  // +0x28
	cRZString path;                       // +0x2C
	cRZFile file;                         // +0x40
	uint32_t fileStartingOffset;          // +0xC0
	uint32_t readBufferSize;              // +0xC4
	uint32_t writeBufferSize;             // +0xC8
	uint32_t nextUserVersionMajor;        // +0xCC
	uint32_t nextUserVersionMinor;        // +0xD0
	uint32_t unknownD4;                   // +0xD4
	tOpenRecordMap_00971617 openRecords;          // +0xD8
	tDBPFHeader_00971617 header;                   // +0xE4
	int32_t holeUseFlags;                 // +0x144
	float holeCompactionMinimumRatio;     // +0x148
	tHoleSetD_00971617 holes;                      // +0x14C
	bool holesChanged;                    // +0x158
	uint8_t unknown159;                   // +0x159
	bool countingEnabled;                 // +0x15A
	uint8_t unknown15B;                   // +0x15B
	tU32Set_00971617 usedTypes;                    // +0x15C
	tU32Set_00971617 usedGroups;                   // +0x170
	bool compressedRecordsChanged;        // +0x184
	bool compressAllRecords;              // +0x185
	uint8_t unknown186[2];                // +0x186
	tU32Set_00971617 compressedTypes;              // +0x188
	tU32Set_00971617 compressedGroups;             // +0x19C
	tCompressedValueTable_00971617 compressedRecords;   // +0x1B0
	void *buffer1C4;                      // +0x1C4
};

#pragma code_seg(".text$00971617")
bool cGZDBSegmentPackedFile::WriteOpenRecord(cGZDBRecordBase_00971617 *record, const cGZPersistResourceKey &key)
{
	bool result = false;
	if ((openFlags & 3) && (openFlags & 2))
	{
		KeyTGI_00971617 recordKey_00971617(key);
		tRecordIndex_00971617::iterator info = recordIndex->find(recordKey_00971617);
		if (info != recordIndex->end())
		{
			tRecordSpan_00971617 oldSpan = info->second;
			AdjustUsedCounts_00971617(key.type, key.group, false);
			SetRecordCompressed(key, false, 0);
			recordIndex->erase(info);
			FreeSpace(oldSpan.position, oldSpan.size);
			recordsChanged = true;
		}
		uint32_t size = record->GetSize();
		if (size != 0)
		{
			if (ShouldRecordBeCompressed_00971617(key, size))
			{
				uint8_t *data = new uint8_t[size + 2];
				data[size + 1] = 0;
				data[size] = 0;
				uint32_t compressedSize = 0;
				uint8_t *compressedData = NULL;
				if (record->SeekAbsolute(0) && record->GetFieldVoid(data, size) && ShouldRecordBeCompressed_00971617(data, size, compressedData, compressedSize))
				{
					uint32_t offset = 0;
					if (AllocateSpace(offset, compressedSize))
					{
						if (WriteFileSpan_00971617(compressedData, offset, compressedSize))
						{
							tRecordIndex_00971617::value_type entry(recordKey_00971617, tRecordSpan_00971617(offset, compressedSize));
							AdjustUsedCounts_00971617(key.type, key.group, true);
							SetRecordCompressed(key, true, size);
							recordIndex->insert(entry);
							recordsChanged = true;
							result = true;
						}
						else
							FreeSpace(offset, compressedSize);
					}
					delete[] compressedData;
				}
				delete[] data;
			}
			if (!result)
			{
				uint32_t offset = 0;
				if (AllocateSpace(offset, size))
				{
					if (record->type == 3 && (result = static_cast<cGZDBWriteRecordPackedFile_00971617 *>(record)->WriteRecordToParent(offset, size)))
					{
						tRecordIndex_00971617::value_type entry(recordKey_00971617, tRecordSpan_00971617(offset, size));
						recordIndex->insert(entry);
						AdjustUsedCounts_00971617(key.type, key.group, true);
						recordsChanged = true;
					}
					else
						FreeSpace(offset, size);
				}
			}
		}
		else
		{
			tRecordIndex_00971617::value_type entry(recordKey_00971617, tRecordSpan_00971617(0, 0));
			recordIndex->insert(entry);
			AdjustUsedCounts_00971617(key.type, key.group, true);
			result = true;
			recordsChanged = true;
		}
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
