// NM 008B3890: orig 319 B, ours 327 B; list<cRZString> via 8B37C0 + splice; own LS list; remaining: register allocation, inlined FreeNode2
// NM 008B39D0: orig 552 B, ours 616 B; breakpoint list into listbox; string copy ctor inlined by cl (orig calls RangeInit 0x408420)
// NM 008B3C00: orig 509 B, ours 523 B; stack-frame list (L21); std::string temp via assign(begin,end); block order
// NM 008B3E00: orig 1030 B, ours 1044 B; locals/upvalues into L23; second loop temp-string path differs from orig
// NM 008B42C0: orig 277 B, ours 269 B; Obj15::Fn8B42C0 breakpoint find/create; instruction order
// NM 008B45C0: orig 339 B, ours 359 B; Obj22 build + push_back; inlined RangeInit vs call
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

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};

struct lua_State { char pad_0xad0[0x10]; void *l_G; char pad_0x14[0x2e - 0x14]; unsigned short nCcalls; };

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

template <int N, class B> struct Pad : Pad<N - 1, B> { virtual void f(Idx<N>, B *) = 0; };
template <class B> struct Pad<0, B> : B {};
struct W0 { virtual bool qi(uint32_t, void **) = 0; virtual uint32_t AddRef() = 0; virtual uint32_t Release() = 0; };

// ---- d3 debugger window model (names inferred)
struct cLB0 : Pad<88, W0> { virtual void v91(int col, int row, int one, uint32_t color) = 0; };       // 0x16c
struct cLBa : Pad<5, cLB0> { virtual void v97(int a, int b, int c, int d) = 0; virtual void v98() = 0; };  // 0x184, 0x188
struct cLBb : Pad<13, cLBa> { virtual void v112(int col, int row, const char *text, int len, int a, int b) = 0; };  // 0x1c0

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

#pragma code_seg()

#pragma code_seg(".text$008B5460")
void cDbgWinD3::Fn8B5460()
{
	if (f13c)
	{
		int i = 0;
		int row = -1;
		cRZString name;
		int n = s14c.Fn8AE780(f13c);
		if (n > 0)
		{
			for (;;)
			{
				if (!s14c.Fn8B1D60(f13c, i, &name, &row))
					break;
				if (name.size() == 4 && !memcmp(name.c_str(), (const char *)0xac735c, 4))
				{
					i++;
					if (i < n)
						continue;
					break;
				}
				Obj22 *info = Fn8AFE40(&name);
				if (!info)
				{
					info = Fn8B45C0(&name);
					if (!info)
						break;
				}
				if (b160)
					Fn8B53C0((cRZString *)info, -1);
				int sel = row;
				if (sel < 0)
					sel = 0;
				if (info->f40 != sel)
				{
					uint32_t c1 = MakeColor(0xff, 0xff, 0xff);
					((cLBb *)info->f3c.p)->v91(2, info->f40, 1, c1);
					if (sel > 0)
					{
						uint32_t c2 = MakeColor(0, 0x88, 0xff);
						((cLBb *)info->f3c.p)->v91(2, sel, 1, c2);
						if (b160)
							Fn8AF980(info->f3c.p, sel);
					}
				}
				info->f40 = sel;
				break;
			}
		}
	}
}

#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/game/cGZWinLuaScriptView/D58_DbgWin5460.cpp
