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

class cGZPersistDBSegmentBase_0096F4CE
{
public:
	virtual void Unknown00_0096F4CE();
	virtual void Unknown01_0096F4CE();
	virtual void Unknown02_0096F4CE();
	virtual void Unknown03_0096F4CE();
	virtual void Unknown04_0096F4CE();
	virtual void Unknown05_0096F4CE();
	virtual void Unknown06_0096F4CE();
	virtual void Unknown07_0096F4CE();
	virtual bool Close();
	virtual bool DoTestForRecord_0096F4CE(const cGZPersistResourceKey &key);
	virtual uint32_t GetResourceKeyList_0096F4CE(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);
protected:
	uint32_t refCount;   // +0x08
};

// (the containers are stood in for where only out-of-line members of their
// STLport instantiations are called)
struct KeyTGI_0096F4CE
{
	KeyTGI_0096F4CE(const cGZPersistResourceKey &key) : type(key.type), group(key.group), instance(key.instance) {}
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

// (a node of the record index hash table)
struct tRecordDataInfo_0096F4CE
{
	tRecordDataInfo_0096F4CE *next;   // +0x00
	cGZPersistResourceKey key;   // +0x04
	uint32_t position;   // +0x10
	uint32_t size;       // +0x14
	operator cGZPersistResourceKey() const { return cGZPersistResourceKey(key.type, key.group, key.instance); }
};

struct tIndexIterator_0096F4CE
{
	tRecordDataInfo_0096F4CE *node;
	void *table;
	void Increment_0096F4CE();   // 0x0096F5B7
};

class tRecordIndex_0096F4CE
{
public:
	tRecordDataInfo_0096F4CE *Find(const KeyTGI_0096F4CE &key);   // 0x0096EEA9
	tIndexIterator_0096F4CE begin();                     // 0x0097C081
};

struct tMapIterator_0096F4CE
{
	void *node;
};

inline bool operator!=(const tMapIterator_0096F4CE &a, const tMapIterator_0096F4CE &b)
{
	return a.node != b.node;
}

// (a node of the open-record tree)
struct tRbNode_0096F4CE
{
	int color;           // +0x00
	tRbNode_0096F4CE *parent;     // +0x04
	tRbNode_0096F4CE *left;       // +0x08
	tRbNode_0096F4CE *right;      // +0x0C
	uint32_t type;       // +0x10
	uint32_t group;      // +0x14
	uint32_t instance;   // +0x18
	void *record;        // +0x1C
	static tRbNode_0096F4CE *Increment_0096F4CE(tRbNode_0096F4CE *node);   // 0x0040D4C0
};

class tOpenRecordMap_0096F4CE
{
public:
	void *FindNode_0096F4CE(const cGZPersistResourceKey &key);   // 0x0097989F (_M_find)
	tMapIterator_0096F4CE find(const cGZPersistResourceKey &key) { tMapIterator_0096F4CE it; it.node = FindNode_0096F4CE(key); return it; }
	tMapIterator_0096F4CE end() { tMapIterator_0096F4CE it; it.node = header; return it; }
	tRbNode_0096F4CE *header;
	uint32_t unknown[5];
};

struct tHashIterator_0096F4CE
{
	tHashIterator_0096F4CE() {}
	tHashIterator_0096F4CE(void *node, void *table) : node(node), table(table) {}
	void *node;
	void *table;
};

inline bool operator!=(const tHashIterator_0096F4CE &a, const tHashIterator_0096F4CE &b)
{
	return a.node != b.node;
}

class tCompressedRecordTable_0096F4CE
{
public:
	tHashIterator_0096F4CE find(const cGZPersistResourceKey &key);   // 0x0096F290
	tHashIterator_0096F4CE end() { return tHashIterator_0096F4CE(NULL, this); }
	uint32_t storage[5];
};

struct tGroupInsertResult_0096F4CE
{
	tGroupInsertResult_0096F4CE();
	void *node;
	void *table;
	bool inserted;
};

// (a hash_map<uint32_t, int>; only its element count is read here)
struct tUseCountMap_0096F4CE
{
	uint32_t storage[4];
	uint32_t count;   // +0x10
};

class tGroupSet_0096F4CE
{
public:
	tGroupInsertResult_0096F4CE insert(const uint32_t &group);   // 0x0045D650
	uint32_t erase(const uint32_t &group);              // 0x0045D460
	uint32_t storage[5];
};

struct HoleRecord_0096F4CE
{
	HoleRecord_0096F4CE(uint32_t start, uint32_t size) : start(start), size(size) {}
	uint32_t start;
	uint32_t size;
};

inline bool operator<(const HoleRecord_0096F4CE &a, const HoleRecord_0096F4CE &b)
{
	return a.size < b.size;   // (sic: ordered by size)
}

// (set::insert is out of line in the original, 0x0096F594)
class tHoleSet_0096F4CE : public std::set<HoleRecord_0096F4CE>
{
public:
	std::pair<iterator, bool> InsertNotInline_0096F4CE(const HoleRecord_0096F4CE &hole);
};

class cGZDBSegmentPackedFile : public cIGZDBSegmentPackedFile, public cGZPersistDBSegmentBase_0096F4CE
{
public:
	virtual bool Shutdown();
	virtual bool SetFileStartingOffset(uint32_t offset);
	virtual void GetPath(cIGZString &path);
	virtual void GetCurrentUserVersion(uint32_t &majorVersion, uint32_t &minorVersion);
	virtual void GetNextUserVersion(uint32_t &majorVersion, uint32_t &minorVersion);
	virtual void SetNextUserVersion(uint32_t majorVersion, uint32_t minorVersion);
	virtual bool SetFileBuffering(uint32_t readBufferSize, uint32_t writeBufferSize);
	virtual bool SetHoleUseFlags(int32_t flags);
	virtual void SetHoleCompactionMinimumRatio(float minRatio);
	virtual bool EnableCompressionForAllRecords(bool value);
	virtual bool GetModificationTime_0096F4CE(uint32_t &creationTime, uint32_t &modificationTime);
	virtual bool SeekAbsolute_0096F4CE(int32_t position);
	virtual bool ReadFileSpan_0096F4CE(void *data, uint32_t offset, uint32_t length);
	virtual bool ReadFileSpanWithCount_0096F4CE(void *data, uint32_t offset, uint32_t &length);
	virtual bool WriteFileSpan_0096F4CE(const void *data, uint32_t offset, uint32_t length);
	virtual bool IsRecordOpen(const cGZPersistResourceKey &key);
	virtual uint32_t GetRecordSizeRaw(const cGZPersistResourceKey &key);
	virtual uint32_t GetRecordPosition(const cGZPersistResourceKey &key);
	virtual bool EnableCompressionByGroup(uint32_t group, bool value);
	virtual bool GetRecordCompressed(const cGZPersistResourceKey &key);
	virtual uint32_t GetCompressedRecordLength(const cGZPersistResourceKey &key);
	virtual bool AllocateSpace(uint32_t &offset, uint32_t size);
	virtual bool FreeSpace(uint32_t unknown1, uint32_t unknown2);
	virtual bool GetFreeSpaceMetrics(uint32_t &unknown1, uint32_t &unknown2);
	virtual uint32_t GetUsedTypeCount_0096F4CE();
	virtual uint32_t GetUsedGroupCount_0096F4CE();
	virtual bool DoTestForRecord_0096F4CE(const cGZPersistResourceKey &key);
	virtual uint32_t GetResourceKeyList_0096F4CE(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);

protected:
	cRZCriticalSection criticalSection;   // +0x0C
	bool isInitialized;                   // +0x14
	uint32_t unknown18;                   // +0x18
	uint32_t openFlags;                   // +0x1C (1 readable, 2 writable)
	uint32_t unknown20;                   // +0x20
	tRecordIndex_0096F4CE *recordIndex;            // +0x24
	uint32_t unknown28;                   // +0x28
	cRZString path;                       // +0x2C
	cRZFile file;                         // +0x40
	uint32_t fileStartingOffset;          // +0xC0
	uint32_t readBufferSize;              // +0xC4
	uint32_t writeBufferSize;             // +0xC8
	uint32_t nextUserVersionMajor;        // +0xCC
	uint32_t nextUserVersionMinor;        // +0xD0
	uint32_t unknownD4;                   // +0xD4
	tOpenRecordMap_0096F4CE openRecords;           // +0xD8
	uint32_t currentUserVersionMajor;     // +0xF0
	uint32_t currentUserVersionMinor;     // +0xF4
	uint32_t unknownF8;                   // +0xF8
	uint32_t creationTime;                // +0xFC
	uint32_t modificationTime;            // +0x100
	uint32_t unknown104[16];              // +0x104
	int32_t holeUseFlags;                 // +0x144
	float holeCompactionMinimumRatio;     // +0x148
	tHoleSet_0096F4CE holes;                       // +0x14C
	bool holesChanged;                    // +0x158
	bool trackTypeAndGroupUse;            // +0x159 (inferred name)
	uint8_t unknown15A[2];                // +0x15A
	tUseCountMap_0096F4CE typeUseCount;            // +0x15C
	tUseCountMap_0096F4CE groupUseCount;           // +0x170
	bool unknown184;                      // +0x184
	bool compressAllRecords;              // +0x185
	uint8_t unknown186[2];                // +0x186
	uint32_t compressedTypes[5];          // +0x188
	tGroupSet_0096F4CE compressedGroups;           // +0x19C
	tCompressedRecordTable_0096F4CE compressedRecords;   // +0x1B0
	void *buffer1C4;                      // +0x1C4
};

// Near miss: 0x0096F9AB GetResourceKeyList_0096F4CE; the original keeps the list in esi and
// the filter in edi, the key copy's third word in ebx; this compile has list in
// ebx and the copy in esi (same code otherwise).
// (the compressed-set record that the index holds is left out)

// Near miss: 0x0096F4CE AllocateSpace; the original keeps size in ebx, this in edi, the
// file in esi and the hole set's end in the size parameter's slot; this compile
// has this in esi and the file in edi.
// (Scion: AllocateSpace; first fit among the holes, else the file is extended)
#pragma code_seg(".text$0096F4CE")
bool cGZDBSegmentPackedFile::AllocateSpace(uint32_t &offset, uint32_t size)
{
	bool result = false;
	if ((openFlags & 3) && (openFlags & 2))
	{
		cRZFile *f = &file;
		uint32_t end = f->Length();
		if (holeUseFlags & 2)
		{
			for (tHoleSet_0096F4CE::iterator it = holes.begin(), last = holes.end(); it != last; ++it)
			{
				if (it->size >= size)
				{
					uint32_t rest = it->start + size;
					uint32_t remaining = it->size - size;
					offset = it->start;
					holes.erase(it);
					FreeSpace(rest, remaining);
					result = true;
					goto done;
				}
			}
		}
		if (f->SetLength(end + size))
		{
			offset = end;
			result = true;
		}
	}
done:
	return result;
}

// Near miss: 0x0096F779 DoTestForRecord_0096F4CE; same code with this and key swapped
// between edi and esi.

#pragma code_seg()



// submitted: noratheexplora
