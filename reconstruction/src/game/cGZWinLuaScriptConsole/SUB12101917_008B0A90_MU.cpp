// NM 008B2AC0 cDbgWinX_008B0A90::Ctor8B2AC0_008B0A90: orig 166 B, ours 166 B, 10 diff lines; constructor; only instruction scheduling of the stores differs
// NM 008B0320 cObjB::Dtor8B0320: orig 126 B, ours 133 B, 74 diff lines; destructor of the breakpoint-manager object, tree member cleared by hand
// NM 008B1BF0 cDbgWinX_008B0A90::Shutdown8B1BF0_008B0A90: orig 264 B, ours 228 B, 42 diff lines; virtual Shutdown of the debugger window
// NM 008B1E00 cDbgWinX_008B0A90::Fn8B1E00_008B0A90: orig 206 B, ours 218 B, 66 diff lines; logic transcribed from the disassembly; remaining differences are register allocation and instruction order
// NM 008B2380 cDbgWinX_008B0A90::Fn8B2380_008B0A90: orig 444 B, ours 296 B, 168 diff lines; std::set iteration/erase written with STLport iterators instead of the inlined tree code
// NM 008B2C80 cDbgWinX_008B0A90::Fn8B2C80_008B0A90: orig 492 B, ours 207 B, 127 diff lines; logic approximate (fills a listbox from text); original is 492 B
// NM 008B3550 cDbgWinX_008B0A90::Fn8B3550_008B0A90: orig 503 B, ours 460 B, 131 diff lines; logic approximate (breakpoint list refresh); string temps simplified
// NM 008B32B0 cObjBy::Fn8B32B0_008B0A90: orig 665 B, ours 563 B, 317 diff lines; breakpoint creation; tail (set insert, 6C0030/412040 helpers) not transcribed
// NM 008B0A90 cDbgWinX_008B0A90::Fn8B0A90: orig 419 B, ours 387 B, 174 diff lines; modal dialog creation; string literal contents unknown
// NM 008B0860 cDbgWinX_008B0A90::Fn8B0860_008B0A90: orig 372 B, ours 329 B, 131 diff lines; service registration; string literal contents unknown
// NM 008B2960 cDbgWinX_008B0A90::Fn8B2960_008B0A90: orig 345 B, ours 397 B, 189 diff lines; middle part guessed; calls members of the debug window via inferred slots
// NM 008B2E70 cDbgWinX_008B0A90::Fn8B2E70x_008B0A90: orig 572 B, ours 735 B, 274 diff lines; listbox creation as a straight sequence of virtual calls; string literal contents unknown
#include <string.h>
#include <stdio.h>
#include <vector>
#include <string>
#include <list>
#include "cRZString.h"
#include "cIGZFramework.h"

#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx_008B0A90 {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_008B0A90<N>) = 0; };
template <> struct Fill<0> {};

struct lua_State_008B0A90 { char pad_0xad0[0x10]; void *l_G; char pad_0x14[0x2e - 0x14]; unsigned short nCcalls; };

cIGZFramework *RZGetFramework();

#include "cRZAutoRefCount.h"

template <class T, uint32_t iid, uint32_t srv>
struct cSvcP_008B0A90
{
	T *p;
	cSvcP_008B0A90() : p(0)
	{
		cIGZFramework *f = RZGetFramework();
		if (f)
			f->GetSystemService(srv, iid, (void **)&p);
	}
	~cSvcP_008B0A90();
	operator T *() const { return p; }
};
#include <new>
void RZSTLFree_008B0A90(void *);
void *RZSTLAlloc_008B0A90(uint32_t);

struct cIMemSvc_008B0A90 : Fill<3>
{
	virtual void *Alloc(uint32_t n) = 0;   // 3
	virtual void Free(void *p) = 0;        // 4
};
extern cIMemSvc_008B0A90 *gMemSvc8B2_008B0A90;  // 0x00B5C42C (name inferred)
typedef cSvcP_008B0A90<cIMemSvc_008B0A90, 0x3ae4beab, 0x3ae4bea3> cMemSvcP_008B0A90;
struct cIUnk2_008B0A90 { virtual bool qi_008B0A90(uint32_t, void **); virtual uint32_t AddRef(); virtual uint32_t Release(); };

