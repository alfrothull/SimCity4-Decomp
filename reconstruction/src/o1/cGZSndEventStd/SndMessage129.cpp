// flags: o1
// cRZMessage2Standard: the framework's general-purpose message (type, four
// data words, and optional string, object and serializable attachments).
// Method order follows Scion; the attachments are smart pointers, and
// messages come from a pool guarded by a critical section.
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cIGZString.h"
#include "cRZCriticalSection.h"
#include "cIGZMessage2.h"
#include "cIGZMessage2Standard.h"
#include "cIGZSerializable.h"

class cRZMessagePool
{
public:
	void *Alloc(uint32_t size);
	void Free(void *p);
};

extern cRZCriticalSection gMessagePoolLock;
extern cRZMessagePool gMessagePool;

class cRZMessage2Standard : public cIGZMessage2Standard
{
public:
	cRZMessage2Standard();
	virtual ~cRZMessage2Standard();

	static void *operator new(unsigned int size);
	static void operator delete(void *p);

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType() const;
	virtual void SetType(uint32_t type);
	virtual bool operator==(const cIGZMessage2 &other) const;
	virtual bool operator<(const cIGZMessage2 &other) const;

	virtual bool GetHasData1() const;
	virtual void *GetData1() const;
	virtual void *GetVoid1() const;
	virtual void SetData1(void *ulData);
	virtual void SetVoid1(void *data);
	virtual bool GetHasData2() const;
	virtual void *GetData2() const;
	virtual void *GetVoid2() const;
	virtual void SetData2(void *ulData);
	virtual void SetVoid2(void *data);
	virtual bool GetHasData3() const;
	virtual void *GetData3() const;
	virtual void *GetVoid3() const;
	virtual void SetData3(void *ulData);
	virtual void SetVoid3(void *data);
	virtual bool GetHasData4() const;
	virtual void *GetData4() const;
	virtual void *GetVoid4() const;
	virtual void SetData4(void *ulData);
	virtual void SetVoid4(void *data);
	virtual bool GetHasString() const;
	virtual bool GetString(uint32_t dwMaxLen, void **ppStringOut) const;
	virtual void SetString(cIGZString *str);
	virtual bool GetHasIGZUnknown() const;
	virtual cIGZUnknown *GetIGZUnknown() const;
	virtual void SetIGZUnknown(cIGZUnknown *unknown);
	virtual bool GetHasExtra() const;
	virtual bool GetExtra(uint32_t dwLen, void **ppOut) const;
	virtual void SetExtra(cIGZSerializable *extra);

protected:
	uint32_t refCount;
	uint8_t hasType : 1;
	uint8_t hasData1 : 1;
	uint8_t hasData2 : 1;
	uint8_t hasData3 : 1;
	uint8_t hasData4 : 1;
	uint8_t hasExtra : 1;
	uint8_t hasString : 1;
	uint8_t hasUnknown : 1;
	uint32_t type;
	void *data1;
	void *data2;
	void *data3;
	void *data4;
	cRZAutoRefCount<cIGZString> str;
	cRZAutoRefCount<cIGZUnknown> unknown;
	cRZAutoRefCount<cIGZSerializable> extra;
};

// ---- a message that carries a pointer for the sound message service ----
// (names inferred) Message type 0xDB53383B, size 0x38, allocated from the
// pool at 0x00B6360C (lock 0x00B63618). A second interface sits at +0x2C
// (vtable 0x00AD7580): the three IUnknown slots plus a flag and a pointer
// accessor; the data live at +0x30 / +0x34.
class cIMsgData129
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual bool GetFlag() const = 0;
	virtual void *GetPtr() const = 0;

	class cSndMessage129 &GetOwner();   // 0x0096BA27
};

struct cSndPool129
{
	void *Alloc();          // 0x005E16E0
	void Free(void *p);     // 0x005FE8D0
};
extern cSndPool129 gSndPool129;           // 0x00B6360C
extern cRZCriticalSection gSndPoolLock129;   // 0x00B63618
void *operator new(unsigned int size);    // 0x005E55E0
void operator delete(void *p);            // 0x005E5620

class cSndMessage129 : public cRZMessage2Standard, public cIMsgData129
{
public:
	cSndMessage129();
	cSndMessage129(void *ptr, uint32_t v1, uint32_t v2, uint32_t v3, uint32_t v4);
	~cSndMessage129();

	void SetTypeC(uint32_t t);        // 0x009132DB (the base methods, called directly)
	void SetData1C(uint32_t v);       // 0x00913322
	void SetData2C(uint32_t v);       // 0x00913330
	void SetData3C(uint32_t v);       // 0x0091333E
	void SetData4C(uint32_t v);       // 0x0091334C

	static void *operator new(unsigned int size);
	static void operator delete(void *p, unsigned int size);

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool GetFlag() const;
	virtual void *GetPtr() const;

	// the pointer slots of the base are switched off in this message
	virtual void *GetVoid1() const { return 0; }
	virtual void SetVoid1(void *) {}
	virtual void *GetVoid2() const { return 0; }
	virtual void SetVoid2(void *) {}
	virtual void *GetVoid3() const { return 0; }
	virtual void SetVoid3(void *) {}
	virtual void *GetVoid4() const { return 0; }
	virtual void SetVoid4(void *) {}
	virtual bool GetHasIGZUnknown() const { return false; }
	virtual bool GetHasExtra() const { return false; }
	virtual void SetExtra(cIGZSerializable *) {}

	void *ptr;
	bool flag;
};

#pragma code_seg(".text$0096BA10")
cSndMessage129::~cSndMessage129()
{
}

#pragma code_seg(".text$0096BA27")
cSndMessage129 &cIMsgData129::GetOwner()
{
	return *(cSndMessage129 *)((char *)this - 0x2C);
}

#pragma code_seg(".text$0096BA6D")
cSndMessage129::cSndMessage129(void *p, uint32_t v1, uint32_t v2, uint32_t v3, uint32_t v4)
{
	SetTypeC(0xDB53383B);
	ptr = p;
	flag = true;
	SetData1C(v1);
	SetData2C(v2);
	SetData3C(v3);
	SetData4C(v4);
}

#pragma code_seg(".text$0096BAD1")
void *cSndMessage129::operator new(unsigned int size)
{
	if (size == 0x38)
	{
		cRZCriticalSectionHolder lock(gSndPoolLock129);
		return gSndPool129.Alloc();
	}
	return ::operator new(size);
}

#pragma code_seg(".text$0096BB0E")
cSndMessage129::cSndMessage129()
	: ptr(0)
{
	flag = false;
	SetTypeC(0xDB53383B);
}

#pragma code_seg(".text$0096BB42")
void cSndMessage129::operator delete(void *p, unsigned int size)
{
	if (p)
	{
		if (size == 0x38)
		{
			cRZCriticalSectionHolder lock(gSndPoolLock129);
			gSndPool129.Free(p);
		}
		else
			::operator delete(p);
	}
}
#pragma code_seg()
