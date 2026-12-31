#include <string.h>
#include <string>
#include "cRZString.h"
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
#include <new>
void RZSTLFree(void *);
void *RZSTLAlloc(uint32_t);
#define VF(t, o) (*(t *)((char *)this + (o)))
struct cIMemSvc : Fill<3>
{
	virtual void *Alloc(uint32_t n) = 0;   // 3
	virtual void Free(void *p) = 0;        // 4
};
extern cIMemSvc *gMemSvc8B2;  // 0x00B5C42C (name inferred)
typedef cSvcP<cIMemSvc, 0x3ae4beab, 0x3ae4bea3> cMemSvcP;
struct cIUnk2 { virtual bool qi(uint32_t, void **); virtual uint32_t AddRef(); virtual uint32_t Release(); };

__forceinline void FreeNode2(void *p)
{
	if (!gMemSvc8B2)
	{
		cMemSvcP s;
		gMemSvc8B2 = s;
	}
	gMemSvc8B2->Free(p);
}

struct Obj20 { int f0; cRZString s4; int f18; char f1c; cRZString s20; Obj20(); Obj20(const Obj20 &o); };
struct Obj21 { cRZString s0; int f14; cRZString s18; int f2c; Obj21(); Obj21(const Obj21 &o); };
struct Obj22 { cRZString s0; cRZString s14; cRZString s28; cRZAutoRefCount<cIUnk2> f3c; int f40; Obj22(); Obj22(const Obj22 &o); };

struct N20 { N20 *next, *prev; Obj20 d; };
struct N21 { N21 *next, *prev; Obj21 d; };
struct N22 { N22 *next, *prev; Obj22 d; };
struct It20 { N20 *node; It20(N20 *n) : node(n) {} };
struct sAlloc { sAlloc() {} };
struct L20 { N20 *head; L20(const sAlloc &a); It20 erase(It20 p); __declspec(noinline) void clear(); __declspec(noinline) ~L20(); __declspec(noinline) N20 *NewNode(const Obj20 &o); };
struct L22 { N22 *head; __declspec(noinline) void clear(); };
struct L21 { N21 *head; __declspec(noinline) void clear(); };

#pragma code_seg(".text$008B0520")
Obj20::Obj20() : f0(-1), f18(-1), f1c(1) {}
#pragma code_seg(".text$008B0590")
Obj21::Obj21() : f14(-1), f2c(-1) {}
#pragma code_seg(".text$008B0600")
Obj22::Obj22() : f40(-1) {}
#pragma code_seg(".text$008B17C0")
Obj20::Obj20(const Obj20 &o) : f0(o.f0), s4(o.s4), f18(o.f18), f1c(o.f1c), s20(o.s20) {}
#pragma code_seg(".text$008B1840")
Obj22::Obj22(const Obj22 &o) : s0(o.s0), s14(o.s14), s28(o.s28), f3c(o.f3c.p), f40(o.f40) {}
#pragma code_seg(".text$008B18F0")
Obj21::Obj21(const Obj21 &o) : s0(o.s0), f14(o.f14), s18(o.s18), f2c(o.f2c) {}
#pragma code_seg(".text$008B1540")
It20 L20::erase(It20 p)
{
	N20 *n = p.node;
	N20 *prev = n->prev;
	N20 *next = n->next;
	prev->next = next;
	next->prev = prev;
	n->d.~Obj20();
	FreeNode2(n);
	return It20(next);
}
#pragma code_seg(".text$008B15E0")
void L20::clear()
{
	N20 *c = head->next;
	while (c != head)
	{
		N20 *n = c;
		c = c->next;
		n->d.~Obj20();
		FreeNode2(n);
	}
	head->next = head;
	head->prev = head;
}
#pragma code_seg(".text$008B1690")
void L22::clear()
{
	N22 *c = head->next;
	while (c != head)
	{
		N22 *n = c;
		c = c->next;
		n->d.~Obj22();
		RZSTLFree(n);
	}
	head->next = head;
	head->prev = head;
}
#pragma code_seg(".text$008B1710")
void L21::clear()
{
	N21 *c = head->next;
	while (c != head)
	{
		N21 *n = c;
		c = c->next;
		n->d.~Obj21();
		RZSTLFree(n);
	}
	head->next = head;
	head->prev = head;
}
#pragma code_seg(".text$008B1D00")
L20::~L20()
{
	clear();
	FreeNode2(head);
}
#pragma code_seg(".text$008B1F30")
N20 *L20::NewNode(const Obj20 &o)
{
	if (!gMemSvc8B2)
	{
		cMemSvcP s;
		gMemSvc8B2 = s;
	}
	N20 *n = (N20 *)gMemSvc8B2->Alloc(0x3c);
	if (&n->d)
		new (&n->d) Obj20(o);
	return n;
}

