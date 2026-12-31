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
	virtual void U03(); virtual void U04(); virtual void Slot05(int32_t a, bool b); virtual void U06();
	virtual void U07(); virtual void U08(); virtual void U09(); virtual void U10();
	virtual void U11();
	virtual int32_t CharHeight();   // slot 12
};

class cIGZOptGrpService : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04();
	virtual cIGZOptGrpFont *GetFont(uint32_t id);   // slot 5
	virtual void U06(); virtual void U07(); virtual void U08(); virtual void U09(); virtual void U10(); virtual void U11();
	virtual void U12(); virtual void U13(); virtual void U14(); virtual void U15(); virtual void U16(); virtual void U17();
	virtual void U18(); virtual void U19(); virtual void U20(); virtual void U21(); virtual void U22(); virtual void U23();
	virtual void U24(); virtual void U25();
	virtual bool Create26(uint32_t a, uint32_t b, void **out);   // slot 26
};
typedef cRZSysServPtrGame<cIGZOptGrpService, 0x22C2EB1F, 0xC2C2EB0F> cOptGrpSvcPtr;   // ctor 0x007B2480, dtor 0x007B24B0

class cIGZChildText : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();
	virtual void SetText(cIGZString *text);   // slot 4
	virtual void Slot5(uint32_t a, uint32_t b);
	virtual void U06(); virtual void Slot7(uint32_t a, uint32_t b); virtual void U08(); virtual void U09();
	virtual void SetColor(uint32_t color);   // slot 10
	virtual void U11(); virtual void U12(); virtual void U13(); virtual void U14();
	virtual void U15(); virtual void Slot16(uint32_t a); virtual void U17();
	virtual void SetFont(cIGZUnknown *font);   // slot 18
};

class cIGZOptGrpImage : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04(); virtual void Slot05(int32_t a, bool b); virtual void U06();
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

class cIGZOptGrpChild70 : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04(); virtual void Slot05(int32_t a, bool b); virtual void U06();
	virtual void U07(); virtual void U08(); virtual void U09(); virtual void U10();
	virtual void U11(); virtual void U12(); virtual void U13(); virtual void U14();
	virtual void U15(); virtual void U16(); virtual void U17(); virtual void U18();
	virtual void U19(); virtual void U20(); virtual void U21(); virtual void U22();
	virtual void SetStateColor(int32_t index, uint32_t color);   // slot 23
	virtual void U24(); virtual void U25();
	virtual void ClearStateColor(int32_t index);   // slot 26
};

class cIGZOptGrpChild71 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();
	virtual void U04(); virtual void Slot05(int32_t a, bool b);
	virtual void U06(); virtual void U07(); virtual void U08(); virtual void U09();
	virtual void U10(); virtual void U11();
	virtual void Slot12(uint32_t a, uint32_t b, uint32_t c);
	virtual void U13(); virtual void U14(); virtual void U15(); virtual void U16();
	virtual void U17(); virtual void U18();
	virtual void Slot19(cIGZUnknown *obj);
	virtual void U20(); virtual void U21(); virtual void U22(); virtual void U23();
	virtual void U24(); virtual void U25(); virtual void U26(); virtual void U27();
	virtual void U28(); virtual void U29(); virtual void U30(); virtual void U31();
	virtual void U32(); virtual void U33(); virtual void U34(); virtual void U35();
	virtual void U36(); virtual void U37(); virtual void U38(); virtual void U39();
	virtual void U40(); virtual void U41(); virtual void U42(); virtual void U43();
	virtual void U44(); virtual void U45(); virtual void U46();
	virtual void Slot47(uint32_t a);
	virtual void U48();
	virtual void Slot49(uint32_t a);
};

#pragma code_seg(".text$009C82A2")
bool cGZWinOptGrp::Slot15(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
	if (!a)
		return false;
	if (GetChildWindowFromID(a))
		return false;
	if (!Helper7A8A())
		return false;
	bool result;
	cOptGrpSvcPtr svc;
	cIGZOptGrpService *s = svc;
	if (!s)
		result = false;
	else
	{
		cIGZOptGrpChild71 *child = 0;
		cIGZOptGrpChild71 **pc = &child;
		cIGZOptGrpService **ps = &s;
		(*ps)->Create26(0xA8963E4B, 0x8810, (void **)pc);
		if (!child)
			result = false;
		else
		{
			if (d)
				child->Slot12(4, d, e);
			child->Slot47(a);
			child->Slot49(b);
			child->Slot19(objectC);
			child->Slot05(4, (flags >> 1) & 1);
			result = ChildAdd(child->AsIGZWin());
			Helper7768();
			Helper8002(GetW(), GetH());
			InvalidateSelfAndParents();
			if (child)
				child->Release();
		}
	}
	return result;
}


#pragma code_seg()
