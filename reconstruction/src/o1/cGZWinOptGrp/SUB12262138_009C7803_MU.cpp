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
#include "cIGZWinOptGrp.h"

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

// ---- cGZWinOptGrp_009C7803 (name from the registry: "GZWinOptGrp" = class 0xA1336CC1,
// interface id 0xA1336CC0 at +0xD8; names inferred). A container window that
// lays its children out in rows, with images and colours per state.
struct cWords4_009C7803
{
	cWords4_009C7803() { w[0] = 0; w[1] = 0; w[2] = 0; w[3] = 0; }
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

class cIGZOptGrpFont_009C7803 : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04(); virtual void U05(); virtual void U06();
	virtual void U07(); virtual void U08(); virtual void U09(); virtual void U10();
	virtual void U11();
	virtual int32_t CharHeight();   // slot 12
};

class cIGZOptGrpService_009C7803 : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04();
	virtual cIGZOptGrpFont_009C7803 *GetFont(uint32_t id);   // slot 5
};
typedef cRZSysServPtrGame<cIGZOptGrpService_009C7803, 0x22C2EB1F, 0xC2C2EB0F> cOptGrpSvcPtr_009C7803;   // ctor 0x007B2480, dtor 0x007B24B0

class cIGZChildText_009C7803 : public cIGZUnknown
{
public:
	virtual void U03();
	virtual void SetText_009C7803(cIGZString *text);   // slot 4
	virtual void Slot5_009C7803(uint32_t a, uint32_t b);
	virtual void U06(); virtual void U07(); virtual void U08(); virtual void U09();
	virtual void SetColor(uint32_t color);   // slot 10
	virtual void U11(); virtual void U12(); virtual void U13(); virtual void U14();
	virtual void U15(); virtual void U16(); virtual void U17();
	virtual void SetFont_009C7803(cIGZUnknown *font);   // slot 18
};

bool __cdecl OptGrpEnumCb7543_009C7803(cIGZWin *parent, uint32_t id, void *object, void *context);   // 0x009C7543

class cGZWinOptGrp_009C7803 : public cGZWin, public cIGZWinOptGrp
{
public:
	cGZWinOptGrp_009C7803();   // 0x009C7BB8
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
	virtual ~cGZWinOptGrp_009C7803();
	virtual cIGZWin *AsIGZWin();
	virtual bool Slot04(uint32_t flag);
	virtual bool Slot05(uint32_t a, bool b);
	virtual bool SetGutters_009C7803(uint8_t x, uint8_t y);
	virtual bool GetGutters_009C7803(uint32_t *x, uint32_t *y);
	virtual bool SetLabelFont_009C7803(cIGZUnknown *obj);
	virtual bool SetBtnFont_009C7803(cIGZUnknown *obj);
	virtual bool SetFontColor_009C7803(int32_t index, uint32_t color);
	virtual bool GetFontColor_009C7803(int32_t index, uint32_t *color);
	virtual bool Slot12(int32_t index);
	virtual bool Slot13();
	virtual bool Slot14(uint32_t id);
	virtual bool Slot15(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);
	virtual bool Slot16(uint32_t id);
	virtual bool Slot17(uint32_t id, int32_t a, int32_t b);
	virtual bool Slot18(uint32_t id, int32_t a, int32_t b);
	virtual bool Slot19(uint32_t id, void **out);
	virtual bool SetBackBMP_009C7803(cIGZUnknown *obj);
	virtual bool SetOutlineColors_009C7803(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
	virtual bool GetOutlineColors_009C7803(uint32_t *a, uint32_t *b, uint32_t *c, uint32_t *d);
	virtual bool Slot23();
	virtual bool Slot24();
	virtual bool Slot25();
	virtual bool Slot26_009C7803();
	virtual bool Slot27(cRZRect *out);
	virtual void SetAutoFillType(int32_t a, int32_t b);
	virtual bool GetAutoFillType_009C7803(int32_t *a, int32_t *b);
	bool SetOptionFlag_009C7803(uint32_t flag, bool set);   // 0x009C73B1
	bool Helper7630_009C7803();   // 0x009C7630
	bool Helper7686_009C7803();   // 0x009C7686
	bool Helper76E9_009C7803();   // 0x009C76E9
	void Helper7768_009C7803();   // 0x009C7768
	bool Helper7A8A_009C7803();   // 0x009C7A8A
	bool Helper7B29_009C7803();   // 0x009C7B29
	bool Helper7D0A_009C7803();   // 0x009C7D0A
	bool Helper8002_009C7803(int32_t a, int32_t b);   // 0x009C8002
	bool Helper7C6C_009C7803(cRZRect *out);   // 0x009C7C6C
	bool Helper7E26_009C7803(cRZRect *out);   // 0x009C7E26

protected:
	uint32_t flags;                            // +0xDC
	int32_t unkE0;                             // +0xE0
	int32_t unkE4;                             // +0xE4
	int32_t unkE8;                             // +0xE8
	uint8_t gutterX, gutterY;                  // +0xEC
	uint16_t colorW0, colorW1, colorW2, colorW3;   // +0xEE
	uint32_t unkF8;                            // +0xF8
	cIGZBuffer *objectA;                       // +0xFC (the background picture)
	cIGZUnknown *objectB;                      // +0x100
	cIGZUnknown *objectC;                      // +0x104
	int32_t stateColors[5];                    // +0x108
};

#pragma code_seg(".text$009C7803")
bool cGZWinOptGrp_009C7803::GZPaint()
{
	if (objectA)
	{
		member6C->BltTiled(objectA, *objectA->GetBufferArea(), rect24, 0, 0);
	}
	else if (flags & 4)
	{
		member6C->SetColor(GetFillColorRGB());
		member6C->Fill(rect24);
	}
	if (flags & 8)
	{
		cRZRect r;
		r.left = rect24.left;
		r.top = rect24.top;
		r.right = rect24.right - 1;
		r.bottom = rect24.bottom - 1;
		member6C->SetColor(colorW0);
		member6C->Line(r.left, r.top, r.left, r.bottom);
		member6C->SetColor(colorW1);
		member6C->Line(r.left, r.top, r.right, r.top);
		member6C->SetColor(colorW2);
		member6C->Line(r.right, r.top, r.right, r.bottom);
		member6C->SetColor(colorW3);
		member6C->Line(r.left, r.bottom, r.right, r.bottom);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// fixes-bug: the slot 12 getter of the picture was given the rect and two zeros that belong to the five-argument blit
