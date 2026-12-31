#include <string.h>
#include <string>
#include <list>
#include "cIGZFramework.h"

#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx_008B6750 {};
template <int N> struct Fill_008B6750 : Fill_008B6750<N - 1> { virtual void f(Idx_008B6750<N>) = 0; };
template <> struct Fill_008B6750<0> {};

struct lua_State_008B6750 { char pad_0xad0[0x10]; void *l_G; char pad_0x14[0x2e - 0x14]; unsigned short nCcalls; };
typedef int (*lua_CFunction)(lua_State_008B6750 *L);

struct sDbgCtx_008B6750 { char pad_0xad[0x49]; char flag; char pad_0xad2[2]; int line; };

// cSCLua_008B6750 slots (see LuaThreads.cpp)
class cSCLua_008B6750 : public Fill_008B6750<4>
{
public:
	virtual lua_State_008B6750 *GetContext() = 0;      // 4
	virtual sDbgCtx_008B6750 *GetUserContext() = 0;          // 5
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

inline cSCLua_008B6750 *LuaHostOf(lua_State_008B6750 *L) { return ((cSCLua_008B6750 **)L)[-1]; }

struct cLuaHolder_008B6750 : Fill_008B6750<3> { virtual cSCLua_008B6750 *GetLua() = 0; };

cIGZFramework *RZGetFramework();

#include "cRZAutoRefCount.h"

template <class T_008B6750, uint32_t iid, uint32_t srv>
struct cSvcP_008B6750
{
	T_008B6750 *p;
	cSvcP_008B6750() : p(0)
	{
		cIGZFramework *f = RZGetFramework();
		if (f)
			f->GetSystemService(srv, iid, (void **)&p);
	}
	~cSvcP_008B6750();
	operator T_008B6750 *() const { return p; }
};
#include <new>
#define VF(t, o) (*(t *)((char *)this + (o)))
struct cIMemSvc_008B6750 : Fill_008B6750<3>
{
	virtual void *Alloc(uint32_t n) = 0;   // 3
	virtual void Free(void *p) = 0;        // 4
};
extern cIMemSvc_008B6750 *gMemSvc8B2;  // 0x00B5C42C (name inferred)
typedef cSvcP_008B6750<cIMemSvc_008B6750, 0x3ae4beab, 0x3ae4bea3> cMemSvcP;

__forceinline void FreeNode2(void *p)
{
	if (!gMemSvc8B2)
	{
		cMemSvcP s;
		gMemSvc8B2 = s;
	}
	gMemSvc8B2->Free(p);
}

template <int N, class B_008B6750> struct Pad_008B6750 : Pad_008B6750<N - 1, B_008B6750> { virtual void f(Idx_008B6750<N>, B_008B6750 *) = 0; };
template <class B_008B6750> struct Pad_008B6750<0, B_008B6750> : B_008B6750 {};
extern cIMemSvc_008B6750 *gMemSvc8B;   // 0x00B5C430 (name inferred)
__forceinline void FreeNode1(void *p)
{
	if (!gMemSvc8B)
	{
		cMemSvcP s;
		gMemSvc8B = s;
	}
	gMemSvc8B->Free(p);
}

struct RefAF83_008B6750 { void *p; void Assign(void *q); };   // 0x005447B0
struct cNode2F83_008B6750 { cNode2F83_008B6750(); char pad_0xad[0x28]; };   // ctor 0x0092A5B0
struct cLBc_008B6750 { void *p; void Clear(); };   // 0x0050A2A0
struct sVecC_008B6750 { int a, b, c; void Clear(); };   // 0x008B66A0
struct MapRc_008B6750 { int a; void *hd; void Clear8EBA60(); };
struct cIArg1_008B6750 : Fill_008B6750<15> { virtual bool v15(void *p) = 0; virtual void v16(void *p) = 0; };
struct cIArg3_008B6750 : Fill_008B6750<5> { virtual const char *v5() = 0; virtual void v6() = 0; virtual int v7() = 0; };
struct cSub38_008B6750 : Fill_008B6750<13> { virtual void v13(cIArg3_008B6750 *a) = 0; };
struct cPartA_008B6750 { char pad_0xad[8]; };
struct cPartB_008B6750 { char pad_0xad[4]; };
struct cDbg12_008B6750
{
	char pad_0xad0[4];
	RefAF83_008B6750 r4;
	sVecC_008B6750 v8;
	cLBc_008B6750 l14;
	MapRc_008B6750 m18;
	char pad_0x20[0x2c - 0x20];
	RefAF83_008B6750 r2c, r30, r34;
	bool Init(cIArg1_008B6750 *a1, cLuaHolder_008B6750 *a2, cIArg3_008B6750 *a3);
};
struct cDbgHost12_008B6750 : cPartA_008B6750, cPartB_008B6750, cDbg12_008B6750 {};
#pragma code_seg(".text$008B6750")
bool cDbg12_008B6750::Init(cIArg1_008B6750 *a1, cLuaHolder_008B6750 *a2, cIArg3_008B6750 *a3)
{
    if (a3->v7() && a2 && a1)
    {
        cDbgHost12_008B6750 *h = (cDbgHost12_008B6750 *)((char *)this - 0xc);
        if (a1->v15(h ? (cPartB_008B6750 *)((char *)this - 4) : 0))
        {
            cSCLua_008B6750 *s = a2->GetLua();
            const char *name = a3->v5();
            s->PushString(name);
            s->RawGet(-10001);
            int t = s->Type(-1);
            s->Pop(1);
            if (t != 5)
            {
                if (t == 0)
                {
                    s->PushString(name);
                    s->PushNewTable();
                    s->RawSet(-10001);
                }
                else
                {
                    a1->v16(h ? (cPartB_008B6750 *)((char *)this - 4) : 0);
                    return false;
                }
            }
            else
            {
            }
            r4.Assign(s);
            r34.Assign(a1);
            ((cSub38_008B6750 *)((char *)this + 0x38))->v13(a3);
            r2c.Assign(new cNode2F83_008B6750);
            r30.Assign(new cNode2F83_008B6750);
            v8.Clear();
            l14.Clear();
            m18.Clear8EBA60();
            return true;
        }
    }
    return false;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/game/cDbg12/PRM_008B6750_M.cpp
