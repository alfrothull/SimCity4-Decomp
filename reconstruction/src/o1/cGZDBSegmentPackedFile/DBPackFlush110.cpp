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

class tRecordIndex
{
public:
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
	virtual bool FreeSpace(uint32_t holeStart, uint32_t holeSize);
	virtual bool GetFreeSpaceMetrics(uint32_t &holeCount, uint32_t &totalHoleSize);
	virtual bool Flush();

public:
	bool WriteHeaderRecord();                 // 0x0096E37B
	bool FlushStep1();                        // 0x0096FE20 (inferred)
	bool FlushStep2();                        // 0x0096EF02
	bool FlushStep3();                        // 0x0096FB0F
	bool FlushStep4();                        // 0x0096EF83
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
	uint8_t unknown159[0x2C];             // +0x159
	bool compressAllRecords;              // +0x185
	uint8_t unknown186[0x16];             // +0x186
	tGroupSet compressedGroups;           // +0x19C
	tCompressedRecordTable compressedRecords;   // +0x1B0
	void *buffer1C4;                      // +0x1C4
};
#pragma code_seg(".text$00970193")
bool cGZDBSegmentPackedFile::Flush()
{
	uint32_t flags = openFlags;
	bool r = true;
	if ((flags & 3) && (flags & 2))
	{
		r = FlushStep1();
		if (r)
		{
			if (holeUseFlags & 1)
			{
				if (FlushStep2())
					CompactDatabase();
			}
			r = FlushStep3();
			if (r)
			{
				r = FlushStep4();
				if (r)
				{
					r = WriteHeaderRecord();
					if (r)
						r = file.Flush();
				}
			}
		}
	}
	return r;
}
#pragma code_seg()
