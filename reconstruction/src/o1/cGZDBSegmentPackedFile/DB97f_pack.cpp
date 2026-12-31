// flags: o1
// cGZDBSegmentPackedFile: a database segment stored in one packed file (a
// cRZFile member), guarded by a critical section. Method set follows Scion;
// the class is declared here only as far as these methods need, with the
// original's layout.
#include <vector>
#include <set>
#include <utility>
#include "cGZPersistResourceKey.h"
#include "cRZCriticalSection.h"
#include "cRZFile.h"
#include "cIGZDBSegmentPackedFile.h"

typedef void *HANDLE;

// the cGZPersistDBSegment base at +4 (only the slot used here)
class cGZPersistDBSegmentBase
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual bool Close();
	virtual bool Flush();
protected:
	uint32_t refCount;   // +0x08
};

// (the containers are stood in for where only out-of-line members of their
// STLport instantiations are called)
struct KeyTGI
{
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

struct tIndexNode
{
	tIndexNode *next;
	uint32_t type;       // +0x04
	uint32_t group;      // +0x08
	uint32_t instance;   // +0x0C
};

struct tIndexIter
{
	tIndexNode *node;
	void *table;
	void Advance();      // 0x0096F5B7
};

struct tUsedCountMap
{
	void Clear();        // 0x008EBA60
	uint32_t storage[5];
};

class tRecordIndex
{
public:
	tIndexIter Begin();   // 0x0097C081
	tRecordDataInfo *Find(const KeyTGI &key);   // 0x0096EEA9
};

struct tMapIterator
{
	void *node;
};

inline bool operator!=(const tMapIterator &a, const tMapIterator &b)
{
	return a.node != b.node;
}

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

class tCompressedRecordTable
{
public:
	tHashIterator find(const cGZPersistResourceKey &key);   // 0x0096F290
	tHashIterator end() { return tHashIterator(NULL, this); }
	uint32_t storage[5];
};

struct tGroupInsertResult
{
	tGroupInsertResult();
	void *node;
	void *table;
	bool inserted;
};

class tGroupSet
{
public:
	tGroupInsertResult insert(const uint32_t &group);   // 0x0045D650
	uint32_t erase(const uint32_t &group);              // 0x0045D460
	uint32_t storage[5];
};

struct HoleRecord
{
	HoleRecord(uint32_t start, uint32_t size) : start(start), size(size) {}
	uint32_t start;
	uint32_t size;
};

inline bool operator<(const HoleRecord &a, const HoleRecord &b)
{
	return a.start < b.start;
}

// (set::insert is out of line in the original, 0x0096F594)
class tHoleSet : public std::set<HoleRecord>
{
public:
	std::pair<iterator, bool> InsertNotInline(const HoleRecord &hole);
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

class cGZDBSegmentPackedFile : public cIGZDBSegmentPackedFile, public cGZPersistDBSegmentBase
{
public:
	virtual bool Shutdown();
	virtual bool SetFileStartingOffset(uint32_t offset);
	virtual void GetPath(cIGZString &path);
	virtual void GetCurrentUserVersion(uint32_t &major, uint32_t &minor);
	virtual void GetNextUserVersion(uint32_t &major, uint32_t &minor);
	virtual void SetNextUserVersion(uint32_t major, uint32_t minor);
	virtual bool SetFileBuffering(uint32_t readBufferSize, uint32_t writeBufferSize);
	virtual bool SetHoleUseFlags(int32_t flags);
	virtual void SetHoleCompactionMinimumRatio(float ratio);
	virtual void EnableUsedTypeAndGroupCounting(bool enabled);
	virtual bool EnableCompressionForAllRecords(bool flag);
	virtual bool EnableCompressionByType(uint32_t type, bool flag);
	virtual bool GetModificationTime(uint32_t &creationTime, uint32_t &modificationTime);
	virtual bool SeekAbsolute(int32_t position);
	virtual bool ReadFileSpan(void *data, uint32_t offset, uint32_t length);
	virtual bool ReadFileSpanWithCount(void *data, uint32_t offset, uint32_t &length);
	virtual bool WriteFileSpan(const void *data, uint32_t offset, uint32_t length);
	virtual bool IsRecordOpen(const cGZPersistResourceKey &key);
	virtual uint32_t GetRecordSizeRaw(const cGZPersistResourceKey &key);
	virtual uint32_t GetRecordPosition(const cGZPersistResourceKey &key);
	virtual bool EnableCompressionByGroup(uint32_t group, bool flag);
	virtual bool GetRecordCompressed(const cGZPersistResourceKey &key);
	virtual uint32_t GetCompressedRecordLength(const cGZPersistResourceKey &key);
	virtual bool FreeSpace(uint32_t holeStart, uint32_t holeSize);
	virtual bool GetFreeSpaceMetrics(uint32_t &holeCount, uint32_t &totalHoleSize);
	virtual bool Flush();

public:
	bool WriteHeaderRecord();                 // 0x0096E37B
	bool FlushStep1();                        // 0x0096FE20 (inferred)
	bool FlushStep2();                        // 0x0096EF02
	bool FlushStep3();                        // 0x0096FB0F
	bool FlushStep4();                        // 0x0096EF83
	void AdjustUsedCounts(uint32_t type, uint32_t group, bool add);   // 0x0097139C
	uint32_t GetCompressedValue(const cGZPersistResourceKey &key);
	bool VerifyHeaderRecordIntegrity();
	bool VerifyHoleRecordIntegrity();
protected:
	cRZCriticalSection criticalSection;   // +0x0C
	bool isInitialized;                   // +0x14
	uint32_t unknown18;                   // +0x18
	uint32_t openFlags;                   // +0x1C (1 readable, 2 writable)
	uint32_t unknown20;                   // +0x20
	tRecordIndex *recordIndex;            // +0x24
	uint32_t unknown28;                   // +0x28
	cRZString path;                       // +0x2C
	cRZFile file;                         // +0x40
	uint32_t fileStartingOffset;          // +0xC0
	uint32_t readBufferSize;              // +0xC4
	uint32_t writeBufferSize;             // +0xC8
	uint32_t nextUserVersionMajor;        // +0xCC
	uint32_t nextUserVersionMinor;        // +0xD0
	uint32_t unknownD4;                   // +0xD4
	uint8_t openRecordsRaw[0xC];          // +0xD8
	tDBPFHeader header;                   // +0xE4
	int32_t holeUseFlags;                 // +0x144
	float holeCompactionMinimumRatio;     // +0x148
	tHoleSet holes;                       // +0x14C
	bool holesChanged;                    // +0x158
	uint8_t unknown159;                   // +0x159
	bool countingEnabled;                 // +0x15A
	uint8_t unknown15B;                   // +0x15B
	tUsedCountMap usedTypes;              // +0x15C
	tUsedCountMap usedGroups;             // +0x170
	uint8_t unknown184;                   // +0x184
	bool compressAllRecords;              // +0x185
	uint8_t unknown186[2];                // +0x186
	tGroupSet compressedTypes;            // +0x188
	tGroupSet compressedGroups;           // +0x19C
	tCompressedRecordTable compressedRecords;   // +0x1B0
	void *buffer1C4;                      // +0x1C4
};

#pragma code_seg(".text$00970030")
// (name not known: the value stored for a compressed record, else -1)
uint32_t cGZDBSegmentPackedFile::GetCompressedValue(const cGZPersistResourceKey &key)
{
	uint32_t result = (uint32_t)-1;
	tHashIterator it = compressedRecords.find(key);
	if (it.node)
		result = *(uint32_t *)((char *)it.node + 0x10);
	return result;
}

#pragma code_seg(".text$00971481")
void cGZDBSegmentPackedFile::EnableUsedTypeAndGroupCounting(bool enabled)
{
	cRZCriticalSectionHolder lock(criticalSection);
	if (countingEnabled != enabled)
	{
		countingEnabled = enabled;
		usedTypes.Clear();
		usedGroups.Clear();
		if (countingEnabled)
		{
			for (tIndexIter it = recordIndex->Begin(); it.node; it.Advance())
				AdjustUsedCounts(it.node->type, it.node->group, true);
		}
	}
}

#pragma code_seg(".text$009714FF")
bool cGZDBSegmentPackedFile::EnableCompressionByType(uint32_t type, bool flag)
{
	cRZCriticalSectionHolder lock(criticalSection);
	if (flag)
		compressedTypes.insert(type);
	else
		compressedTypes.erase(type);
	return false;
}

#pragma code_seg()
