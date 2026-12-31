// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZDrawContext.h"
#include "cIGZDrawSystem.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMgr.h"
#include "models/RZSysServPtr.h"

// (the fade effect a window surface exposes)
class cIGZWinSurfaceFade : public cIGZUnknown
{
public:
	virtual void SetFade(uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha) = 0;   // slot 3
};


typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

// (a buffer's drawing access: slot 4)
class cIGZBufferPixels : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual cIGZDrawContext *GetPixels() = 0;   // slot 4
};

template <class T> __forceinline void SafeReleaseP(T **pp)
{
	if (*pp)
	{
		(*pp)->Release();
		*pp = 0;
	}
}

// ---- two list-owning windows laid out as interface (+0) and cGZWin (+4); only the

// ======= f31's notifier: the 0x118-byte label window it creates (names inferred) =======
template <int K, int N> struct TIdx {};
template <class B, int K, int N> struct TPad : TPad<B, K, N - 1> { virtual void tp(TIdx<K, N>) = 0; };
template <class B, int K> struct TPad<B, K, 0> : B {};
struct cNtfPad0 : cIGZUnknown {};

// the interface at +0xD8 of the label window
class cIGZLabelB : public cIGZUnknown
{
public:
	virtual cGZWin *GetWin() = 0;   // slot 3
	virtual bool SetFont(cIGZUnknown *font, bool a, bool b) = 0;   // slot 4
	virtual bool SetText(const void *info) = 0;   // slot 5
};

class cGZWinLabel : public cGZWin, public cIGZLabelB
{
public:
	cGZWinLabel();   // 0x009D9C6C
	virtual ~cGZWinLabel();   // 0x009D9A18 (0x009D9CD3 deleting)

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009D9624
	virtual bool DoMessage(cGZMessage &msg);   // 0x009D96C9
	virtual bool Init();   // 0x009D9CEF
	virtual bool Shutdown();   // 0x009D9664
	virtual bool GZPaint();   // 0x009D96A6
	virtual bool Layout();   // slot 151, 0x009DA106
	virtual void ColorOut(uint32_t *out, uint32_t rgb);   // slot 152, 0x009D980E

	virtual cGZWin *GetWin();   // 0x0095BA6F
	virtual bool IsPointInWindowScreenCoordinates(int32_t x, int32_t y);   // 0x0093877E (shared stub)
	virtual bool IsPointInWindowWindowCoordinates(int32_t x, int32_t y);   // 0x0093877E
	virtual uint32_t IsPointInWindowParentCoordinates(int32_t x, int32_t y);   // 0x0093877E
	virtual bool SetFont(cIGZUnknown *font, bool a, bool b);   // 0x009D97B0
	virtual bool SetText(const void *info);   // 0x009DA05E
	virtual uint32_t AddRef();
	virtual uint32_t Release();

protected:
	cIGZUnknown *objDC;            // +0xDC
	uint8_t flagE0;
	uint8_t flagE1;
	cIGZBuffer *surfE4;            // +0xE4
	cRZRect rectE8;                // +0xE8
	cRZRect rectF8;                // +0xF8
	uint32_t v108, v10C, v110, v114;
};

#pragma code_seg(".text$009D9C6C")
cGZWinLabel::cGZWinLabel() : objDC(0), flagE0(0), flagE1(0), surfE4(0), rectF8(0, 0, 0, 0), v108(0), v10C(0), v110(0), v114(0)
{
}

#pragma code_seg(".text$009D9A18")
cGZWinLabel::~cGZWinLabel()
{
	cGZWinLabel::Shutdown();
}

#pragma code_seg(".text$009D9624")
bool cGZWinLabel::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 0x22C010CF)
		*outPtr = static_cast<cIGZLabelB *>(this);
	else if (iid == 0xE98B2F57)
		*outPtr = this;
	else
		return cGZWin::QueryInterface(iid, outPtr);
	AddRef();
	return true;
}

#pragma code_seg(".text$009D9664")
bool cGZWinLabel::Shutdown()
{
	if (surfE4)
	{
		surfE4->Shutdown();
		surfE4->Release();
		surfE4 = 0;
	}
	SafeReleaseP(&objDC);
	return cGZWin::Shutdown();
}

