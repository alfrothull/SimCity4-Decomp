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
#include "cRZTimer.h"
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

// ======= the ticker window (names inferred): a cGZWin that scrolls a queue of text entries =======
template <int K, int N> struct TIdx {};
template <class B, int K, int N> struct TPad : TPad<B, K, N - 1> { virtual void tp(TIdx<K, N>) = 0; };
template <class B, int K> struct TPad<B, K, 0> : B {};

struct cTickPad0 : cIGZUnknown {};

// the text font (slots as used here)
struct cTickFontA : TPad<cTickPad0, 11, 9> { virtual void Slot12() = 0; };
struct cTickFontB : TPad<cTickFontA, 12, 24> { virtual int Slot37(int a, int b) = 0; };
struct cTickFontC : TPad<cTickFontB, 13, 2> { virtual int CharsWidth(const char *text, uint32_t n) = 0; };
struct cTickFontD : TPad<cTickFontC, 14, 7> { virtual int TextWidth(const char *text, uint32_t n) = 0; };
struct cTickFontE : TPad<cTickFontD, 15, 2> { virtual void DrawText(cIGZBuffer *s, int x, int y, const char *text, uint32_t n, uint32_t c1, uint32_t c2, int a, int b) = 0; };
struct cTickFontF : TPad<cTickFontE, 16, 3> { virtual bool Begin(cIGZBuffer *s) = 0; virtual void End(cIGZBuffer *s) = 0; };
typedef cTickFontF cTickFont;

class cTickMsgSvcA : public cIGZUnknown { public: virtual void s3() = 0; virtual void Post(const cGZMessage *m, int flag) = 0; };
cTickMsgSvcA *RZGetTickMsgSvc();   // 0x00913B97

typedef void (*AccelCallback)(uint32_t a, uint32_t b);
class cAccelItemF
{
public:
	cAccelItemF(uint32_t a1, cIGZUnknown *a2, cIGZUnknown *a3, uint32_t a4, uint32_t a5, uint32_t a6,
		uint32_t a7, uint32_t a8, const cGZMessage *a9, AccelCallback a10, uint32_t a11);   // 0x009D60CD
	virtual ~cAccelItemF();   // 0x009D603B (0x009D6169 deleting)

	uint32_t f04, f08;
	cIGZUnknown *u1;     // +0x0C
	cIGZUnknown *u2;     // +0x10
	int32_t f14, f18, f1C, f20;
	uint32_t f24, f28, f2C, f30;
	cGZMessage msg;      // +0x34
	AccelCallback cb;    // +0x44
	uint32_t cbData;     // +0x48
	int32_t Right() const { return f1C; }
};


int __cdecl Fn9106A9(const char *text, uint32_t len, int encoding);   // 0x009106A9
int __cdecl Fn940DA8();   // 0x00940DA8

class cIGZTicker : public cIGZUnknown
{
public:
	virtual uint32_t AddA(cIGZString *text, uint32_t a, uint32_t b, uint32_t c, const cGZMessage *msg) = 0;   // slot 3
	virtual uint32_t AddB(cIGZString *text, uint32_t a, uint32_t b, uint32_t c, AccelCallback cb, uint32_t d) = 0;   // slot 4
	virtual bool Remove(uint32_t id) = 0;   // slot 5
	virtual bool Clear() = 0;   // slot 6
	virtual bool SetFont(cIGZUnknown *font) = 0;   // slot 7
	virtual void SetSpeed(int32_t v) = 0;   // slot 8
	virtual void SetInterval(int32_t v) = 0;   // slot 9
	virtual int32_t GetSpeed() = 0;   // slot 10
	virtual int32_t GetInterval() = 0;   // slot 11
	virtual cGZWin *GetWin() = 0;   // slot 12
};

class cGZTicker : public cIGZTicker, public cGZWin
{
public:
	cGZTicker();   // 0x009D6530
	virtual ~cGZTicker();   // 0x009D6620 (0x009D671F deleting)

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009D6066
	virtual uint32_t AddRef();   // 0x009D6090
	virtual uint32_t Release();   // 0x009D6098
	virtual uint32_t AddA(cIGZString *text, uint32_t a, uint32_t b, uint32_t c, const cGZMessage *msg);
	virtual uint32_t AddB(cIGZString *text, uint32_t a, uint32_t b, uint32_t c, AccelCallback cb, uint32_t d);
	virtual bool Remove(uint32_t id);
	virtual bool Clear();
	virtual bool SetFont(cIGZUnknown *font);
	virtual void SetSpeed(int32_t v);
	virtual void SetInterval(int32_t v);
	virtual int32_t GetSpeed();
	virtual int32_t GetInterval();
	virtual cGZWin *GetWin();
	virtual void Promote();
	virtual void Enqueue(cAccelItemF *e);

