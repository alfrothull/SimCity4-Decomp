// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
#include <algorithm>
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
	virtual cIGZWin *GetMessageText();

protected:
	cMsgStr text;                // +0xE0
	uint32_t style;              // +0xF4
	uint32_t titleFill;          // +0xF8
	cIGZUnknown *defaultButton;  // +0xFC
	cIGZUnknown *cancelButton;   // +0x100
	cIGZWin *titleText;          // +0x104
	cIGZWin *messageText;        // +0x108
	cIGZMsgImage *image;         // +0x10C
	uint32_t frameA;             // +0x110
	uint32_t frameB;             // +0x114
};

#pragma code_seg(".text$009CD88C")
bool cGZWinMsgBox::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x57C)
		return cGZWinY::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZWinMsgBox *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009CD8B9")
bool cGZWinMsgBox::Shutdown()
{
	if (defaultButton)
	{
		defaultButton->Release();
		defaultButton = 0;
	}
	if (cancelButton)
	{
		cancelButton->Release();
		cancelButton = 0;
	}
	if (titleText)
	{
		titleText->Release();
		titleText = 0;
	}
	if (messageText)
	{
		messageText->Release();
		messageText = 0;
	}
	SetFlag(1, false);
	PrivateBuffer(false);
	return cGZWin::Shutdown();
}

#pragma code_seg(".text$009CD9A8")
bool cGZWinMsgBox::GZOnKeyDown(uint32_t key, uint32_t modifiers)
{
	switch (key)
	{
	case 0xD:
		GZOnCommand(0x287259F6, 0x5301814A);
		break;
	case 0x73:
		if (!(modifiers & 4))
			break;
	case 0x1B:
		GZOnCommand(0x287259F6, 0x53018147);
		break;
	}
	return true;
}

#pragma code_seg(".text$009CD9E2")
bool cGZWinMsgBox::GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags)
{
	SetMemberA0(x, z);
	SetFlag(0x400, true);
	CaptureMouse();
	return true;
}

#pragma code_seg(".text$009CDA10")
bool cGZWinMsgBox::GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags)
{
	if (GetFlag(0x400))
	{
		ReleaseMouse();
		SetFlag(0x400, false);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009CDA45")
bool cGZWinMsgBox::GZOnMouseMove(int32_t x, int32_t z, uint32_t flags)
{
	if (GetFlag(0x400))
		GZWinOffset(x - unknownA0, z - unknownA4);
	return true;
}

#pragma code_seg(".text$009CDA7F")
bool cGZWinMsgBox::GZOnCommand(uint32_t command, uint32_t data)
{
	if (command != 0x287259F6)
		return false;
	((cIGZWinD *)(cIGZWin *)this)->GetWinMgr()->GZWinMsgPost(0xF, (uint32_t)(cGZWin *)this, data);
	return true;
}

#pragma code_seg(".text$009CDAAB")
cIGZWin *cGZWinMsgBox::AsIGZWin()
{
	return this;
}

#pragma code_seg(".text$009CDAB2")
bool cGZWinMsgBox::CreateDlgTitle(cIGZString *text, cIGZString *caption, uint32_t flags)
{
	(*(cIGZString *)&this->text) = *text;
	SetCaption(*caption);
	style = flags;
	defaultButton = 0;
	cancelButton = 0;
	titleText = 0;
	messageText = 0;
	image = 0;
	return true;
}

#pragma code_seg(".text$009CDAF1")
bool cGZWinMsgBox::CreateDlgText(cIGZString *text, uint32_t flags)
{
	(*(cIGZString *)&this->text) = *text;
	style = flags;
	defaultButton = 0;
	cancelButton = 0;
	titleText = 0;
	messageText = 0;
	titleFill = 0;
	image = 0;
	return true;
}

// (inline: the destructor below expands it)
#pragma code_seg(".text$009CDB21")
inline bool cGZWinMsgBox::DestroyDlg()
{
	return Shutdown();
}

#pragma code_seg(".text$009CDB2C")
void cGZWinMsgBox::SetTitleFill(uint32_t color)
{
	titleFill = color;
}

#pragma code_seg(".text$009CDB36")
void cGZWinMsgBox::SetTitleFillRGB(uint8_t red, uint8_t green, uint8_t blue)
{
	titleFill = MakeFillColor(red, green, blue);
}

#pragma code_seg(".text$009CDBA5")
cGZWinMsgBox::cGZWinMsgBox()
{
	style = 0;
	titleFill = 0;
	defaultButton = 0;
	cancelButton = 0;
	titleText = 0;
	messageText = 0;
	image = 0;
	titleFill = cGZWin::MakeFillColor(0x7C, 0x90, 0xFF);
}

#pragma code_seg(".text$009CDC23")
cIGZWin *cGZWinMsgBox::GetTitleText()
{
	return titleText;
}

#pragma code_seg(".text$009CDC27")
cIGZWin *cGZWinMsgBox::GetMessageText()
{
	return messageText;
}

// closes the dialog; the text and the window base clean up after themselves
#pragma code_seg(".text$009CDC6D")
cGZWinMsgBox::~cGZWinMsgBox()
{
	DestroyDlg();
}

#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
