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
// ---- cGZWinMsgBox_009CD92E (Mac name; interface id 0x57C at +0xDC): a modal message
// box window on cGZWinY_009CD92E (0xAE2398, the keyboard-post base at +0xD8, whose
// members are defined elsewhere). Vtables 0xAE2648 (window), 0xAE2638 (cIGZWinY_009CD92E),
// 0xAE2604 (cIGZWinMsgBox_009CD92E).
class cIGZWinY_009CD92E : public cIGZUnknown
{
public:
	virtual void Post_009CD92E(uint32_t data) = 0;   // slot 3
};

class cGZWinY_009CD92E : public cGZWin, public cIGZWinY_009CD92E
{
public:
	cGZWinY_009CD92E();   // 0x009CDB5A
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009DA629
	virtual uint32_t AddRef();   // 0x008FB729
	virtual uint32_t Release();   // 0x008FB72E
	virtual bool GZOnCharacter(uint8_t character);   // 0x0091559A
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x009DA676
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);   // 0x0092B33A
	virtual ~cGZWinY_009CD92E();   // 0x009DA656
	virtual void Post_009CD92E(uint32_t data);   // 0x009DA6C5
};

class cMsgStr_009CD92E
{
public:
	cMsgStr_009CD92E();   // 0x00578390 (a cRZString)
	~cMsgStr_009CD92E();   // 0x00414250
	void *vptr;
	uint8_t data[0x10];
};

void __cdecl MsgDrawFrame_009CD92E(cIGZDrawContext *draw, const cRZRect *rect, uint32_t a, uint32_t b);   // 0x008D9470

class cIGZWinMgrD_009CD92E : public cIGZUnknown
{
public:
	virtual void u03_009CD92E() = 0; virtual void u04_009CD92E() = 0; virtual void u05_009CD92E() = 0; virtual void u06_009CD92E() = 0;
	virtual void u07_009CD92E() = 0; virtual void u08_009CD92E() = 0;
	virtual bool GZWinMsgPost(uint32_t a, uint32_t b, uint32_t c) = 0;   // 9
	virtual void u10_009CD92E() = 0; virtual void u11_009CD92E() = 0; virtual void u12_009CD92E() = 0; virtual void u13_009CD92E() = 0;
	virtual void u14_009CD92E() = 0; virtual void u15_009CD92E() = 0; virtual void u16_009CD92E() = 0; virtual void u17_009CD92E() = 0;
	virtual void u18_009CD92E() = 0; virtual void u19_009CD92E() = 0; virtual void u20_009CD92E() = 0; virtual void u21_009CD92E() = 0;
	virtual void u22_009CD92E() = 0; virtual void u23_009CD92E() = 0;
	virtual bool IsWindowValid(cIGZWin *win) = 0;   // 24
};

class cIGZWinD_009CD92E : public cIGZUnknown
{
public:
	virtual void u03_009CD92E() = 0; virtual void u04_009CD92E() = 0; virtual void u05_009CD92E() = 0;
	virtual cIGZWinMgrD_009CD92E *GetWinMgr() = 0;   // slot 6
};

class cIGZWinMsgBox_009CD92E : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // 3
	virtual bool CreateDlgText_009CD92E(cIGZString *text, uint32_t flags) = 0;   // 4
	virtual bool CreateDlgTitle_009CD92E(cIGZString *text, cIGZString *caption, uint32_t flags) = 0;   // 5
	virtual bool DestroyDlg_009CD92E() = 0;   // 6
	virtual void SetTitleFillRGB_009CD92E(uint8_t red, uint8_t green, uint8_t blue) = 0;   // 7
	virtual void SetTitleFill_009CD92E(uint32_t color) = 0;   // 8
	virtual cIGZWin *GetDefaultButton_009CD92E() = 0;   // 9
	virtual cIGZWin *GetCancelButton_009CD92E() = 0;   // 10
	virtual cIGZWin *GetTitleText_009CD92E() = 0;   // 11
	virtual cIGZWin *GetMessageText_009CD92E() = 0;   // 12
};

class cGZWinMsgBox_009CD92E : public cGZWinY_009CD92E, public cIGZWinMsgBox_009CD92E
{
public:
	cGZWinMsgBox_009CD92E();   // 0x009CDBA5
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
	virtual ~cGZWinMsgBox_009CD92E();
	virtual cIGZWin *AsIGZWin();
	virtual bool CreateDlgText_009CD92E(cIGZString *text, uint32_t flags);
	virtual bool CreateDlgTitle_009CD92E(cIGZString *text, cIGZString *caption, uint32_t flags);
	virtual bool DestroyDlg_009CD92E();
	virtual void SetTitleFillRGB_009CD92E(uint8_t red, uint8_t green, uint8_t blue);
	virtual void SetTitleFill_009CD92E(uint32_t color);
	virtual cIGZWin *GetDefaultButton_009CD92E();   // 0x009D8564
	virtual cIGZWin *GetCancelButton_009CD92E();   // 0x009D858F
	virtual cIGZWin *GetTitleText_009CD92E();
	virtual cIGZWin *GetMessageText_009CD92E();

protected:
	cMsgStr_009CD92E text;                // +0xE0
	uint32_t style;              // +0xF4
	uint32_t titleFill;          // +0xF8
	cIGZUnknown *defaultButton;  // +0xFC
	cIGZUnknown *cancelButton;   // +0x100
	cIGZWin *titleText;          // +0x104
	cIGZWin *messageText;        // +0x108
	cIGZBuffer *image;         // +0x10C
	uint32_t frameA;             // +0x110
	uint32_t frameB;             // +0x114
};

#pragma code_seg(".text$009CD92E")
bool cGZWinMsgBox_009CD92E::GZPaint()
{
	if (image)
		member6C->BltTiled(image, *image->GetBufferArea(), rect24, 0, 0);
	else
	{
		member6C->SetColor(GetFillColorRGB());
		member6C->Fill(rect24);
	}
	MsgDrawFrame_009CD92E(member6C, &rect24, frameA, frameB);
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
