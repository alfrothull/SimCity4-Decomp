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

struct cBrowserString_008F736E
{
	uint8_t data[0x14];
	void Construct();   // 0x00578390
	__forceinline cBrowserString_008F736E() { Construct(); }
	void CopyFrom_008F736E(const cBrowserString_008F736E &o, uint32_t pos, uint32_t cnt);   // 0x00408BE0 (cRZString's copy constructor)
	__forceinline cBrowserString_008F736E(const cBrowserString_008F736E &o) { CopyFrom_008F736E(o, 0, (uint32_t)-1); }
	~cBrowserString_008F736E();  // 0x00414250 (cRZString's)
	cBrowserString_008F736E &operator=(const cBrowserString_008F736E &o);   // 0x00424380 (cRZString's)
};
// std::string whose copy constructor is the game-code copy (0x00408A20)
struct sStr30_008F736E : public std::string
{
	sStr30_008F736E() {}
	sStr30_008F736E(const sStr30_008F736E &o);
	sStr30_008F736E &operator=(const sStr30_008F736E &o);   // 0x00408C40
};
// element of the lists at +0x3c/+0x40 (0x50 bytes; names inferred)
struct sElem_008F736E
{
	sElem_008F736E();
	sElem_008F736E(const sElem_008F736E &o);
	~sElem_008F736E();
	sElem_008F736E &operator=(const sElem_008F736E &o);
	uint32_t a;
	uint32_t kind;
	cBrowserString_008F736E s8_008F736E;
	int i1c, i20, i24, i28;
	char b2c;
	sStr30_008F736E s30;
	int k3c, i40, i44, i48, i4c;
};

class cHtmlCell_008F736E;
typedef std::list<cHtmlCell_008F736E *> L2_008F736E;
struct cObjB_008F736E { char pad_0xad[0xe8]; cObjB_008F736E(); void F81cc10_008F736E(int a); virtual void v0_008F736E(); virtual void v1_008F736E(); virtual void v2_008F736E(); virtual void v3(); virtual void v4(); void F817a40_008F736E(int a); };   // 0x00817A40

// ---- f56 additions: the service object itself (this = the +0 subobject) ----
class cIGZMessage2Std_008F736E
{
public:
	virtual void v0_008F736E(); virtual uint32_t AddRef(); virtual uint32_t Release();
	virtual void Create(); virtual uint32_t GetType_008F736E(); virtual void SetType_008F736E(uint32_t t);
	virtual void v6_008F736E(); virtual void v7_008F736E(); virtual void v8_008F736E(); virtual void v9(); virtual void v10_008F736E(); virtual void v11_008F736E();
	virtual void SetVoid1_008F736E(void *p);          // 12 (+0x30)
	virtual void v13_008F736E(); virtual void v14_008F736E(); virtual void *GetVoid2_008F736E();
	virtual void SetData2_008F736E(int v);            // 16 (+0x40)
	virtual void SetVoid2_008F736E(void *p);          // 17 (+0x44)
	virtual void v18_008F736E(); virtual void v19_008F736E(); virtual void *GetVoid3_008F736E(); virtual void v21_008F736E();
	virtual void SetVoid3_008F736E(void *p);          // 22 (+0x58)
	virtual void v23_008F736E(); virtual void v24_008F736E(); virtual void v25_008F736E();
};