#pragma code_seg(".text$009D96A6")
bool cGZWinLabel::GZPaint()
{
	member6C->Blt(surfE4, rectE8, rect24);
	return true;
}

#pragma code_seg(".text$009D9CEF")
bool cGZWinLabel::Init()
{
	if (!IsInitialized())
	{
		SetFlag(0x8000000, true);
		cGZWin::Init();
		cIGZGraphicSystem *gfx = RZGetGraphicSystem();
		if (gfx)
		{
			gfx->CreateBuffer(&surfE4);
			surfE4->Init(0x100, 0x40, cGZBufferColorType(1));
		}
		HideWindow();
	}
	return true;
}

#pragma code_seg(".text$009D97B0")
bool cGZWinLabel::SetFont(cIGZUnknown *font, bool a, bool b)
{
	bool changed = false;
	if (font != objDC)
	{
		if (font)
			font->AddRef();
		if (objDC)
			objDC->Release();
		objDC = font;
		changed = true;
	}
	if ((uint8_t)a != flagE0 || (uint8_t)b != flagE0)
	{
		flagE0 = a;
		flagE1 = b;
		changed = true;
	}
	if (changed)
		IsInitialized();
	return true;
}

#pragma code_seg(".text$009D980E")
void cGZWinLabel::ColorOut(uint32_t *out, uint32_t rgb)
{
	*out = surfE4->ConvertRGBValueToNative(rgb >> 16, rgb >> 8, rgb);
}

#pragma code_seg(".text$009D96C9")
bool cGZWinLabel::DoMessage(cGZMessage &msg)
{
	switch (msg.type)
	{
	case 0xE2C7C83C:
		if (surfE4)
		{
			ColorOut(&v110, msg.data1);
			Layout();
		}
		break;
	case 0xE2C7C83B:
		if (surfE4)
		{
			ColorOut(&v10C, msg.data1);
			Layout();
		}
		break;
	case 0xE2C7C83A:
		if (surfE4)
		{
			ColorOut(&v108, msg.data1);
			Layout();
		}
		break;
	case 0xE2C7C839:
		HideWindow();
		break;
	case 0xE2C7C838:
		if (Layout())
		{
			SetFlag(0x800, true);
			PullToFront();
			SetFlag(0x800, false);
			ShowWindow();
		}
		break;
	default:
		return false;
	}
	return true;
}


// ======= the notifier itself (class from dec/f31_ntf.cpp) =======
class cRZCallbackTimer
{
public:
	cRZCallbackTimer();   // 0x00932C23
	virtual ~cRZCallbackTimer();   // 0x00932AFE
	virtual void V1(uint32_t a);
	virtual void V2();
	virtual void V3(uint32_t a);
	virtual void V4(); virtual void V5(uint32_t a, uint32_t b); virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9(void (*cb)(), int flag);
protected:
	uint8_t data[0x28 - 4];
};

// the window service (0x00913C46; slot 3 gives the window manager)
class cNtfWinMgr : public cIGZUnknown
{
public:
	virtual void s3() = 0; virtual void s4() = 0; virtual void s5() = 0; virtual void s6() = 0;
	virtual void s7() = 0; virtual void s8() = 0; virtual void s9() = 0; virtual void s10() = 0;
	virtual void s11() = 0; virtual void s12() = 0; virtual void s13() = 0;
	virtual bool Add(cIGZWin *win) = 0;   // slot 14
	virtual void s15() = 0; virtual void s16() = 0; virtual void s17() = 0; virtual void s18() = 0; virtual void s19() = 0;
	virtual void s20() = 0; virtual void s21() = 0; virtual void s22() = 0; virtual void s23() = 0; virtual void s24() = 0;
	virtual void s25() = 0; virtual void s26() = 0; virtual void s27() = 0; virtual void s28() = 0; virtual void s29() = 0;
	virtual void s30() = 0; virtual void s31() = 0; virtual void s32() = 0; virtual void s33() = 0; virtual void s34() = 0;
	virtual void s35() = 0;
	virtual bool QI3(uint32_t a, uint32_t b, void **out) = 0;   // slot 36
};
struct cNtfSvcPad : TPad<cNtfPad0, 30, 0> { virtual cNtfWinMgr *GetWinMgr() = 0; };
struct cNtfSvcPad2 : TPad<cNtfSvcPad, 31, 20> { virtual bool Fw(cGZWin *w) = 0; };
class cNtfWinSvcOld : public cIGZUnknown
{
public:
	virtual cNtfWinMgr *GetWinMgr() = 0;   // slot 3
};
typedef cNtfSvcPad2 cNtfWinSvc;
cNtfWinSvc *RZGetNtfWinSvc();   // 0x00913C46

