// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
#include <algorithm>
#include "cIGZString.h"
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZUnknown.h"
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
// ---- cGZWinMsgBox (Mac name; interface id 0x57C at +0xDC): a modal message
// box window on cGZWinY (0xAE2398, the keyboard-post base at +0xD8, whose
// members are defined elsewhere). Vtables 0xAE2648 (window), 0xAE2638 (cIGZWinY),
// 0xAE2604 (cIGZWinMsgBox).
class cIGZWinY : public cIGZUnknown
{
public:
	virtual void Post(uint32_t data) = 0;   // slot 3
};

class cGZWinY : public cGZWin, public cIGZWinY
{
public:
	cGZWinY();   // 0x009CDB5A
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009DA629
	virtual uint32_t AddRef();   // 0x008FB729
	virtual uint32_t Release();   // 0x008FB72E
	virtual bool GZOnCharacter(uint8_t character);   // 0x0091559A
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x009DA676
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);   // 0x0092B33A
	virtual ~cGZWinY();   // 0x009DA656
	virtual void Post(uint32_t data);   // 0x009DA6C5
};

class cMsgStr
{
public:
	cMsgStr();   // 0x00578390 (a cRZString)
	~cMsgStr();   // 0x00414250
	void *vptr;
	uint8_t data[0x10];
};

class cIGZMsgImage : public cIGZUnknown
{
public:
	virtual void u03() = 0; virtual void u04() = 0; virtual void u05() = 0; virtual void u06() = 0;
	virtual void u07() = 0; virtual void u08() = 0; virtual void u09() = 0; virtual void u10() = 0;
	virtual void u11() = 0;
	virtual int32_t Prepare(const cRZRect *rect, uint32_t a, uint32_t b) = 0;   // slot 12
};

void __cdecl MsgDrawFrame(cIGZDrawContext *draw, const cRZRect *rect, uint32_t a, uint32_t b);   // 0x008D9470

class cIGZWinMgrD : public cIGZUnknown
{
public:
	virtual void u03() = 0; virtual void u04() = 0; virtual void u05() = 0; virtual void u06() = 0;
	virtual void u07() = 0; virtual void u08() = 0;
	virtual bool GZWinMsgPost(uint32_t a, uint32_t b, uint32_t c) = 0;   // 9
	virtual void u10() = 0; virtual void u11() = 0; virtual void u12() = 0; virtual void u13() = 0;
	virtual void u14() = 0; virtual void u15() = 0; virtual void u16() = 0; virtual void u17() = 0;
	virtual void u18() = 0; virtual void u19() = 0; virtual void u20() = 0; virtual void u21() = 0;
	virtual void u22() = 0; virtual void u23() = 0;
	virtual bool IsWindowValid(cIGZWin *win) = 0;   // 24
};

class cIGZWinD : public cIGZUnknown
{
public:
	virtual void u03() = 0; virtual void u04() = 0; virtual void u05() = 0;
	virtual cIGZWinMgrD *GetWinMgr() = 0;   // slot 6
};

class cIGZWinMsgBox : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // 3
	virtual bool CreateDlgText(cIGZString *text, uint32_t flags) = 0;   // 4
	virtual bool CreateDlgTitle(cIGZString *text, cIGZString *caption, uint32_t flags) = 0;   // 5
	virtual bool DestroyDlg() = 0;   // 6
	virtual void SetTitleFillRGB(uint8_t red, uint8_t green, uint8_t blue) = 0;   // 7
	virtual void SetTitleFill(uint32_t color) = 0;   // 8
	virtual cIGZWin *GetDefaultButton() = 0;   // 9
	virtual cIGZWin *GetCancelButton() = 0;   // 10
	virtual cIGZWin *GetTitleText() = 0;   // 11
	virtual cIGZWin *GetMessageText() = 0;   // 12
};

class cIBtnX
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZWin *GetWin();   // 3
	virtual void u04();
	virtual void m05(uint32_t a, uint32_t b);   // 0x14
	virtual void u06(); virtual void u07(); virtual void u08(); virtual void u09();
	virtual void u10(); virtual void u11();
	virtual void m12(uint32_t a, uint32_t b, uint32_t c);   // 0x30
	virtual void u13(); virtual void u14(); virtual void u15(); virtual void u16();
	virtual void u17(); virtual void u18(); virtual void u19(); virtual void u20();
	virtual void u21(); virtual void u22(); virtual void u23(); virtual void u24();
	virtual void u25(); virtual void u26(); virtual void u27(); virtual void u28();
	virtual void u29(); virtual void u30(); virtual void u31(); virtual void u32();
	virtual void m33();   // 0x84
};
class cIBtnObjX : public cIBtnX
{
public:
	cIBtnObjX();   // 0x009B1C27
	uint8_t pad[0x1b4 - 4];
};
class cITextX
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZWin *GetWin();   // 3
	virtual void SetText(cIGZString *text);   // 4 (0x10)
	virtual void m05(uint32_t a, uint32_t b);   // 0x14
	virtual void u06();
	virtual void m07(uint32_t a, uint32_t b);   // 0x1c
	virtual void u08(); virtual void u09(); virtual void u10(); virtual void u11();
	virtual void u12(); virtual void u13(); virtual void u14(); virtual void u15();
	virtual void m16(uint32_t a);   // 0x40
	virtual void u17(); virtual void u18(); virtual void u19(); virtual void u20();
	virtual void m21(uint32_t a);   // 0x54
};
class cBaseTextX
{
public:
	virtual void Unused0();
	uint8_t pad[0xd4];
};
class cTextObjX : public cBaseTextX, public cITextX
{
public:
	cTextObjX();   // 0x009C19C8
	uint8_t pad2[0x114 - 0xdc];
};
class cIWinSvcX : public cIGZUnknown
{
public:
	virtual void u03() = 0; virtual void u04() = 0; virtual void u05() = 0; virtual void u06() = 0;
	virtual void u07() = 0; virtual void u08() = 0;
	virtual cIBtnX *CreateBtn(uint32_t id, cIGZString *text, uint32_t a, uint32_t b, uint32_t c) = 0;   // 9
	virtual void u10() = 0; virtual void u11() = 0; virtual void u12() = 0;
	virtual cITextX *GetText(uint32_t a, cIGZString *text) = 0;   // 13
	virtual void u14() = 0; virtual void u15() = 0; virtual void u16() = 0; virtual void u17() = 0;
	virtual void u18() = 0; virtual void u19() = 0; virtual void u20() = 0; virtual void u21() = 0;
	virtual void u22() = 0; virtual void u23() = 0; virtual void u24() = 0; virtual void u25() = 0;
	virtual void u26() = 0; virtual void u27() = 0; virtual void u28() = 0; virtual void u29() = 0;
	virtual void u30() = 0; virtual void u31() = 0; virtual void u32() = 0; virtual void u33() = 0;
	virtual void u34() = 0;
	virtual cIGZString *GetString(uint32_t id) = 0;   // 35
};
cIWinSvcX *RZGetWinSvcX();   // 0x00913C72

