// flags: o1
// Small methods of a browser-side service class (vtable 0x00ACCE48; inferred).
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cRZString.h"
#include "cIGZMessageServer2.h"

class cRZCriticalSection
{
public:
	cRZCriticalSection();   // 0x00930B91
	virtual ~cRZCriticalSection();
	virtual uint32_t Lock();
	virtual uint32_t Unlock();
private:
	void *platformData;
};

struct cBrowserString
{
	uint8_t data[0x14];
	void Construct();   // 0x00578390
	__forceinline cBrowserString() { Construct(); }
	void CopyFrom(const cBrowserString &o, uint32_t pos, uint32_t cnt);   // 0x00408BE0 (cRZString's copy constructor)
	__forceinline cBrowserString(const cBrowserString &o) { CopyFrom(o, 0, (uint32_t)-1); }
	~cBrowserString();  // 0x00414250 (cRZString's)
	cBrowserString &operator=(const cBrowserString &o);   // 0x00424380 (cRZString's)
};
// std::string whose copy constructor is the game-code copy (0x00408A20)
struct sStr30 : public std::string
{
	sStr30() {}
	sStr30(const sStr30 &o);
	sStr30 &operator=(const sStr30 &o);   // 0x00408C40
};
// element of the lists at +0x3c/+0x40 (0x50 bytes; names inferred)
struct sElem
{
	sElem();
	sElem(const sElem &o);
	~sElem();
	sElem &operator=(const sElem &o);
	uint32_t a;
	uint32_t kind;
	cBrowserString s8;
	int i1c, i20, i24, i28;
	char b2c;
	sStr30 s30;
	int k3c, i40, i44, i48, i4c;
};

class cHtmlCell;
typedef std::list<cHtmlCell *> L2;
struct cObjB { char pad_0xad[0xe8]; cObjB(); void F81cc10(int a); virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); void F817a40(int a); };   // 0x00817A40

// ---- f56 additions: the service object itself (this = the +0 subobject) ----
class cIGZMessage2
{
public:
	virtual void v0(); virtual uint32_t AddRef(); virtual uint32_t Release();
	virtual void Create(); virtual uint32_t GetType(); virtual void SetType(uint32_t t);
	virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
	virtual void SetVoid1(void *p);          // 12 (+0x30)
	virtual void v13(); virtual void v14(); virtual void *GetVoid2();
	virtual void SetData2(int v);            // 16 (+0x40)
	virtual void SetVoid2(void *p);          // 17 (+0x44)
	virtual void v18(); virtual void v19(); virtual void *GetVoid3(); virtual void v21();
	virtual void SetVoid3(void *p);          // 22 (+0x58)
	virtual void v23(); virtual void v24(); virtual void v25();
};
class cRZMessage2Standard : public cIGZMessage2
{
public:
	static void *operator new(size_t size);   // 0x009133DA
	cRZMessage2Standard();                    // 0x009134D6
	uint8_t data[0x2C - 4];
};
template <class T> class cRefB
{
public:
	cRefB(T *q);   // 0x004F20C0

	T *operator->() const { return p; }
	operator T *() const { return p; }
	T *p;
};

struct cObjQ { char pad_0xad[0x1c]; int f1c; bool F819170(int id, std::string *s, unsigned idx); };   // 0x00819170
struct cIfB
{
	virtual void w0(); virtual void w1(); virtual void w2(); virtual void w3(); virtual void w4(); virtual void w5();
	virtual void w6(); virtual void w7(); virtual void w8();
	virtual void w9(std::string *s, void *p);
};
struct cObjP { cRZString &F8238D0(); };   // 0x008238D0
struct cEIf4 { virtual void i4_0(); };
struct cEIf8 { virtual void i8_0(); };
struct cEPrimary
{
	virtual bool QueryInterface(uint32_t iid, void **out);   // 0x008F687D
	virtual uint32_t AddRef();                               // 0x008F68C6
	virtual uint32_t Release();
	virtual bool DoMessage(cIGZMessage2 *msg);            // 0x008F698B
	virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual bool v9(cObjP *o, int *out);
	virtual bool v10(cObjQ *o);
	virtual bool v11(cIGZMessage2 *m); virtual bool v12(cIGZMessage2 *m); virtual bool v13(cIGZMessage2 *m); virtual bool v14(cIGZMessage2 *m);
	virtual void v15(cIGZMessageServer2 *srv, sElem *e);     // 0x008F6A9A
	virtual void v16(cIGZMessageServer2 *srv, void *a, void *b);   // 0x008F6B15
};
struct cObjC2 { char pad_0xad[0x48]; cObjC2(); virtual void c0(); virtual void c1(); virtual void c2(); void F8120b0(int a); };
struct cNetCacheX { cNetCacheX(); virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3(); virtual void c4(); char pad_0xad[0x58]; };   // 0x008FD389
struct cJarX { cJarX(); virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3(); virtual void c4(); virtual void c5(); virtual void c6(); virtual void c7(); virtual void c8(); virtual void c9(std::string *s, void *p); char pad_0xad[0x38]; };   // 0x008F9BAD
class cE : public cEPrimary, public cEIf4, public cEIf8
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual bool DoMessage(cIGZMessage2 *msg);
	virtual void v15(cIGZMessageServer2 *srv, sElem *e);
	virtual void v16(cIGZMessageServer2 *srv, void *a, void *b);
	virtual bool v11(cIGZMessage2 *m);
	virtual bool v13(cIGZMessage2 *m);
	virtual bool v10(cObjQ *o);
	virtual bool v9(cObjP *o, int *out);
	char pad_0xc[0x30 - 0xc];
	cRZCriticalSection cs;
	cIfB *m38;
	void *p3c;
	std::list<sElem> l3c;
	std::list<sElem> l40;
	bool b48, b49;
	char pad_0xad4a[2];
	cNetCacheX *m4c;
	cObjB *m50;
	cObjC2 *m54;
	cJarX *m58;
	L2 l5c;
	void Dtor();   // 0x008F8992 (the body of the destructor)
	cE *SDel(unsigned flags);   // 0x008F8C3E
	cE *Ctor();   // 0x008F9BED
};

#pragma code_seg(".text$008F6A9A")
void cE::v15(cIGZMessageServer2 *srv, sElem *e)
{
	cRefB<cIGZMessage2> ref(new cRZMessage2Standard);
	cIGZMessage2 *msg;
	msg = *(cIGZMessage2 * volatile *)&ref.p;
	msg->SetType(0x75758483);
	msg->SetVoid1((cEIf4 *)this);
	msg->SetData2(e->i1c != 0);
	msg->SetVoid3(e);
	srv->MessageSend(msg);
	msg->Release();
}

#pragma code_seg(".text$008F6B15")
void cE::v16(cIGZMessageServer2 *srv, void *a, void *b)
{
	cRefB<cIGZMessage2> ref(new cRZMessage2Standard);
	cIGZMessage2 *msg;
	msg = *(cIGZMessage2 * volatile *)&ref.p;
	msg->SetType(0x75758484);
	msg->SetVoid1((cEIf4 *)this);
	msg->SetVoid2(b);
	msg->SetVoid3(a);
	srv->MessageSend(msg);
	msg->Release();
}
#pragma code_seg()