struct sInfo
{
	cRZAutoRefCount<cIUnk2> f0;
	cRZString s4, s18, s2c;
	int f40, f44;
	char b48, b49;
	int f4c;
	L20 l50;
	sInfo();
	~sInfo();
};
#pragma code_seg(".text$008B2250")
sInfo::~sInfo() {}
#pragma code_seg(".text$008B3200")
sInfo::sInfo() : f40(0), f44(0), b48(0), b49(0), f4c(-1), l50(sAlloc()) {}

struct Obj13;
struct Obj { void ctorGen(); Obj13 *f99AF6E(); };
struct Obj13
{
	Obj13 *Body8B2BD0();
};
#pragma code_seg(".text$008B2BD0")
Obj13 *Obj13::Body8B2BD0()
{
	L22 &l = FLD(L22, 0x150);
	FLD(uint32_t, 0) = 0xac88a0;
	FLD(uint32_t, 0xd8) = 0xac8820;
	FLD(uint32_t, 0x128) = 0xac8810;
	l.clear();
	if (l.head)
		RZSTLFree(l.head);
	if (FLD(cIUnk2 *, 0x148)) FLD(cIUnk2 *, 0x148)->Release();
	if (FLD(cIUnk2 *, 0x144)) FLD(cIUnk2 *, 0x144)->Release();
	if (FLD(cIUnk2 *, 0x140)) FLD(cIUnk2 *, 0x140)->Release();
	if (FLD(cIUnk2 *, 0x13c)) FLD(cIUnk2 *, 0x13c)->Release();
	if (FLD(cIUnk2 *, 0x134)) FLD(cIUnk2 *, 0x134)->Release();
	if (FLD(cIUnk2 *, 0x130)) FLD(cIUnk2 *, 0x130)->Release();
	if (FLD(cIUnk2 *, 0x12c)) FLD(cIUnk2 *, 0x12c)->Release();
	return ((Obj *)this)->f99AF6E();
}

struct RbNode { int color; RbNode *parent, *left, *right; };
struct Obj12;
struct ObjB { void ctorSS(uint32_t a, int b); Obj12 *dtorBase(); };
struct cNew4c { cNew4c(); char pad_0xad[0x4c]; };
struct sMap { RbNode *header; uint32_t count; };
template <int N, class B> struct Pad : Pad<N - 1, B> { virtual void f(Idx<N>, B *) = 0; };
template <class B> struct Pad<0, B> : B {};
struct sIntVec { int *b, *e, *cap; };
extern cIMemSvc *gMemSvc8B;   // 0x00B5C430 (name inferred)
struct cM0 { virtual void s0() = 0; };
struct cM9 : Pad<8, cM0> { virtual void s9(int key) = 0; };
struct cM10 : cM9 { virtual void s10(int key) = 0; };
struct cM19 : Pad<8, cM10> { virtual void s19(sIntVec *v) = 0; };
struct Obj12 : cM19
{
	void Notify8AEBC0(int key, uint32_t id, int n);
	int fn8B1180(int key);
	int fn8B1290(int key);
};
__forceinline void FreeNode1(void *p)
{
	if (!gMemSvc8B)
	{
		cMemSvcP s;
		gMemSvc8B = s;
	}
	gMemSvc8B->Free(p);
}
#pragma code_seg(".text$008B07C0")
cNew4c::cNew4c()
{
	char *base = (char *)this + 4;
	FLD(uint32_t, 0) = 0xac7368;
	((ObjB *)base)->ctorSS(0x4bd10133, (int)0xfff0bdc1);
	VF(uint32_t, 0) = 0xac8710;
	*(uint32_t *)base = 0xac86dc;
	((uint32_t *)this)[2] = 0xac86c4;
	((uint32_t *)this)[0x20 / 4] = 0;
	((uint8_t *)this)[0x24] = 0;
	((uint32_t *)this)[0x28 / 4] = 0;
	((uint32_t *)this)[0x2c / 4] = 0;
	((uint32_t *)this)[0x30 / 4] = -1;
	((uint32_t *)this)[0x34 / 4] = 0;
	((uint32_t *)this)[0x38 / 4] = 0;
	sMap &m = ((sMap *)((char *)this + 0x3c))[0];
	m.header = 0;
	m.header = (RbNode *)RZSTLAlloc(0x18);
	m.count = 0;
	*(char *)m.header = 0;
	m.header->parent = 0;
	m.header->left = m.header;
	m.header->right = m.header;
	((uint32_t *)this)[0x48 / 4] = 0;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/game/cGZLuaScriptServer/LuaDbgTypes80.cpp
