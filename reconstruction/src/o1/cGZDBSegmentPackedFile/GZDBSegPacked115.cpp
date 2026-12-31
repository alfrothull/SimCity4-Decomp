// flags: o1
// cGZDBSegmentPackedFile: a database segment stored in one packed file (a
// cRZFile member), guarded by a critical section. Method set follows Scion;
// the class is declared here only as far as these methods need, with the
// original's layout.
#include <vector>
#include <deque>
#include <set>
#include <utility>
#include "cGZPersistResourceKey.h"
#include "cRZCriticalSection.h"
#include "cRZFile.h"
#include "cIGZPersistDBRecord.h"

typedef void *HANDLE;

class cIGZPersistResourceKeyFilter;
class cIGZPersistResourceKeyList : public cIGZUnknown
{
};

class cIGZPersistDBSegment : public cIGZUnknown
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
	virtual uint32_t GetRecordCount(cIGZPersistResourceKeyFilter *filter) = 0;
	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter) = 0;
	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList &list) = 0;
	virtual bool TestForRecord(cGZPersistResourceKey const &key) = 0;
	virtual int32_t GetRecordSize(cGZPersistResourceKey const &key) = 0;
	virtual bool OpenRecord(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out, uint32_t flags) = 0;
	virtual bool CreateNewRecord(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out) = 0;
	virtual bool CloseRecord(cIGZPersistDBRecord *record) = 0;
	virtual bool CloseRecord(cIGZPersistDBRecord **record) = 0;
	virtual bool AbortRecord(cIGZPersistDBRecord *record) = 0;
	virtual bool AbortRecord(cIGZPersistDBRecord **record) = 0;
	virtual bool DeleteRecord(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t ReadRecord(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool WriteRecord(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen) = 0;
};

class cGZPersistDBSegment : public cIGZPersistDBSegment
{
public:
	cGZPersistDBSegment();
	virtual ~cGZPersistDBSegment();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Lock();
	virtual bool Unlock();

	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);
	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList &list);

	virtual bool TestForRecord(cGZPersistResourceKey const &key);
	virtual int32_t GetRecordSize(cGZPersistResourceKey const &key);
	virtual bool OpenRecord(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out, uint32_t flags);
	virtual bool CreateNewRecord(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out);
	virtual bool CloseRecord(cIGZPersistDBRecord *record);
	virtual bool CloseRecord(cIGZPersistDBRecord **recordPtr);
	virtual bool AbortRecord(cIGZPersistDBRecord *record);
	virtual bool AbortRecord(cIGZPersistDBRecord **recordPtr);
	virtual bool DeleteRecord(cGZPersistResourceKey const &key);
	virtual uint32_t ReadRecord(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool WriteRecord(cGZPersistResourceKey const &key, void *data, uint32_t length);

	virtual void FinalRelease();

	virtual bool DoTestForRecord(cGZPersistResourceKey const &key) = 0;
	virtual int32_t DoGetRecordSize(cGZPersistResourceKey const &key) = 0;
	virtual bool DoOpenRecord(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags) = 0;
	virtual bool DoCreateNewRecord(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr) = 0;
	virtual bool DoCloseRecord(cIGZPersistDBRecord *record) = 0;
	virtual bool DoAbortRecord(cIGZPersistDBRecord *record) = 0;
	virtual bool DoDeleteRecord(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t DoReadRecord(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool DoWriteRecord(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;

protected:
	uint32_t refCount;                    // +0x04
	cRZCriticalSection criticalSection;   // +0x08
};

// (the containers are stood in for where only out-of-line members of their
// STLport instantiations are called)
struct KeyTGI
{
	KeyTGI() {}
	KeyTGI(const cGZPersistResourceKey &key) : type(key.type), group(key.group), instance(key.instance) {}
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

struct tRecordDataInfo
{
	uint32_t unknown[4];
	uint32_t position;   // +0x10
	uint32_t size;       // +0x14
};

struct tPairResult
{
	tPairResult();
	void *node;
	void *table;
	bool inserted;
};

struct tRecordPair
{
	tRecordPair() {}
	KeyTGI key;
	uint32_t position;
	uint32_t size;
};

struct tHashIterator
{
	tHashIterator() {}
	tHashIterator(void *node, void *table) : node(node), table(table) {}
	void *node;
	void *table;
};

inline bool operator!=(const tHashIterator &a, const tHashIterator &b)
{
	return a.node != b.node;
}

class tRecordIndex
{
public:
	~tRecordIndex();                                        // 0x0099784E
	tRecordDataInfo *FindNode(const KeyTGI &key);           // 0x0096EEA9
	tHashIterator find(const KeyTGI &key) { return tHashIterator(FindNode(key), this); }
	tHashIterator end() { return tHashIterator(NULL, this); }
	tPairResult Insert(const tRecordPair &value);           // 0x0097005C
	void Erase(tHashIterator it);                           // 0x0097C221
	uint32_t storage[5];
};

struct tMapIterator
{
	void *node;
};

inline bool operator!=(const tMapIterator &a, const tMapIterator &b)
{
	return a.node != b.node;
}

inline bool operator==(const tMapIterator &a, const tMapIterator &b)
{
	return a.node == b.node;
}

class tOpenRecordMapD
{
public:
	~tOpenRecordMapD();                                      // 0x0096F0FF
	void *FindNode(const cGZPersistResourceKey &key);       // 0x0097989F (_M_find)
	tMapIterator find(const cGZPersistResourceKey &key) { tMapIterator it; it.node = FindNode(key); return it; }
	tMapIterator end() { tMapIterator it; it.node = header; return it; }
	void *header;
	uint32_t unknown[2];
};

struct tCompressedValueTable
{
	~tCompressedValueTable();                               // 0x0099784E
	void Clear();                                           // 0x0097C1A2
	tHashIterator find(const cGZPersistResourceKey &key);   // 0x0096F290
	tHashIterator end() { return tHashIterator(NULL, this); }
	uint32_t storage[5];
};

struct tU32Set
{
	~tU32Set();                                             // 0x0058F3A0
	void Clear();                                           // 0x008EBA60
	uint32_t storage[5];
};

struct tHoleSetD
{
	~tHoleSetD();                                           // 0x0096F116
	void Clear();                                           // 0x0096ED93
	uint32_t storage[3];
};

// the list of keys a segment fills in (a deque at +0x18)
class cGZPersistResourceKeyList : public cIGZPersistResourceKeyList
{
public:
	cGZPersistResourceKeyList();   // 0x00974E7A
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	uint32_t unknown04[4];
	uint32_t refCount;           // +0x14
	std::deque<cGZPersistResourceKey> keys;   // +0x18
};

// the primary interface, slot for slot as the vtable (0x00AD87D0) has it
class cIGZDBSegmentPackedFile : public cIGZUnknown
{
public:
	virtual cIGZPersistDBSegment *AsIGZPersistDBSegment() = 0;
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
	virtual bool GetRecordAsIGZFile(cIGZPersistDBRecord *record, cIGZFile **fileOut) = 0;
	virtual uint32_t GetRecordSizeRaw(const cGZPersistResourceKey &key) = 0;
	virtual uint32_t ReadRecordRaw(const cGZPersistResourceKey &key, void *data, uint32_t &bytesRead) = 0;
	virtual uint32_t WriteRecordRaw(const cGZPersistResourceKey &key, void *data, uint32_t size) = 0;
	virtual uint32_t GetRecordPosition(const cGZPersistResourceKey &key) = 0;
	virtual uint32_t GetUsedTypeCount() = 0;
	virtual uint32_t GetUsedGroupCount() = 0;
	virtual void EnableUsedTypeAndGroupCounting(bool enabled) = 0;
	virtual uint32_t CopyDatabaseRecords(cIGZPersistDBSegment *segment, cIGZPersistResourceKeyFilter *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord) = 0;
	virtual uint32_t CopyDatabaseRecords(cIGZString const &path, cIGZPersistResourceKeyFilter *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord) = 0;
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

struct tDBPFHeader
{
	uint32_t signature, majorVersion, minorVersion, currentUserVersionMajor, currentUserVersionMinor;
	uint32_t reserved0, timestampCreated, timestampModified, indexMajorVersion;
	uint32_t indexEntryCount, indexRecordOffset, indexTableSize;
	uint32_t holeEntryCount, holeRecordOffset, holeRecordSize;
	uint32_t indexMinorVersion, indexTableOffset;
	char reserved1[28];
};

class cGZDBSegmentPackedFile : public cIGZDBSegmentPackedFile, public cGZPersistDBSegment
{
public:
	cGZDBSegmentPackedFile *Construct();   // 0x0097212D (the constructor, called under another name)
	virtual ~cGZDBSegmentPackedFile();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual cIGZPersistDBSegment *AsIGZPersistDBSegment();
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
	virtual bool GetRecordAsIGZFile(cIGZPersistDBRecord *record, cIGZFile **fileOut);
	virtual uint32_t GetRecordSizeRaw(const cGZPersistResourceKey &key);
	virtual uint32_t ReadRecordRaw(const cGZPersistResourceKey &key, void *data, uint32_t &bytesRead);
	virtual uint32_t WriteRecordRaw(const cGZPersistResourceKey &key, void *data, uint32_t size);
	virtual uint32_t GetRecordPosition(const cGZPersistResourceKey &key);
	virtual uint32_t GetUsedTypeCount();
	virtual uint32_t GetUsedGroupCount();
	virtual void EnableUsedTypeAndGroupCounting(bool enabled);
	virtual uint32_t CopyDatabaseRecords(cIGZPersistDBSegment *segment, cIGZPersistResourceKeyFilter *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);
	virtual uint32_t CopyDatabaseRecords(cIGZString const &path, cIGZPersistResourceKeyFilter *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);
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
	virtual uint32_t GetRecordCount(cIGZPersistResourceKeyFilter *filter);
	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);
	virtual void FinalRelease();
	virtual bool DoTestForRecord(cGZPersistResourceKey const &key);
	virtual int32_t DoGetRecordSize(cGZPersistResourceKey const &key);
	virtual bool DoOpenRecord(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags);
	virtual bool DoCreateNewRecord(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoCloseRecord(cIGZPersistDBRecord *record);
	virtual bool DoAbortRecord(cIGZPersistDBRecord *record);
	virtual bool DoDeleteRecord(cGZPersistResourceKey const &key);
	virtual uint32_t DoReadRecord(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool DoWriteRecord(cGZPersistResourceKey const &key, void *data, uint32_t length);

	// the packed file's own additions
	virtual bool DoOpenRecordForWrite(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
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
	uint32_t CopyDatabaseRecordsFrom(cIGZPersistDBSegment *segment, cIGZPersistResourceKeyFilter *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);
	bool CopyDatabaseRecord(cIGZPersistDBSegment *segment, const cGZPersistResourceKey &key, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);   // 0x009708BE
	void AdjustUsedCounts(uint32_t type, uint32_t group, bool add);   // 0x0097139C
	uint32_t GetCompressedValue(const cGZPersistResourceKey &key);    // 0x00970030
	bool VerifyHeaderRecordIntegrity();
	bool VerifyHoleRecordIntegrity();
protected:
	bool isInitialized;                   // +0x14
	uint32_t segmentID;                   // +0x18
	uint32_t openFlags;                   // +0x1C (1 readable, 2 writable)
	uint32_t unknown20;                   // +0x20
	tRecordIndex *recordIndex;            // +0x24
	bool recordsChanged;                  // +0x28
	cRZString path;                       // +0x2C
	cRZFile file;                         // +0x40
	uint32_t fileStartingOffset;          // +0xC0
	uint32_t readBufferSize;              // +0xC4
	uint32_t writeBufferSize;             // +0xC8
	uint32_t nextUserVersionMajor;        // +0xCC
	uint32_t nextUserVersionMinor;        // +0xD0
	uint32_t unknownD4;                   // +0xD4
	tOpenRecordMapD openRecords;           // +0xD8
	tDBPFHeader header;                   // +0xE4
	int32_t holeUseFlags;                 // +0x144
	float holeCompactionMinimumRatio;     // +0x148
	tHoleSetD holes;                      // +0x14C
	bool holesChanged;                    // +0x158
	uint8_t unknown159;                   // +0x159
	bool countingEnabled;                 // +0x15A
	uint8_t unknown15B;                   // +0x15B
	tU32Set usedTypes;                    // +0x15C
	tU32Set usedGroups;                   // +0x170
	uint8_t unknown184;                   // +0x184
	bool compressAllRecords;              // +0x185
	uint8_t unknown186[2];                // +0x186
	tU32Set compressedTypes;              // +0x188
	tU32Set compressedGroups;             // +0x19C
	tCompressedValueTable compressedRecords;   // +0x1B0
	void *buffer1C4;                      // +0x1C4
};

#pragma code_seg(".text$009700E5")
cGZDBSegmentPackedFile::~cGZDBSegmentPackedFile()
{
	Shutdown();
}

#pragma code_seg(".text$009710F2")
bool cGZDBSegmentPackedFile::Close()
{
	bool result;
	uint32_t flags = openFlags;
	if (flags & 3)
	{
		if (flags & 2)
		{
			result = CloseOpenRecords();
			if (result)
				result = Flush();
		}
		else
			result = true;
		tRecordIndex *index = recordIndex;
		if (index)
			delete index;
		recordIndex = 0;
		usedTypes.Clear();
		usedGroups.Clear();
		holes.Clear();
		compressedRecords.Clear();
		file.Close();
		openFlags = 0;
	}
	else
		result = true;
	return result;
}



#pragma code_seg(".text$009708BE")
bool cGZDBSegmentPackedFile::CopyDatabaseRecord(cIGZPersistDBSegment *segment, const cGZPersistResourceKey &key, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord)
{
	cRZCriticalSectionHolder lock(criticalSection);
	bool succeeded = false;
	if (copyFromSegmentToSelf)
	{
		if (segment->TestForRecord(key))
		{
		cIGZDBSegmentPackedFile *packedFile = 0;
		bool retry = true;
		if (segment->QueryInterface(0x286D4A6A, (void **)&packedFile))
		{
			if (packedFile->GetRecordCompressed(key))
			{
				uint32_t rawSize = packedFile->GetRecordSizeRaw(key);
				uint32_t decompressedSize = segment->GetRecordSize(key);
				if (rawSize != (uint32_t)-1)
				{
					uint8_t *rawBuffer = new uint8_t[rawSize];
					if (packedFile->ReadRecordRaw(key, rawBuffer, rawSize) != (uint32_t)-1 && WriteRecordRaw(key, rawBuffer, rawSize))
					{
						SetRecordCompressed(key, true, decompressedSize);
						if (!skipDeletingSourceRecord)
							segment->DeleteRecord(key);
						succeeded = true;
						retry = false;
					}
					delete[] rawBuffer;
				}
			}
			packedFile->Release();
			packedFile = 0;
		}
		if (retry)
		{
			uint32_t size = segment->GetRecordSize(key);
			if (size != (uint32_t)-1)
			{
				uint8_t *buffer = new uint8_t[size];
				if (segment->ReadRecord(key, buffer, size) && WriteRecord(key, buffer, size))
				{
					if (!skipDeletingSourceRecord)
						segment->DeleteRecord(key);
					succeeded = true;
				}
				delete[] buffer;
			}
		}
		}
	}
	else
	{
		if (TestForRecord(key))
		{
		cIGZDBSegmentPackedFile *packedFile = 0;
		bool retry = true;
		if (segment->QueryInterface(0x286D4A6A, (void **)&packedFile))
		{
			if (GetRecordCompressed(key))
			{
				uint32_t rawSize = GetRecordSizeRaw(key);
				uint32_t decompressedSize = GetCompressedValue(key);
				if (rawSize != (uint32_t)-1)
				{
					uint8_t *rawBuffer = new uint8_t[rawSize];
					if (ReadRecordRaw(key, rawBuffer, rawSize) != (uint32_t)-1 && packedFile->WriteRecordRaw(key, rawBuffer, rawSize))
					{
						packedFile->SetRecordCompressed(key, true, decompressedSize);
						if (!skipDeletingSourceRecord)
							DeleteRecord(key);
						succeeded = true;
						retry = false;
					}
					delete[] rawBuffer;
				}
			}
			packedFile->Release();
			packedFile = 0;
		}
		if (retry)
		{
			uint32_t size = GetRecordSize(key);
			if (size != (uint32_t)-1)
			{
				uint8_t *buffer = new uint8_t[size];
				if (ReadRecord(key, buffer, size) && segment->WriteRecord(key, buffer, size))
				{
					if (!skipDeletingSourceRecord)
						DeleteRecord(key);
					succeeded = true;
				}
				delete[] buffer;
			}
		}
		}
	}
	return succeeded;
}


#pragma code_seg(".text$00970B4F")
uint32_t cGZDBSegmentPackedFile::CopyDatabaseRecords(cIGZPersistDBSegment *segment, cIGZPersistResourceKeyFilter *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord)
{
	cRZCriticalSectionHolder lock(criticalSection);
	uint32_t recordsCopied = 0;
	Lock();
	segment->Lock();
	cGZPersistResourceKeyList *keyList = new cGZPersistResourceKeyList();
	keyList->AddRef();
	if (copyFromSegmentToSelf)
		segment->GetResourceKeyList(keyList, filter);
	else
		GetResourceKeyList(keyList, filter);
	std::deque<cGZPersistResourceKey>::iterator it = keyList->keys.begin();
	std::deque<cGZPersistResourceKey>::iterator end = keyList->keys.end();
	for (; it != end; ++it)
	{
		if (CopyDatabaseRecord(segment, *it, copyFromSegmentToSelf, skipDeletingSourceRecord))
			++recordsCopied;
	}
	keyList->Release();
	segment->Unlock();
	Unlock();
	return recordsCopied;
}


#pragma code_seg(".text$00972542")
uint32_t cGZDBSegmentPackedFile::CopyDatabaseRecords(cIGZString const &path, cIGZPersistResourceKeyFilter *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord)
{
	cRZCriticalSectionHolder lock(criticalSection);
	uint32_t recordsCopied = (uint32_t)-1;
	void *memory = operator new(sizeof(cGZDBSegmentPackedFile));
	cGZDBSegmentPackedFile *otherFile = memory ? ((cGZDBSegmentPackedFile *)memory)->Construct() : 0;
	otherFile->AddRef();
	if (otherFile->Init())
	{
		if (otherFile->SetPath(path))
		{
			bool writable;
			if (!copyFromSegmentToSelf || !skipDeletingSourceRecord)
				writable = true;
			else
				writable = false;
			if (otherFile->Open(true, writable))
			{
				recordsCopied = CopyDatabaseRecords(otherFile, filter, copyFromSegmentToSelf, skipDeletingSourceRecord);
				otherFile->Close();
			}
		}
		otherFile->Shutdown();
	}
	otherFile->Release();
	return recordsCopied;
}

#pragma code_seg()