class cGZWinMsgBox : public cGZWinY, public cIGZWinMsgBox
{
public:
	cGZWinMsgBox();   // 0x009CDBA5
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool GZPaint();
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnCommand(uint32_t command, uint32_t data);
	virtual ~cGZWinMsgBox();
	virtual cIGZWin *AsIGZWin();
	virtual bool CreateDlgText(cIGZString *text, uint32_t flags);
	virtual bool CreateDlgTitle(cIGZString *text, cIGZString *caption, uint32_t flags);
	virtual bool DestroyDlg();
	virtual void SetTitleFillRGB(uint8_t red, uint8_t green, uint8_t blue);
	virtual void SetTitleFill(uint32_t color);
	virtual cIGZWin *GetDefaultButton();   // 0x009D8564
	virtual cIGZWin *GetCancelButton();   // 0x009D858F
	virtual cIGZWin *GetTitleText();
	cIBtnX *create_and_add_button(uint32_t id);   // 0x009CDCA2
	virtual cIGZWin *GetMessageText();

protected:
	cMsgStr text;                // +0xE0
	uint32_t style;              // +0xF4
	uint32_t titleFill;          // +0xF8
	cIBtnX *defaultButton;  // +0xFC
	cIBtnX *cancelButton;   // +0x100
	cITextX *titleText;          // +0x104
	cITextX *messageText;        // +0x108
	cIGZMsgImage *image;         // +0x10C
	uint32_t frameA;             // +0x110
	uint32_t frameB;             // +0x114
};

#pragma code_seg(".text$009CDCA2")
cIBtnX *cGZWinMsgBox::create_and_add_button(uint32_t id)
{
	uint32_t red = MakeFillColor(0xC0, 0, 0);
	uint32_t green = MakeFillColor(0, 0xC0, 0);
	uint32_t yellow = MakeFillColor(0xC0, 0xC0, 0);
	cIWinSvcX *svc = RZGetWinSvcX();
	cIGZString *cap;
	if (svc)
		cap = svc->GetString(id);
	else
		cap = 0;
	cRZString str;
	cIBtnX *btn;
	if (!svc || !(btn = svc->CreateBtn(id, &str, 0, 0, 0)))
	{
		btn = new cIBtnObjX;
		btn->AddRef();
		btn->m12(2, 0, 0);
		btn->GetWin()->SetID(id);
	}
	cIGZWin *win = btn->GetWin();
	switch (id)
	{
	case 0x53018146:
		if (cap)
			win->SetCaption(*cap);
		else
			win->SetCaption(cRZString("Abort"));
		win->SetFillColor(red);
		break;
	case 0x53018147:
		if (cap)
			win->SetCaption(*cap);
		else
			win->SetCaption(cRZString("Cancel"));
		win->SetFillColor(red);
		break;
	case 0x53018148:
		if (cap)
			win->SetCaption(*cap);
		else
			win->SetCaption(cRZString("Ignore"));
		win->SetFillColor(yellow);
		break;
	case 0x53018149:
		if (cap)
			win->SetCaption(*cap);
		else
			win->SetCaption(cRZString("No"));
		win->SetFillColor(red);
		break;
	case 0x5301814A:
		if (cap)
			win->SetCaption(*cap);
		else
			win->SetCaption(cRZString("OK"));
		win->SetFillColor(green);
		break;
	case 0x5301814B:
		if (cap)
			win->SetCaption(*cap);
		else
			win->SetCaption(cRZString("Retry"));
		win->SetFillColor(green);
		break;
	case 0x5301814C:
		if (cap)
			win->SetCaption(*cap);
		else
			win->SetCaption(cRZString("Yes"));
		win->SetFillColor(green);
		break;
	default:
		GetWindowManager()->DestroyWindow(win);
		btn->Release();
		return 0;
	}
	btn->m33();
	btn->m05(0x20, 0);
	win->SetW(100);
	if (!ChildAdd(win))
	{
		GetWindowManager()->DestroyWindow(win);
		btn->Release();
		return 0;
	}
	return btn;
}

#pragma code_seg()
