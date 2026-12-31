// flags: o1
// cGZPersistDBRecord: the base of the resource database records (vtable
// 0x00AD8D48), holding its key and a reference to the segment it came from.
// Layout and method set follow Scion; methods Scion's sources reproduce
// exactly are linked from Scion and only declared here.
#include "gzcom.h"
#include "cIGZPersistDBRecord.h"
#include "cIGZPersistDBSegment.h"

struct cGZPersistResourceKey
{
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

class cGZPersistDBRecord : public cIGZPersistDBRecord
{
public:
	virtual ~cGZPersistDBRecord();   // 0x0097598D

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual cGZPersistResourceKey GetKey() const;
	virtual uint16_t GetAccessFlags() const;
	virtual bool Close();

	virtual void SetKey(cGZPersistResourceKey const &key);
	virtual void SetAccessFlags(int32_t flags);

protected:
	uint16_t refCount;               // +0x04
	uint16_t accessFlags;            // +0x06
	cGZPersistResourceKey key;       // +0x08
	cIGZPersistDBSegment *segment;   // +0x14 (released by the destructor)
};

#pragma code_seg(".text$009759A0")
bool cGZPersistDBRecord::QueryInterface(uint32_t iid, void **outPtr)
{
	// (GZIID_cIGZPersistDBRecord, GZIID_cIGZUnknown; the goto reproduces the
	// original block order)
	if (iid == 0xE56B8F03)
		goto found;
	if (iid == 1)
	{
found:
		*outPtr = this;
		AddRef();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009759CE")
uint32_t cGZPersistDBRecord::Release()
{
	if (refCount > 1)
		return --refCount;
	delete this;
	return 0;
}

#pragma code_seg(".text$009759ED")
bool cGZPersistDBRecord::Close()
{
	bool succeeded = false;
	if (segment)
	{
		succeeded = segment->CloseRecord(this);
		if (segment)
		{
			segment->Release();
			segment = 0;
		}
	}
	return succeeded;
}

#pragma code_seg()