struct cObjQ_008F736E { char pad_0xad[0x1c]; int f1c; bool F819170_008F736E(int id, std::string *s, unsigned idx); };   // 0x00819170
struct cIfB_008F736E
{
	virtual void w0_008F736E(); virtual void w1_008F736E(); virtual void w2_008F736E(); virtual void w3_008F736E(); virtual void w4_008F736E(); virtual void w5_008F736E();
	virtual void w6_008F736E(); virtual void w7_008F736E(); virtual void w8_008F736E();
	virtual void w9_008F736E(std::string *s, void *p);
};
struct cObjP_008F736E { cRZString &F8238D0(); };   // 0x008238D0
bool F918417_008F736E(const cRZString &in, cRZString &out);   // 0x00918417
struct cEIf4_008F736E { virtual void i4_0_008F736E(); };
struct cEIf8_008F736E { virtual void i8_0_008F736E(); };
struct cEPrimary_008F736E
{
	virtual bool QueryInterface(uint32_t iid, void **out);   // 0x008F687D
	virtual uint32_t AddRef();                               // 0x008F68C6
	virtual uint32_t Release();
	virtual bool DoMessage(cIGZMessage2Std_008F736E *msg);            // 0x008F698B
	virtual void v4(); virtual void v5_008F736E(); virtual void v6_008F736E(); virtual void v7_008F736E(); virtual void v8_008F736E(); virtual bool v9(cObjP_008F736E *o, int *out);
	virtual bool v10_008F736E(cObjQ_008F736E *o);
	virtual bool v11_008F736E(cIGZMessage2Std_008F736E *m); virtual bool v12_008F736E(cIGZMessage2Std_008F736E *m); virtual bool v13_008F736E(cIGZMessage2Std_008F736E *m); virtual bool v14_008F736E(cIGZMessage2Std_008F736E *m);
	virtual void v15_008F736E(cIGZMessageServer2 *srv, sElem_008F736E *e);     // 0x008F6A9A
	virtual void v16_008F736E(cIGZMessageServer2 *srv, void *a, void *b);   // 0x008F6B15
};
struct cObjC2_008F736E { char pad_0xad[0x48]; cObjC2_008F736E(); virtual void c0_008F736E(); virtual void c1_008F736E(); virtual void c2_008F736E(); void F8120b0_008F736E(int a); };
struct cNetCacheX_008F736E { cNetCacheX_008F736E(); virtual void c0_008F736E(); virtual void c1_008F736E(); virtual void c2_008F736E(); virtual void c3_008F736E(); virtual void c4_008F736E(); char pad_0xad[0x58]; };   // 0x008FD389
struct cJarX_008F736E { cJarX_008F736E(); virtual void c0_008F736E(); virtual void c1_008F736E(); virtual void c2_008F736E(); virtual void c3_008F736E(); virtual void c4_008F736E(); virtual void c5_008F736E(); virtual void c6_008F736E(); virtual void c7_008F736E(); virtual void c8_008F736E(); virtual void c9_008F736E(std::string *s, void *p); char pad_0xad[0x38]; };   // 0x008F9BAD
class cE_008F736E : public cEPrimary_008F736E, public cEIf4_008F736E, public cEIf8_008F736E
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual bool DoMessage(cIGZMessage2Std_008F736E *msg);
	virtual void v15_008F736E(cIGZMessageServer2 *srv, sElem_008F736E *e);
	virtual void v16_008F736E(cIGZMessageServer2 *srv, void *a, void *b);
	virtual bool v11_008F736E(cIGZMessage2Std_008F736E *m);
	virtual bool v13_008F736E(cIGZMessage2Std_008F736E *m);
	virtual bool v10_008F736E(cObjQ_008F736E *o);
	virtual bool v9(cObjP_008F736E *o, int *out);
	char pad_0xc[0x30 - 0xc];
	cRZCriticalSection cs;
	cIfB_008F736E *m38;
	void *p3c;
	std::list<sElem_008F736E> l3c;
	std::list<sElem_008F736E> l40;
	bool b48, b49;
	char pad_0xad4a[2];
	cNetCacheX_008F736E *m4c;
	cObjB_008F736E *m50;
	cObjC2_008F736E *m54;
	cJarX_008F736E *m58;
	L2_008F736E l5c;
	void Dtor_008F736E();   // 0x008F8992 (the body of the destructor)
	cE_008F736E *SDel_008F736E(unsigned flags);   // 0x008F8C3E
	cE_008F736E *Ctor_008F736E();   // 0x008F9BED
};

#pragma code_seg(".text$008F736E")
bool cE_008F736E::v9(cObjP_008F736E *o, int *out)
{
    cRZString s(o->F8238D0());
    cRZString t;
    *out = 3;
    bool r = true;
    if (F918417_008F736E(s, t))
    {
        t.MakeLower();
        if (t == ".html" || t == ".htm")
            *out = 1;
        else if (t == ".shtml" || t == ".asp" || t == ".plg")
            *out = 1;
    }
    return r;
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