// the message service (0x00913B97)
class cNtfMsgSvc : public cIGZUnknown
{
public:
	virtual void s3() = 0;
	virtual void Post(const cGZMessage *m, int flag) = 0;   // slot 4
	virtual void Add(void *target, uint32_t type) = 0;   // slot 5
};
cNtfMsgSvc *RZGetNtfMsgSvc();   // 0x00913B97

struct cNtfInfo { uint32_t pad0; uint32_t flags; uint8_t pad1[0x20]; uint32_t id; };

struct cNtfMsg
{
	cNtfMsg(uint32_t t) : type(t), data1(0), data2(0), data3(0) {}
	uint32_t type, data1, data2, data3;
};

class cNotifierF31 : public cIGZUnknown
{
public:
	cNotifierF31();    // 0x009D9F0E
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009D9841
	virtual uint32_t AddRef();                                  // 0x00968B60
	virtual uint32_t Release();                                 // 0x009D9863
	virtual bool Slot3(const cGZMessage *msg);                  // 0x009D9EA8
	virtual bool Init(cIGZUnknown *font, bool a, bool b);      // 0x009D9D57
	virtual bool Shutdown();                                       // 0x009D987A
	virtual ~cNotifierF31();                                    // body 0x009D9833

	bool Notify(uint32_t id, uint32_t a, uint32_t b);           // 0x009D9996
	bool SetTarget(uint32_t target);                            // 0x009D9A5F
	bool ClearTarget(uint32_t target);                          // 0x009D9A81
	cIGZLabelB *Helper9930();                                   // 0x009D9930
	bool CaseA9ABB(const cGZMessage *msg);                      // 0x009D9ABB
	bool CaseB9B69(const cGZMessage *msg);                      // 0x009D9B69
	bool CaseC9BB1(const cGZMessage *msg);                      // 0x009D9BB1

protected:
	int32_t refCount;       // +4
	bool b08;               // +8
	cRZCallbackTimer timer; // +0xC
	uint32_t f34, f38, f3C; // +0x34
	bool active;            // +0x40
	uint32_t f44;           // +0x44
	uint32_t target;        // +0x48
};

#pragma code_seg(".text$009D9C27")
void __cdecl NtfTimerCb()
{
	cNtfMsgSvc *s = RZGetNtfMsgSvc();
	if (s)
	{
		static cNtfMsg msg(0x533CCA1E);
		s->Post((const cGZMessage *)&msg, 0);
	}
}

#pragma code_seg(".text$009D9D57")
bool cNotifierF31::Init(cIGZUnknown *font, bool a, bool b)
{
	if (!b08)
	{
		cNtfWinSvc *svc = RZGetNtfWinSvc();
		if (svc)
		{
			cNtfWinMgr *wm = svc->GetWinMgr();
			if (wm)
			{
				cNtfMsgSvc *ms = RZGetNtfMsgSvc();
				if (ms)
				{
					ms->Add(this, 0x533CCA1E);
					ms->Add(this, 0x22C010D0);
					ms->Add(this, 0x22C010D1);
					ms->Add(this, 0x22C010D2);
					ms->Add(this, 0x22C010D5);
					ms->Add(this, 0x22C010D6);
					ms->Add(this, 0x22C010D8);
				}
				cGZWinLabel *w = new cGZWinLabel;
				cIGZLabelB *lb = w;
				bool ok = false;
				if (lb)
				{
					lb->AddRef();
					lb->SetFont(font, a, b);
					cGZWin *g = lb->GetWin();
					g->SetID(0x82F0121D);
					g->HideWindow();
					ok = wm->Add(g);
					lb->Release();
				}
				if (!ok)
				{
					Shutdown();
					return false;
				}
				timer.V3(0x2EE);
				timer.V1(0x2EE);
				timer.V9(NtfTimerCb, 0);
				b08 = true;
			}
		}
	}
	return true;
}

