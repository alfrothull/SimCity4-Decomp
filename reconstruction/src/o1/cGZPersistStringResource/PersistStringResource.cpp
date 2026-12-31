// flags: o1
// String resource (type 0x2026960B) classes and factory, framework text
// resources: cGZPersistStringResource (inferred) is a cRZString-like string
// (vtable 0x00ADA4F0) with the persist resource base at +0x14 (vtable
// 0x00ADA564), created by its factory (vtable 0x00AD8B14 + 0x34).
#include <stddef.h>
#include <string.h>
#include "gzcom.h"
#include "cIGZString.h"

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

class cGZPersistResourceImpl : public cIGZUnknown
{
public:
	cGZPersistResourceImpl();    // 0x00975633

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x00975395
	virtual uint32_t AddRef();                                   // 0x009753B7
	virtual uint32_t Release();                                  // 0x009753C5
	virtual void GetKey(cGZPersistResourceKey *key);             // 0x009753EA
	virtual bool SetKey(const cGZPersistResourceKey &key);       // 0x00975402
	virtual bool Unused05();
	virtual bool Unused06();
	virtual bool Unused07();
	virtual bool Unused08();
	virtual bool Unused09();
	virtual bool SetInstance(uint32_t instance);                 // 0x0097541C
	virtual bool Unused11();
	virtual ~cGZPersistResourceImpl();   // 0x0097538E

	volatile uint32_t refCount;      // +4
	uint32_t field8;                 // +8
	cGZPersistResourceKey key;       // +0xC
};

// the cRZString of the game code, with a plain (non-virtual) destructor
class cRZStringF : public cIGZString
{
public:
	cRZStringF();    // 0x00578390
	~cRZStringF();   // 0x00414250

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual cIGZString &Sprintf(const char *format, ...);
private:
	uint8_t data[0x10];
};

class cGZPersistStringResource : public cRZStringF, public cGZPersistResourceImpl
{
public:
	cGZPersistStringResource();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

class cGZPersistStringResourceFactory : public cGZPersistResourceFactory
{
public:
	virtual ~cGZPersistStringResourceFactory() {}
protected:
	virtual bool CreateInstance(uint32_t type, uint32_t iid, void **outPtr);
	virtual bool SerialRead(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record);
	virtual bool SerialWrite(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record);
};

#pragma code_seg(".text$0098407D")
bool cGZPersistStringResource::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 0x456B8F1D)
	{
		*outPtr = static_cast<cGZPersistResourceImpl *>(this);
		AddRef();
		return true;
	}
	return cRZStringF::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$009840A7")
bool cGZPersistStringResourceFactory::SerialRead(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record)
{
	if (resource.GetType() == 0x2026960B)
	{
		cIGZString *str = NULL;
		if (resource.QueryInterface(0x089B7DC8, reinterpret_cast<void **>(&str)))
		{
			bool result = record.GetFieldString(*str);
			str->Release();
			return result;
		}
	}
	return false;
}

#pragma code_seg(".text$009840F5")
bool cGZPersistStringResourceFactory::SerialWrite(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record)
{
	if (resource.GetType() == 0x2026960B)
	{
		cIGZString *str = NULL;
		if (resource.QueryInterface(0x089B7DC8, reinterpret_cast<void **>(&str)))
		{
			bool result = record.SetFieldString(*str);
			str->Release();
			return result;
		}
	}
	return false;
}

#pragma code_seg(".text$00984146")
cGZPersistStringResource::cGZPersistStringResource()
{
}

#pragma code_seg(".text$0098416A")
uint32_t cGZPersistStringResource::AddRef()
{
	return cGZPersistResourceImpl::AddRef();
}

#pragma code_seg(".text$00984172")
uint32_t cGZPersistStringResource::Release()
{
	return cGZPersistResourceImpl::Release();
}

#pragma code_seg(".text$0098419A")
bool cGZPersistStringResourceFactory::CreateInstance(uint32_t type, uint32_t iid, void **outPtr)
{
	if (type == 0x2026960B)
	{
		cIGZUnknown *resource = static_cast<cRZStringF *>(new cGZPersistStringResource);
		return resource->QueryInterface(iid, outPtr);
	}
	return false;
}

#pragma code_seg()
