// flags: o1
// cGZDBSegmentPackedFile: a database segment stored in one packed file. The class is declared here only as far as
// DoCloseRecord needs it; its other members are named in the matched files of the same class (0x00971617, 0x00971B1D).
// codegen-only: STLport's forced instantiations are off: otherwise cl compiles the tree functions in this
// file, knows their bodies and gives this and the iterator other registers.
#define _STLP_NO_FORCE_INSTANTIATE 1
#include <map>
#include "gzcom.h"

class cIGZString;

struct cGZPersistResourceKey
{
	bool operator==(const cGZPersistResourceKey &other) const   // 0x00431180
	{
		return type == other.type && group == other.group && instance == other.instance;
	}
	bool operator<(const cGZPersistResourceKey &other) const    // 0x00662810
	{
		if (type != other.type)
			return type < other.type;
		if (group != other.group)
			return group < other.group;
		return instance < other.instance;
	}
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

class cIGZPersistDBRecord : public cIGZUnknown
{
public:
	virtual void GetKey(cGZPersistResourceKey &key) = 0;   // +0x0C
	virtual uint32_t GetAccessFlags() = 0;                 // +0x10 (2 = writable)
	virtual bool Close() = 0;
};

// the other interface of a record; its own methods are not used here
class cIGZPersistDBSerialRecord : public cIGZUnknown
{
};

// base of the records that a packed file segment hands out
class cGZDBRecordBase : public cIGZPersistDBSerialRecord, public cIGZPersistDBRecord
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

class cIGZPersistResourceKeyFilter;
class cIGZPersistResourceKeyList;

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
	virtual ~cGZPersistDBSegment();
	virtual void FinalRelease();
	virtual bool DoTestForRecord(cGZPersistResourceKey const &key) = 0;
	virtual int32_t DoGetRecordSize(cGZPersistResourceKey const &key) = 0;
	virtual bool DoOpenRecord(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags) = 0;
	virtual bool DoCreateNewRecord(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr) = 0;
	virtual bool DoCloseRecord(cIGZPersistDBRecord *record) = 0;

protected:
	uint32_t refCount;                    // +0x04
	uint32_t criticalSection[2];          // +0x08 (a cRZCriticalSection)
};

// the primary interface of the packed file; its own methods are not used here
class cIGZDBSegmentPackedFile : public cIGZUnknown
{
};

typedef std::multimap<cGZPersistResourceKey, cGZDBRecordBase *> tOpenRecordMap;

class cGZDBSegmentPackedFile : public cIGZDBSegmentPackedFile, public cGZPersistDBSegment
{
public:
	virtual bool DoCloseRecord(cIGZPersistDBRecord *record);

private:
	bool WriteOpenRecord(cGZDBRecordBase *record, const cGZPersistResourceKey &key);   // 0x00971617
	void ReleaseOpenRecord(cIGZPersistDBRecord *record);                               // 0x0096E363, uses no member of the segment

	bool isInitialized;                   // +0x14
	uint32_t segmentID;                   // +0x18
	uint32_t openFlags;                   // +0x1C (1 readable, 2 writable)
	uint8_t pad_0x20[0xD8 - 0x20];
	tOpenRecordMap openRecords;           // +0xD8
};

#pragma code_seg(".text$00971991")
// Closes a record that was opened through this segment: a record opened for writing is written
// to the file first, then the segment's reference and its entry among the open records go.
bool cGZDBSegmentPackedFile::DoCloseRecord(cIGZPersistDBRecord *record)
{
	bool result = false;
	if (openFlags & 3)
	{
		cGZPersistResourceKey key;
		record->GetKey(key);
		tOpenRecordMap::iterator it = openRecords.find(key);
		while (it != openRecords.end())
		{
			// codegen-only: the reference, and the key test in the loop; it->first in the loop condition gives other bytes
			tOpenRecordMap::value_type &entry = *it;
			if (!(entry.first == key))
				break;
			cGZDBRecordBase *openRecord = entry.second;
			if (openRecord == record)
			{
				if (record->GetAccessFlags() & 2)
					WriteOpenRecord(openRecord, key);
				ReleaseOpenRecord(openRecord);
				openRecord->Release();
				openRecords.erase(it);
				result = true;
				break;
			}
			++it;
		}
	}
	return result;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
