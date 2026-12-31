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

#pragma code_seg(".text$009CE00B")
bool cGZWinMsgBox::Init()
{
	if (IsInitialized())
		return true;
	int32_t width;
	uint32_t s;
	int32_t base;
	cIWinSvcX *svc;
	cIGZWin *titleWin;
	cIGZWin *msgWin;
	s = style & 0xFFFF;
	width = 200;
	int32_t titleW = 0;
	titleWin = 0;
	svc = RZGetWinSvcX();
	switch (s)
	{
	case 0:
		width = 100;
		break;
	case 1:
	case 2:
	case 3:
		width = 0xD0;
		break;
	case 4:
	case 5:
		width = 0x13C;
		break;
	}
	base = width;
	if (width < 200)
		width = 200;
	if (GetCaption()->Strlen() > 0)
	{
		cRZString cap(*GetCaption());
		if (svc)
			titleText = svc->GetText(0, &cap);
		if (!titleText)
		{
			titleText = new cTextObjX;
			titleText->SetText(&cap);
			titleText->AddRef();
		}
		titleWin = titleText->GetWin();
		titleText->m16(1);
		titleWin->SetFillColor(titleFill);
		titleText->m07(1, 1);
		if (!ChildAdd(titleWin))
		{
			GetWindowManager()->DestroyWindow(titleWin);
			return false;
		}
		titleText->m05(0, 0);
		titleW = titleWin->GetW() + 0x10;
	}
	if (width < titleW)
		width = titleW;
	if (svc)
		messageText = svc->GetText(0, (cIGZString *)&text);
	if (!messageText)
	{
		messageText = new cTextObjX;
		messageText->SetText((cIGZString *)&text);
		messageText->AddRef();
	}
	msgWin = messageText->GetWin();
	messageText->m21(4);
	messageText->m07(2, 1);
	messageText->m07(4, 0);
	if (!ChildAdd(msgWin))
	{
		GetWindowManager()->DestroyWindow(msgWin);
		return false;
	}
	for (;;)
	{
		msgWin->SetW(width);
		messageText->m05(0, 0);
		if (msgWin->GetH() * 2 < width)
			break;
		width += 0x10;
	}
	int32_t y;
	if (GetCaption()->Strlen() > 0)
		y = msgWin->GetH() + titleWin->GetH() + 0x18;
	else
		y = msgWin->GetH() + 0x18;
	int32_t x = (width - base) / 2 + 8;
	cIBtnX *btn;
	cIGZWin *w;
	switch (s)
	{
	case 0:
		btn = create_and_add_button(0x5301814A);
		if (!btn)
			return false;
		w = btn->GetWin();
		w->GZWinMoveTo(x, y);
		defaultButton = btn;
		cancelButton = btn;
		btn->AddRef();
		y += w->GetH();
		if (width < w->GetW() + x)
			width = w->GetW() + x;
		break;
	case 1:
		btn = create_and_add_button(0x5301814A);
		if (!btn)
			return false;
		w = btn->GetWin();
		w->GZWinMoveTo(x, y);
		defaultButton = btn;
		x += w->GetW() + 8;
		btn = create_and_add_button(0x53018147);
		if (!btn)
			return false;
		w = btn->GetWin();
		w->GZWinMoveTo(x, y);
		cancelButton = btn;
		y += w->GetH();
		if (width < w->GetW() + x)
			width = w->GetW() + x;
		break;
	case 2:
		btn = create_and_add_button(0x5301814B);
		if (!btn)
			return false;
		w = btn->GetWin();
		w->GZWinMoveTo(x, y);
		defaultButton = btn;
		x += w->GetW() + 8;
		btn = create_and_add_button(0x53018147);
		if (!btn)
			return false;
		w = btn->GetWin();
		w->GZWinMoveTo(x, y);
		cancelButton = btn;
		y += w->GetH();
		if (width < w->GetW() + x)
			width = w->GetW() + x;
		break;
	case 3:
		btn = create_and_add_button(0x5301814C);
		if (!btn)
			return false;
		w = btn->GetWin();
		w->GZWinMoveTo(x, y);
		defaultButton = btn;
		x += w->GetW() + 8;
		btn = create_and_add_button(0x53018149);
		if (!btn)
			return false;
		w = btn->GetWin();
		w->GZWinMoveTo(x, y);
		cancelButton = btn;
		y += w->GetH();
		if (width < w->GetW() + x)
			width = w->GetW() + x;
		break;
	case 4:
		btn = create_and_add_button(0x5301814C);
		if (!btn)
			return false;
		w = btn->GetWin();
		w->GZWinMoveTo(x, y);
		defaultButton = btn;
		x += w->GetW() + 8;
		btn = create_and_add_button(0x53018149);
		if (!btn)
			return false;
		w = btn->GetWin();
		w->GZWinMoveTo(x, y);
		x += w->GetW() + 8;
		btn->Release();
		btn = create_and_add_button(0x53018147);
		if (!btn)
			return false;
		w = btn->GetWin();
		w->GZWinMoveTo(x, y);
		cancelButton = btn;
		y += w->GetH();
		if (width < w->GetW() + x)
			width = w->GetW() + x;
		break;
	case 5:
		btn = create_and_add_button(0x53018146);
		if (!btn)
			return false;
		w = btn->GetWin();
		w->GZWinMoveTo(x, y);
		defaultButton = btn;
		x += w->GetW() + 8;
		btn = create_and_add_button(0x5301814B);
		if (!btn)
			return false;
		w = btn->GetWin();
		w->GZWinMoveTo(x, y);
		x += w->GetW() + 8;
		btn->Release();
		btn = create_and_add_button(0x53018148);
		if (!btn)
			return false;
		w = btn->GetWin();
		w->GZWinMoveTo(x, y);
		cancelButton = btn;
		y += w->GetH();
		if (width < w->GetW() + x)
			width = w->GetW() + x;
		break;
	default:
		return false;
	}
	SetArea(0, 0, width + 8, y + 8);
	if (GetCaption()->Strlen() > 0)
	{
		titleWin->SetW(GetW() - 0x10);
		titleWin->GZWinMoveTo(8, 8);
	}
	msgWin->SetW(GetW() - 0x10);
	if (GetCaption()->Strlen() > 0)
		msgWin->GZWinMoveTo(8, titleWin->GetB() + 8);
	else
		msgWin->GZWinMoveTo(8, 8);
	PrivateBuffer(true);
	cIGZWin *mainWin = GetMainWindow();
	if (!mainWin)
		return false;
	GZWinMoveTo((mainWin->GetW() - GetW()) / 2, (mainWin->GetH() - GetH()) / 2);
	SetFillColor(MakeFillColor(0x7C, 0x90, 0xFF));
	frameA = 0xFFFFFFFF;
	frameB = 0xFF808080;
	SetID(0xA999B756);
	return cGZWin::Init();
}

#pragma code_seg()
