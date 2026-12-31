// NM 008B3890: orig 319 B, ours 327 B; list<cRZString> via 8B37C0 + splice; own LS_008B5600 list; remaining: register allocation, inlined FreeNode2_008B5600
// NM 008B39D0: orig 552 B, ours 616 B; breakpoint list into listbox; string copy ctor inlined by cl (orig calls RangeInit 0x408420)
// NM 008B3C00: orig 509 B, ours 523 B; stack-frame list (L21_008B5600); std::string temp via assign(begin,end); block order
// NM 008B3E00: orig 1030 B, ours 1044 B; locals/upvalues into L23_008B5600; second loop temp-string path differs from orig
// NM 008B42C0: orig 277 B, ours 269 B; Obj15::Fn8B42C0 breakpoint find/create; instruction order
// NM 008B45C0: orig 339 B, ours 359 B; Obj22_008B5600 build + push_back; inlined RangeInit vs call
// NM 008B4720: orig 273 B, ours 285 B; reload window state via mgr->v20; schedule order
// NM 008B4840: orig 310 B, ours 308 B; refresh breakpoint marks; register choice
// NM 008B4980: orig 540 B, ours 545 B; call-stack listbox fill; string copy ctor path
// NM 008B4BA0: orig 694 B, ours 715 B; variables listbox fill (4 columns); string copy path
// NM 008B5250: orig 197 B, ours 197 B; MATCH (also in a non-_nm file)
// NM 008B5320: orig 150 B, ours 150 B; MATCH (also in a non-_nm file)
// NM 008B53C0: orig 157 B, ours 157 B; MATCH (also in a non-_nm file)
// NM 008B5460: orig 405 B, ours 430 B; select current line; register allocation
// NM 008B5600: orig 635 B, ours 643 B; DoMessage switch (0x2bab105e, 3, 0x8ba2bc62, 0x9a1552d3); structure right
// NM 008B5880: orig 221 B, ours 223 B; select stack level; edi/ebp swap
#include <string.h>
#include <string>
#include <list>
#include "cRZString.h"
#include "cIGZFramework.h"

#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx_008B5600 {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_008B5600<N>) = 0; };
template <> struct Fill<0> {};

struct lua_State_008B5600 { char pad_0xad0[0x10]; void *l_G; char pad_0x14[0x2e - 0x14]; unsigned short nCcalls; };

cIGZFramework *RZGetFramework();

#include "cRZAutoRefCount.h"

template <class T, uint32_t iid, uint32_t srv>
struct cSvcP_008B5600
{
	T *p;
	cSvcP_008B5600() : p(0)
	{
		cIGZFramework *f = RZGetFramework();
		if (f)
			f->GetSystemService(srv, iid, (void **)&p);
	}
	~cSvcP_008B5600();
	operator T *() const { return p; }
};
#include <new>
void RZSTLFree_008B5600(void *);
void *RZSTLAlloc_008B5600(uint32_t);
#define VF(t, o) (*(t *)((char *)this + (o)))
struct cIMemSvc_008B5600 : Fill<3>
{
	virtual void *Alloc(uint32_t n) = 0;   // 3
	virtual void Free(void *p) = 0;        // 4
};
extern cIMemSvc_008B5600 *gMemSvc8B2_008B5600;  // 0x00B5C42C (name inferred)
typedef cSvcP_008B5600<cIMemSvc_008B5600, 0x3ae4beab, 0x3ae4bea3> cMemSvcP_008B5600;
struct cIUnk2_008B5600 { virtual bool qi_008B5600(uint32_t, void **); virtual uint32_t AddRef(); virtual uint32_t Release(); };

__forceinline void FreeNode2_008B5600(void *p)
{
	if (!gMemSvc8B2_008B5600)
	{
		cMemSvcP_008B5600 s;
		gMemSvc8B2_008B5600 = s;
	}
	gMemSvc8B2_008B5600->Free(p);
}

template <int N, class B> struct Pad_008B5600 : Pad_008B5600<N - 1, B> { virtual void f(Idx_008B5600<N>, B *) = 0; };
template <class B> struct Pad_008B5600<0, B> : B {};
struct W0_008B5600 { virtual bool qi_008B5600(uint32_t, void **) = 0; virtual uint32_t AddRef() = 0; virtual uint32_t Release() = 0; };

