#include <string.h>
#include <stdio.h>
#include <vector>
#include <string>
#include <list>
#include "cRZString.h"
#include "cIGZFramework.h"

#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx_008B2E70 {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_008B2E70<N>) = 0; };
template <> struct Fill<0> {};

struct lua_State_008B2E70 { char pad_0xad0[0x10]; void *l_G; char pad_0x14[0x2e - 0x14]; unsigned short nCcalls; };

cIGZFramework *RZGetFramework();

#include "cRZAutoRefCount.h"

template <class T, uint32_t iid, uint32_t srv>
struct cSvcP_008B2E70
{
	T *p;
	cSvcP_008B2E70() : p(0)
	{
		cIGZFramework *f = RZGetFramework();
		if (f)
			f->GetSystemService(srv, iid, (void **)&p);
	}
	~cSvcP_008B2E70();
	operator T *() const { return p; }
};
#include <new>
void RZSTLFree_008B2E70(void *);
void *RZSTLAlloc_008B2E70(uint32_t);
struct cIMemSvc_008B2E70 : Fill<3>
{
	virtual void *Alloc(uint32_t n) = 0;   // 3
	virtual void Free(void *p) = 0;        // 4
};
extern cIMemSvc_008B2E70 *gMemSvc8B2_008B2E70;  // 0x00B5C42C (name inferred)
typedef cSvcP_008B2E70<cIMemSvc_008B2E70, 0x3ae4beab, 0x3ae4bea3> cMemSvcP_008B2E70;
struct cIUnk2_008B2E70 { virtual bool qi_008B2E70(uint32_t, void **); virtual uint32_t AddRef(); virtual uint32_t Release(); };

__forceinline void FreeNode2_008B2E70(void *p)
{
	if (!gMemSvc8B2_008B2E70)
	{
		cMemSvcP_008B2E70 s;
		gMemSvc8B2_008B2E70 = s;
	}
	gMemSvc8B2_008B2E70->Free(p);
}

template <int N, class B> struct Pad_008B2E70 : Pad_008B2E70<N - 1, B> { virtual void f(Idx_008B2E70<N>, B *) = 0; };
template <class B> struct Pad_008B2E70<0, B> : B {};
struct W0_008B2E70 { virtual bool qi_008B2E70(uint32_t, void **) = 0; virtual uint32_t AddRef() = 0; virtual uint32_t Release() = 0; };

// ---- d3 debugger window model (names inferred)
struct cLB0_008B2E70 : Pad_008B2E70<88, W0_008B2E70> { virtual void v91_008B2E70(int col, int row, int one, uint32_t color) = 0; };       // 0x16c
struct cLBa_008B2E70 : Pad_008B2E70<5, cLB0_008B2E70> { virtual void v97_008B2E70(int a, int b, int c, int d) = 0; virtual void v98_008B2E70() = 0; };  // 0x184, 0x188
struct cLBb_008B2E70 : Pad_008B2E70<13, cLBa_008B2E70> { virtual void v112_008B2E70(int col, int row, const char *text, int len, int a, int b) = 0; };  // 0x1c0

