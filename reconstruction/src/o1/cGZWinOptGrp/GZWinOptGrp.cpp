// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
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

#pragma warning(disable: 4716)

// ---- cGZWinSpinner (name from the Mac build symbols and the interface ID
// 0x612CE0C3 = cIGZWinSpinner): a number field with up/down buttons. Second
// base cIGZWinSpinner at +0xD8. Interface methods are numbered by vtable slot.

// ---- cGZWinOptGrp (name from the registry: "GZWinOptGrp" = class 0xA1336CC1,
// interface id 0xA1336CC0 at +0xD8; names inferred). A container window that
// lays its children out in rows, with images and colours per state.
struct cWords4
{
	cWords4() { w[0] = 0; w[1] = 0; w[2] = 0; w[3] = 0; }
	uint16_t w[4];
};

class cIGZAsWinObj : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();   // slot 3
	virtual void U04(); virtual void U05(); virtual void U06(); virtual void U07();
	virtual void U08(); virtual void U09(); virtual void U10(); virtual void U11();
	virtual void U12(); virtual void U13(); virtual void U14(); virtual void U15();
	virtual void U16(); virtual void U17(); virtual void U18();
	virtual void Slot19(uint32_t arg);   // slot 19
};

class cIGZOptGrpFont : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04(); virtual void U05(); virtual void U06();
	virtual void U07(); virtual void U08(); virtual void U09(); virtual void U10();
	virtual void U11();
	virtual int32_t CharHeight();   // slot 12
};

class cIGZOptGrpService : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04();
	virtual cIGZOptGrpFont *GetFont(uint32_t id);   // slot 5
};
typedef cRZSysServPtrGame<cIGZOptGrpService, 0x22C2EB1F, 0xC2C2EB0F> cOptGrpSvcPtr;   // ctor 0x007B2480, dtor 0x007B24B0

class cIGZChildText : public cIGZUnknown
{
public:
	virtual void U03();
	virtual void SetText(cIGZString *text);   // slot 4
	virtual void Slot5(uint32_t a, uint32_t b);
	virtual void U06(); virtual void U07(); virtual void U08(); virtual void U09();
	virtual void SetColor(uint32_t color);   // slot 10
	virtual void U11(); virtual void U12(); virtual void U13(); virtual void U14();
	virtual void U15(); virtual void U16(); virtual void U17();
	virtual void SetFont(cIGZUnknown *font);   // slot 18
};

class cIGZOptGrpImage : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04(); virtual void U05(); virtual void U06();
	virtual void U07(); virtual void U08(); virtual void U09(); virtual void U10();
	virtual void U11();
	virtual int32_t Prepare(const cRZRect *rect, uint32_t a, uint32_t b);   // slot 12
};

class cIGZWinOptGrp : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
	virtual bool Slot04(uint32_t flag) = 0;
	virtual bool Slot05(uint32_t a, bool b) = 0;
	virtual bool SetGutters(uint8_t x, uint8_t y) = 0;               // 6
	virtual bool GetGutters(uint32_t *x, uint32_t *y) = 0;
	virtual bool SetLabelFont(cIGZUnknown *obj) = 0;                   // 8
	virtual bool SetBtnFont(cIGZUnknown *obj) = 0;
	virtual bool SetFontColor(int32_t index, uint32_t color) = 0;   // 10
	virtual bool GetFontColor(int32_t index, uint32_t *color) = 0;
	virtual bool Slot12(int32_t index) = 0;
	virtual bool Slot13() = 0;
	virtual bool Slot14(uint32_t id) = 0;
	virtual bool Slot15(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) = 0;
	virtual bool Slot16(uint32_t id) = 0;
	virtual bool Slot17(uint32_t id, int32_t a, int32_t b) = 0;
	virtual bool Slot18(uint32_t id, int32_t a, int32_t b) = 0;
	virtual bool Slot19(uint32_t id, void **out) = 0;
	virtual bool SetBackBMP(cIGZUnknown *obj) = 0;                   // 20
	virtual bool SetOutlineColors(uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;   // 21
	virtual bool GetOutlineColors(uint32_t *a, uint32_t *b, uint32_t *c, uint32_t *d) = 0;
	virtual bool Slot23() = 0;
	virtual bool Slot24() = 0;
	virtual bool Slot25() = 0;
	virtual bool Slot26() = 0;
	virtual bool Slot27(cRZRect *out) = 0;
	virtual void SetAutoFillType(int32_t a, int32_t b) = 0;                 // 28
	virtual bool GetAutoFillType(int32_t *a, int32_t *b) = 0;
};

bool __cdecl OptGrpEnumCb7543(cIGZWin *parent, uint32_t id, void *object, void *context);   // 0x009C7543

