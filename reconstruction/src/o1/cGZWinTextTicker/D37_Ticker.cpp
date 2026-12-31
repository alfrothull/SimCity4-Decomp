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
// the drawing surface (slots as used here)
struct cTickSurfA0 : cTickPad0 { virtual bool Create(int32_t w, int32_t h, cGZBufferColorType f) = 0; };
struct cTickSurfA : TPad<cTickSurfA0, 1, 2> { virtual bool Lock(uint32_t f) = 0; virtual void Unlock(uint32_t f) = 0; };
struct cTickSurfB : TPad<cTickSurfA, 2, 1> { virtual int GetW() = 0; virtual int GetH() = 0; };
struct cTickSurfC : TPad<cTickSurfB, 3, 1> { virtual const cRZRect *GetRect() = 0; };
struct cTickSurfD : TPad<cTickSurfC, 4, 5> { virtual void Clear(uint32_t color, uint32_t flags) = 0; };
struct cTickSurfE : TPad<cTickSurfD, 5, 1> { virtual void FillRect(uint32_t color, const cRZRect *rect, uint32_t flags) = 0; };
struct cTickSurfF : TPad<cTickSurfE, 6, 2> { virtual void SetEffect(void *effect) = 0; };
struct cTickSurfG : TPad<cTickSurfF, 7, 2> { virtual void GetColor(uint32_t *color) = 0; };
struct cTickSurfH : TPad<cTickSurfG, 8, 1>
{
	virtual void DrawLine(int x1, int y1, int x2, int y2, uint32_t color, int w) = 0;
	virtual void Scroll(cTickSurfH *src, const cRZRect *s, const cRZRect *d, int f) = 0;
};
typedef cTickSurfH cTickSurf;

// the text font (slots as used here)
struct cTickFontA : TPad<cTickPad0, 11, 9> { virtual void Slot12() = 0; };
struct cTickFontB : TPad<cTickFontA, 12, 24> { virtual int Slot37(int a, int b) = 0; };
struct cTickFontC : TPad<cTickFontB, 13, 2> { virtual int CharsWidth(const char *text, uint32_t n) = 0; };
struct cTickFontD : TPad<cTickFontC, 14, 7> { virtual int TextWidth(const char *text, uint32_t n) = 0; };
struct cTickFontE : TPad<cTickFontD, 15, 2> { virtual void DrawText(cTickSurf *s, int x, int y, const char *text, uint32_t n, uint32_t c1, uint32_t c2, int a, int b) = 0; };
struct cTickFontF : TPad<cTickFontE, 16, 3> { virtual bool Begin(cTickSurf *s) = 0; virtual void End(cTickSurf *s) = 0; };
typedef cTickFontF cTickFont;

struct cIGZNameLookup : TPad<cTickPad0, 17, 29> { virtual void *Lookup(uint32_t id) = 0; };
cIGZNameLookup *GetNameTable();   // 0x00913C72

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
	cRZRect rect;       // +0x14
	uint32_t f24, f28, f2C, f30;
	cGZMessage msg;      // +0x34
	AccelCallback cb;    // +0x44
	uint32_t cbData;     // +0x48
	int32_t Right() const { return rect.right; }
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
	cTickSurf *surf;                        // +0xFC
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

#pragma code_seg(".text$009D66A5")
void cGZTicker::Advance()
{
	if (!active.empty())
	{
		std::list<cAccelItemF *>::iterator end = active.end();
		std::list<cAccelItemF *>::iterator it = active.begin();
		while (it != end)
		{
			cAccelItemF *e = *it;
			e->rect.Offset(-speed, 0);
			if (e->rect.right < 0)
			{
				std::list<cAccelItemF *>::iterator dead = it;
				++it;
				if (cur == dead)
					Rewind();
				delete *dead;
				active.erase(dead);
			}
			else
				++it;
		}
	}
}

#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