__forceinline void FreeNode2_008B0A90(void *p)
{
	if (!gMemSvc8B2_008B0A90)
	{
		cMemSvcP_008B0A90 s;
		gMemSvc8B2_008B0A90 = s;
	}
	gMemSvc8B2_008B0A90->Free(p);
}

template <int N, class B> struct Pad_008B0A90 : Pad_008B0A90<N - 1, B> { virtual void f(Idx_008B0A90<N>, B *) = 0; };
template <class B> struct Pad_008B0A90<0, B> : B {};
struct W0_008B0A90 { virtual bool qi_008B0A90(uint32_t, void **) = 0; virtual uint32_t AddRef() = 0; virtual uint32_t Release() = 0; };

// ---- d3 debugger window model (names inferred)
struct cLB0_008B0A90 : Pad_008B0A90<88, W0_008B0A90> { virtual void v91_008B0A90(int col, int row, int one, uint32_t color) = 0; };       // 0x16c
struct cLBa_008B0A90 : Pad_008B0A90<5, cLB0_008B0A90> { virtual void v97_008B0A90(int a, int b, int c, int d) = 0; virtual void v98_008B0A90() = 0; };  // 0x184, 0x188
struct cLBb_008B0A90 : Pad_008B0A90<13, cLBa_008B0A90> { virtual void v112_008B0A90(int col, int row, const char *text, int len, int a, int b) = 0; };  // 0x1c0

struct cIKey_008B0A90 : Pad_008B0A90<7, W0_008B0A90> { virtual int v10_008B0A90() = 0; };
struct cIObj13c_008B0A90 : Pad_008B0A90<7, W0_008B0A90> { virtual int v10_008B0A90(const cRZString *name, struct L20_008B0A90 *out) = 0; };
struct cIObj130_008B0A90 : Pad_008B0A90<1, W0_008B0A90> { virtual lua_State_008B0A90 *GetState_008B0A90() = 0; virtual void v5_008B0A90(int r) = 0; virtual void v6_008B0A90() = 0; virtual void v7_008B0A90() = 0; virtual void v8_008B0A90() = 0; virtual void v9_008B0A90(void *out) = 0; virtual void v10_008B0A90() = 0; virtual void v11_008B0A90() = 0; virtual void v12_008B0A90() = 0; virtual void v13_008B0A90(void *out) = 0; };
struct cIMgrD3_008B0A90 : Pad_008B0A90<6, W0_008B0A90>
{
	virtual void v9_008B0A90(int key) = 0;
	virtual void v10_008B0A90(int key) = 0; virtual void v11_008B0A90() = 0; virtual void v12_008B0A90() = 0;
	virtual void v13_008B0A90(int key, void *a, void *b) = 0; virtual void v14_008B0A90() = 0; virtual void v15_008B0A90() = 0; virtual void v16_008B0A90() = 0; virtual void v17_008B0A90() = 0;
	virtual void v18_008B0A90(int k) = 0; virtual void v19_008B0A90() = 0;
	virtual bool v20_008B0A90(int key, void *a, void *b, void *c, void *d, void *e, int f) = 0;
};
struct cIX4_008B0A90 : Pad_008B0A90<11, W0_008B0A90> { virtual void v14_008B0A90(void *w, uint32_t type, int a, int b, int c) = 0; };