class cGZWinOptGrp : public cGZWin, public cIGZWinOptGrp
{
public:
	cGZWinOptGrp();   // 0x009C7BB8
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual uint32_t SetFlag(uint32_t flag, bool value);
	virtual cIGZString &SetCaption(cIGZString const &text);
	virtual bool GZPaint();
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);
	virtual bool GZOnCommand(uint32_t command, uint32_t data);
	virtual ~cGZWinOptGrp();
	virtual cIGZWin *AsIGZWin();
	virtual bool Slot04(uint32_t flag);
	virtual bool Slot05(uint32_t a, bool b);
	virtual bool SetGutters(uint8_t x, uint8_t y);
	virtual bool GetGutters(uint32_t *x, uint32_t *y);
	virtual bool SetLabelFont(cIGZUnknown *obj);
	virtual bool SetBtnFont(cIGZUnknown *obj);
	virtual bool SetFontColor(int32_t index, uint32_t color);
	virtual bool GetFontColor(int32_t index, uint32_t *color);
	virtual bool Slot12(int32_t index);
	virtual bool Slot13();
	virtual bool Slot14(uint32_t id);
	virtual bool Slot15(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);
	virtual bool Slot16(uint32_t id);
	virtual bool Slot17(uint32_t id, int32_t a, int32_t b);
	virtual bool Slot18(uint32_t id, int32_t a, int32_t b);
	virtual bool Slot19(uint32_t id, void **out);
	virtual bool SetBackBMP(cIGZUnknown *obj);
	virtual bool SetOutlineColors(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
	virtual bool GetOutlineColors(uint32_t *a, uint32_t *b, uint32_t *c, uint32_t *d);
	virtual bool Slot23();
	virtual bool Slot24();
	virtual bool Slot25();
	virtual bool Slot26();
	virtual bool Slot27(cRZRect *out);
	virtual void SetAutoFillType(int32_t a, int32_t b);
	virtual bool GetAutoFillType(int32_t *a, int32_t *b);
	bool SetOptionFlag(uint32_t flag, bool set);   // 0x009C73B1
	bool Helper7630();   // 0x009C7630
	bool Helper7686();   // 0x009C7686
	bool Helper76E9();   // 0x009C76E9
	void Helper7768();   // 0x009C7768
	bool Helper7A8A();   // 0x009C7A8A
	bool Helper7B29();   // 0x009C7B29
	bool Helper7D0A();   // 0x009C7D0A
	bool Helper8002(int32_t a, int32_t b);   // 0x009C8002
	bool Helper7C6C(cRZRect *out);   // 0x009C7C6C
	bool Helper7E26(cRZRect *out);   // 0x009C7E26

protected:
	uint32_t flags;                            // +0xDC
	int32_t unkE0;                             // +0xE0
	int32_t unkE4;                             // +0xE4
	int32_t unkE8;                             // +0xE8
	uint8_t gutterX, gutterY;                  // +0xEC
	uint16_t colorW0, colorW1, colorW2, colorW3;   // +0xEE
	uint32_t unkF8;                            // +0xF8
	cIGZUnknown *objectA;                      // +0xFC
	cIGZUnknown *objectB;                      // +0x100
	cIGZUnknown *objectC;                      // +0x104
	int32_t stateColors[5];                    // +0x108
};

