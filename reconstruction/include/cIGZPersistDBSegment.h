#ifndef SC4_CIGZPERSISTDBSEGMENT_H
#define SC4_CIGZPERSISTDBSEGMENT_H
// cIGZPersistDBSegment (IID 0x656B8F0C): 30 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The segment base class has these slots in its vtable 0x00AD8728.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

struct cGZPersistResourceKey;
class cIGZPersistDBRecord;
class cIGZPersistResourceKeyFilter;
class cIGZPersistResourceKeyList;
class cIGZString;

class cIGZPersistDBSegment : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 4
	virtual bool Shutdown() = 0;
	virtual bool Open(bool openRead, bool openWrite) = 0;
	virtual bool IsOpen() const = 0;
	virtual bool Close() = 0;
	virtual bool Flush() = 0;
	virtual void GetPath(cIGZString &path) const = 0;   // slot 10
	virtual bool SetPath(const cIGZString &path) = 0;
	virtual bool Lock() = 0;
	virtual bool Unlock() = 0;
	virtual uint32_t GetSegmentID() const = 0;
	virtual bool SetSegmentID(const uint32_t &segmentID) = 0;
	virtual uint32_t GetRecordCount(cIGZPersistResourceKeyFilter *filter) = 0;
	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter) = 0;   // slot 18
	virtual bool GetResourceKeyList(cIGZPersistResourceKeyList &list) = 0;   // slot 17
	virtual bool TestForRecord(const cGZPersistResourceKey &key) = 0;
	virtual uint32_t GetRecordSize(const cGZPersistResourceKey &key) = 0;   // slot 20
	virtual bool OpenRecord(const cGZPersistResourceKey &key, cIGZPersistDBRecord **record, int32_t accessMode) = 0;
	virtual bool CreateNewRecord(const cGZPersistResourceKey &key, cIGZPersistDBRecord **record) = 0;
	virtual bool CloseRecord(cIGZPersistDBRecord *record) = 0;   // slot 24
	virtual bool CloseRecord(cIGZPersistDBRecord **record) = 0;   // slot 23
	virtual bool AbortRecord(cIGZPersistDBRecord *record) = 0;   // slot 26
	virtual bool AbortRecord(cIGZPersistDBRecord **record) = 0;   // slot 25
	virtual bool DeleteRecord(const cGZPersistResourceKey &key) = 0;
	virtual uint32_t ReadRecord(const cGZPersistResourceKey &key, void *buffer, uint32_t &recordSize) = 0;
	virtual bool WriteRecord(const cGZPersistResourceKey &key, void *buffer, uint32_t recordSize) = 0;
	virtual bool Init(uint32_t segmentID, const cIGZString &path, bool unknown2) = 0;   // slot 3
};

#endif
