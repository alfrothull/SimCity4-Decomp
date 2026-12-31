// flags: o1
// cGZPersistResourceFactory: the base of the resource factories. Unlike
// Scion's, creating a resource from a database record also reads it from the
// record (Read) before handing out the requested interface. (MSVC lays out
// overloaded virtuals in reverse order of declaration.)
#include <stddef.h>
#include "gzcom.h"
#include "cGZPersistResourceKey.h"
#include "cRZCriticalSection.h"
#include "cIGZPersistDBRecord.h"
#include "cIGZPersistResource.h"
#include "cIGZPersistResourceFactory.h"

class cIGZPersistDBSerialRecord;

class cGZPersistResourceFactory : public cIGZPersistResourceFactory
{
public:
	cGZPersistResourceFactory();
	virtual ~cGZPersistResourceFactory();

	virtual bool CreateInstance(cIGZPersistDBRecord &record, uint32_t riid, void **ppvObj, uint32_t unknown1, cIGZUnknown *unknown2);
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool CreateInstance(uint32_t type, uint32_t iid, void **outPtr, uint32_t n3, cIGZUnknown *ptr2);
	virtual bool Read(cIGZPersistResource &resource, cIGZPersistDBRecord &record);
	virtual bool Write(const cIGZPersistResource &resource, cIGZPersistDBRecord &record);

protected:
	virtual bool CreateInstance(uint32_t type, uint32_t iid, void **outPtr) = 0;
	virtual bool CreateInstance(cIGZPersistDBRecord &record, uint32_t iid, void **outPtr);
	virtual bool SerialRead(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record) = 0;
	virtual bool SerialWrite(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record) = 0;

	uint32_t refCount;                     // +0x04
	cRZCriticalSection criticalSection;    // +0x08
};

#pragma code_seg(".text$00975436")
bool cGZPersistResourceFactory::QueryInterface(uint32_t iid, void **outPtr)
{
	bool r;
	if (iid == 0xA56B8F17)
		goto found;
	if (iid == 1)
	{
found:
		*outPtr = this;
		AddRef();
		r = true;
	}
	else
		r = false;
	return r;
}

#pragma code_seg(".text$0097545B")
uint32_t cGZPersistResourceFactory::Release()
{
	uint32_t r;
	criticalSection.Lock();
	if (refCount > 1)
	{
		r = --refCount;
		criticalSection.Unlock();
	}
	else
	{
		criticalSection.Unlock();
		delete this;
		r = 0;
	}
	return r;
}

#pragma code_seg()
