// NM 008B2AC0 cDbgWinX::Ctor8B2AC0: orig 166 B, ours 166 B, 10 diff lines; constructor; only instruction scheduling of the stores differs
// NM 008B0320 cObjB::Dtor8B0320: orig 126 B, ours 133 B, 74 diff lines; destructor of the breakpoint-manager object, tree member cleared by hand
// NM 008B1BF0 cDbgWinX::Shutdown8B1BF0: orig 264 B, ours 228 B, 42 diff lines; virtual Shutdown of the debugger window
// NM 008B1E00 cDbgWinX::Fn8B1E00: orig 206 B, ours 218 B, 66 diff lines; logic transcribed from the disassembly; remaining differences are register allocation and instruction order
// NM 008B2380 cDbgWinX::Fn8B2380: orig 444 B, ours 296 B, 168 diff lines; std::set iteration/erase written with STLport iterators instead of the inlined tree code
// NM 008B2C80 cDbgWinX::Fn8B2C80: orig 492 B, ours 207 B, 127 diff lines; logic approximate (fills a listbox from text); original is 492 B
// NM 008B3550 cDbgWinX::Fn8B3550: orig 503 B, ours 460 B, 131 diff lines; logic approximate (breakpoint list refresh); string temps simplified
// NM 008B32B0 cObjBy::Fn8B32B0: orig 665 B, ours 563 B, 317 diff lines; breakpoint creation; tail (set insert, 6C0030/412040 helpers) not transcribed
// NM 008B0A90 cDbgWinX::Fn8B0A90: orig 419 B, ours 387 B, 174 diff lines; modal dialog creation; string literal contents unknown
// NM 008B0860 cDbgWinX::Init: orig 372 B, ours 329 B, 131 diff lines; service registration; string literal contents unknown
// NM 008B2960 cDbgWinX::Fn8B2960: orig 345 B, ours 397 B, 189 diff lines; middle part guessed; calls members of the debug window via inferred slots
// NM 008B2E70 cDbgWinX::Fn8B2E70x: orig 572 B, ours 735 B, 274 diff lines; listbox creation as a straight sequence of virtual calls; string literal contents unknown
#include <string.h>
#include <stdio.h>
#include <vector>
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
	virtual void PushNil() = 0; virtual void PushNumber(double n) = 0; virtual void s50() = 0;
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
#define VF(t, o) (*(volatile t *)((char *)this + (o)))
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

template <int N, class B> struct Pad : Pad<N - 1, B> { virtual void f(Idx<N>, B *) = 0; };
template <class B> struct Pad<0, B> : B {};
struct W0 { virtual bool qi(uint32_t, void **) = 0; virtual uint32_t AddRef() = 0; virtual uint32_t Release() = 0; };

// ---- d3 debugger window model (names inferred)
struct cLB0 : Pad<88, W0> { virtual void v91(int col, int row, int one, uint32_t color) = 0; };       // 0x16c
struct cLBa : Pad<5, cLB0> { virtual void v97(int a, int b, int c, int d) = 0; virtual void v98() = 0; };  // 0x184, 0x188
struct cLBb : Pad<13, cLBa> { virtual void v112(int col, int row, const char *text, int len, int a, int b) = 0; };  // 0x1c0

struct cIKey : Pad<7, W0> { virtual int v10() = 0; };
struct cIObj13c : Pad<7, W0> { virtual int v10(const cRZString *name, struct L20 *out) = 0; };
struct cIObj130 : Pad<1, W0> { virtual lua_State *GetState() = 0; virtual void v5(int r) = 0; virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0; virtual void v9(void *out) = 0; virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13(void *out) = 0; };
struct cIMgrD3 : Pad<6, W0>
{
	virtual void v9(int key) = 0;
	virtual void v10(int key) = 0; virtual void v11() = 0; virtual void v12() = 0;
	virtual void v13(int key, void *a, void *b) = 0; virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
	virtual void v18(int k) = 0; virtual void v19() = 0;
	virtual bool v20(int key, void *a, void *b, void *c, void *d, void *e, int f) = 0;
};
struct cIX4 : Pad<11, W0> { virtual void v14(void *w, uint32_t type, int a, int b, int c) = 0; };

