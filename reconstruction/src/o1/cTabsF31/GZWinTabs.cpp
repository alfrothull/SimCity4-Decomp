// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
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

// ---- f31: small members of a tab-strip style window (class name unknown; list of
// entries at +0xE8, selected index at +0xF4). Only what these touch.
struct cTabEntryF31
{
	cRZString text;     // +0
	int32_t a14;
	int32_t a18;
	int32_t a1C;
	int32_t a20;
	int32_t id;         // +0x24
};

class cTabsF31
{
public:
	bool SelectByID(int32_t id);               // 0x009D71B1
	int32_t TotalWidth();                      // 0x009D71E4
	bool GetSelectedText(cIGZString *out);     // 0x009D7203
	bool GetSelectedID(int32_t *out);          // 0x009D7232
	bool SelectByText(const cIGZString *text); // 0x009D716F
	void ClearSelection();                     // 0x009D77B2

	uint8_t pad[0xE8];
	std::list<cTabEntryF31> entries;           // +0xE8
	uint8_t padEC[0xF4 - 0xEC];
	int32_t selIndex;                          // +0xF4
};

#pragma code_seg(".text$009D71B1")
bool cTabsF31::SelectByID(int32_t id)
{
	int32_t index = 0;
	for (std::list<cTabEntryF31>::iterator it = entries.begin(); it != entries.end(); ++it)
	{
		if (it->id == id)
		{
			selIndex = index;
			return true;
		}
		index++;
	}
	return false;
}

#pragma code_seg(".text$009D71E4")
int32_t cTabsF31::TotalWidth()
{
	int32_t total = 0;
	for (std::list<cTabEntryF31>::iterator it = entries.begin(); it != entries.end(); ++it)
		total += it->a1C - it->a14;
	return total;
}

