// flags: o1
// cGZPersistBinaryResource (inferred from Scion; vtable 0x00ADA4BC, interface
// cIGZPersistBinaryResource at +0x18 with vtable 0x00ADA4A4) and its factory
// cGZPersistBinaryResourceFactory (clsid 0x0A63DF8C, vtable 0x00ADA45C): a
// resource that is a plain byte buffer (type 0xCA63E2A3). Unlike Scion's, SetData
// returns a bool, and the base resource is 0x18 bytes.
#include <stddef.h>
#include <string.h>
#include "gzcom.h"
#include "cIGZPersistDBRecord.h"
#include "cIGZPersistDBSerialRecord.h"
#include "cIGZPersistResource.h"
#include "cIGZPersistResourceFactory.h"

struct cGZPersistResourceKey
{
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

class cRZCriticalSection
{
public:
	cRZCriticalSection();     // 0x00930B91
	~cRZCriticalSection();    // 0x00930B02
	virtual uint32_t Release();
	virtual uint32_t Lock();
	virtual uint32_t Unlock();
private:
	void *data;
};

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

class cGZPersistResourceF : public cIGZPersistResource
{
public:
	cGZPersistResourceF();   // 0x00975633
	virtual ~cGZPersistResourceF();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual cGZPersistResourceKey GetKey() const;
	virtual bool SetKey(const cGZPersistResourceKey &key);
	virtual uint32_t GetType() const;
	virtual uint32_t GetGroup() const;
	virtual uint32_t GetInstance() const;
	virtual bool SetType(uint32_t value);
	virtual bool SetGroup(uint32_t value);
	virtual bool SetInstance(uint32_t value);
	virtual uint32_t GetRefCount() const;

protected:
	uint32_t refCount;     // +0x04
	uint32_t key[4];       // +0x08
};

class cIGZPersistBinaryResource : public cIGZUnknown
{
public:
	virtual bool SetData(void *data, uint32_t length) = 0;
	virtual void *GetData() const = 0;
	virtual uint32_t GetDataLength() const = 0;
};

class cGZPersistBinaryResource : public cGZPersistResourceF, public cIGZPersistBinaryResource
{
public:
	cGZPersistBinaryResource();   // 0x00983FE4
	virtual ~cGZPersistBinaryResource();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool SetData(void *newData, uint32_t newLength);
	virtual void *GetData() const;
	virtual uint32_t GetDataLength() const;

protected:
	void *data;                  // +0x1C
	uint32_t allocatedLength;    // +0x20
	uint32_t length;             // +0x24
};

class cGZPersistBinaryResourceFactory : public cGZPersistResourceFactory
{
public:
	cGZPersistBinaryResourceFactory();   // 0x00983E3B
	virtual ~cGZPersistBinaryResourceFactory() {}

protected:
	virtual bool CreateInstance(uint32_t type, uint32_t iid, void **outPtr);
	virtual bool SerialRead(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record);
	virtual bool SerialWrite(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record);
};

// (as Scion's, but constructed out of line from a raw pointer)
template <class T> class cRZAutoRefCountB
{
public:
	cRZAutoRefCountB(T *q);   // 0x0096E773
	T *operator->() const { return p; }
	T *p;
};

// Adds a reference to a new object and returns it; the caller releases it.
__forceinline cIGZUnknown *AddReference_0098402B(cIGZUnknown *object)
{
	cRZAutoRefCountB<cIGZUnknown> reference(object);
	return reference.p;
}

#pragma code_seg(".text$0098402B")
bool cGZPersistBinaryResourceFactory::CreateInstance(uint32_t type, uint32_t iid, void **outPtr)
{
	if (type == 0xCA63E2A3)
	{
		cIGZUnknown *p = AddReference_0098402B(static_cast<cGZPersistResourceF *>(new cGZPersistBinaryResource));
		bool r = p->QueryInterface(iid, outPtr);
		p->Release();
		return r;
	}
	return false;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