struct cVar { char b[0x14]; cVar(); cVar(const cVar &o); ~cVar(); };   // 0x9166D4 / 0x916712 / 0x915EB5
struct sVar { int kind; int type; cRZString name; cVar val; sVar() : kind(0), type(-1) {} sVar(const sVar &o); };
struct Obj20 { int f0; cRZString s4; int f18; char f1c; cRZString s20; Obj20(); Obj20(const Obj20 &o); };
struct Obj21 { cRZString s0; int f14; cRZString s18; int f2c; Obj21(); Obj21(const Obj21 &o); };
struct Obj22 { cRZString s0; cRZString s14; cRZString s28; cRZAutoRefCount<cIUnk2> f3c; int f40; Obj22(); Obj22(const Obj22 &o); ~Obj22(); };
struct N20 { N20 *next, *prev; Obj20 d; };
struct N21 { N21 *next, *prev; Obj21 d; };
struct N22 { N22 *next, *prev; Obj22 d; };
struct N23 { N23 *next, *prev; sVar d; };
struct sAlloc { sAlloc() {} };
struct L20 { N20 *head; L20(const sAlloc &a); __declspec(noinline) void clear(); __declspec(noinline) N20 *NewNode(const Obj20 &o);
	__forceinline void Destroy() { clear(); FreeNode2(head); } };
struct L21 { N21 *head; __declspec(noinline) void clear(); };
struct L22 { N22 *head; __declspec(noinline) void clear(); };
struct L23 { N23 *head; __declspec(noinline) void clear(); };
struct NS { NS *next, *prev; cRZString v; };
struct LS
{
	NS *head;
	__forceinline LS() { head = (NS *)RZSTLAlloc(sizeof(NS)); head->next = head; head->prev = head; }
	__forceinline void Destroy()
	{
		NS *p = head->next;
		while (p != head)
		{
			NS *n = p;
			p = p->next;
			cRZString *pv = &n->v;
			pv->~cRZString();
			RZSTLFree(n);
		}
		head->next = head;
		head->prev = head;
		RZSTLFree(head);
	}
};
template <class N> __forceinline void LinkBack(N *head, N *n) { n->prev = head->prev; n->next = head; head->prev->next = n; head->prev = n; }

struct cFrameD3   // sub-object at +0x138 of the debugger window
{
	int level;
	bool Fn8B3C00(cIObj130 *src, L21 *out);
	bool Fn8B3E00(cIObj130 *src, int lvl, uint32_t flags, L23 *out, bool values);
	void Fn8B1FA0(int kind, cRZString *out);
	void Fn8B2090(int type, cRZString *out);
	void Fn8B0690(void *lua, cVar *v);
};
struct cSub14c { int Fn8AE780(cIObj13c *a); bool Fn8B1D60(cIObj13c *a, int idx, cRZString *name, int *row); };

struct W1 : Pad<33, W0> { virtual bool GetChildAs(uint32_t id, uint32_t iid, void **out) = 0; };   // 0x90
struct W2 : Pad<71, W1> { virtual uint32_t MakeColor(uint8_t r, uint8_t g, uint8_t b) = 0; };       // 0x1b0
struct W3 : Pad<44, W2> { virtual void v153() = 0; virtual void v154() = 0; virtual void v155() = 0; virtual void v156() = 0; virtual void v157(int a, int b) = 0; };

struct cGZMsgD3 { uint32_t type, data1, data2, data3; };

struct cDbgWinD3 : W3
{
	cIX4 *f04;
	char pad_0x8[0x128 - 8];
	void *vt128;
	cIMgrD3 *mgr;             // 12c
	cRZAutoRefCount<cIObj130> src;   // 130
	cRZAutoRefCount<cLBb> lb;       // 134
	int level;                // 138
	cRZAutoRefCount<cIObj13c> f13c;  // 13c
	W3 *f140; W3 *f144; W3 *f148;
	cSub14c s14c;             // 14c
	L22 bps;                  // 150
	int f154, f158, f15c;
	bool b160, b161; char pad_0xad162[2];
	int f164;