// ---- d3 debugger window model (names inferred)
struct cLB0_008B5600 : Pad_008B5600<88, W0_008B5600> { virtual void v91_008B5600(int col, int row, int one, uint32_t color) = 0; };       // 0x16c
struct cLBa_008B5600 : Pad_008B5600<5, cLB0_008B5600> { virtual void v97_008B5600(int a, int b, int c, int d) = 0; virtual void v98_008B5600() = 0; };  // 0x184, 0x188
struct cLBb_008B5600 : Pad_008B5600<13, cLBa_008B5600> { virtual void v112_008B5600(int col, int row, const char *text, int len, int a, int b) = 0; };  // 0x1c0

struct cIObj130b_008B5600 : Pad_008B5600<1, W0_008B5600> { virtual void v4(cRZString *s, void *p) = 0; virtual void v5_008B5600(int r) = 0; virtual void v6_008B5600() = 0; virtual void v7_008B5600() = 0; virtual void v8_008B5600() = 0; virtual void v9(void *out) = 0; virtual void v10_008B5600() = 0; virtual void v11_008B5600() = 0; virtual void v12_008B5600() = 0; virtual void v13(void *out) = 0; };
struct cIObj13c_008B5600 : Pad_008B5600<7, W0_008B5600> { virtual int v10_008B5600(const cRZString *name, struct L20_008B5600 *out) = 0; };
struct cIObj130_008B5600 : Pad_008B5600<1, W0_008B5600> { virtual lua_State_008B5600 *GetState_008B5600() = 0; virtual void v5_008B5600(int r) = 0; virtual void v6_008B5600() = 0; virtual void v7_008B5600() = 0; virtual void v8_008B5600() = 0; virtual void v9(void *out) = 0; virtual void v10_008B5600() = 0; virtual void v11_008B5600() = 0; virtual void v12_008B5600() = 0; virtual void v13(void *out) = 0; };
struct cIMgrD3_008B5600 : Pad_008B5600<6, W0_008B5600>
{
	virtual void v9(int key) = 0;
	virtual void v10_008B5600(int key) = 0; virtual void v11_008B5600() = 0; virtual void v12_008B5600() = 0;
	virtual void v13(int key, void *a, void *b) = 0; virtual void v14() = 0; virtual void v15_008B5600() = 0; virtual void v16_008B5600() = 0; virtual void v17_008B5600() = 0;
	virtual void v18_008B5600(int k) = 0; virtual void v19_008B5600() = 0;
	virtual bool v20(int key, void *a, void *b, void *c, void *d, void *e, int f) = 0;
};
struct cIX4_008B5600 : Pad_008B5600<11, W0_008B5600> { virtual void v14(void *w, uint32_t type, int a, int b, int c) = 0; };

struct cVar_008B5600 { char b[0x14]; cVar_008B5600(); cVar_008B5600(const cVar_008B5600 &o); ~cVar_008B5600(); };   // 0x9166D4 / 0x916712 / 0x915EB5
struct sVar_008B5600 { int kind; int type; cRZString name; cVar_008B5600 val; sVar_008B5600() : kind(0), type(-1) {} sVar_008B5600(const sVar_008B5600 &o); };
struct Obj20_008B5600 { int f0; cRZString s4; int f18; char f1c; cRZString s20_008B5600; Obj20_008B5600(); Obj20_008B5600(const Obj20_008B5600 &o); };
struct Obj21_008B5600 { cRZString s0; int f14; cRZString s18; int f2c; Obj21_008B5600(); Obj21_008B5600(const Obj21_008B5600 &o); };
struct Obj22_008B5600 { cRZString s0; cRZString s14; cRZString s28_008B5600; cRZAutoRefCount<cIUnk2_008B5600> f3c; int f40; Obj22_008B5600(); Obj22_008B5600(const Obj22_008B5600 &o); ~Obj22_008B5600(); };
struct N20_008B5600 { N20_008B5600 *next, *prev; Obj20_008B5600 d; };
struct N21_008B5600 { N21_008B5600 *next, *prev; Obj21_008B5600 d; };
struct N22_008B5600 { N22_008B5600 *next, *prev; Obj22_008B5600 d; };
struct N23_008B5600 { N23_008B5600 *next, *prev; sVar_008B5600 d; };
struct sAlloc_008B5600 { sAlloc_008B5600() {} };
struct L20_008B5600 { N20_008B5600 *head; L20_008B5600(const sAlloc_008B5600 &a); __declspec(noinline) void clear(); __declspec(noinline) N20_008B5600 *NewNode_008B5600(const Obj20_008B5600 &o);
	__forceinline void Destroy() { clear(); FreeNode2_008B5600(head); } };