struct cIKey_008B2E70 : Pad_008B2E70<7, W0_008B2E70> { virtual int v10_008B2E70() = 0; };
struct cIObj13c_008B2E70 : Pad_008B2E70<7, W0_008B2E70> { virtual int v10_008B2E70(const cRZString *name, struct L20_008B2E70 *out) = 0; };
struct cIObj130_008B2E70 : Pad_008B2E70<1, W0_008B2E70> { virtual lua_State_008B2E70 *GetState_008B2E70() = 0; virtual void v5_008B2E70(int r) = 0; virtual void v6_008B2E70() = 0; virtual void v7_008B2E70() = 0; virtual void v8_008B2E70() = 0; virtual void v9_008B2E70(void *out) = 0; virtual void v10_008B2E70() = 0; virtual void v11_008B2E70() = 0; virtual void v12_008B2E70() = 0; virtual void v13_008B2E70(void *out) = 0; };
struct cIMgrD3_008B2E70 : Pad_008B2E70<6, W0_008B2E70>
{
	virtual void v9_008B2E70(int key) = 0;
	virtual void v10_008B2E70(int key) = 0; virtual void v11_008B2E70() = 0; virtual void v12_008B2E70() = 0;
	virtual void v13_008B2E70(int key, void *a, void *b) = 0; virtual void v14_008B2E70() = 0; virtual void v15_008B2E70() = 0; virtual void v16_008B2E70() = 0; virtual void v17_008B2E70() = 0;
	virtual void v18_008B2E70(int k) = 0; virtual void v19_008B2E70() = 0;
	virtual bool v20_008B2E70(int key, void *a, void *b, void *c, void *d, void *e, int f) = 0;
};
struct cIX4_008B2E70 : Pad_008B2E70<11, W0_008B2E70> { virtual void v14_008B2E70(void *w, uint32_t type, int a, int b, int c) = 0; };

struct cVar_008B2E70 { char b[0x14]; cVar_008B2E70(); cVar_008B2E70(const cVar_008B2E70 &o); ~cVar_008B2E70(); };   // 0x9166D4 / 0x916712 / 0x915EB5
struct sVar_008B2E70 { int kind; int type; cRZString name; cVar_008B2E70 val; sVar_008B2E70() : kind(0), type(-1) {} sVar_008B2E70(const sVar_008B2E70 &o); };
struct Obj20_008B2E70 { int f0; cRZString s4; int f18; char f1c; cRZString s20_008B2E70; Obj20_008B2E70(); Obj20_008B2E70(const Obj20_008B2E70 &o); };
struct Obj21_008B2E70 { cRZString s0; int f14; cRZString s18; int f2c; Obj21_008B2E70(); Obj21_008B2E70(const Obj21_008B2E70 &o); };
struct Obj22_008B2E70 { cRZString s0; cRZString s14; cRZString s28_008B2E70; cRZAutoRefCount<cIUnk2_008B2E70> f3c; int f40; Obj22_008B2E70(); Obj22_008B2E70(const Obj22_008B2E70 &o); ~Obj22_008B2E70(); };
struct N20_008B2E70 { N20_008B2E70 *next, *prev; Obj20_008B2E70 d; };
struct N21_008B2E70 { N21_008B2E70 *next, *prev; Obj21_008B2E70 d; };
struct N22_008B2E70 { N22_008B2E70 *next, *prev; Obj22_008B2E70 d; };
struct N23_008B2E70 { N23_008B2E70 *next, *prev; sVar_008B2E70 d; };
struct sAlloc_008B2E70 { sAlloc_008B2E70() {} };
struct L20_008B2E70 { N20_008B2E70 *head; L20_008B2E70(const sAlloc_008B2E70 &a); __declspec(noinline) void clear(); __declspec(noinline) N20_008B2E70 *NewNode_008B2E70(const Obj20_008B2E70 &o);
	__forceinline void Destroy() { clear(); FreeNode2_008B2E70(head); } };
struct L21_008B2E70 { N21_008B2E70 *head; __declspec(noinline) void clear(); };
struct L22_008B2E70 { N22_008B2E70 *head; __declspec(noinline) void clear(); };
struct L23_008B2E70 { N23_008B2E70 *head; __declspec(noinline) void clear(); };
struct NS_008B2E70 { NS_008B2E70 *next, *prev; cRZString v; };
struct LS_008B2E70
{
	NS_008B2E70 *head;
	__forceinline LS_008B2E70() { head = (NS_008B2E70 *)RZSTLAlloc_008B2E70(sizeof(NS_008B2E70)); head->next = head; head->prev = head; }
	__forceinline void Destroy()
	{
		NS_008B2E70 *p = head->next;
		while (p != head)
		{
			NS_008B2E70 *n = p;
			p = p->next;
			cRZString *pv = &n->v;
			pv->~cRZString();
			RZSTLFree_008B2E70(n);
		}
		head->next = head;
		head->prev = head;
		RZSTLFree_008B2E70(head);
	}
};
template <class N> __forceinline void LinkBack_008B2E70(N *head, N *n) { n->prev = head->prev; n->next = head; head->prev->next = n; head->prev = n; }