#pragma code_seg(".text$009D9930")
cIGZLabelB *cNotifierF31::Helper9930()
{
	cNtfWinSvc *svc = RZGetNtfWinSvc();
	if (svc)
	{
		cNtfWinMgr *wm = svc->GetWinMgr();
		if (wm)
		{
			cIGZLabelB *local = 0;
			if (wm->QI3(0x82F0121D, 0x22C010CF, (void **)&local))
			{
				if (svc->Fw(local->GetWin()))
				{
					local->Release();
					return local;
				}
				local->Release();
			}
		}
	}
	return 0;
}

#pragma code_seg(".text$009D9B69")
bool cNotifierF31::CaseB9B69(const cGZMessage *msg)
{
	if (active)
	{
		cNtfInfo *info = (cNtfInfo *)msg->data1;
		if (info)
		{
			cIGZLabelB *w = Helper9930();
			if (w)
			{
				w->SetText(info);
				return SetTarget(info->id);
			}
		}
	}
	return false;
}


#pragma code_seg(".text$009D9ABB")
bool cNotifierF31::CaseA9ABB(const cGZMessage *msg)
{
	cNtfInfo *info = (cNtfInfo *)msg->data1;
	if (info && RZGetNtfWinSvc())
	{
		cIGZLabelB *w = Helper9930();
		if (w)
		{
			ClearTarget(target);
			w->SetText(info);
			target = info->id = ++f44;
			if (info->flags & 1)
				SetTarget(info->id);
			if (info->flags & 2)
			{
				if (!active)
					SetTarget(info->id);
				timer.V7();
			}
			else
			{
				f3C = 0;
				f34 = 1;
				f38 = 3;
				timer.V7();
				timer.V5(0, 0);
			}
			return true;
		}
	}
	return false;
}

// ---- the label text: the caption fitted to the label's width ----
struct cNtfStrTool   // (the std::string part of a cRZString; the game-code copies of erase/append)
{
	void erase(uint32_t pos, uint32_t n);   // 0x004425C0
	void append(const char *s, uint32_t n);   // 0x004D8650
	const char *start;
	const char *finish;
};
struct cNtfRZStr { void RTrim(); };   // 0x0090E887

struct cNtfFontA : TPad<cNtfPad0, 40, 39> { virtual int Fit(const char *text, uint32_t n, int width, int flag) = 0; };
struct cNtfFont : TPad<cNtfFontA, 41, 5> { virtual int TextWidth(const char *text, uint32_t n) = 0; };

struct cNtfNames : TPad<cNtfPad0, 42, 32> { virtual cIGZString *Lookup(uint32_t id) = 0; };
cNtfNames *RZGetNtfNames();   // 0x00913C72

void __cdecl NtfFree(void *p);   // 0x0090CF63

// (a cRZString built from a literal: its constructor is 0x00408480; destroyed inline)
struct cNtfDots
{
	cNtfDots(const char *s);   // 0x00408480
	~cNtfDots()
	{
		vptr = (void *)0x00A80810;
		if (start)
			NtfFree(start);
	}
	void *vptr;
	char *start;
	char *finish;
	char *eos;
	uint32_t refCount;
};

bool __cdecl NtfFit(cRZString *s, int width, cNtfFont *font);   // 0x009D9F56

struct cNtfText
{
	uint32_t pad0;
	uint32_t flags;      // +4
	cIGZString *text;    // +8
	cRZRect rect;        // +0xC
	uint32_t colA, colB, colC;   // +0x1C
};

#pragma code_seg(".text$009DA05E")
bool cGZWinLabel::SetText(const void *vinfo)
{
	const cNtfText *info = (const cNtfText *)vinfo;
	if (info->text)
	{
		((cIGZString &)caption) = *info->text;
		NtfFit(&caption, 0x100, (cNtfFont *)objDC);
	}
	else
		((cNtfStrTool *)((char *)&caption + 4))->erase(0, (uint32_t)-1);
	rectF8 = info->rect;
	uint32_t fl = info->flags;
	v114 = fl;
	if (!(fl & 0xFFFF0000))
		v114 = fl | 0x8000000;
	if (surfE4)
	{
		ColorOut(&v108, info->colA);
		ColorOut(&v10C, info->colB);
		ColorOut(&v110, info->colC);
	}
	return true;
}

#pragma code_seg()
