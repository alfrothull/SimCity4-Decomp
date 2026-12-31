// flags: o1
// NM 00971CC7 cGZDBSegmentPackedFile::DoWriteRecordFile_0096F3ED: orig 795 B, ours 792 B, 24 diff lines; register/slot order
// NM 00972233 cGZDBSegmentPackedFile::CompactDatabase_0096F3ED: orig 783 B, ours 783 B, 4 diff lines; push order of CopyDatabaseRecords_0096F3ED args
// NM 0096F3ED cGZDBSegmentPackedFile::DoAbortRecord: orig 167 B, ours 152 B, 26 diff lines
// NM 0096FA6B cGZDBSegmentPackedFile::CloseOpenRecords_0096F3ED: orig 164 B, ours 162 B, 21 diff lines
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
#include "cRZCriticalSection.h"
#include "cRZFile.h"
#include "cIGZDBSegmentPackedFile.h"
#include "cIGZPersistDBSegment.h"
#include "cIGZPersistDBSerialRecord.h"
#include "cIGZPersistResourceKeyList.h"

typedef void *HANDLE;
struct cGZPersistResourceKey;

class cIGZPersistDBRecord_0096F3ED : public cIGZUnknown
{
public:
	virtual void GetKey(cGZPersistResourceKey &key) = 0;
	virtual uint32_t GetAccessFlags_0096F3ED() = 0;
	virtual bool Close() = 0;
};

struct cGZPersistResourceKey
{
	bool IsEqual(const cGZPersistResourceKey &other) const;   // 0x00431180
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

class cIGZPersistResourceKeyFilter;

class cGZPersistDBSegment_0096F3ED : public cIGZPersistDBSegment
{
public:
	cGZPersistDBSegment_0096F3ED();
	virtual ~cGZPersistDBSegment_0096F3ED();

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

	virtual void FinalRelease_0096F3ED();

