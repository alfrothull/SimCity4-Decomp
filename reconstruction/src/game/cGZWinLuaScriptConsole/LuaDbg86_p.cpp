#include <string.h>
#include <string>
#include "cRZString.h"
#include "cIGZFramework.h"

#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};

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

struct cIWC4 { virtual void s0()=0; virtual void s1()=0; virtual uint32_t Release()=0;
virtual void s3()=0;
virtual void s4()=0;
virtual void s5()=0;
virtual void s6()=0;
virtual void s7()=0;
virtual void s8()=0;
virtual void s9()=0;
virtual void s10()=0;
virtual void s11()=0;
virtual void s12()=0;
virtual void s13()=0;
virtual void s14()=0;
virtual void s15()=0;
virtual void s16()=0;
virtual void s17()=0;
virtual void s18()=0;
virtual void s19()=0;
virtual void s20()=0;
virtual void s21()=0;
virtual void s22()=0;
virtual void s23()=0;
virtual void s24()=0;
virtual void s25()=0;
virtual void s26()=0;
virtual void s27()=0;
virtual void s28()=0;
virtual void s29()=0;
virtual void s30()=0;
virtual void s31()=0;
virtual void s32()=0;
virtual void s33()=0;
virtual void s34()=0;
virtual void s35()=0;
virtual void s36()=0;
virtual void s37()=0;
virtual void s38()=0;
virtual void s39()=0;
virtual void s40()=0;
virtual void s41()=0;
virtual bool v42(int *a, int *b)=0;
virtual void s43()=0;
virtual void s44()=0;
virtual void s45()=0;
virtual void s46()=0;
virtual void s47()=0;
virtual void s48()=0;
virtual void s49()=0;
virtual void s50()=0;
virtual void s51()=0;
virtual void s52()=0;
virtual void s53()=0;
virtual void s54()=0;
virtual void s55()=0;
virtual void s56()=0;
virtual void s57()=0;
virtual void s58()=0;
virtual void s59()=0;
virtual void s60()=0;
virtual void s61()=0;
virtual void s62()=0;
virtual void s63()=0;
virtual void s64()=0;
virtual void s65()=0;
virtual void s66()=0;
virtual void s67()=0;
virtual void s68()=0;
virtual void s69()=0;
virtual void s70()=0;
virtual void s71()=0;
virtual void s72()=0;
virtual void s73()=0;
virtual void s74()=0;
virtual void s75()=0;
virtual void s76()=0;
virtual void s77()=0;
virtual void s78()=0;
virtual void s79()=0;
virtual void s80()=0;
virtual void s81()=0;
virtual void s82()=0;
virtual void s83()=0;
virtual void s84()=0;
virtual void s85()=0;
virtual void s86()=0;
virtual void s87()=0;
virtual void s88()=0;
virtual void s89()=0;
virtual void s90()=0;
virtual void s91()=0;
virtual void s92()=0;
virtual void s93()=0;
virtual void s94()=0;
virtual void s95()=0;
virtual void s96()=0;
virtual void s97()=0;
virtual void s98()=0;
virtual void s99()=0;
virtual void s100()=0;
virtual void s101()=0;
virtual void s102()=0;
virtual void s103()=0;
virtual void s104()=0;
virtual void s105()=0;
virtual void s106()=0;
virtual void s107()=0;
virtual void s108()=0;
virtual void s109()=0;
virtual void s110()=0;
virtual void v111(int a, int b, cIGZString &s)=0;
};
unsigned long RZHexToULong(const char *s);
struct WinQ
{
	char pad_0xad[0x130];
	cIWC4 *f130;
	unsigned long Get8B09E0();
};
#pragma code_seg(".text$008B09E0")
unsigned long WinQ::Get8B09E0()
{
	struct { int x; int y; } q;
	unsigned long r = 0;
	if (f130->v42(&q.y, &q.x)) {
		cRZString s;
		f130->v111(0, q.x, s);
		r = RZHexToULong(s.c_str());
	}
	return r;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/game/cGZWinLuaScriptConsole/LuaDbg86_p.cpp
