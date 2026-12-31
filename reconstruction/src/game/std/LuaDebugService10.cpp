#include "cIGZFramework.h"
#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};

struct lua_State { char pad_0xad0[0x10]; void *l_G; char pad_0x14[0x2e - 0x14]; unsigned short nCcalls; };
typedef int (*lua_CFunction)(lua_State *L);

struct sDbgCtx { char pad_0xad[0x49]; char flag; char pad_0xad2[2]; int line; };

// cSCLua slots (see LuaThreads.cpp)
class cSCLua : public Fill<4>
{
public:
	virtual lua_State *GetContext() = 0;      // 4
	virtual sDbgCtx *GetUserContext() = 0;          // 5
	virtual void s6() = 0; virtual void s7() = 0; virtual void s8() = 0; virtual void s9() = 0;
	virtual int V10() = 0;
	virtual void s11() = 0; virtual void s12() = 0; virtual void s13() = 0;
	virtual int GetTop() = 0;               // 14
	virtual void SetTop(int idx) = 0;       // 15
	virtual void PushValue(int idx) = 0;    // 16
	virtual void Remove(int idx) = 0;       // 17
	virtual void Insert(int idx) = 0;       // 18
	virtual void Pop(int n) = 0;            // 19
	virtual void s20() = 0; virtual void s21() = 0; virtual void s22() = 0;
	virtual int Type(int idx) = 0;          // 23
	virtual void s24() = 0; virtual void s25() = 0; virtual void s26() = 0; virtual void s27() = 0;
	virtual void s28() = 0; virtual void s29() = 0; virtual void s30() = 0; virtual void s31() = 0;
	virtual void s32() = 0; virtual void s33() = 0; virtual void s34() = 0; virtual void s35() = 0;
	virtual void s36() = 0; virtual void s37() = 0; virtual void s38() = 0; virtual void s39() = 0;
	virtual void s40() = 0; virtual void s41() = 0; virtual void s42() = 0; virtual void s43() = 0;
	virtual void s44() = 0; virtual void s45() = 0; virtual void s46() = 0; virtual void s47() = 0;
	virtual void PushNil() = 0; virtual void s49() = 0; virtual void s50() = 0;
	virtual void PushString(const char *s) = 0;                    // 51
	virtual void PushCClosure(lua_CFunction fn, int n) = 0;        // 52
	virtual void s53() = 0;
	virtual void PushLightUserData(void *p) = 0;                   // 54
	virtual void *NewUserData(unsigned sz) = 0;                    // 55
	virtual void PushNewTable() = 0;                                   // 56
	virtual void s57() = 0;
	virtual void RawGet(int idx) = 0;                              // 58
	virtual void s59() = 0; virtual void s60() = 0; virtual void s61() = 0; virtual void s62() = 0;
	virtual void s63() = 0; virtual void s64() = 0;
	virtual void RawSet(int idx) = 0;                              // 65
	virtual void s66() = 0; virtual void s67() = 0;
	virtual void SetMetaTable(int idx) = 0;                        // 68
};

inline cSCLua *LuaHostOf(lua_State *L) { return ((cSCLua **)L)[-1]; }

cIGZFramework *RZGetFramework();

#include "cRZAutoRefCount.h"

template <class T, uint32_t iid, uint32_t srv>
struct cSvcP
{
	T *p;
	cSvcP() : p(0)
	{
		cIGZFramework *f = RZGetFramework();
		if (f)
			f->GetSystemService(srv, iid, (void **)&p);
	}
	~cSvcP();
	operator T *() const { return p; }
};
struct cIUnk2 { virtual bool qi(uint32_t, void **); virtual uint32_t AddRef(); virtual uint32_t Release(); };
struct cIStr : Fill<13> { virtual void Copy(void *dst) = 0; };
struct sInfo
{
	cIUnk2 *f0;
	char s4[0x14];
	char s18[0x28];
	uint32_t f40, f44;
	char b48, b49;
};
struct cMapNode { char pad_0xad[0x14]; sInfo *value; };
struct cMapIt { cMapNode *node; };
struct cDbgMap
{
	cDbgMap *header;
	cMapIt find(const int &k);
};

struct cIMemSvc : Fill<3>
{
	virtual void *Alloc(uint32_t n) = 0;   // 3
	virtual void Free(void *p) = 0;        // 4
};
extern cIMemSvc *gMemSvc8B;   // 0x00B5C430 (name inferred)
extern cIMemSvc *gMemSvc8B2;  // 0x00B5C42C (name inferred)
typedef cSvcP<cIMemSvc, 0x3ae4beab, 0x3ae4bea3> cMemSvcP;

struct Node3c { Node3c *next, *prev; char pad_0x8[0x3c - 8]; };

struct Obj11
{
	Obj11 *fn8B02B0(int);
	bool GetScriptInfo(int key, cIUnk2 **o1, cIStr *s1, cIStr *s2, uint32_t *o5, uint32_t *o6, char *o7);
	char GetScriptAutoYieldEnabled(int key);
	bool SetScriptAutoYieldEnabled(int key, bool v);
};

#pragma code_seg(".text$008B0160")
void __stdcall Free8B0160(void *p, int)
{
	if (!gMemSvc8B)
	{
		cMemSvcP s;
		gMemSvc8B = s;
	}
	gMemSvc8B->Free(p);
}

#pragma code_seg(".text$008B02B0")
Obj11 *Obj11::fn8B02B0(int)
{
	FLD(Node3c *, 0) = 0;
	if (!gMemSvc8B2)
	{
		cMemSvcP s;
		gMemSvc8B2 = s;
	}
	Node3c *h = (Node3c *)gMemSvc8B2->Alloc(0x3c);
	h->next = h;
	h->prev = h;
	FLD(Node3c *, 0) = h;
	return this;
}

#pragma code_seg(".text$008B0410")
bool Obj11::GetScriptInfo(int key, cIUnk2 **o1, cIStr *s1, cIStr *s2, uint32_t *o5, uint32_t *o6, char *o7)
{
	cDbgMap *m = &FLD(cDbgMap, 0x3c);
	cMapIt it = m->find(key);
	if (it.node != (cMapNode *)m->header)
	{
	sInfo *info = it.node->value;
	if (o1)
	{
		*o1 = info->f0;
		if (info->f0)
			info->f0->AddRef();
	}
	if (s1)
		s1->Copy(info->s4);
	if (s2)
		s2->Copy(info->s18);
	if (o5)
		*o5 = info->f40;
	if (o6)
		*o6 = info->f44;
	if (o7)
		*o7 = info->b48;
	return true;
	}
	return false;
}

#pragma code_seg(".text$008B04A0")
char Obj11::GetScriptAutoYieldEnabled(int key)
{
	cDbgMap *m = &FLD(cDbgMap, 0x3c);
	cMapIt it = m->find(key);
	if (it.node != (cMapNode *)m->header)
		return it.node->value->b49;
	return 0;
}

#pragma code_seg(".text$008B04E0")
bool Obj11::SetScriptAutoYieldEnabled(int key, bool v)
{
	cDbgMap *m = &FLD(cDbgMap, 0x3c);
	cMapIt it = m->find(key);
	if (it.node != (cMapNode *)m->header)
	{
		it.node->value->b49 = v;
		return true;
	}
	return false;
}
#pragma code_seg()