struct cVar_008B0A90 { char b[0x14]; cVar_008B0A90(); cVar_008B0A90(const cVar_008B0A90 &o); ~cVar_008B0A90(); };   // 0x9166D4 / 0x916712 / 0x915EB5
struct sVar_008B0A90 { int kind; int type; cRZString name; cVar_008B0A90 val; sVar_008B0A90() : kind(0), type(-1) {} sVar_008B0A90(const sVar_008B0A90 &o); };
struct Obj20_008B0A90 { int f0; cRZString s4; int f18; char f1c; cRZString s20_008B0A90; Obj20_008B0A90(); Obj20_008B0A90(const Obj20_008B0A90 &o); };
struct Obj21_008B0A90 { cRZString s0; int f14; cRZString s18; int f2c; Obj21_008B0A90(); Obj21_008B0A90(const Obj21_008B0A90 &o); };
struct Obj22_008B0A90 { cRZString s0; cRZString s14; cRZString s28_008B0A90; cRZAutoRefCount<cIUnk2_008B0A90> f3c; int f40; Obj22_008B0A90(); Obj22_008B0A90(const Obj22_008B0A90 &o); ~Obj22_008B0A90(); };
struct N20_008B0A90 { N20_008B0A90 *next, *prev; Obj20_008B0A90 d; };
struct N21_008B0A90 { N21_008B0A90 *next, *prev; Obj21_008B0A90 d; };
struct N22_008B0A90 { N22_008B0A90 *next, *prev; Obj22_008B0A90 d; };
struct N23_008B0A90 { N23_008B0A90 *next, *prev; sVar_008B0A90 d; };
struct sAlloc_008B0A90 { sAlloc_008B0A90() {} };
struct L20_008B0A90 { N20_008B0A90 *head; L20_008B0A90(const sAlloc_008B0A90 &a); __declspec(noinline) void clear(); __declspec(noinline) N20_008B0A90 *NewNode_008B0A90(const Obj20_008B0A90 &o);
	__forceinline void Destroy() { clear(); FreeNode2_008B0A90(head); } };
struct L21_008B0A90 { N21_008B0A90 *head; __declspec(noinline) void clear(); };
struct L22_008B0A90 { N22_008B0A90 *head; __declspec(noinline) void clear(); };
struct L23_008B0A90 { N23_008B0A90 *head; __declspec(noinline) void clear(); };
struct NS_008B0A90 { NS_008B0A90 *next, *prev; cRZString v; };
struct LS_008B0A90
{
	NS_008B0A90 *head;
	__forceinline LS_008B0A90() { head = (NS_008B0A90 *)RZSTLAlloc_008B0A90(sizeof(NS_008B0A90)); head->next = head; head->prev = head; }
	__forceinline void Destroy()
	{
		NS_008B0A90 *p = head->next;
		while (p != head)
		{
			NS_008B0A90 *n = p;
			p = p->next;
			cRZString *pv = &n->v;
			pv->~cRZString();
			RZSTLFree_008B0A90(n);
		}
		head->next = head;
		head->prev = head;
		RZSTLFree_008B0A90(head);
	}
};
template <class N> __forceinline void LinkBack_008B0A90(N *head, N *n) { n->prev = head->prev; n->next = head; head->prev->next = n; head->prev = n; }

struct cFrameD3_008B0A90   // sub-object at +0x138 of the debugger window
{
	int level;
	bool Fn8B3C00_008B0A90(cIObj130_008B0A90 *src, L21_008B0A90 *out);
	bool Fn8B3E00_008B0A90(cIObj130_008B0A90 *src, int lvl, uint32_t flags, L23_008B0A90 *out, bool values);
	void Fn8B1FA0_008B0A90(int kind, cRZString *out);
	void Fn8B2090_008B0A90(int type, cRZString *out);
	void Fn8B0690_008B0A90(void *lua, cVar_008B0A90 *v);
};
struct cSub14c_008B0A90 { int Fn8AE780_008B0A90(cIObj13c_008B0A90 *a); bool Fn8B1D60_008B0A90(cIObj13c_008B0A90 *a, int idx, cRZString *name, int *row); };

struct W1_008B0A90 : Pad_008B0A90<33, W0_008B0A90> { virtual bool GetChildAs(uint32_t id, uint32_t iid, void **out) = 0; };   // 0x90
struct W2_008B0A90 : Pad_008B0A90<71, W1_008B0A90> { virtual uint32_t MakeColor(uint8_t r, uint8_t g, uint8_t b) = 0; };       // 0x1b0
struct W3_008B0A90 : Pad_008B0A90<44, W2_008B0A90> { virtual void v153_008B0A90() = 0; virtual void v154_008B0A90() = 0; virtual void v155_008B0A90() = 0; virtual void v156_008B0A90() = 0; virtual void v157_008B0A90(int a, int b) = 0; };

