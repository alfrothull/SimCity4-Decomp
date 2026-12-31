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
#include "cIGZPersistResourceKeyFilter.h"
#include "cIGZPersistResourceKeyList.h"

typedef void *HANDLE;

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
	virtual bool DoTestForRecord(const cGZPersistResourceKey &key);
	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);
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

// (a node of the record index hash table)
struct tRecordDataInfo
{
	tRecordDataInfo *next;   // +0x00
	cGZPersistResourceKey key;   // +0x04
	uint32_t position;   // +0x10
	uint32_t size;       // +0x14
	operator cGZPersistResourceKey() const { return cGZPersistResourceKey(key.type, key.group, key.instance); }
};

struct tIndexIterator
{
	tRecordDataInfo *node;
	void *table;
	void Increment();   // 0x0096F5B7
};

class tRecordIndex
{
public:
	tRecordDataInfo *Find(const KeyTGI &key);   // 0x0096EEA9
	tIndexIterator begin();                     // 0x0097C081
};

struct tMapIterator
{
	void *node;
};

inline bool operator!=(const tMapIterator &a, const tMapIterator &b)
{
	return a.node != b.node;
}

// (a node of the open-record tree)
struct tRbNode
{
	int color;           // +0x00
	tRbNode *parent;     // +0x04
	tRbNode *left;       // +0x08
	tRbNode *right;      // +0x0C
	uint32_t type;       // +0x10
	uint32_t group;      // +0x14
	uint32_t instance;   // +0x18
	void *record;        // +0x1C
	static tRbNode *Increment(tRbNode *node);   // 0x0040D4C0
};

class tOpenRecordMap
{
public:
	void *FindNode(const cGZPersistResourceKey &key);   // 0x0097989F (_M_find)
	tMapIterator find(const cGZPersistResourceKey &key) { tMapIterator it; it.node = FindNode(key); return it; }
	tMapIterator end() { tMapIterator it; it.node = header; return it; }
	tRbNode *header;
	uint32_t unknown[5];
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

// (a hash_map<uint32_t, int>; only its element count is read here)
struct tUseCountMap
{
	uint32_t storage[4];
	uint32_t count;   // +0x10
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
	return a.size < b.size;   // (sic: ordered by size)
}

// (set::insert is out of line in the original, 0x0096F594)
class tHoleSet : public std::set<HoleRecord>
{
public:
	std::pair<iterator, bool> InsertNotInline(const HoleRecord &hole);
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
	virtual bool EnableCompressionForAllRecords(bool flag);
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
	virtual bool AllocateSpace(uint32_t &offset, uint32_t size);
	virtual bool FreeSpace(uint32_t holeStart, uint32_t holeSize);
	virtual bool GetFreeSpaceMetrics(uint32_t &holeCount, uint32_t &totalHoleSize);
	virtual uint32_t GetUsedTypeCount();
	virtual uint32_t GetUsedGroupCount();
	virtual bool DoTestForRecord(const cGZPersistResourceKey &key);
	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);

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
	tOpenRecordMap openRecords;           // +0xD8
	uint32_t currentUserVersionMajor;     // +0xF0
	uint32_t currentUserVersionMinor;     // +0xF4
	uint32_t unknownF8;                   // +0xF8
	uint32_t creationTime;                // +0xFC
	uint32_t modificationTime;            // +0x100
	uint32_t unknown104[16];              // +0x104
	int32_t holeUseFlags;                 // +0x144
	float holeCompactionMinimumRatio;     // +0x148
	tHoleSet holes;                       // +0x14C
	bool holesChanged;                    // +0x158
	bool trackTypeAndGroupUse;            // +0x159 (inferred name)
	uint8_t unknown15A[2];                // +0x15A
	tUseCountMap typeUseCount;            // +0x15C
	tUseCountMap groupUseCount;           // +0x170
	bool unknown184;                      // +0x184
	bool compressAllRecords;              // +0x185
	uint8_t unknown186[2];                // +0x186
	uint32_t compressedTypes[5];          // +0x188
	tGroupSet compressedGroups;           // +0x19C
	tCompressedRecordTable compressedRecords;   // +0x1B0
	void *buffer1C4;                      // +0x1C4
};

// (Scion: GetUsedTypeCount; the set of used types is built when no counts are kept)
#pragma code_seg(".text$0096F879")
uint32_t cGZDBSegmentPackedFile::GetUsedTypeCount()
{
	cRZCriticalSectionHolder lock(criticalSection);
	uint32_t result;
	uint32_t count = typeUseCount.count;
	if (count == 0)
	{
		std::set<uint32_t> types;
		for (tIndexIterator it = recordIndex->begin(); it.node; it.Increment())
			types.insert(it.node->key.type);
		tRbNode *end = openRecords.header;
		for (tRbNode *node = end->left; node != end; node = tRbNode::Increment(node))
			types.insert(node->type);
		result = types.size();
	}
	else
		result = count;
	return result;
}

#pragma code_seg(".text$0096F912")
uint32_t cGZDBSegmentPackedFile::GetUsedGroupCount()
{
	cRZCriticalSectionHolder lock(criticalSection);
	uint32_t result;
	uint32_t count = groupUseCount.count;
	if (count == 0)
	{
		std::set<uint32_t> groups;
		for (tIndexIterator it = recordIndex->begin(); it.node; it.Increment())
			groups.insert(it.node->key.group);
		tRbNode *end = openRecords.header;
		for (tRbNode *node = end->left; node != end; node = tRbNode::Increment(node))
			groups.insert(node->group);
		result = groups.size();
	}
	else
		result = count;
	return result;
}

#pragma code_seg()