	virtual bool DoTestForRecord_0096F3ED(cGZPersistResourceKey const &key) = 0;
	virtual int32_t DoGetRecordSize_0096F3ED(cGZPersistResourceKey const &key) = 0;
	virtual bool DoOpenRecord_0096F3ED(cGZPersistResourceKey const &key, cIGZPersistDBRecord_0096F3ED **outPtr, uint32_t flags) = 0;
	virtual bool DoCreateNewRecord_0096F3ED(cGZPersistResourceKey const &key, cIGZPersistDBRecord_0096F3ED **outPtr) = 0;
	virtual bool DoCloseRecord_0096F3ED(cIGZPersistDBRecord_0096F3ED *record) = 0;
	virtual bool DoAbortRecord(cIGZPersistDBRecord_0096F3ED *record) = 0;
	virtual bool DoDeleteRecord_0096F3ED(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t DoReadRecord_0096F3ED(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool DoWriteRecord_0096F3ED(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;

protected:
	uint32_t refCount;                    // +0x04
	cRZCriticalSection criticalSection;   // +0x08
};

// (the containers are stood in for where only out-of-line members of their
// STLport instantiations are called)
struct KeyTGI_0096F3ED
{
	KeyTGI_0096F3ED() {}
	KeyTGI_0096F3ED(const cGZPersistResourceKey &key) : type(key.type), group(key.group), instance(key.instance) {}
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

struct tMapInsRes_0096F3ED
{
	tMapInsRes_0096F3ED();
	void *node;
};

struct tInsertResult_0096F3ED
{
	tInsertResult_0096F3ED();
	void *node;
	bool inserted;
};

struct tSpan_0096F3ED
{
	uint32_t position;
	uint32_t size;
};

struct tRecordDataInfo_0096F3ED
{
	uint32_t unknown[4];
	uint32_t position;   // +0x10
	uint32_t size;       // +0x14
};

// the record's entry in the table of open records (cGZDBSerialRecord based)
class tOpenRec_0096F3ED : public cIGZPersistDBSerialRecord, public cIGZPersistDBRecord_0096F3ED
{
public:
	uint8_t unknown08[0x38];
	uint32_t mode;       // +0x40
	uint32_t unknown44;  // +0x44
	uint32_t unknown48;
	uint32_t unknown4C;  // +0x4C
};

struct tOpenPair_0096F3ED
{
	cGZPersistResourceKey first;
	tOpenRec_0096F3ED *second;
};

struct tOpenPairIns_0096F3ED
{
	tOpenPairIns_0096F3ED() {}
	tOpenPairIns_0096F3ED(const cGZPersistResourceKey &k, tOpenRec_0096F3ED *r) : first(k), second(r) {}
	void Set(const cGZPersistResourceKey &k, tOpenRec_0096F3ED *r) { first.type = k.type; first.group = k.group; first.instance = k.instance; second = r; }
	KeyTGI_0096F3ED first;
	tOpenRec_0096F3ED *second;
};

struct tPairResult_0096F3ED
{
	tPairResult_0096F3ED();
	void *node;
	void *table;
	bool inserted;
};

struct tRecordPair_0096F3ED
{
	tRecordPair_0096F3ED() {}
	tRecordPair_0096F3ED(const tRecordPair_0096F3ED &o) : key(o.key), position(o.position), size(o.size) {}
	tRecordPair_0096F3ED(const KeyTGI_0096F3ED &k, uint32_t s, uint32_t p) : key(k), position(p), size(s) {}
	KeyTGI_0096F3ED key;
	uint32_t position;
	uint32_t size;
};

struct tHashIterator_0096F3ED
{
	tHashIterator_0096F3ED &operator++();   // 0x0096F5B7
	tHashIterator_0096F3ED() {}
	tHashIterator_0096F3ED(void *node, void *table) : node(node), table(table) {}
	tHashIterator_0096F3ED(const tHashIterator_0096F3ED &o) : node(o.node), table(o.table) {}
	void *node;
	void *table;
};

inline bool operator!=(const tHashIterator_0096F3ED &a, const tHashIterator_0096F3ED &b)
{
	return a.node != b.node;
}

class tRecordIndex_0096F3ED
{
public:
	tRecordIndex_0096F3ED();                                         // 0x00969AD5
	~tRecordIndex_0096F3ED();                                        // 0x0099784E
	tRecordDataInfo_0096F3ED *FindNode_0096F3ED(const KeyTGI_0096F3ED &key);           // 0x0096EEA9
	tHashIterator_0096F3ED begin();                                  // 0x0097C081
	tHashIterator_0096F3ED find(const KeyTGI_0096F3ED &key) { return tHashIterator_0096F3ED(FindNode_0096F3ED(key), this); }
	tHashIterator_0096F3ED end() { return tHashIterator_0096F3ED(NULL, this); }
	tPairResult_0096F3ED Insert(const tRecordPair_0096F3ED &value);           // 0x0097005C
	void Erase(tHashIterator_0096F3ED it);                           // 0x0097C221
	uint32_t storage[5];
};

struct tMapIterator_0096F3ED
{
	tMapIterator_0096F3ED() {}
	tMapIterator_0096F3ED(const tMapIterator_0096F3ED &o) : node(o.node) {}
	void *node;
};

inline bool operator!=(const tMapIterator_0096F3ED &a, const tMapIterator_0096F3ED &b)
{
	return a.node != b.node;
}

inline bool operator==(const tMapIterator_0096F3ED &a, const tMapIterator_0096F3ED &b)
{
	return a.node == b.node;
}

class tOpenRecordMapD_0096F3ED
{
public:
	tMapInsRes_0096F3ED Insert(const struct tOpenPairIns_0096F3ED &value); // 0x0096F5CD
	tOpenRecordMapD_0096F3ED();                                       // 0x0096F57B
	~tOpenRecordMapD_0096F3ED();                                      // 0x0096F0FF
	void *FindNode_0096F3ED(const cGZPersistResourceKey &key);       // 0x0097989F (_M_find)
	void Erase(tMapIterator_0096F3ED it);                            // 0x00927CF8
	tMapIterator_0096F3ED find(const cGZPersistResourceKey &key) { tMapIterator_0096F3ED it; it.node = FindNode_0096F3ED(key); return it; }
	tMapIterator_0096F3ED end() { tMapIterator_0096F3ED it; it.node = header; return it; }
	void *header;
	uint32_t unknown[2];
};

struct tCompressedPair_0096F3ED
{
	tCompressedPair_0096F3ED(const cGZPersistResourceKey &k, uint32_t s) : key(k), size(s) {}
	KeyTGI_0096F3ED key;
	uint32_t size;
};

struct tCompressedValueTable_0096F3ED
{
	tPairResult_0096F3ED Insert(const tCompressedPair_0096F3ED &value);       // 0x0097C51A
	void EraseKey_0096F3ED(const cGZPersistResourceKey &key);        // 0x0097E4B6
	tCompressedValueTable_0096F3ED();                                // 0x00969AD5
	~tCompressedValueTable_0096F3ED();                               // 0x0099784E
	void Clear();                                           // 0x0097C1A2
	tHashIterator_0096F3ED begin();                                  // 0x0097C081
	tHashIterator_0096F3ED find(const cGZPersistResourceKey &key);   // 0x0096F290
	tHashIterator_0096F3ED end() { return tHashIterator_0096F3ED(NULL, this); }
	uint32_t storage[5];
};

struct tU32Pair_0096F3ED
{
	uint32_t key;
	uint32_t count;
};

struct tU32Set_0096F3ED
{
	void *FindNode_0096F3ED(const uint32_t &key);                    // 0x0058EFE0
	tHashIterator_0096F3ED find(const uint32_t &key);                // 0x006F1530
	tPairResult_0096F3ED Insert(const tU32Pair_0096F3ED &value);              // 0x005E06D0
	void Erase(tHashIterator_0096F3ED it);                           // 0x0092DC3A
	tU32Set_0096F3ED();                                              // 0x0060EE30
	~tU32Set_0096F3ED();                                             // 0x0058F3A0
	void Clear();                                           // 0x008EBA60
	uint32_t storage[5];
};

struct tHoleSetD_0096F3ED
{
	tInsertResult_0096F3ED Insert(const tSpan_0096F3ED &value);               // 0x0096F594
	tHoleSetD_0096F3ED();                                            // 0x0092E6C9
	~tHoleSetD_0096F3ED();                                           // 0x0096F116
	void Clear();                                           // 0x0096ED93
	uint32_t storage[3];
};

struct tDBPFHeader_0096F3ED
{
	tDBPFHeader_0096F3ED();   // 0x0096D8BC
	uint32_t signature, majorVersion, minorVersion, currentUserVersionMajor, currentUserVersionMinor;
	uint32_t reserved0, timestampCreated, timestampModified, indexMajorVersion;
	uint32_t indexEntryCount, indexRecordOffset, indexTableSize;
	uint32_t holeEntryCount, holeRecordOffset, holeRecordSize;
	uint32_t indexMinorVersion, indexTableOffset;
	char reserved1[28];
};

class cGZDBSegmentPackedFile : public cIGZDBSegmentPackedFile, public cGZPersistDBSegment_0096F3ED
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

	// the cGZPersistDBSegment_0096F3ED base's methods that are overridden
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen);
	virtual bool Open(bool readable, bool writable);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual bool Flush();
	virtual uint32_t GetSegmentID_0096F3ED() const;
	virtual bool SetSegmentID_0096F3ED(uint32_t const &id);
	virtual uint32_t GetRecordCount_0096F3ED(cIGZPersistResourceKeyFilter *filter);
	virtual uint32_t GetResourceKeyList_0096F3ED(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);
	virtual void FinalRelease_0096F3ED();
	virtual bool DoTestForRecord_0096F3ED(cGZPersistResourceKey const &key);
	virtual int32_t DoGetRecordSize_0096F3ED(cGZPersistResourceKey const &key);
	virtual bool DoOpenRecord_0096F3ED(cGZPersistResourceKey const &key, cIGZPersistDBRecord_0096F3ED **outPtr, uint32_t flags);
	virtual bool DoCreateNewRecord_0096F3ED(cGZPersistResourceKey const &key, cIGZPersistDBRecord_0096F3ED **outPtr);
	virtual bool DoCloseRecord_0096F3ED(cIGZPersistDBRecord_0096F3ED *record);
	virtual bool DoAbortRecord(cIGZPersistDBRecord_0096F3ED *record);
	virtual bool DoDeleteRecord_0096F3ED(cGZPersistResourceKey const &key);
	virtual uint32_t DoReadRecord_0096F3ED(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool DoWriteRecord_0096F3ED(cGZPersistResourceKey const &key, void *data, uint32_t length);

	// the packed file's own additions
	virtual bool DoOpenRecordForWrite_0096F3ED(cGZPersistResourceKey const &key, cIGZPersistDBRecord_0096F3ED **outPtr);
	virtual bool DoReadRecordFile_0096F3ED(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool DoWriteRecordFile_0096F3ED(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool GetModificationTime_0096F3ED(uint32_t &creationTime, uint32_t &modificationTime);
	virtual bool SeekAbsolute_0096F3ED(int32_t position);
	virtual bool ReadFileSpan_0096F3ED(void *data, uint32_t offset, uint32_t length);
	virtual bool ReadFileSpanWithCount_0096F3ED(void *data, uint32_t offset, uint32_t &length);
	virtual bool WriteFileSpan_0096F3ED(const void *data, uint32_t offset, uint32_t length);

public:
	bool WriteHeaderRecord_0096F3ED();                 // 0x0096E37B
	bool WriteIndexRecord_0096F3ED();                  // 0x0096FB0F
	bool WriteHoleRecord_0096F3ED();                   // 0x0096EF83
	bool WriteCompressedSetRecord_0096F3ED();          // 0x0096FE20
	bool ShouldCompactDatabase_0096F3ED();             // 0x0096EF02
	bool CloseOpenRecords_0096F3ED();                  // 0x0096FA6B
	uint32_t CopyDatabaseRecordsFrom_0096F3ED(cIGZPersistDBSegment *segment, cIGZPersistResourceKeyFilter *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);
	bool CopyDatabaseRecord_0096F3ED(cIGZPersistDBSegment *segment, const cGZPersistResourceKey &key, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);   // 0x009708BE
	void AdjustUsedCounts_0096F3ED(uint32_t type, uint32_t group, bool add);   // 0x0097139C
	uint32_t GetCompressedValue_0096F3ED(const cGZPersistResourceKey &key);    // 0x00970030
	void WriteOpenRecord_0096F3ED(tOpenRec_0096F3ED *rec, const cGZPersistResourceKey &key);   // 0x00971617
	void ReleaseOpenRecord_0096F3ED(cIGZPersistDBRecord_0096F3ED *rec);                        // 0x0096E363
	bool VerifyHeaderRecordIntegrity_0096F3ED();
	bool DecompressRecord_0096F3ED(const cGZPersistResourceKey &key, uint8_t *&data, uint32_t &decompressedSize);   // 0x0096FF7E
	bool DecompressRecord_0096F3ED(uint32_t offset, uint32_t size, uint8_t *&data, uint32_t &decompressedSize);   // 0x0096E6F4
	bool VerifyIndexRecordIntegrity_0096F3ED();        // 0x0096FC95
	bool ReadHoleRecord_0096F3ED();                    // 0x0096FCE8
	bool ReadCompressedSetRecord_0096F3ED();           // 0x009718B9
	void WriteEmptyHeaderRecord_0096F3ED();            // 0x0096E99A
	uint32_t FindHeaderRecord_0096F3ED();              // 0x009725FB
	bool ReadIndexRecord_0096F3ED();                   // 0x00972761 (inferred)
	bool ReadHeaderRecord_0096F3ED();                  // 0x00972999
	bool VerifyHoleRecordIntegrity_0096F3ED();
	bool ShouldRecordBeCompressed_0096F3ED(const cGZPersistResourceKey &key, uint32_t size);   // 0x0096FF01
	static bool __stdcall CompressData_0096F3ED(uint8_t *data, uint32_t size, uint8_t *&compressedData, uint32_t &compressedSize);   // 0x0096E4DC
	bool DecompressData_0096F3ED(uint8_t *data, uint32_t size, uint8_t *&decompressedData, uint32_t &decompressedSize);   // 0x0096E617
	bool ShouldRecordBeCompressed_0096F3ED(uint8_t *data, uint32_t size, uint8_t *&compressedData, uint32_t &compressedSize);   // 0x0096EA47
protected:
	bool isInitialized;                   // +0x14
	uint32_t segmentID;                   // +0x18
	uint32_t openFlags;                   // +0x1C (1 readable, 2 writable)
	uint32_t unknown20;                   // +0x20
	tRecordIndex_0096F3ED *recordIndex;            // +0x24
	bool recordsChanged;                  // +0x28
	cRZString path;                       // +0x2C
	cRZFile file;                         // +0x40
	uint32_t fileStartingOffset;          // +0xC0
	uint32_t readBufferSize;              // +0xC4
	uint32_t writeBufferSize;             // +0xC8
	uint32_t nextUserVersionMajor;        // +0xCC
	uint32_t nextUserVersionMinor;        // +0xD0
	uint32_t unknownD4;                   // +0xD4
	tOpenRecordMapD_0096F3ED openRecords;           // +0xD8
	tDBPFHeader_0096F3ED header;                   // +0xE4
	int32_t holeUseFlags;                 // +0x144
	float holeCompactionMinimumRatio;     // +0x148
	tHoleSetD_0096F3ED holes;                      // +0x14C
	bool holesChanged;                    // +0x158
	uint8_t unknown159;                   // +0x159
	bool countingEnabled;                 // +0x15A
	uint8_t unknown15B;                   // +0x15B
	tU32Set_0096F3ED usedTypes;                    // +0x15C
	tU32Set_0096F3ED usedGroups;                   // +0x170
	uint8_t unknown184;                   // +0x184
	bool compressAllRecords;              // +0x185
	uint8_t unknown186[2];                // +0x186
	tU32Set_0096F3ED compressedTypes;              // +0x188
	tU32Set_0096F3ED compressedGroups;             // +0x19C
	tCompressedValueTable_0096F3ED compressedRecords;   // +0x1B0
	void *buffer1C4;                      // +0x1C4
};

void *__cdecl TreeIncD6_0096F3ED(void *node);   // 0x0040D4C0

#pragma code_seg(".text$0096F3ED")
bool cGZDBSegmentPackedFile::DoAbortRecord(cIGZPersistDBRecord_0096F3ED *record)
{
	bool result = false;
	if (openFlags & 3)
	{
		cGZPersistResourceKey key;
		record->GetKey(key);
		tMapIterator_0096F3ED it = openRecords.find(key);
		while (it != openRecords.end())
		{
			tOpenPair_0096F3ED &p = *(tOpenPair_0096F3ED *)((char *)it.node + 0x10);
			if (!p.first.IsEqual(key))
				break;
			tOpenRec_0096F3ED *r = p.second;
			if (static_cast<cIGZPersistDBRecord_0096F3ED *>(r) == record)
			{
				ReleaseOpenRecord_0096F3ED(static_cast<cIGZPersistDBRecord_0096F3ED *>(r));
				((cIGZPersistDBSerialRecord *)r)->Release();
				openRecords.Erase(it);
				result = true;
				break;
			}
			it.node = TreeIncD6_0096F3ED(it.node);
		}
	}
	return result;
}




#pragma code_seg()
// submitted: e8-a; model claude-fable-5-2