#pragma code_seg(".text$009D7203")
bool cTabsF31::GetSelectedText(cIGZString *out)
{
	if (selIndex >= 0)
	{
		std::list<cTabEntryF31>::iterator it = entries.begin();
		for (int32_t n = selIndex; n > 0; n--)
			++it;
		out->Copy(it->text);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D7232")
bool cTabsF31::GetSelectedID(int32_t *out)
{
	if (selIndex >= 0)
	{
		std::list<cTabEntryF31>::iterator it = entries.begin();
		for (int32_t n = selIndex; n > 0; n--)
			++it;
		*out = it->id;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D716F")
bool cTabsF31::SelectByText(const cIGZString *text)
{
	int32_t index = 0;
	for (std::list<cTabEntryF31>::iterator it = entries.begin(); it != entries.end(); ++it)
	{
		cIGZString &t = it->text;
		if (t.IsEqual(text, true))
		{
			selIndex = index;
			return true;
		}
		index++;
	}
	return false;
}

#pragma code_seg(".text$009D77B2")
void cTabsF31::ClearSelection()
{
	selIndex = -1;
}

// (two more window classes of the same family: sized objects held at +0xE4 / +0xE8)
class cIGZSizedT : public cIGZUnknown
{
public:
	virtual void T3() = 0; virtual void T4() = 0; virtual void T5() = 0;
	virtual void T6() = 0; virtual void T7() = 0; virtual void T8() = 0;
	virtual uint32_t GetWidth() = 0;    // slot 9
	virtual uint32_t GetHeight() = 0;   // slot 10
};

class cTabsB : public cIGZUnknown, public cGZWin
{
public:
	void SetObjE4(cIGZUnknown *obj);       // 0x009D6DD1
	void SetSizedE8(cIGZSizedT *obj);      // 0x009D6E18
protected:
	uint8_t padDC[0xE4 - 0xDC];
	cIGZUnknown *objE4;                    // +0xE4
	cIGZSizedT *sizedE8;                   // +0xE8
	uint32_t halfWidthEC;                  // +0xEC
	uint32_t heightF0;                     // +0xF0
	bool dirtyF4;                          // +0xF4
};

#pragma code_seg(".text$009D6DD1")
void cTabsB::SetObjE4(cIGZUnknown *obj)
{
	if (objE4 != obj)
	{
		if (obj)
			obj->AddRef();
		if (objE4)
			objE4->Release();
		objE4 = obj;
		dirtyF4 = true;
		InvalidateSelfAndParents();
	}
}

#pragma code_seg(".text$009D6E18")
void cTabsB::SetSizedE8(cIGZSizedT *obj)
{
	if (obj != sizedE8)
	{
		if (obj)
			obj->AddRef();
		if (sizedE8)
			sizedE8->Release();
		sizedE8 = obj;
		if (obj)
		{
			halfWidthEC = obj->GetWidth() >> 1;
			heightF0 = sizedE8->GetHeight();
		}
		else
		{
			halfWidthEC = 0;
			heightF0 = 0;
		}
		dirtyF4 = true;
		InvalidateSelfAndParents();
	}
}

class cTabsC : public cGZWin
{
public:
	virtual bool Shutdown();               // 0x009D6C01
	void SetObjF0(cIGZUnknown *obj);       // 0x009D6C9F
protected:
	cIGZUnknown *objD8;                    // +0xD8
	uint8_t padDC[0xEC - 0xDC];
	cIGZUnknown *objEC;                    // +0xEC
	cIGZUnknown *objF0;                    // +0xF0
};

#pragma code_seg(".text$009D6C01")
bool cTabsC::Shutdown()
{
	if (objD8)
	{
		objD8->Release();
		objD8 = 0;
	}
	if (objEC)
	{
		objEC->Release();
		objEC = 0;
	}
	return cGZWin::Shutdown();
}

#pragma code_seg(".text$009D6C9F")
void cTabsC::SetObjF0(cIGZUnknown *obj)
{
	if (objF0 != obj)
	{
		if (obj)
			obj->AddRef();
		if (objF0)
			objF0->Release();
		objF0 = obj;
	}
}

// ---- f31: assorted small accessors of the window family around 0x9D7000 (class names
// unknown; the three field readers belong to three different classes).
struct cAccF04F31 { uint8_t pad0[4]; int32_t f04; bool Get(int32_t *out); };           // 0x009D7E67
struct cAccF0CF31 { uint8_t pad0[0xC]; int32_t f0C; bool Get(int32_t *out); };         // 0x009D7ED7
struct cAccF18F31 { uint8_t pad0[0x18]; int32_t f18; bool Get(int32_t *out); };        // 0x009D7EE5
struct cAcc51F31
{
	uint8_t pad0[0x50];
	uint8_t flags50;
	uint8_t b51;
	bool Set(uint32_t v);   // 0x009D7DB1
	bool Get(uint32_t *out);   // 0x009D7DD2
};
struct cAcc14F31
{
	uint8_t pad0[0x14];
	int32_t f14;
	int32_t f18;
	bool SetF14(int32_t v);   // 0x009D84D4
	bool SetF18(int32_t v);   // 0x009D84F3
};

#pragma code_seg(".text$009D7E67")
bool cAccF04F31::Get(int32_t *out)
{
	*out = f04;
	return true;
}

#pragma code_seg(".text$009D7ED7")
bool cAccF0CF31::Get(int32_t *out)
{
	*out = f0C;
	return true;
}

#pragma code_seg(".text$009D7EE5")
bool cAccF18F31::Get(int32_t *out)
{
	*out = f18;
	return true;
}

#pragma code_seg(".text$009D7DD2")
bool cAcc51F31::Get(uint32_t *out)
{
	*out = b51;
	return true;
}

#pragma code_seg(".text$009D7DB1")
bool cAcc51F31::Set(uint32_t v)
{
	if (v != 0 && v == 1)
		return true;
	if (v != b51)
	{
		flags50 |= 3;
		b51 = (uint8_t)v;
	}
	return true;
}

#pragma code_seg(".text$009D84D4")
bool cAcc14F31::SetF14(int32_t v)
{
	int32_t zero = 0;
	f14 = std::max(zero, v);
	return true;
}

#pragma code_seg(".text$009D84F3")
bool cAcc14F31::SetF18(int32_t v)
{
	int32_t zero = 0;
	f18 = std::max(zero, v);
	return true;
}

class cObjM10F31 : public cIGZUnknown
{
public:
	virtual void M3() = 0; virtual void M4() = 0; virtual void M5() = 0;
	virtual void M6() = 0; virtual void M7() = 0; virtual void M8() = 0;
	virtual void M9() = 0;
	virtual bool M10(uint32_t arg) = 0;   // slot 10
};

class cListsF31
{
public:
	bool CallFirst(uint32_t arg);                      // 0x009D7278
	bool GetTextAt(int32_t index, cIGZString *out);    // 0x009D7293
	void GetCount(int32_t *out);                       // 0x009D74BD
	uint8_t pad[0xDC];
	std::list<cTabEntryF31> texts;                     // +0xDC
	std::list<cObjM10F31 *> objs;                      // +0xE0
};

#pragma code_seg(".text$009D7278")
bool cListsF31::CallFirst(uint32_t arg)
{
	if (!objs.empty())
		return objs.front()->M10(arg);
	return false;
}

#pragma code_seg(".text$009D7293")
bool cListsF31::GetTextAt(int32_t index, cIGZString *out)
{
	int32_t n = 0;
	for (std::list<cTabEntryF31>::iterator it = texts.begin(); it != texts.end(); ++it, n++)
	{
		if (n == index)
		{
			out->Copy(it->text);
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009D74BD")
void cListsF31::GetCount(int32_t *out)
{
	int32_t n = 0;
	for (std::list<cTabEntryF31>::iterator it = texts.begin(); it != texts.end(); ++it)
		n++;
	*out = n;
}

#pragma code_seg()