	cFrameD3 *fr() { return (cFrameD3 *)&level; }
	void Fn8B37C0(LS *dst);
	bool GetChildAsD3(uint32_t id, uint32_t iid, void **out) { return GetChildAs(id, iid, out); }
	void Fn8B3890(L20 *out);
	void Fn8B39D0();
	Obj22 *Fn8B45C0(cRZString *name);
	void Fn8B4720();
	void Fn8B4840();
	void Fn8B4980();
	void Fn8B4BA0();
	void PostInit();
	bool Fn8B53C0(cRZString *name, int line);
	void Fn8B5460();
	bool DoMessageD3(cGZMsgD3 *m);
	bool Fn8B5880(int idx);
	Obj22 *Fn8AFE40(cRZString *name);
	void Fn8AFED0();
	void Fn8AF930();
	void Fn8AF980(void *win, int line);
	void Fn8AFF60();
	int Fn8AFF20(cRZString *name);
	void Fn8B0C40(int k);
	void Fn8B2E70(cRZAutoRefCount<cIUnk2> *r, cRZString *s);
	void Fn8B30B0();
	void Fn8B0260(int a);
	void Fn8AF840(); void Fn8AF8A0(); void Fn8AF910();
	void *Fn8AFE90();
	bool DoMessageBase(cGZMsgD3 *m);
};

__forceinline void Transfer(N20 *pos, N20 *first, N20 *last)
{
	if (pos != last)
	{
		last->prev->next = pos;
		first->prev->next = last;
		pos->prev->next = first;
		N20 *tmp = pos->prev;
		pos->prev = last->prev;
		last->prev = first->prev;
		first->prev = tmp;
	}
}

// ---- d2: remaining functions of the debugger window class (rough drafts) ----
#include <set>
struct cIUnkR { virtual bool qi(uint32_t, void **) = 0; virtual uint32_t AddRef() = 0; virtual uint32_t Release() = 0; };
#define SL(NAME, K, RET, ARGS) struct NAME : Pad<(K) / 4 - 3, W0> { virtual RET m ARGS = 0; };
struct cIFw0 : Fill<5> { virtual void GetSystemService(uint32_t srv, uint32_t iid, void **out) = 0; };
SL(cISel, 0xac, void, (int a, int row))
SL(cIMgrGetBp, 0x4c, void, (void *vec))
SL(cIMgrLine, 0x50, void, (int line, int a, int b, void *s1, void *s2, int c, int d))
SL(cIMgrCur, 0x60, int, ())
SL(cILb188, 0x188, void, ())
SL(cICellSet, 0x1c0, void, (int col, int row, const char *text, int len, int one, int zero))
SL(cIAddRow, 0x1c0, void, (int col, int row, const char *text, int len, int one, int zero))
SL(cIUnkWin, 0x2c, void, (void *p))
SL(cIMgrFind, 0x1c, int, (void *a, void *b))
SL(cIMgrSel, 0x24, void, (int idx))

struct sInfoX { cIKey *f0; char pad_0x4[0x40 - 4]; int f40; char pad_0xad44[4]; char f48; char pad_0xad49[3]; int f4c; L20 l50; };

struct cDbgWinX : cDbgWinD3
{
	bool Base99BC31();      // 0x0099BC31
	void *Base99A804();     // 0x0099A804
	void SetTargetA(bool b);   // 0x008AF280
	void SetTargetB(bool b);   // 0x008AF3C0
	void SetTargetC(bool b);   // 0x008AF500
	void *Shutdown8B1BF0();
	bool Fn8B1E00(sInfoX *info);
	bool Fn8B2380(bool x);
	bool Fn8B2960(bool selectLine, bool showMark);
	void Fn8B1ED0x(cRZString *s);   // 0x008B1ED0 (stdcall, one argument)
	void Fn8B2C80(cILb188 *lb, cRZString *text);
	cDbgWinX *Ctor8B2AC0();
	void Fn8B3550();
	int Fn8B32B0(sInfoX *seed, cRZString *name, int line);
	void Fn8B2E70x(cRZAutoRefCount<cIUnk2> *r, cRZString *s);
	void Base99B6A5();      // 0x0099B6A5
	void Fn8AEBC0(int a, int b);   // 0x008AEBC0
	bool Fn8B0A90(cRZString *a, cRZString *b);
	void Fn8B2540(sInfoX *s);
	bool Init();
	bool Base8AED10();   // 0x008AED10 (thiscall in the original)
	std::set<sInfoX *> sets;
};

struct HolderF83 { void *p; HolderF83(); ~HolderF83(); };

#pragma code_seg()