struct L21_008B5600 { N21_008B5600 *head; __declspec(noinline) void clear(); };
struct L22_008B5600 { N22_008B5600 *head; __declspec(noinline) void clear(); };
struct L23_008B5600 { N23_008B5600 *head; __declspec(noinline) void clear(); };
struct NS_008B5600 { NS_008B5600 *next, *prev; cRZString v; };
struct LS_008B5600
{
	NS_008B5600 *head;
	__forceinline LS_008B5600() { head = (NS_008B5600 *)RZSTLAlloc_008B5600(sizeof(NS_008B5600)); head->next = head; head->prev = head; }
	__forceinline void Destroy()
	{
		NS_008B5600 *p = head->next;
		while (p != head)
		{
			NS_008B5600 *n = p;
			p = p->next;
			cRZString *pv = &n->v;
			pv->~cRZString();
			RZSTLFree_008B5600(n);
		}
		head->next = head;
		head->prev = head;
		RZSTLFree_008B5600(head);
	}
};
template <class N> __forceinline void LinkBack_008B5600(N *head, N *n) { n->prev = head->prev; n->next = head; head->prev->next = n; head->prev = n; }

struct cFrameD3_008B5600   // sub-object at +0x138 of the debugger window
{
	int level;
	bool Fn8B3C00_008B5600(cIObj130_008B5600 *src, L21_008B5600 *out);
	bool Fn8B3E00_008B5600(cIObj130_008B5600 *src, int lvl, uint32_t flags, L23_008B5600 *out, bool values);
	void Fn8B1FA0_008B5600(int kind, cRZString *out);
	void Fn8B2090_008B5600(int type, cRZString *out);
	void Fn8B0690_008B5600(void *lua, cVar_008B5600 *v);
};
struct cSub14c_008B5600 { int Fn8AE780_008B5600(cIObj13c_008B5600 *a); bool Fn8B1D60_008B5600(cIObj13c_008B5600 *a, int idx, cRZString *name, int *row); };

struct W1_008B5600 : Pad_008B5600<33, W0_008B5600> { virtual bool GetChildAs(uint32_t id, uint32_t iid, void **out) = 0; };   // 0x90
struct W2_008B5600 : Pad_008B5600<71, W1_008B5600> { virtual uint32_t MakeColor(uint8_t r, uint8_t g, uint8_t b) = 0; };       // 0x1b0
struct W3_008B5600 : Pad_008B5600<44, W2_008B5600> { virtual void v153_008B5600() = 0; virtual void v154_008B5600() = 0; virtual void v155() = 0; virtual void v156_008B5600() = 0; virtual void v157(int a, int b) = 0; };

struct cGZMsgD3_008B5600 { uint32_t type, data1, data2, data3; };

struct cDbgWinD3_008B5600 : W3_008B5600
{
	cIX4_008B5600 *f04;
	char pad_0x8[0x128 - 8];
	void *vt128;
	cIMgrD3_008B5600 *mgr;             // 12c
	cRZAutoRefCount<cIObj130_008B5600> src;   // 130
	cRZAutoRefCount<cLBb_008B5600> lb;       // 134
	int level;                // 138
	cRZAutoRefCount<cIObj13c_008B5600> f13c;  // 13c
	W3_008B5600 *f140; W3_008B5600 *f144; W3_008B5600 *f148;
	cSub14c_008B5600 s14c;             // 14c
	L22_008B5600 bps;                  // 150
	int f154, f158, f15c;
	bool b160, b161; char pad_0xad162[2];
	int f164;

