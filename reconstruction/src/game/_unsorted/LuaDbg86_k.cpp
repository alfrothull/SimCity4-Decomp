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
#define VF(t, o) (*(t *)((char *)this + (o)))
struct cIMemSvc : Fill<3>
{
	virtual void *Alloc(uint32_t n) = 0;   // 3
	virtual void Free(void *p) = 0;        // 4
};
extern cIMemSvc *gMemSvc8B2;  // 0x00B5C42C (name inferred)
typedef cSvcP<cIMemSvc, 0x3ae4beab, 0x3ae4bea3> cMemSvcP;

__forceinline void FreeNode2(void *p)
{
	if (!gMemSvc8B2)
	{
		cMemSvcP s;
		gMemSvc8B2 = s;
	}
	gMemSvc8B2->Free(p);
}

struct cIRel { virtual void v0(); virtual void v1(); virtual void Release(); };
struct Obj2cR { int f0; char s4[0x14]; char s18[0x14]; };
struct MapR { int a; void *hd; void Clear8EBA60(); void Dtor() { Clear8EBA60(); if (hd) RZSTLFree(hd); } };
struct MemR { void Dtor5650A0(); };
struct W61
{
	uint32_t vp0, pad4, vp8, vpc;
	cIRel *f10;
	Obj2cR *f14, *f18;
	uint32_t pad1c;
	MemR m20;
	MapR m24;
	char pad_0x2c[0x38 - 0x2c];
	cIRel *f38, *f3c, *f40;
	cRZString s44;
	void Base90D990();
	void Body8B61C0();
};
void __cdecl DestroyRange8B5ED0(Obj2cR *b, Obj2cR *e, char *tag);
#pragma code_seg(".text$008B61C0")
void W61::Body8B61C0()
{
	vp0 = 0xac8be0;
	vp8 = 0xac8bc4;
	vpc = 0xac8bb0;
	s44.cRZString::~cRZString();
	if (f40)
		f40->Release();
	if (f3c)
		f3c->Release();
	if (f38)
		f38->Release();
	m24.Dtor();
	m20.Dtor5650A0();
	char tag;
	DestroyRange8B5ED0(f14, f18, &tag);
	if (f14)
		RZSTLFree(f14);
	if (f10)
		f10->Release();
	Base90D990();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/game/_unsorted/LuaDbg86_k.cpp