	virtual bool Init();   // 0x009D619B
	virtual bool Shutdown();   // 0x009D62B1
	virtual bool GZPaint();   // 0x009D69FC
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);   // 0x009D6664
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x009BC21D (shared)
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);   // 0x009BC237 (shared)
	virtual cIGZString &SetCaption(cIGZString const &text);   // 0x00949B73 (shared stub)

	cAccelItemF *FindAt(int32_t x);   // 0x009D6429
	void Rewind();   // 0x009D645B
	void Advance();   // 0x009D66A5
	void Draw();   // 0x009D673B

protected:
	uint32_t padT_;
	cRZTimer timer;                       // +0xE0
	int32_t scroll;                         // +0xF8
	cIGZBuffer *surf;                        // +0xFC
	uint32_t entryFlags;                    // +0x100
	int32_t encoding;                       // +0x104
	std::list<cAccelItemF *>::iterator cur; // +0x108
	const char *textPos;                    // +0x10C
	uint32_t idCounter;                     // +0x110
	cTickFont *font114;                     // +0x114
	cTickFont *font118;                     // +0x118
	uint32_t color11C;
	uint32_t color120;
	std::list<cAccelItemF *> active;        // +0x124
	std::list<cAccelItemF *> pending;       // +0x128
	int32_t speed;                          // +0x12C
	int32_t interval;                       // +0x130
};

#pragma code_seg(".text$009D6530")
cGZTicker::cGZTicker() : timer(4), scroll(0), surf(0), entryFlags(0), encoding(0), textPos(0), idCounter(0), font114(0), font118(0), color11C(0), color120(0)
{
	speed = 2;
	interval = 50;
	RZGetGraphicSystem()->CreateBuffer(&surf);
}

#pragma code_seg(".text$009D619B")
bool cGZTicker::Init()
{
	if (IsInitialized())
		return true;
	scroll = 0;
	timer.Restart();
	SetH(font114->Slot37(0, 0));
	int32_t h = rect24.bottom - rect24.top;
	int32_t w = rect24.right - rect24.left;
	if (!surf->Init(w, h, cGZBufferColorType(3)))
		return false;
	surf->SetTransparency(RZGetWinCtrlMgr()->DefaultColor(0x8963F6C));
	if (surf->Lock(0x8001))
	{
		surf->Fill(GetFillColor(), 0);
		surf->Unlock(0x8001);
	}
	cur = active.end();
	SetCursor(GetCursorManager()->GetCursor(0x12), false);
	encoding = Fn940DA8();
	return cGZWin::Init();
}

#pragma code_seg(".text$009D62B1")
bool cGZTicker::Shutdown()
{
	Clear();
	while (!active.empty())
	{
		delete active.front();
		active.pop_front();
	}
	if (font114)
	{
		font114->Release();
		font114 = 0;
	}
	if (surf)
	{
		surf->Release();
		surf = 0;
	}
	return cGZWin::Shutdown();
}

#pragma code_seg(".text$009D6314")
bool cGZTicker::Clear()
{
	while (!pending.empty())
	{
		delete pending.front();
		pending.pop_front();
	}
	while (!active.empty())
	{
		delete active.front();
		active.pop_front();
	}
	if (surf && surf->Lock(0x8001))
	{
		surf->Fill(GetFillColor(), 0);
		surf->Unlock(0x8001);
	}
	return true;
}

#pragma code_seg(".text$009D63B4")
void cGZTicker::Promote()
{
	if (!pending.empty())
	{
		cAccelItemF *e = pending.front();
		pending.erase(pending.begin());
		Enqueue(e);
	}
}

