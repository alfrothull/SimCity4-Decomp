#include <string.h>
#include <string>
#include <list>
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

struct N20 { N20 *next, *prev; Obj20 d; };
struct It20 { N20 *node; It20(N20 *n) : node(n) {} };
struct sAlloc { sAlloc() {} };
struct L20 { N20 *head; L20(const sAlloc &a); It20 erase(It20 p); __declspec(noinline) void clear(); __declspec(noinline) ~L20(); __declspec(noinline) N20 *NewNode(const Obj20 &o); };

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

struct tRbNode { int color; tRbNode *parent, *left, *right; };
struct Obj12;
struct sMap { tRbNode *header; uint32_t count; };
struct cMapNode { char pad_0xad[0x14]; sInfo *value; };
struct cMapIt { cMapNode *node; };
struct cDbgMap { cDbgMap *header; cMapIt find(const int &k); };
template <int N, class B> struct Pad : Pad<N - 1, B> { virtual void f(Idx<N>, B *) = 0; };
template <class B> struct Pad<0, B> : B {};
struct sIntVec { int *b, *e, *cap; };
struct cIObj7 : Fill<7> { virtual void v7(int a) = 0; };
struct cIObj10 : Fill<10> { virtual int v10() = 0; };
tRbNode *__cdecl RbRebalanceForErase(tRbNode *node, tRbNode **root, tRbNode **leftmost, tRbNode **rightmost);   // 0x0040DAF0
void __cdecl RZFreeF83(void *p);   // 0x005E5620 (operator delete)
extern cIMemSvc *gMemSvc8B;   // 0x00B5C430 (name inferred)
struct cM0 { virtual void s0() = 0; };
struct cM9 : Pad<8, cM0> { virtual void s9(int key) = 0; };
struct cM10 : cM9 { virtual void s10(int key) = 0; };
struct cM19 : Pad<8, cM10> { virtual void s19(sIntVec *v) = 0; };
struct Obj12 : cM19
{
	void Notify8AEBC0(int key, uint32_t id, int n);
	bool fn8B4210(int key, const cIGZString *name, L20 *out);
	bool fn8B22B0(int key);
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

#pragma code_seg(".text$008B1180")
int Obj12::fn8B1180(int key)
{
	if (key == -1)
	{
		sIntVec v;
		v.b = 0; v.e = 0; v.cap = 0;
		s19(&v);
		uint32_t n = v.e - v.b;
		for (uint32_t i = 0; i < n; i++)
			s9(v.b[i]);
		if (v.b)
			FreeNode1(v.b);
		return 1;
	}
	{
	cDbgMap *m = &FLD(cDbgMap, 0x3c);
	int k = key;
	cMapIt it = m->find(k);
	if (it.node != (cMapNode *)m->header)
	{
		sInfo *info = it.node->value;
		if (++info->f40 == 1)
			Notify8AEBC0(key, 0xebaaf9be, info->f40);
		return info->f40;
	}
	return 0;
	}
}
#pragma code_seg(".text$008B1290")
int Obj12::fn8B1290(int key)
{
	if (key == -1)
	{
		sIntVec v;
		v.b = 0; v.e = 0; v.cap = 0;
		s19(&v);
		uint32_t n = v.e - v.b;
		for (uint32_t i = 0; i < n; i++)
			s10(v.b[i]);
		if (v.b)
			FreeNode1(v.b);
		return 1;
	}
	{
	cDbgMap *m = &FLD(cDbgMap, 0x3c);
	int k = key;
	cMapIt it = m->find(k);
	if (it.node != (cMapNode *)m->header)
	{
		sInfo *info = it.node->value;
		if (--info->f40 == 0)
		{
			Notify8AEBC0(key, 0xebaaf9be, 0);
			info->f44++;
		}
		return info->f40;
	}
	return 0;
	}
}
#pragma code_seg(".text$008B22B0")
bool Obj12::fn8B22B0(int key)
{
	bool r = false;
	cDbgMap *m = &FLD(cDbgMap, 0x3c);
	cMapIt it = m->find(key);
	if (it.node != (cMapNode *)m->header)
	{
		sInfo *info = it.node->value;
		cIObj7 *svc = FLD(cIObj7 *, 0x34);
		svc->v7(((cIObj10 *)info->f0.p)->v10());
		Notify8AEBC0(((cIObj10 *)info->f0.p)->v10(), 0xcba990d3, 0);
		info->f0 = 0;
		info->~sInfo();
		RZFreeF83(info);
		tRbNode *h = (tRbNode *)m->header;
		tRbNode *n = RbRebalanceForErase((tRbNode *)it.node, &h->parent, &h->left, &h->right);
		if (n)
			RZSTLFree(n);
		((sMap *)m)->count--;
		r = true;
	}
	return r;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/game/cGZLuaScriptServer/LuaDbg92b.cpp