	cFrameD3_008B5600 *fr() { return (cFrameD3_008B5600 *)&level; }
	void Fn8B37C0_008B5600(LS_008B5600 *dst);
	bool GetChildAsD3_008B5600(uint32_t id, uint32_t iid, void **out) { return GetChildAs(id, iid, out); }
	void Fn8B3890_008B5600(L20_008B5600 *out);
	void Fn8B39D0_008B5600();
	Obj22_008B5600 *Fn8B45C0_008B5600(cRZString *name);
	void Fn8B4720_008B5600();
	void Fn8B4840_008B5600();
	void Fn8B4980_008B5600();
	void Fn8B4BA0_008B5600();
	void Fn8B5250_008B5600();
	bool Fn8B53C0_008B5600(cRZString *name, int line);
	void Fn8B5460_008B5600();
	bool DoMessageD3(cGZMsgD3_008B5600 *m);
	bool Fn8B5880_008B5600(int idx);
	Obj22_008B5600 *Fn8AFE40_008B5600(cRZString *name);
	void Fn8AFED0_008B5600();
	void Fn8AF930_008B5600();
	void Fn8AF980_008B5600(void *win, int line);
	void Fn8AFF60_008B5600();
	int Fn8AFF20_008B5600(cRZString *name);
	void Fn8B0C40_008B5600(int k);
	void Fn8B2E70_008B5600(cRZAutoRefCount<cIUnk2_008B5600> *r, cRZString *s);
	void Fn8B30B0_008B5600();
	void Fn8B0260_008B5600(int a);
	void Fn8AF840_008B5600(); void Fn8AF8A0_008B5600(); void Fn8AF910_008B5600();
	void *Fn8AFE90_008B5600();
	bool DoMessageBase_008B5600(cGZMsgD3_008B5600 *m);
};
struct cSubA_008B5600 { void fn8AF280(bool b); void fn8AF3C0(bool b); void fn8AF500(bool b); };

__forceinline void Transfer_008B5600(N20_008B5600 *pos, N20_008B5600 *first, N20_008B5600 *last)
{
	if (pos != last)
	{
		last->prev->next = pos;
		first->prev->next = last;
		pos->prev->next = first;
		N20_008B5600 *tmp = pos->prev;
		pos->prev = last->prev;
		last->prev = first->prev;
		first->prev = tmp;
	}
}

#pragma code_seg(".text$008B5600")
bool cDbgWinD3_008B5600::DoMessageD3(cGZMsgD3_008B5600 *m)
{
    switch (m->type)
    {
        case 0x2bab105e:
        {
            f04->v14(this, 0x2bab105e, 0, 0, 0);
            int a = 0, b = 0;
            {
                void * a_31 = &a;
                mgr->v20(level, 0, 0, 0, a_31, &b, 0);
            }
            if (a != 0)
            {
                if (b != f158)
                {
                    Fn8B5460_008B5600();
                    if (f140)
                    {
                        f140->v155();
                    }
                    if (f144)
                    {
                        f144->v157(f164, 1);
                    }
                    if (f148)
                    {
                        f148->v155();
                    }
                    f158 = b;
                }
            }
            if (b161)
            {
                mgr->v9(level);
                b161 = false;
            }
            return true;
        }
        case 3:
        if (m->data1 != 0x287259f6)
        {
            if (m->data1 != 0x287259f7)
            {
                if (0xe87111be == m->data1)
                {
                    int tmp;
                    ((cIObj130b_008B5600 *)src.p)->v9(&tmp);
                    Fn8B0260_008B5600(tmp);
                }
            }
            else
            {
                if (m->data2 == 0x4ba9f3e0)
                {
                    b160 = m->data3 != 0;
                }
            }
        }
        else
        {
            uint32_t d = m->data2;
            if (d == 0x2bab2175)
            {
                Fn8AF840_008B5600();
            }
            else
            {
                if (d == 0xcbab2176)
                {
                    Fn8AF8A0_008B5600();
                }
                else
                {
                    if (d == 0x8bab2178)
                    {
                        Fn8AF910_008B5600();
                    }
                    else
                    {
                        if (0x6bd6762f == d)
                        {
                            ((cSubA_008B5600 *)this)->fn8AF280(true);
                        }
                        else
                        {
                            if (d == 0xabd67630)
                            {
                                ((cSubA_008B5600 *)this)->fn8AF3C0(true);
                            }
                            else
                            {
                                if (d == 0x6bd67632)
                                {
                                    ((cSubA_008B5600 *)this)->fn8AF500(true);
                                }
                                else
                                {
                                    if (d == 0x42b7c353)
                                    {
                                        Fn8AF930_008B5600();
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        return true;
        case 0x8ba2bc62:
        v153_008B5600();
        return true;
        case 0x9a1552d3:
        {
            {
                uint32_t id = m->data1;
                Obj22_008B5600 *info = (Obj22_008B5600 *)Fn8AFE90_008B5600();
                if (info && id == *(uint32_t *)((char *)info + 0x3c))
                {
                    int *p = (int *)m->data2;
                    if (p[0] == 5 && p[1] == 1)
                    {
                        mgr->v13(level, info, (void *)p[2]);
                    }
                }
            }
            return true;
        }
    }
    return DoMessageBase_008B5600(m);
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/game/cGZWinLuaScriptView/PRM_008B5600_MU.cpp
