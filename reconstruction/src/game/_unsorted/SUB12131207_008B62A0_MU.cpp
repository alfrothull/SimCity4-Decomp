#include <string.h>
#include <string>
#include "cRZString.h"
#include "cIGZFramework.h"

#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx_008B62A0 {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_008B62A0<N>) = 0; };
template <> struct Fill<0> {};

struct lua_State_008B62A0 { char pad_0xad0[0x10]; void *l_G; char pad_0x14[0x2e - 0x14]; unsigned short nCcalls; };
typedef int (*lua_CFunction)(lua_State_008B62A0 *L);

struct sDbgCtx_008B62A0 { char pad_0xad[0x49]; char flag; char pad_0xad2[2]; int line; };

// cSCLua_008B62A0 slots (see LuaThreads.cpp)
class cSCLua_008B62A0 : public Fill<4>
{
public:
	virtual lua_State_008B62A0 *GetContext_008B62A0() = 0;      // 4
	virtual sDbgCtx_008B62A0 *GetUserContext_008B62A0() = 0;          // 5
	virtual void s6_008B62A0() = 0; virtual void s7_008B62A0() = 0; virtual void s8_008B62A0() = 0; virtual void s9_008B62A0() = 0;
	virtual int V10_008B62A0() = 0;
	virtual void s11_008B62A0() = 0; virtual void s12_008B62A0() = 0; virtual void s13_008B62A0() = 0;
	virtual int GetTop_008B62A0() = 0;               // 14
	virtual void SetTop(int idx) = 0;       // 15
	virtual void PushValue_008B62A0(int idx) = 0;    // 16
	virtual void Remove(int idx) = 0;       // 17
	virtual void Insert(int idx) = 0;       // 18
	virtual void Pop_008B62A0(int n) = 0;            // 19
	virtual void s20_008B62A0() = 0; virtual void s21_008B62A0() = 0; virtual void s22_008B62A0() = 0;
	virtual int Type(int idx) = 0;          // 23
	virtual void s24_008B62A0() = 0; virtual void s25_008B62A0() = 0; virtual void s26_008B62A0() = 0; virtual void s27_008B62A0() = 0;
	virtual void s28_008B62A0() = 0; virtual void s29_008B62A0() = 0; virtual void s30_008B62A0() = 0; virtual void s31_008B62A0() = 0;
	virtual void s32_008B62A0() = 0; virtual void s33_008B62A0() = 0; virtual void s34_008B62A0() = 0; virtual void s35_008B62A0() = 0;
	virtual void s36_008B62A0() = 0; virtual void s37_008B62A0() = 0; virtual void s38_008B62A0() = 0; virtual void s39_008B62A0() = 0;
	virtual void s40_008B62A0() = 0; virtual void s41_008B62A0() = 0; virtual void s42_008B62A0() = 0; virtual void s43_008B62A0() = 0;
	virtual void s44_008B62A0() = 0; virtual void s45_008B62A0() = 0; virtual void s46_008B62A0() = 0; virtual void s47_008B62A0() = 0;
	virtual void PushNil_008B62A0() = 0; virtual void s49_008B62A0() = 0; virtual void s50_008B62A0() = 0;
	virtual void PushString_008B62A0(const char *s) = 0;                    // 51
	virtual void PushCClosure_008B62A0(lua_CFunction fn, int n) = 0;        // 52
	virtual void s53_008B62A0() = 0;
	virtual void PushLightUserData_008B62A0(void *p) = 0;                   // 54
	virtual void *NewUserData_008B62A0(unsigned sz) = 0;                    // 55
	virtual void PushNewTable_008B62A0() = 0;                                   // 56
	virtual void s57_008B62A0() = 0;
	virtual void RawGet_008B62A0(int idx) = 0;                              // 58
	virtual void s59_008B62A0() = 0; virtual void s60_008B62A0() = 0; virtual void s61_008B62A0() = 0; virtual void s62_008B62A0() = 0;
	virtual void s63_008B62A0() = 0; virtual void s64_008B62A0() = 0;
	virtual void RawSet_008B62A0(int idx) = 0;                              // 65
	virtual void s66_008B62A0() = 0; virtual void s67_008B62A0() = 0;
	virtual void SetMetaTable_008B62A0(int idx) = 0;                        // 68
};

inline cSCLua_008B62A0 *LuaHostOf_008B62A0(lua_State_008B62A0 *L) { return ((cSCLua_008B62A0 **)L)[-1]; }

cIGZFramework *RZGetFramework();

#include "cRZAutoRefCount.h"

template <class T, uint32_t iid, uint32_t srv>
struct cSvcP_008B62A0
{
	T *p;
	cSvcP_008B62A0() : p(0)
	{
		cIGZFramework *f = RZGetFramework();
		if (f)
			f->GetSystemService(srv, iid, (void **)&p);
	}
	~cSvcP_008B62A0();
	operator T *() const { return p; }
};
#include <new>
void *RZSTLAlloc_008B62A0(uint32_t);
struct cIMemSvc_008B62A0 : Fill<3>
{
	virtual void *Alloc(uint32_t n) = 0;   // 3
	virtual void Free(void *p) = 0;        // 4
};
extern cIMemSvc_008B62A0 *gMemSvc8B2_008B62A0;  // 0x00B5C42C (name inferred)
typedef cSvcP_008B62A0<cIMemSvc_008B62A0, 0x3ae4beab, 0x3ae4bea3> cMemSvcP_008B62A0;

__forceinline void FreeNode2_008B62A0(void *p)
{
	if (!gMemSvc8B2_008B62A0)
	{
		cMemSvcP_008B62A0 s;
		gMemSvc8B2_008B62A0 = s;
	}
	gMemSvc8B2_008B62A0->Free(p);
}

struct Obj2c_008B62A0
{
	int f0;
	cRZString s4, s18;
	Obj2c_008B62A0();
	__declspec(noinline) Obj2c_008B62A0(const Obj2c_008B62A0 &o);
};
struct AllocProxy2c_008B62A0
{
	Obj2c_008B62A0 *d;
	AllocProxy2c_008B62A0(int) : d(0) {}
	Obj2c_008B62A0 *allocate(uint32_t n) { return n ? (Obj2c_008B62A0 *)RZSTLAlloc_008B62A0(n * sizeof(Obj2c_008B62A0)) : 0; }
};
struct sVec2cN_008B62A0
{
	Obj2c_008B62A0 *b, *e;
	AllocProxy2c_008B62A0 cap_008B62A0;
	sVec2cN_008B62A0(uint32_t n);
};
__forceinline Obj2c_008B62A0 *FillN2c_008B62A0(Obj2c_008B62A0 *first, uint32_t n, const Obj2c_008B62A0 &x)
{
	for (; n > 0; --n, ++first) {
		if (first)
			new (first) Obj2c_008B62A0(x);
	}
	return first;
}
#pragma code_seg(".text$008B62A0")
sVec2cN_008B62A0::sVec2cN_008B62A0(uint32_t n) : b(0), e(0), cap_008B62A0(0)
{
	b = cap_008B62A0.allocate(n);
	e = b;
	cap_008B62A0.d = b + n;
	e = FillN2c_008B62A0(b, n, Obj2c_008B62A0());
}
#pragma code_seg()
// submitted: f1-c; model claude-fable-5-2
// improves: 008B62A0
// submitted: ploppable-llama; model claude-opus-5-5