struct cGZMsgD3_008B0A90 { uint32_t type, data1, data2, data3; };

struct cDbgWinD3_008B0A90 : W3_008B0A90
{
	cIX4_008B0A90 *f04;
	char pad_0x8[0x128 - 8];
	void *vt128;
	cIMgrD3_008B0A90 *mgr;             // 12c
	cRZAutoRefCount<cIObj130_008B0A90> src;   // 130
	cRZAutoRefCount<cLBb_008B0A90> lb;       // 134
	int level;                // 138
	cRZAutoRefCount<cIObj13c_008B0A90> f13c;  // 13c
	W3_008B0A90 *f140; W3_008B0A90 *f144; W3_008B0A90 *f148;
	cSub14c_008B0A90 s14c;             // 14c
	L22_008B0A90 bps;                  // 150
	int f154, f158, f15c;
	bool b160, b161; char pad_0xad162[2];
	int f164;

	cFrameD3_008B0A90 *fr() { return (cFrameD3_008B0A90 *)&level; }
	void Fn8B37C0_008B0A90(LS_008B0A90 *dst);
	bool GetChildAsD3_008B0A90(uint32_t id, uint32_t iid, void **out) { return GetChildAs(id, iid, out); }
	void Fn8B3890_008B0A90(L20_008B0A90 *out);
	void Fn8B39D0_008B0A90();
	Obj22_008B0A90 *Fn8B45C0_008B0A90(cRZString *name);
	void Fn8B4720_008B0A90();
	void Fn8B4840_008B0A90();
	void Fn8B4980_008B0A90();
	void Fn8B4BA0_008B0A90();
	void Fn8B5250_008B0A90();
	bool Fn8B53C0_008B0A90(cRZString *name, int line);
	void Fn8B5460_008B0A90();
	bool DoMessageD3_008B0A90(cGZMsgD3_008B0A90 *m);
	bool Fn8B5880_008B0A90(int idx);
	Obj22_008B0A90 *Fn8AFE40_008B0A90(cRZString *name);
	void Fn8AFED0_008B0A90();
	void Fn8AF930_008B0A90();
	void Fn8AF980_008B0A90(void *win, int line);
	void Fn8AFF60_008B0A90();
	int Fn8AFF20_008B0A90(cRZString *name);
	void Fn8B0C40_008B0A90(int k);
	void Fn8B2E70_008B0A90(cRZAutoRefCount<cIUnk2_008B0A90> *r, cRZString *s);
	void Fn8B30B0_008B0A90();
	void Fn8B0260_008B0A90(int a);
	void Fn8AF840_008B0A90(); void Fn8AF8A0_008B0A90(); void Fn8AF910_008B0A90();
	void *Fn8AFE90_008B0A90();
	bool DoMessageBase_008B0A90(cGZMsgD3_008B0A90 *m);
};

__forceinline void Transfer_008B0A90(N20_008B0A90 *pos, N20_008B0A90 *first, N20_008B0A90 *last)
{
	if (pos != last)
	{
		last->prev->next = pos;
		first->prev->next = last;
		pos->prev->next = first;
		N20_008B0A90 *tmp = pos->prev;
		pos->prev = last->prev;
		last->prev = first->prev;
		first->prev = tmp;
	}
}

// ---- d2: remaining functions of the debugger window class (rough drafts) ----
#include <set>
#define SL_008B0A90(NAME, K, RET, ARGS) struct NAME : Pad_008B0A90<(K) / 4 - 3, W0_008B0A90> { virtual RET m ARGS = 0; };
struct cIFw0_008B0A90 : Fill<5> { virtual void GetSystemService(uint32_t srv, uint32_t iid, void **out) = 0; };
SL_008B0A90(cISel, 0xac, void, (int a, int row))
SL_008B0A90(cIMgrGetBp, 0x4c, void, (void *vec))
SL_008B0A90(cIMgrLine, 0x50, void, (int line, int a, int b, void *s1, void *s2, int c, int d))
SL_008B0A90(cIMgrCur, 0x60, int, ())
SL_008B0A90(cILb188, 0x188, void, ())
SL_008B0A90(cICellSet, 0x1c0, void, (int col, int row, const char *text, int len, int one, int zero))
SL_008B0A90(cIAddRow, 0x1c0, void, (int col, int row, const char *text, int len, int one, int zero))
SL_008B0A90(cIUnkWin, 0x2c, void, (void *p))
SL_008B0A90(cIMgrFind, 0x1c, int, (void *a, void *b))
SL_008B0A90(cIMgrSel, 0x24, void, (int idx))