struct cFrameD3_008B2E70   // sub-object at +0x138 of the debugger window
{
	int level;
	bool Fn8B3C00_008B2E70(cIObj130_008B2E70 *src, L21_008B2E70 *out);
	bool Fn8B3E00_008B2E70(cIObj130_008B2E70 *src, int lvl, uint32_t flags, L23_008B2E70 *out, bool values);
	void Fn8B1FA0_008B2E70(int kind, cRZString *out);
	void Fn8B2090_008B2E70(int type, cRZString *out);
	void Fn8B0690_008B2E70(void *lua, cVar_008B2E70 *v);
};
struct cSub14c_008B2E70 { int Fn8AE780_008B2E70(cIObj13c_008B2E70 *a); bool Fn8B1D60_008B2E70(cIObj13c_008B2E70 *a, int idx, cRZString *name, int *row); };

struct W1_008B2E70 : Pad_008B2E70<33, W0_008B2E70> { virtual bool GetChildAs(uint32_t id, uint32_t iid, void **out) = 0; };   // 0x90
struct W2_008B2E70 : Pad_008B2E70<71, W1_008B2E70> { virtual uint32_t MakeColor(uint8_t r, uint8_t g, uint8_t b) = 0; };       // 0x1b0
struct W3_008B2E70 : Pad_008B2E70<44, W2_008B2E70> { virtual void v153_008B2E70() = 0; virtual void v154_008B2E70() = 0; virtual void v155_008B2E70() = 0; virtual void v156_008B2E70() = 0; virtual void v157_008B2E70(int a, int b) = 0; };

struct cGZMsgD3_008B2E70 { uint32_t type, data1, data2, data3; };

struct cDbgWinD3_008B2E70 : W3_008B2E70
{
	cIX4_008B2E70 *f04;
	char pad_0x8[0x128 - 8];
	void *vt128;
	cIMgrD3_008B2E70 *mgr;             // 12c
	cRZAutoRefCount<cIObj130_008B2E70> src;   // 130
	cRZAutoRefCount<cLBb_008B2E70> lb;       // 134
	int level;                // 138
	cRZAutoRefCount<cIObj13c_008B2E70> f13c;  // 13c
	W3_008B2E70 *f140; W3_008B2E70 *f144; W3_008B2E70 *f148;
	cSub14c_008B2E70 s14c;             // 14c
	L22_008B2E70 bps;                  // 150
	int f154, f158, f15c;
	bool b160, b161; char pad_0xad162[2];
	int f164;

	cFrameD3_008B2E70 *fr() { return (cFrameD3_008B2E70 *)&level; }
	void Fn8B37C0_008B2E70(LS_008B2E70 *dst);
	bool GetChildAsD3_008B2E70(uint32_t id, uint32_t iid, void **out) { return GetChildAs(id, iid, out); }
	void Fn8B3890_008B2E70(L20_008B2E70 *out);
	void Fn8B39D0_008B2E70();
	Obj22_008B2E70 *Fn8B45C0_008B2E70(cRZString *name);
	void Fn8B4720_008B2E70();
	void Fn8B4840_008B2E70();
	void Fn8B4980_008B2E70();
	void Fn8B4BA0_008B2E70();
	void Fn8B5250_008B2E70();
	bool Fn8B53C0_008B2E70(cRZString *name, int line);
	void Fn8B5460_008B2E70();
	bool DoMessageD3_008B2E70(cGZMsgD3_008B2E70 *m);
	bool Fn8B5880_008B2E70(int idx);
	Obj22_008B2E70 *Fn8AFE40_008B2E70(cRZString *name);
	void Fn8AFED0_008B2E70();
	void Fn8AF930_008B2E70();
	void Fn8AF980_008B2E70(void *win, int line);
	void Fn8AFF60_008B2E70();
	int Fn8AFF20_008B2E70(cRZString *name);
	void Fn8B0C40_008B2E70(int k);
	void Fn8B2E70_008B2E70(cRZAutoRefCount<cIUnk2_008B2E70> *r, cRZString *s);
	void Fn8B30B0_008B2E70();
	void Fn8B0260_008B2E70(int a);
	void Fn8AF840_008B2E70(); void Fn8AF8A0_008B2E70(); void Fn8AF910_008B2E70();
	void *Fn8AFE90_008B2E70();
	bool DoMessageBase_008B2E70(cGZMsgD3_008B2E70 *m);
};

