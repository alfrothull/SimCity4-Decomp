// flags: o1
// Resource index table (type 0xA2E3D533, inferred name cGZPersistIndexTable): an
// object with the persist resource base at +4 (vtable 0x00ADA5C0) and a map
// from id to (resource key, resource) at +0x1C, plus its factory (vtable
// 0x00AD8B14 + 0x34).
#include <stddef.h>
#include <string.h>
#include <map>
#include <utility>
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

struct cGZMessage
{
	cGZMessage() {}
	cGZMessage(const cGZMessage &other);              // 0x0097BF85
	cGZMessage &operator=(const cGZMessage &other);   // 0x00473080

	uint32_t type;
	uint32_t data1;
	uint32_t data2;
	uint32_t data3;
};

class cIGZIndexVisitor : public cIGZUnknown
{
public:
	virtual void V3() = 0;
	virtual void V4() = 0;
	virtual void Visit(uint32_t id, cGZMessage *entry) = 0;
};

typedef std::map<uint32_t, cGZMessage > tIndexMap;

class cGZPersistIndexTable : public cIGZUnknown, public cGZPersistResourceImpl
{
public:
	cGZPersistIndexTable();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool ForEach(cIGZIndexVisitor *visitor);
	virtual bool ReadText(void *stream);
	virtual bool WriteText(void *stream);
	virtual ~cGZPersistIndexTable();

	tIndexMap entries;   // +0x1C
};

class cGZPersistIndexTableFactory : public cGZPersistResourceFactory
{
public:
	virtual ~cGZPersistIndexTableFactory() {}
protected:
	virtual bool CreateInstance(uint32_t type, uint32_t iid, void **outPtr);
	virtual bool SerialRead(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record);
	virtual bool SerialWrite(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record);
};

typedef std::pair<const uint32_t, cGZMessage> tIndexVal;
template class std::map<uint32_t, cGZMessage >;
template class std::_Rb_tree<uint32_t, tIndexVal, std::_Select1st<tIndexVal>, std::less<uint32_t>, std::allocator<tIndexVal> >;

#pragma code_seg(".text$009841FC")
bool cGZPersistIndexTable::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x42E3EA4B)
		return cGZPersistResourceImpl::QueryInterface(iid, outPtr);
	*outPtr = this;
	AddRef();
	return true;
}

#pragma code_seg(".text$0098421E")
uint32_t cGZPersistIndexTable::AddRef()
{
	return cGZPersistResourceImpl::AddRef();
}

#pragma code_seg(".text$00984226")
uint32_t cGZPersistIndexTable::Release()
{
	return cGZPersistResourceImpl::Release();
}

#pragma code_seg(".text$009842EE")
bool cGZPersistIndexTable::ForEach(cIGZIndexVisitor *visitor)
{
	for (tIndexMap::iterator it = entries.begin(); it != entries.end(); ++it)
		visitor->Visit(it->first, &it->second);
	return true;
}

#pragma code_seg(".text$00984249")
bool cGZPersistIndexTableFactory::SerialRead(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record)
{
	return static_cast<cGZPersistIndexTable *>((cGZPersistResourceImpl *)&resource)->ReadText(&record);
}

#pragma code_seg(".text$00984262")
bool cGZPersistIndexTableFactory::SerialWrite(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record)
{
	return static_cast<cGZPersistIndexTable *>((cGZPersistResourceImpl *)&resource)->WriteText(&record);
}

#pragma code_seg(".text$0098435D")
cGZPersistIndexTable::~cGZPersistIndexTable()
{
}

#pragma code_seg(".text$0098446E")
bool cGZPersistIndexTableFactory::CreateInstance(uint32_t type, uint32_t iid, void **outPtr)
{
	if (type == 0xA2E3D533)
	{
		cIGZUnknown *table = new cGZPersistIndexTable;
		return table->QueryInterface(iid, outPtr);
	}
	*outPtr = NULL;
	return false;
}

#pragma code_seg(".text$00984425")
cGZPersistIndexTable::cGZPersistIndexTable()
{
}

#pragma code_seg()
// @place 0098427B ??0?$pair@$$CBIUcGZMessage@@@_STL@@QAE@ABIABUcGZMessage@@@Z
// @place 0098433C ?_M_create_node@?$_Rb_tree@IU?$pair@$$CBIUcGZMessage@@@_STL@@U?$_Select1st@U?$pair@$$CBIUcGZMessage@@@_STL@@@2@U?$less@I@2@V?$allocator@U?$pair@$$CBIUcGZMessage@@@_STL@@@2@@_STL@@IAEPAU?$_Rb_tree_node@U?$pair@$$CBIUcGZMessage@@@_STL@@@2@ABU?$pair@$$CBIUcGZMessage@@@2@@Z