SL(cIWinSlot14, 0x14, struct cIWinF *, ())
SL(cIWinSlot110, 0x110, void, (int flags, int on))
SL(cIWinSlot38, 0x38, void *, ())
SL(cIWinSlot2c, 0x2c, void, (void *p))
SL(cIMgrSlot2c, 0x2c, void *, (void *p))
SL(cIWinSlotC0, 0xc0, void *, ())
SL(cIWinSlotD8, 0xd8, void, (void *p))
SL(cIWinSlot78, 0x78, void, (int a, int b, int c))
SL(cIWinSlot60, 0x60, void, (int a, int b, int c, int d))
SL(cIWinSlot30, 0x30, void, (int a))
SL(cIWinSlot118, 0x118, int, (int a, int b))
SL(cIWinSlot104, 0x104, void, (int a, int b, int c))
SL(cIWinSlot4c, 0x4c, void, (int a, int b, int c, int d))
SL(cIWinSlot3c, 0x3c, void, (void *p))
SL(cIWinSlot40, 0x40, void, (int a))
struct cIWinF : Pad<0x14 / 4 - 3, W0> { virtual void m(); };


#pragma code_seg()

SL(cSvc5c, 0x5c, void, (void *p))
SL(cSvcA4, 0xa4, int, (void *win))
SL(cSvcB0, 0xb0, void, (void *a, void *b, int c, int d, int e))
SL(cDlg48, 0x48, int, (int *out))
SL(cDlg44, 0x44, void, (void *p))
SL(cDlg14, 0x14, void, (int a))
SL(cDlgC, 0xc, cIWinSlot2c *, ())
SL(cWin100, 0x100, void, (uint32_t id))
SL(cWinE0, 0xe0, void, (int a, int b))
SL(cObj34, 0x34, void, (int a))
SL(cMgrC, 0xc, bool, (uint32_t iid, uint32_t srv, void *out))
SL(cObj10b, 0x10, bool, (int a))
SL(cObj10c, 0x10, bool, (void *a, void *b, void *c))
SL(cObj14, 0x14, void, ())
SL(cFw24, 0x24, void, (void *p))
cIMgrD3 *Get90DDF1();   // 0x0090DDF1


#pragma code_seg(".text$008B0860")
bool cDbgWinX::Init()
{
	char *self = (char *)this;
#define p34 ((cIUnkR **)(self + 0x34))
#define p38 ((cIUnkR **)(self + 0x38))
	if (*(char *)(self + 0x24) == 0) {
		cIUnkR *v34 = *p34;
		*(char *)(self + 0x24) = 1;
		if (v34 == 0) {
			cIMgrD3 *m1 = Get90DDF1();
			if (*p34) {
				cIUnkR *t = *p34;
				*p34 = 0;
				t->Release();
			}
			if (((cMgrC *)m1)->m(0x4b2811aa, 0x6b2811a6, p34)) {
				if (!((cObj10b *)*p34)->m(0x7e) && *p34) {
					cIUnkR *t = *p34;
					*p34 = 0;
					t->Release();
				}
			}
			if (*p34 == 0)
				return false;
			{
				cIMgrD3 *m2 = Get90DDF1();
				if (*p38) {
					cIUnkR *t = *p38;
					*p38 = 0;
					t->Release();
				}
				if (((cMgrC *)m2)->m(0x2bd13fb4, 0x2bd144df, p38)) {
					cIUnkR *a = *p34;
					cObj10c *o = (cObj10c *)*p38;
					void *hp; bool bad = !o->m((hp = HolderF83().p), a, &cRZString("sc4app"));
					if (bad && *p38) {
						cIUnkR *t = *p38;
						*p38 = 0;
						t->Release();
					}
				}
			}
			if (*p38 == 0) {
				((cObj14 *)*p34)->m();
				if (*p34) {
					cIUnkR *t = *p34;
					*p34 = 0;
					t->Release();
				}
				return false;
			}
		}
		cIFw0 *fw = (cIFw0 *)RZGetFramework();
		if (fw)
			((cFw24 *)fw)->m(self + 4);
	}
	return Base8AED10();
}
#undef p34
#undef p38
#pragma code_seg()

SL(cWin134, 0x134, int, (long ptr, long len, long x))
SL(cWinCC, 0xcc, void, (const char *text))
SL(cWin4c1, 0x4c, void, (int a))
SL(cSvc18, 0x18, int, (void *s, int a, uint32_t id))
SL(cObj18, 0x18, void, (void *s))
SL(cObjMC, 0xc, void *, ())
void *Ctor8B3200(void *mem);   // 0x008B3200 (thiscall)

#pragma code_seg()