__forceinline void Transfer_008B2E70(N20_008B2E70 *pos, N20_008B2E70 *first, N20_008B2E70 *last)
{
	if (pos != last)
	{
		last->prev->next = pos;
		first->prev->next = last;
		pos->prev->next = first;
		N20_008B2E70 *tmp = pos->prev;
		pos->prev = last->prev;
		last->prev = first->prev;
		first->prev = tmp;
	}
}

// ---- d2: remaining functions of the debugger window class (rough drafts) ----
#include <set>
#define SL_008B2E70(NAME, K, RET, ARGS) struct NAME : Pad_008B2E70<(K) / 4 - 3, W0_008B2E70> { virtual RET m ARGS = 0; };
SL_008B2E70(cISel, 0xac, void, (int a, int row))
SL_008B2E70(cIMgrGetBp, 0x4c, void, (void *vec))
SL_008B2E70(cIMgrLine, 0x50, void, (int line, int a, int b, void *s1, void *s2, int c, int d))
SL_008B2E70(cIMgrCur, 0x60, int, ())
SL_008B2E70(cILb188, 0x188, void, ())
SL_008B2E70(cICellSet, 0x1c0, void, (int col, int row, const char *text, int len, int one, int zero))
SL_008B2E70(cIAddRow, 0x1c0, void, (int col, int row, const char *text, int len, int one, int zero))
SL_008B2E70(cIUnkWin, 0x2c, void, (void *p))
SL_008B2E70(cIMgrFind, 0x1c, int, (void *a, void *b))
SL_008B2E70(cIMgrSel, 0x24, void, (int idx))

struct sInfoX_008B2E70 { cIKey_008B2E70 *f0; char pad_0x4[0x40 - 4]; int f40; char pad_0xad44[4]; char f48; char pad_0xad49[3]; int f4c; L20_008B2E70 l50; };

