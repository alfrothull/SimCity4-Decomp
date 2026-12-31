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

struct Obj22h { cRZString s0; cRZString s14; cRZString s28; cRZAutoRefCount<cIUnk2> f3c; int f40; Obj22h(); Obj22h(const Obj22h &o); ~Obj22h(); };

struct N22h { N22h *next, *prev; Obj22h d; };
struct L22h { N22h *head; __declspec(noinline) void clear(); };
class cVarMem
{
public:
	cVarMem();   // 0x009166D4
	cVarMem(const cVarMem &o);   // 0x00916712
	~cVarMem();   // 0x00915EB5
	cVarMem &operator=(const cVarMem &other);   // 0x00915EC0
	unsigned char data[0x14];
};
struct Obj23 { int a; int b; cRZString s; cVarMem v; Obj23(const Obj23 &o); };
struct N23 { N23 *next, *prev; Obj23 d; };
struct L23 { N23 *head; __declspec(noinline) void clear(); };
struct cIObjB : Fill<69> { virtual void v69() = 0; };
struct cIObjA : Fill<5> { virtual cIObjB *v5() = 0; };
struct WinX
{
	char pad_0xad[0x150];
	L22h list;
	int f154;
	bool B8aff60();
	bool Sel8B0260(int idx);
	void SetText8B0C40(int v);
};
#pragma code_seg(".text$008B0260")
bool WinX::Sel8B0260(int idx)
{
	bool r = false;
	B8aff60();
	N22h *h = list.head;
	int i = 0;
	for (N22h *n = h->next; n != h; n = n->next, i++) {
		if (i == idx) {
			((cIObjA *)n->d.f3c.p)->v5()->v69();
			r = true;
			break;
		}
	}
	return r;
}
#pragma code_seg(".text$008B0CD0")
Obj22h::~Obj22h()
{
}
#pragma code_seg(".text$008B1770")
void L23::clear()
{
	N23 *c = head->next;
	while (c != head)
	{
		N23 *n = c;
		c = c->next;
		n->d.~Obj23();
		RZSTLFree(n);
	}
	head->next = head;
	head->prev = head;
}
#pragma code_seg(".text$008B1970")
Obj23::Obj23(const Obj23 &o) : a(o.a), b(o.b), s(o.s), v(o.v) {}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/game/cGZWinLuaScriptView/LuaDbg86_h.cpp