struct sInfoX_008B0A90 { cIKey_008B0A90 *f0; char pad_0x4[0x40 - 4]; int f40; char pad_0xad44[4]; char f48; char pad_0xad49[3]; int f4c; L20_008B0A90 l50; };

struct cDbgWinX_008B0A90 : cDbgWinD3_008B0A90
{
	bool Base99BC31_008B0A90();      // 0x0099BC31
	void *Base99A804_008B0A90();     // 0x0099A804
	void SetTargetA_008B0A90(bool b);   // 0x008AF280
	void SetTargetB_008B0A90(bool b);   // 0x008AF3C0
	void SetTargetC_008B0A90(bool b);   // 0x008AF500
	void *Shutdown8B1BF0_008B0A90();
	bool Fn8B1E00_008B0A90(sInfoX_008B0A90 *info);
	bool Fn8B2380_008B0A90(bool x);
	bool Fn8B2960_008B0A90(bool selectLine, bool showMark);
	void Fn8B1ED0x_008B0A90(cRZString *s);   // 0x008B1ED0 (stdcall, one argument)
	void Fn8B2C80_008B0A90(cILb188 *lb, cRZString *text);
	cDbgWinX_008B0A90 *Ctor8B2AC0_008B0A90();
	void Fn8B3550_008B0A90();
	int Fn8B32B0_008B0A90(sInfoX_008B0A90 *seed, cRZString *name, int line);
	void Fn8B2E70x_008B0A90(cRZAutoRefCount<cIUnk2_008B0A90> *r, cRZString *s);
	void Base99B6A5_008B0A90();      // 0x0099B6A5
	void Fn8AEBC0_008B0A90(int a, int b);   // 0x008AEBC0
	bool Fn8B0A90(cRZString *a, cRZString *b);
	void Fn8B2540_008B0A90(sInfoX_008B0A90 *s);
	static bool Fn8B0860_008B0A90(char *self);
	static bool Base8AED10_008B0A90(char *self);   // 0x008AED10 (thiscall in the original)
	std::set<sInfoX_008B0A90 *> sets;
};

#pragma code_seg()

SL_008B0A90(cIWinSlot14, 0x14, struct cIWinF_008B0A90 *, ())
SL_008B0A90(cIWinSlot110, 0x110, void, (int flags, int on))
SL_008B0A90(cIWinSlot38, 0x38, void *, ())
SL_008B0A90(cIWinSlot2c, 0x2c, void, (void *p))
SL_008B0A90(cIMgrSlot2c, 0x2c, void *, (void *p))
SL_008B0A90(cIWinSlotC0, 0xc0, void *, ())
SL_008B0A90(cIWinSlotD8, 0xd8, void, (void *p))
SL_008B0A90(cIWinSlot78, 0x78, void, (int a, int b, int c))
SL_008B0A90(cIWinSlot60, 0x60, void, (int a, int b, int c, int d))
SL_008B0A90(cIWinSlot30, 0x30, void, (int a))
SL_008B0A90(cIWinSlot118, 0x118, int, (int a, int b))
SL_008B0A90(cIWinSlot104, 0x104, void, (int a, int b, int c))
SL_008B0A90(cIWinSlot4c, 0x4c, void, (int a, int b, int c, int d))
SL_008B0A90(cIWinSlot3c, 0x3c, void, (void *p))
SL_008B0A90(cIWinSlot40, 0x40, void, (int a))
struct cIWinF_008B0A90 : Pad_008B0A90<0x14 / 4 - 3, W0_008B0A90> { virtual void m(); };