SL_008B2E70(cIWinSlot14, 0x14, struct cIWinF_008B2E70 *, ())
SL_008B2E70(cIWinSlot110, 0x110, void, (int flags, int on))
SL_008B2E70(cIWinSlot38, 0x38, void *, ())
SL_008B2E70(cIWinSlot2c, 0x2c, void, (void *p))
SL_008B2E70(cIMgrSlot2c, 0x2c, void *, (void *p))
SL_008B2E70(cIWinSlotC0, 0xc0, void *, ())
SL_008B2E70(cIWinSlotD8, 0xd8, void, (void *p))
SL_008B2E70(cIWinSlot78, 0x78, void, (int a, int b, int c))
SL_008B2E70(cIWinSlot60, 0x60, void, (int a, int b, int c, int d))
SL_008B2E70(cIWinSlot30, 0x30, void, (int a))
SL_008B2E70(cIWinSlot118, 0x118, int, (int a, int b))
SL_008B2E70(cIWinSlot104, 0x104, void, (int a, int b, int c))
SL_008B2E70(cIWinSlot4c, 0x4c, void, (int a, int b, int c, int d))
SL_008B2E70(cIWinSlot3c, 0x3c, void, (void *p))
SL_008B2E70(cIWinSlot40, 0x40, void, (int a))
struct cIWinF_008B2E70 : Pad_008B2E70<0x14 / 4 - 3, W0_008B2E70> { virtual void m(); };
SL_008B2E70(cIMgrSlot2c5, 0x2c, cIWinSlot2c *, (const cRZString &name, int a, int b, int c, int d))
SL_008B2E70(cIThisSlot38, 0x38, void, (void *p))
struct cLB9ABC95_008B2E70 { cLB9ABC95_008B2E70(uint32_t id); virtual bool qi_008B2E70(uint32_t, void **); virtual uint32_t AddRef(); virtual uint32_t Release(); char pad_0xad[0x2e4]; };   // 0x009ABC95
cIMgrD3_008B2E70 *Get913D22_008B2E70();   // 0x00913D22
struct cDbgWinY_008B2E70 : cDbgWinD3_008B2E70
{
	void Fn8B2C80_008B2E70(cILb188 *lb, cRZString *text);
	bool Fn8B2E70x(W0_008B2E70 **r, cRZString *s);
};
#pragma code_seg(".text$008B2E70")
#define TMP tmp.p
#define BODY \
    ((cIWinSlot110 *)((cIWinSlot14 *)w)->m())->m(0x10000, 1); \
    ((cIWinSlot110 *)((cIWinSlot14 *)w)->m())->m(0x20000, 1); \
    ((cIWinSlot110 *)((cIWinSlot14 *)w)->m())->m(0x40000, 1); \
    ((cIWinSlot110 *)((cIWinSlot14 *)w)->m())->m(4, 1); \
    ((cIWinSlot2c *)w)->m(((cIWinSlot38 *)TMP)->m()); \
    { \
        cIWinSlot14 *a = (cIWinSlot14 *)((cIWinSlot14 *)TMP)->m(); \
        cIWinSlot14 *b = (cIWinSlot14 *)((cIWinSlot14 *)w)->m(); \
        ((cIWinSlotD8 *)b)->m(((cIWinSlotC0 *)a)->m()); \
    } \
    ((cIWinSlot78 *)w)->m(3, 0, 1); \
    ((cIWinSlot60 *)w)->m(0, 0, 0, 0); \
    ((cIWinSlot30 *)w)->m(2); \
    for (unsigned int i = 0; i < 3; i++) \
    { \
        int v = ((cIWinSlot118 *)TMP)->m(i, 1); \
        ((cIWinSlot104 *)w)->m(i, 1, v); \
    } \
    { \
        uint32_t color = MakeColor(0xc0, 0xc0, 0xc0); \
        ((cIWinSlot4c *)w)->m(color, 1, 0, 1); \
    } \
    { \
        cIWinSlot2c *o = ((cIMgrSlot2c5 *)Get913D22_008B2E70())->m(cRZString("Courier LD", 10), 0, 0xc, 0, 1); \
        if (o) \
        { \
            ((cIWinSlot40 *)o)->m(1); \
            ((cIWinSlot3c *)w)->m(o); \
            ((W0_008B2E70 *)o)->Release(); \
        } \
    } \
    Fn8B2C80_008B2E70((cILb188 *)w, s); \
    ((cIThisSlot38 *)this)->m(((cIWinSlot14 *)w)->m());
#define GETW \
    W0_008B2E70 *w = *r; \
    if (!w) \
    { \
        w = (W0_008B2E70 *)new cLB9ABC95_008B2E70(0x19bff); \
        w->AddRef(); \
        *r = w; \
    }

bool cDbgWinY_008B2E70::Fn8B2E70x(W0_008B2E70 **r, cRZString *s)
{
    GETW
    cRZAutoRefCount<W0_008B2E70> tmp;
    GetChildAs(0x2ba7ffce, 0xdaa6b9be, (void **)&tmp.p);
    BODY
    return true;
}
#pragma code_seg()
// submitted: f1-a; model claude-fable-5-2
