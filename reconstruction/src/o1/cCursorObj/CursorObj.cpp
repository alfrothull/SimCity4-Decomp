// flags: o1
// A mouse-cursor holder object (Ghidra name cClass286A98A8; vtable 0x00AC52D4;
// interface id 0x834C471E) and its neighbours. Names are inferred.
#include <windows.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cIGZGraphicSystem.h"

cIGZGraphicSystem *RZGetGraphicSystem();   // 0x00913C1A
class cIGZFramework;
cIGZFramework *RZGetFramework();   // 0x008793EC
class cIGZBtnWinMgr
{
public:
	virtual void s0();
	virtual void s1();
	virtual void s2();
	virtual void s3();
	virtual void s4();
	virtual void s5();
	virtual void s6();
	virtual void s7();
	virtual void s8();
	virtual void s9();
	virtual void s10();
	virtual void s11();
	virtual void s12();
	virtual void s13();
	virtual void s14();
	virtual void s15();
	virtual void s16();
	virtual void s17();
	virtual void s18();
	virtual void s19();
	virtual void s20();
	virtual void s21();
	virtual void s22();
	virtual void s23();
	virtual void s24();
	virtual void s25();
	virtual void s26();
	virtual void s27();
	virtual void s28();
	virtual void s29();
	virtual void s30();
	virtual void s31();
	virtual class cBtnSub *GetSub();   // slot 32
};

class cBtnSub
{
public:
	virtual void s0();
	virtual void s1();
	virtual void s2();
	virtual void s3();
	virtual void s4();
	virtual void s5();
	virtual void s6();
	virtual void s7();
	virtual void s8();
	virtual void s9();
	virtual void s10();
	virtual void s11();
	virtual bool Enter(bool a);   // slot 12
	virtual void Leave();   // slot 13
};

cIGZBtnWinMgr *RZGetBtnWinMgr();   // 0x00913C46

class cObjRef
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

class cCursorObj
{
public:
	cCursorObj();
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void Apply(bool b);
	virtual void ShowCursor(bool b);
	virtual void GetHotSpot(int *x, int *y);
	virtual void SetHotSpot(short x, short y);
	virtual void v9();
	virtual void SetCursorHandle(HCURSOR h);
	virtual void SetImage(cObjRef *o);
	virtual bool GetFlag8();
	virtual void v13();
	virtual ~cCursorObj();

	uint32_t refCount;           // +0x04
	bool hardware;               // +0x08
	cIGZGraphicSystem *gfx;      // +0x0C
	cRZString name;              // +0x10
	cObjRef *image;              // +0x24
	short hotX;                  // +0x28
	short hotY;                  // +0x2A
	HCURSOR cursor;              // +0x2C
};

#pragma code_seg(".text$00891C72")
uint32_t cCursorObj::Release()
{
	if (refCount > 1)
		return --refCount;
	delete this;
	return 0;
}

#pragma code_seg(".text$00891C89")
bool cCursorObj::QueryInterface(uint32_t iid, void **out)
{
	if (iid == 1 || iid == 0x834C471E)
	{
		*out = this;
		AddRef();
		return true;
	}
	return false;
}

#pragma code_seg(".text$00891CAE")
void cCursorObj::Apply(bool b)
{
	if (b)
	{
		if (cursor)
		{
			if (!hardware && gfx && !gfx->DoesSystemHaveCursorSupport())
				gfx->SetCursorBuffer(reinterpret_cast<cIGZBuffer *>((uint32_t)image), 0, 0);
			else
				SetCursor(cursor);
		}
		else if (gfx)
			gfx->SetCursorBuffer(reinterpret_cast<cIGZBuffer *>((uint32_t)image), hotX, hotY);
	}
}

#pragma code_seg(".text$00891D06")
void cCursorObj::ShowCursor(bool b)
{
	if (b)
		::ShowCursor(TRUE);
	else
		::ShowCursor(FALSE);
}

#pragma code_seg(".text$00891D1C")
void cCursorObj::GetHotSpot(int *x, int *y)
{
	*x = hotX;
	*y = hotY;
}

#pragma code_seg(".text$00891D33")
void cCursorObj::SetHotSpot(short x, short y)
{
	hotX = x;
	hotY = y;
}

#pragma code_seg(".text$00891D48")
void cCursorObj::SetCursorHandle(HCURSOR h)
{
	if (cursor != h)
	{
		if (cursor)
			DestroyCursor(cursor);
		cursor = h;
	}
}

#pragma code_seg(".text$00891D6A")
void cCursorObj::SetImage(cObjRef *o)
{
	if (image != o)
	{
		if (o)
			o->AddRef();
		if (image)
			image->Release();
		image = o;
	}
}

#pragma code_seg(".text$00891D96")
bool cCursorObj::GetFlag8()
{
	return hardware;
}

#pragma code_seg(".text$0089229E")
cCursorObj::cCursorObj() : refCount(0), hardware(false), gfx(0), image(0), hotX(0), hotY(0), cursor(0)
{
	if (RZGetFramework())
	{
		gfx = RZGetGraphicSystem();
		if (gfx)
			hardware = gfx->DoesSystemHaveCursorSupport();
	}
}

#pragma code_seg(".text$008922F0")
cCursorObj::~cCursorObj()
{
	if (cursor)
		SetCursorHandle(0);
	if (image)
	{
		image->Release();
		image = 0;
	}
}

// Show/hide counter helpers (Win32 ShowCursor loops)
#pragma code_seg(".text$00891DEE")
void RZShowCursorUntilHidden()
{
	while (ShowCursor(FALSE) >= 0)
		;
}

#pragma code_seg(".text$00891DFB")
void RZShowCursorUntilShown()
{
	while (ShowCursor(TRUE) < 0)
		;
}

// button-window manager guard
struct cBtnGuard
{
	bool entered;
	cBtnGuard(bool a);
	~cBtnGuard();
};

#pragma code_seg(".text$00891D9A")
cBtnGuard::cBtnGuard(bool a)
{
	entered = false;
	cIGZBtnWinMgr *m = RZGetBtnWinMgr();
	if (m)
	{
		cBtnSub *s = m->GetSub();
		if (s)
			entered = s->Enter(a);
	}
}

#pragma code_seg(".text$00891DCA")
cBtnGuard::~cBtnGuard()
{
	if (entered)
	{
		cIGZBtnWinMgr *m = RZGetBtnWinMgr();
		if (m)
		{
			cBtnSub *s = m->GetSub();
			if (s)
				s->Leave();
		}
	}
}
#pragma code_seg()
