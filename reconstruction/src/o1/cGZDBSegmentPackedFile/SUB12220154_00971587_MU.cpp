// flags: o1
// cGZDBSegmentPackedFile: a database segment stored in one packed file (a
// cRZFile member), guarded by a critical section. Method set follows Scion;
// the class is declared here only as far as these methods need, with the
// original's layout.
#include <vector>
#include <deque>
#include <hash_map>
#include <set>
#include <utility>
#include "cGZPersistResourceKey.h"
#include "cRZCriticalSection.h"
#include "cRZFile.h"
#include "cIGZDBSegmentPackedFile.h"
#include "cIGZPersistDBRecord.h"
#include "cIGZPersistDBSegment.h"
#include "cIGZPersistDBSerialRecord.h"
#include "cIGZPersistResourceKeyList.h"

typedef void *HANDLE;

class cIGZPersistResourceKeyFilter;

class cGZPersistDBSegment_00971587 : public cIGZPersistDBSegment
{
public:
	cGZPersistDBSegment_00971587();
	virtual ~cGZPersistDBSegment_00971587();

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

	virtual void FinalRelease_00971587();

	virtual bool DoTestForRecord_00971587(cGZPersistResourceKey const &key) = 0;
	virtual int32_t DoGetRecordSize_00971587(cGZPersistResourceKey const &key) = 0;
	virtual bool DoOpenRecord_00971587(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags) = 0;
	virtual bool DoCreateNewRecord_00971587(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr) = 0;
	virtual bool DoCloseRecord_00971587(cIGZPersistDBRecord *record) = 0;
	virtual bool DoAbortRecord_00971587(cIGZPersistDBRecord *record) = 0;
	virtual bool DoDeleteRecord_00971587(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t DoReadRecord_00971587(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool DoWriteRecord_00971587(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;

protected:
	uint32_t refCount;                    // +0x04
	cRZCriticalSection criticalSection;   // +0x08
};

// (the containers are stood in for where only out-of-line members of their
// STLport instantiations are called)
struct KeyTGI_00971587
{
	KeyTGI_00971587() {}
	KeyTGI_00971587(const cGZPersistResourceKey &key) : type(key.type), group(key.group), instance(key.instance) {}
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

struct tInsertResult_00971587
{
	tInsertResult_00971587();
	void *node;
	bool inserted;
};

struct tRecordDataInfo_00971587
{
	uint32_t unknown[4];
	uint32_t position;   // +0x10
	uint32_t size;       // +0x14
};

// the record's entry in the table of open records (cGZDBSerialRecord based)
class tOpenRec_00971587 : public cIGZPersistDBSerialRecord, public cIGZPersistDBRecord
{
public:
	uint8_t unknown08[0x38];
	uint32_t mode;       // +0x40
	uint32_t unknown44;  // +0x44
	uint32_t unknown48;
	uint32_t unknown4C;  // +0x4C
};

struct tPairResult_00971587
{
	tPairResult_00971587();
	void *node;
	void *table;
	bool inserted;
};

struct tRecordPair_00971587
{
	tRecordPair_00971587() {}
	tRecordPair_00971587(const tRecordPair_00971587 &o) : key(o.key), position(o.position), size(o.size) {}
	tRecordPair_00971587(const KeyTGI_00971587 &k, uint32_t s, uint32_t p) : key(k), position(p), size(s) {}
	KeyTGI_00971587 key;
	uint32_t position;
	uint32_t size;
};

struct tHashIterator_00971587
{
	tHashIterator_00971587() {}
	tHashIterator_00971587(void *node, void *table) : node(node), table(table) {}
	tHashIterator_00971587(const tHashIterator_00971587 &o) : node(o.node), table(o.table) {}
	void *node;
	void *table;
};

inline bool operator!=(const tHashIterator_00971587 &a, const tHashIterator_00971587 &b)
{
	return a.node != b.node;
}

class tRecordIndex_00971587
{
public:
	tRecordIndex_00971587();                                         // 0x00969AD5
	~tRecordIndex_00971587();                                        // 0x0099784E
	tRecordDataInfo_00971587 *FindNode_00971587(const KeyTGI_00971587 &key);           // 0x0096EEA9
	tHashIterator_00971587 find(const KeyTGI_00971587 &key) { return tHashIterator_00971587(FindNode_00971587(key), this); }
	tHashIterator_00971587 end() { return tHashIterator_00971587(NULL, this); }
	tPairResult_00971587 Insert(const tRecordPair_00971587 &value);           // 0x0097005C
	void Erase(tHashIterator_00971587 it);                           // 0x0097C221
	uint32_t storage[5];
};

struct tMapIterator_00971587
{
	void *node;
};

inline bool operator!=(const tMapIterator_00971587 &a, const tMapIterator_00971587 &b)
{
	return a.node != b.node;
}

inline bool operator==(const tMapIterator_00971587 &a, const tMapIterator_00971587 &b)
{
	return a.node == b.node;
}

class tOpenRecordMapD_00971587
{
public:
	tInsertResult_00971587 Insert(const struct tOpenPair_00971587 &value); // 0x0096F5CD
	tOpenRecordMapD_00971587();                                       // 0x0096F57B
	~tOpenRecordMapD_00971587();                                      // 0x0096F0FF
	void *FindNode_00971587(const cGZPersistResourceKey &key);       // 0x0097989F (_M_find)
	void Erase(tMapIterator_00971587 it);                            // 0x00927CF8
	tMapIterator_00971587 find(const cGZPersistResourceKey &key) { tMapIterator_00971587 it; it.node = FindNode_00971587(key); return it; }
	tMapIterator_00971587 end() { tMapIterator_00971587 it; it.node = header; return it; }
	void *header;
	uint32_t unknown[2];
};

// (buckets by instance)
struct ResourceKeyHash_00971587
{
	size_t operator()(cGZPersistResourceKey const key) const { return key.instance; }
};
typedef std::hash_map<cGZPersistResourceKey, uint32_t, ResourceKeyHash_00971587> tCompressedValueTable_00971587;

struct tU32Pair_00971587
{
	uint32_t key;
	uint32_t count;
};

struct tU32Set_00971587
{
	void *FindNode_00971587(const uint32_t &key);                    // 0x0058EFE0
	tPairResult_00971587 Insert(const tU32Pair_00971587 &value);              // 0x005E06D0
	void Erase(tHashIterator_00971587 it);                           // 0x0092DC3A
	tU32Set_00971587();                                              // 0x0060EE30
	~tU32Set_00971587();                                             // 0x0058F3A0
	void Clear();                                           // 0x008EBA60
	uint32_t storage[5];
};

struct tHoleSetD_00971587
{
	tHoleSetD_00971587();                                            // 0x0092E6C9
	~tHoleSetD_00971587();                                           // 0x0096F116
	void Clear();                                           // 0x0096ED93
	uint32_t storage[3];
};

struct tDBPFHeader_00971587
{
	tDBPFHeader_00971587();   // 0x0096D8BC
	uint32_t signature, majorVersion, minorVersion, currentUserVersionMajor, currentUserVersionMinor;
	uint32_t reserved0, timestampCreated, timestampModified, indexMajorVersion;
	uint32_t indexEntryCount, indexRecordOffset, indexTableSize;
	uint32_t holeEntryCount, holeRecordOffset, holeRecordSize;
	uint32_t indexMinorVersion, indexTableOffset;
	char reserved1[28];
};

class cGZDBSegmentPackedFile : public cIGZDBSegmentPackedFile, public cGZPersistDBSegment_00971587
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
	virtual void SetRecordCompressed(const cGZPersistResourceKey &key, bool flag, uint32_t size);
	virtual uint32_t GetCompressedRecordLength(const cGZPersistResourceKey &key);
	virtual bool AllocateSpace(uint32_t &unknown1, uint32_t unknown2);
	virtual bool FreeSpace(uint32_t unknown1, uint32_t unknown2);
	virtual bool ReallocateSpace(const cGZPersistResourceKey &key, uint32_t &unknown2, uint32_t unknown3);
	virtual bool GetFreeSpaceMetrics(uint32_t &unknown1, uint32_t &unknown2);

	// the cGZPersistDBSegment_00971587 base's methods that are overridden
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen);
	virtual bool Open(bool readable, bool writable);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual bool Flush();
	virtual uint32_t GetSegmentID_00971587() const;
	virtual bool SetSegmentID_00971587(uint32_t const &id);
	virtual uint32_t GetRecordCount_00971587(cIGZPersistResourceKeyFilter *filter);
	virtual uint32_t GetResourceKeyList_00971587(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);
	virtual void FinalRelease_00971587();
	virtual bool DoTestForRecord_00971587(cGZPersistResourceKey const &key);
	virtual int32_t DoGetRecordSize_00971587(cGZPersistResourceKey const &key);
	virtual bool DoOpenRecord_00971587(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags);
	virtual bool DoCreateNewRecord_00971587(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoCloseRecord_00971587(cIGZPersistDBRecord *record);
	virtual bool DoAbortRecord_00971587(cIGZPersistDBRecord *record);
	virtual bool DoDeleteRecord_00971587(cGZPersistResourceKey const &key);
	virtual uint32_t DoReadRecord_00971587(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool DoWriteRecord_00971587(cGZPersistResourceKey const &key, void *data, uint32_t length);

	// the packed file's own additions
	virtual bool DoOpenRecordForWrite_00971587(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoReadRecord_00971587(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool DoWriteRecord_00971587(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool GetModificationTime_00971587(uint32_t &creationTime, uint32_t &modificationTime);
	virtual bool SeekAbsolute_00971587(int32_t position);
	virtual bool ReadFileSpan_00971587(void *data, uint32_t offset, uint32_t length);
	virtual bool ReadFileSpanWithCount_00971587(void *data, uint32_t offset, uint32_t &length);
	virtual bool WriteFileSpan_00971587(const void *data, uint32_t offset, uint32_t length);

public:
	bool WriteHeaderRecord_00971587();                 // 0x0096E37B
	bool FlushStep1_00971587();                        // 0x0096FE20 (inferred)
	bool FlushStep2_00971587();                        // 0x0096EF02
	bool FlushStep3_00971587();                        // 0x0096FB0F
	bool FlushStep4_00971587();                        // 0x0096EF83
	bool CloseOpenRecords_00971587();                  // 0x0096FA6B
	uint32_t CopyDatabaseRecordsFrom_00971587(cIGZPersistDBSegment *segment, cIGZPersistResourceKeyFilter *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);
	bool CopyDatabaseRecord_00971587(cIGZPersistDBSegment *segment, const cGZPersistResourceKey &key, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);   // 0x009708BE
	void AdjustUsedCounts_00971587(uint32_t type, uint32_t group, bool add);   // 0x0097139C
	uint32_t GetCompressedValue_00971587(const cGZPersistResourceKey &key);    // 0x00970030
	void WriteOpenRecord_00971587(tOpenRec_00971587 *rec, const cGZPersistResourceKey &key);   // 0x00971617
	void ReleaseOpenRecord_00971587(cIGZPersistDBRecord *rec);                        // 0x0096E363
	bool VerifyHeaderRecordIntegrity_00971587();
	bool DecompressRecord_00971587(uint32_t offset, uint32_t size, uint8_t *&data, uint32_t &decompressedSize);   // 0x0096E6F4
	bool VerifyIndexRecordIntegrity_00971587();        // 0x0096FC95
	bool ReadHoleRecord_00971587();                    // 0x0096FCE8
	bool ReadCompressedSetRecord_00971587();           // 0x009718B9
	bool WriteEmptyHeaderRecord_00971587();            // 0x0096E99A
	uint32_t FindHeaderRecord_00971587();              // 0x009725FB
	bool ReadIndexRecord_00971587();                   // 0x00972761 (inferred)
	bool ReadHeaderRecord_00971587();                  // 0x00972999
	bool VerifyHoleRecordIntegrity_00971587();
protected:
	bool isInitialized;                   // +0x14
	uint32_t segmentID;                   // +0x18
	uint32_t openFlags;                   // +0x1C (1 readable, 2 writable)
	uint32_t unknown20;                   // +0x20
	tRecordIndex_00971587 *recordIndex;            // +0x24
	bool recordsChanged;                  // +0x28
	cRZString path;                       // +0x2C
	cRZFile file;                         // +0x40
	uint32_t fileStartingOffset;          // +0xC0
	uint32_t readBufferSize;              // +0xC4
	uint32_t writeBufferSize;             // +0xC8
	uint32_t nextUserVersionMajor;        // +0xCC
	uint32_t nextUserVersionMinor;        // +0xD0
	uint32_t unknownD4;                   // +0xD4
	tOpenRecordMapD_00971587 openRecords;           // +0xD8
	tDBPFHeader_00971587 header;                   // +0xE4
	int32_t holeUseFlags;                 // +0x144
	float holeCompactionMinimumRatio;     // +0x148
	tHoleSetD_00971587 holes;                      // +0x14C
	bool holesChanged;                    // +0x158
	uint8_t unknown159;                   // +0x159
	bool countingEnabled;                 // +0x15A
	uint8_t unknown15B;                   // +0x15B
	tU32Set_00971587 usedTypes;                    // +0x15C
	tU32Set_00971587 usedGroups;                   // +0x170
	bool compressedRecordsChanged;        // +0x184
	bool compressAllRecords;              // +0x185
	uint8_t unknown186[2];                // +0x186
	tU32Set_00971587 compressedTypes;              // +0x188
	tU32Set_00971587 compressedGroups;             // +0x19C
	tCompressedValueTable_00971587 compressedRecords;   // +0x1B0
	void *buffer1C4;                      // +0x1C4
};
#pragma code_seg(".text$00971587")
void cGZDBSegmentPackedFile::SetRecordCompressed(const cGZPersistResourceKey &key, bool compressed, uint32_t size)
{
	cRZCriticalSectionHolder lock(criticalSection);
	tCompressedValueTable_00971587::iterator it = compressedRecords.find(key);
	bool found = it != compressedRecords.end();
	if (compressed)
	{
		if (found)
			it->second = size;
		else
		{
			compressedRecords.insert(tCompressedValueTable_00971587::value_type(key, size));
			compressedRecordsChanged = true;
		}
	}
	else if (found)
	{
		compressedRecords.erase(key);
		compressedRecordsChanged = true;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