#pragma code_seg()

SL_008B0A90(cSvc5c, 0x5c, void, (void *p))
SL_008B0A90(cSvcA4, 0xa4, int, (void *win))
SL_008B0A90(cSvcB0, 0xb0, void, (void *a, void *b, int c, int d, int e))
SL_008B0A90(cDlg48, 0x48, int, (int *out))
SL_008B0A90(cDlg44, 0x44, void, (void *p))
SL_008B0A90(cDlg14, 0x14, void, (int a))
SL_008B0A90(cDlgC, 0xc, cIWinSlot2c *, ())
SL_008B0A90(cWin100, 0x100, void, (uint32_t id))
SL_008B0A90(cWinE0, 0xe0, void, (int a, int b))
SL_008B0A90(cObj34, 0x34, void, (int a))
SL_008B0A90(cMgrC, 0xc, bool, (uint32_t iid, uint32_t srv, void *out))
SL_008B0A90(cObj10b, 0x10, bool, (int a))
SL_008B0A90(cObj10c, 0x10, bool, (void *a, void *b, void *c))
SL_008B0A90(cObj14, 0x14, void, ())
SL_008B0A90(cFw24, 0x24, void, (void *p))
cIMgrD3_008B0A90 *Get90DDF1_008B0A90();   // 0x0090DDF1
struct cIDlgSvcPtr_008B0A90 { void *p; cIDlgSvcPtr_008B0A90() : p(0) {} ~cIDlgSvcPtr_008B0A90(); cSvcB0 *operator->() const { return (cSvcB0 *)p; } };   // destructor 0x004177F0

extern const char gStrAC8778[], gStrA8E1E0_008B0A90[];
struct sDlgRes_008B0A90 { int type; int f4; int val; int fc; int f10; };
SL_008B0A90(cDlg48b, 0x48, bool, (sDlgRes_008B0A90 *out))
struct sDlgBase9A_008B0A90 { sDlgBase9A_008B0A90 *Ctor(); };
#pragma code_seg(".text$008B0A90")
bool cDbgWinX_008B0A90::Fn8B0A90(cRZString *a0, cRZString *a1)
{
    bool ok = false;
    cIDlgSvcPtr_008B0A90 svc;
    cIFw0_008B0A90 *fw = (cIFw0_008B0A90 *)RZGetFramework();
    if (fw)
        fw->GetSystemService(0xa417445e, 0x5a4, &svc.p);
    if (svc.p)
    {
        char *dlg;
        void *mem = ::operator new(0x364);
        if (mem)
        {
            ((sDlgBase9A_008B0A90 *)mem)->Ctor();
            *(long *)mem = 0xac7630;
            *(long *)((char *)mem + 4) = 0xac73d0;
            dlg = (char *)mem;
        }
        else
            dlg = 0;
        if (dlg)
            ((W0_008B0A90 *)dlg)->AddRef();
        cIWinSlot2c *win = ((cDlgC *)dlg)->m();
        ((cWin100 *)win)->m(0x2baad750);
        ((cWinE0 *)win)->m(200, 200);
        ((cIWinSlot110 *)win)->m(0x100, 1);
        ((cDlg14 *)dlg)->m(2);
        ((cDlg44 *)dlg)->m(a0);
        sDlgRes_008B0A90 res;
        if (((cSvcA4 *)svc.p)->m(win) && ((cDlg48b *)dlg)->m(&res))
        {
            if (res.type == 2)
            {
                ((cObj34 *)a1)->m(res.val);
                ok = true;
            }
            else
            {
                cSvcB0 *p = (cSvcB0 *)svc.p;
                p->m(&cRZString(gStrAC8778), &cRZString(gStrA8E1E0_008B0A90), 0, 1, 0);
            }
        }
        ((cSvc5c *)svc.p)->m(win);
        ((W0_008B0A90 *)dlg)->Release();
    }
    return ok;
}
#pragma code_seg()
// submitted: f1-c; model claude-fable-5-2