#pragma code_seg(".text$009C7094")
bool cGZWinOptGrp::QueryInterface(uint32_t iid, void **outPtr)
{
	switch (iid)
	{
	case 0xA1336CC0:
		if (!outPtr)
			return false;
		*outPtr = static_cast<cIGZWinOptGrp *>(this);
		AddRef();
		return true;
	}
	return cGZWin::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$009C70CB")
bool cGZWinOptGrp::Shutdown()
{
	HideWindow();
	if (objectA)
	{
		objectA->Release();
		objectA = 0;
	}
	SetLabelFont(0);
	SetBtnFont(0);
	cGZWin::Shutdown();
	return true;
}

#pragma code_seg(".text$009C721D")
bool cGZWinOptGrp::GZOnCommand(uint32_t command, uint32_t data)
{
	if (command != 0x287259F6)
		return false;
	Slot14(data);
	return true;
}

#pragma code_seg(".text$009C7328")
void cGZWinOptGrp::SetAutoFillType(int32_t a, int32_t b)
{
	unkE4 = a;
	unkE8 = b > 0 ? b : 1;
}

#pragma code_seg(".text$009C7340")
bool cGZWinOptGrp::GetAutoFillType(int32_t *a, int32_t *b)
{
	*a = unkE4;
	*b = unkE8;
	return true;
}

#pragma code_seg(".text$009C7357")
bool cGZWinOptGrp::SetBackBMP(cIGZUnknown *obj)
{
	if (obj)
		obj->AddRef();
	if (objectA)
		objectA->Release();
	objectA = obj;
	return true;
}

#pragma code_seg(".text$009C7380")
bool cGZWinOptGrp::SetGutters(uint8_t x, uint8_t y)
{
	gutterX = x;
	gutterY = y;
	Slot24();
	return true;
}

#pragma code_seg(".text$009C7398")
bool cGZWinOptGrp::GetGutters(uint32_t *x, uint32_t *y)
{
	*x = gutterX;
	*y = gutterY;
	return true;
}

#pragma code_seg(".text$009C7415")
bool cGZWinOptGrp::SetOutlineColors(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
	colorW0 = ConvertNativeToPackedRGB(a);
	colorW1 = ConvertNativeToPackedRGB(b);
	colorW2 = ConvertNativeToPackedRGB(c);
	colorW3 = ConvertNativeToPackedRGB(d);
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C7478")
bool cGZWinOptGrp::GetOutlineColors(uint32_t *a, uint32_t *b, uint32_t *c, uint32_t *d)
{
	*a = ConvertPackedRGBToNative(colorW0);
	*b = ConvertPackedRGBToNative(colorW1);
	*c = ConvertPackedRGBToNative(colorW2);
	*d = ConvertPackedRGBToNative(colorW3);
	return true;
}

#pragma code_seg(".text$009C74DD")
bool cGZWinOptGrp::GetFontColor(int32_t index, uint32_t *color)
{
	if (index < 5 && stateColors[index] != -1)
	{
		*color = stateColors[index];
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C7790")
cGZWinOptGrp::~cGZWinOptGrp()
{
	cGZWinOptGrp::Shutdown();
}

#pragma code_seg(".text$009C7924")
bool cGZWinOptGrp::Slot05(uint32_t a, bool b)
{
	return SetOptionFlag(a, b);
}

#pragma code_seg(".text$009C7A3B")
bool cGZWinOptGrp::SetFontColor(int32_t index, uint32_t color)
{
	stateColors[index] = color;
	if (index >= 0)
	{
		if (index > 1)
		{
			if (index <= 4)
			{
				Helper7686();
				Helper7768();
				return true;
			}
		}
		else
		{
			Helper7630();
			Helper76E9();
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009C7BB8")
cGZWinOptGrp::cGZWinOptGrp()
	: unkE0(0), unkE4(0), colorW0(0), colorW1(0), colorW2(0), colorW3(0), unkF8(0), objectA(0), objectB(0), objectC(0)
{
	flags = 0xB;
	unkE8 = 0x80;
	gutterX = 4;
	gutterY = 4;
	for (int i = 0; i < 5; i++)
		stateColors[i] = -1;
}

#pragma code_seg(".text$009C7DFF")
cIGZUnknown *CreateClassA1336CC1()
{
	return static_cast<cIGZWinOptGrp *>(new cGZWinOptGrp());
}

#pragma code_seg(".text$009C710F")
bool __cdecl OptGrpEnumSetFlag2(cIGZWin *parent, uint32_t id, void *object, void *context)
{
	((cIGZAsWinObj *)object)->AsIGZWin()->SetFlag(2, *(bool *)context);
	return true;
}

#pragma code_seg(".text$009C712F")
bool cGZWinOptGrp::Slot16(uint32_t id)
{
	cIGZWin *win = GetChildWindowFromID(id);
	if (IsWindowValid(win))
	{
		ChildDelete(win);
		if (unkF8 == id)
			unkF8 = 0;
		InvalidateParentChain();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C717D")
bool cGZWinOptGrp::Slot17(uint32_t id, int32_t a, int32_t b)
{
	cIGZWin *win = GetChildWindowFromID(id);
	if (IsWindowValid(win))
	{
		win->GZWinMoveTo(a, b);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C71BE")
bool cGZWinOptGrp::Slot18(uint32_t id, int32_t a, int32_t b)
{
	cIGZWin *win = GetChildWindowFromID(id);
	if (IsWindowValid(win))
	{
		win->SetSize(a, b);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C71FF")
bool cGZWinOptGrp::Slot19(uint32_t id, void **out)
{
	return GetChildAs(id, 0x8810, out);
}

#pragma code_seg(".text$009C723F")
cIGZString &cGZWinOptGrp::SetCaption(cIGZString const &text)
{
	cIGZChildText *child = 0;
	if (GetChildAs(0x2E3A3E5, 0x212CDC1F, (void **)&child))
	{
		child->SetText((cIGZString *)&text);
		child->Release();
	}
	return cGZWin::SetCaption(text);
}

#pragma code_seg(".text$009C7622")
void __cdecl OptGrpEnumCall19(cIGZWin *parent, uint32_t id, void *object, void *context)
{
	((cIGZAsWinObj *)object)->Slot19((uint32_t)context);
}

#pragma code_seg(".text$009C7630")
bool cGZWinOptGrp::Helper7630()
{
	if (flags & 1)
	{
		if (!objectB)
			return false;
		int32_t v = ((cIGZOptGrpFont *)objectB)->CharHeight();
		SetOptionFlag(0x100000, stateColors[0] != v);
		SetOptionFlag(0x400000, stateColors[1] != v);
	}
	return true;
}

#pragma code_seg(".text$009C76E9")
bool cGZWinOptGrp::Helper76E9()
{
	if (flags & 1)
	{
		cIGZChildText *child = 0;
		if (!GetChildAs(0x2E3A3E5, 0x212CDC1F, (void **)&child))
			return false;
		if (GetFlag(2))
		{
			if (flags & 0x100000)
				child->SetColor(stateColors[0]);
		}
		else if (flags & 0x400000)
			child->SetColor(stateColors[1]);
		child->Release();
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009C7686")
bool cGZWinOptGrp::Helper7686()
{
	if (!objectC)
		return false;
	int32_t v = ((cIGZOptGrpFont *)objectC)->CharHeight();
	SetOptionFlag(0x1000000, stateColors[2] != v);
	SetOptionFlag(0x2000000, stateColors[3] != v);
	SetOptionFlag(0x4000000, stateColors[4] != v);
	return true;
}

#pragma code_seg(".text$009C7768")
void cGZWinOptGrp::Helper7768()
{
	InvalidateSelfAndParents();
	EnumChildren(0x8810, OptGrpEnumCb7543, &stateColors[0]);
}

#pragma code_seg(".text$009C77BB")
uint32_t cGZWinOptGrp::SetFlag(uint32_t flag, bool value)
{
	uint32_t result = cGZWin::SetFlag(flag, value);
	if (flag == 2)
	{
		EnumChildren(0x8810, OptGrpEnumSetFlag2, &value);
		Helper7630();
		Helper76E9();
	}
	return result;
}

#pragma code_seg(".text$009C792F")
bool cGZWinOptGrp::Slot24()
{
	cRZRect r;
	if (Slot27(&r))
		SetSize(r.left, r.top);
	return true;
}

#pragma code_seg(".text$009C83C2")
bool cGZWinOptGrp::Slot27(cRZRect *out)
{
	if (unkE4 == 0)
		return Helper7E26(out);
	return Helper7C6C(out);
}

#pragma code_seg(".text$009C73B1")
bool cGZWinOptGrp::SetOptionFlag(uint32_t flag, bool set)
{
	if (set)
		flags |= flag;
	else
		flags &= ~flag;
	switch (flag)
	{
	case 1:
		if (set)
			Helper7D0A();
		else
			ChildDelete(GetChildWindowFromID(0x2E3A3E5));
		break;
	case 4:
	case 8:
		InvalidateSelfAndParents();
		break;
	}
	return true;
}

#pragma code_seg(".text$009C7960")
bool cGZWinOptGrp::SetLabelFont(cIGZUnknown *obj)
{
	if (obj)
		obj->AddRef();
	if (objectB)
		objectB->Release();
	objectB = obj;
	if (flags & 1)
	{
		cIGZChildText *child = 0;
		if (GetChildAs(0x2E3A3E5, 0x212CDC1F, (void **)&child))
		{
			child->SetFont(objectB);
			child->Slot5(0, 0);
			child->Release();
		}
	}
	Helper7630();
	Helper76E9();
	return true;
}

#pragma code_seg(".text$009C79E9")
bool cGZWinOptGrp::SetBtnFont(cIGZUnknown *obj)
{
	if (obj)
		obj->AddRef();
	if (objectC)
		objectC->Release();
	objectC = obj;
	EnumChildren(0x8810, (EnumChildrenCallback)OptGrpEnumCall19, obj);
	Helper7686();
	Helper7768();
	return true;
}

#pragma code_seg(".text$009C81F7")
void cGZWinOptGrp::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	int32_t w = right - left;
	int32_t h = bottom - top;
	if (w < 1)
		w = 1;
	if (h < 1)
		h = 1;
	if (w != GetW() || h != GetH())
	{
		if (unkE4 == 0)
			unkE8 = h;
		cRZRect rc;
		if (Slot27(&rc))
		{
			if (w < rc.left)
				w = rc.left;
			if (w > rc.right)
				w = rc.right;
			if (h < rc.top)
				h = rc.top;
			if (h > rc.bottom)
				h = rc.bottom;
		}
	}
	cGZWin::SetArea(left, top, left + w, top + h);
	Helper8002(w, h);
}

#pragma code_seg()