#pragma code_seg(".text$009D63E5")
bool cGZTicker::Remove(uint32_t id)
{
	for (std::list<cAccelItemF *>::iterator it = pending.begin(); it != pending.end(); ++it)
	{
		cAccelItemF *e = *it;
		if (e->f04 == id)
		{
			pending.erase(it);
			delete e;
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009D6429")
cAccelItemF *cGZTicker::FindAt(int32_t x)
{
	if (!active.empty())
	{
		for (std::list<cAccelItemF *>::iterator it = active.begin(); it != active.end(); ++it)
		{
			cAccelItemF *e = *it;
			if (x >= e->f14 && x < e->f1C)
				return e;
		}
	}
	return 0;
}

#pragma code_seg(".text$009D6620")
cGZTicker::~cGZTicker()
{
	Shutdown();
}

#pragma code_seg(".text$009D6664")
bool cGZTicker::GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags)
{
	cAccelItemF *e = FindAt(x);
	if (e)
	{
		if (e->cb)
			e->cb(e->f04, e->cbData);
		if (e->msg.type)
			RZGetTickMsgSvc()->Post(&e->msg, 0);
	}
	return true;
}

#pragma code_seg(".text$009D645B")
void cGZTicker::Rewind()
{
	Promote();
	if (active.empty())
	{
		textPos = 0;
		cur = active.begin();
	}
	else
	{
		cur = active.end();
		--cur;
		cAccelItemF *e = *cur;
		font118 = (cTickFont *)e->u2;
		entryFlags = e->f08;
		color11C = e->f24;
		color120 = e->f28;
		textPos = ((cIGZString *)e->u1)->Data();
		e->f14 = GetW() + 0x14;
		e->f1C = font118->TextWidth(((cIGZString *)e->u1)->Data(), ((cIGZString *)e->u1)->Strlen()) + GetW() + 0x14;
		scroll = -0x14;
	}
}

#pragma code_seg(".text$009D6A57")
uint32_t cGZTicker::AddB(cIGZString *text, uint32_t a, uint32_t b, uint32_t c, AccelCallback cb, uint32_t d)
{
	if (!font114)
		return 0;
	cAccelItemF *p = new cAccelItemF(++idCounter, text, font114, a, b, c, 0, 0, 0, cb, d);
	pending.push_back(p);
	return p->f04;
}

#pragma code_seg(".text$009D6AC8")
uint32_t cGZTicker::AddA(cIGZString *text, uint32_t a, uint32_t b, uint32_t c, const cGZMessage *msg)
{
	if (!font114)
		return 0;
	cAccelItemF *p = new cAccelItemF(++idCounter, text, font114, a, b, c, 0, 0, msg, 0, 0);
	pending.push_back(p);
	return p->f04;
}

#pragma code_seg(".text$009D6B37")
void cGZTicker::Enqueue(cAccelItemF *e)
{
	if (e)
	{
		e->f14 = GetW() + 0x14;
		e->f1C = font114->TextWidth(((cIGZString *)e->u1)->Data(), ((cIGZString *)e->u1)->Strlen()) + GetW() + 0x14;
		active.push_back(e);
		if (!font118)
		{
			font118 = (cTickFont *)e->u2;
			entryFlags = e->f08;
			color11C = e->f24;
			color120 = e->f28;
		}
	}
}

#pragma code_seg(".text$009D673B")
void cGZTicker::Draw()
{
	int32_t w = surf->Width();
	int32_t h = surf->Height();
	cRZRect dst(0, 0, w - speed, h);
	cRZRect src(speed, 0, w, h);
	if (surf->Lock(0x8010))
	{
		surf->Blt(surf, src, dst, 0);
		surf->Unlock(0x8010);
	}
	if (surf->Lock(0x8001))
	{
		cRZRect fill(w - speed, 0, w, h);
		surf->Fill(GetFillColor(), fill, 0);
		surf->Unlock(0x8001);
	}
	scroll += speed;
	Advance();
	if (active.empty())
		Rewind();
	cAccelItemF *e = *cur;
	const char *text = ((cIGZString *)e->u1)->Data();
	const char *end = text + ((cIGZString *)e->u1)->Strlen();
	if (textPos && textPos < end)
	{
		uint32_t color;
		surf->GetTransparentColor(color);
		if (e->f28 != color && surf->Lock(0x8001))
		{
			cRZRect bar(w - scroll, 0, w, h);
			surf->Fill(e->f28, bar, 0);
			surf->Unlock(0x8001);
		}
		if ((entryFlags & 1) && surf->Lock(0x8004))
		{
			surf->DrawLine(w - scroll, h - 1, w, h - 1, color11C, 1);
			surf->Unlock(0x8004);
		}
		if (scroll > 0)
		{
			font118->Slot12();
			int32_t n = Fn9106A9(textPos, end - textPos, encoding);
			if (font118->Begin(surf))
			{
				font118->DrawText(surf, w - scroll, 0, textPos, n, color11C, color120, 0, 0);
				font118->End(surf);
			}
			int32_t wd = font114->CharsWidth(textPos, n);
			if (scroll >= wd)
			{
				scroll -= wd;
				textPos += n;
			}
		}
	}
	else
		Rewind();
}

#pragma code_seg(".text$009D69FC")
bool cGZTicker::GZPaint()
{
	if (timer.GetElapsedTime() > (uint32_t)interval)
	{
		Draw();
		timer.Restart();
	}
	member6C->Blt(surf, *surf->GetBufferArea(), rect24);
	InvalidateSelf();
	return true;
}

#pragma code_seg()
