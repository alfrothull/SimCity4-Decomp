// flags: o1

// cGZWinIMEComposition_0099412D: the window that shows the text of an input method while it is being composed.
// It is a text edit window (base at +8) behind its own interface; class and method names from the Mac symbols.
#include <stddef.h>
#include "cIGZFont.h"
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "models/RZSysServPtr.h"
#include "cIGZMessageServer2.h"
#include "cIGZWin.h"
#include "cIGZWinMgr.h"
#include "cIGZWinTextEdit.h"

class cIGZWinIMEComposition_0099412D
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;   // +0x00
	virtual uint32_t AddRef() = 0;   // +0x04
	virtual uint32_t Release() = 0;   // +0x08
	virtual void vfn_0x0C_0099412D();
	virtual bool Init() = 0;   // +0x10
	virtual void vfn_0x14_0099412D(); virtual void vfn_0x18_0099412D();
	virtual bool SetFont_0099412D(cIGZUnknown *font) = 0;   // +0x1C
	virtual void vfn_0x20_0099412D(); virtual void vfn_0x24_0099412D(); virtual void vfn_0x28_0099412D(); virtual void vfn_0x2C_0099412D();
	virtual void vfn_0x30_0099412D(); virtual void vfn_0x34_0099412D(); virtual void vfn_0x38_0099412D(); virtual void vfn_0x3C_0099412D();
	virtual void vfn_0x40_0099412D();
	virtual void imeSlot_0x44_0099412D(uint32_t value) = 0;   // +0x44
	virtual void vfn_0x48_0099412D();
	virtual void imeSlot_0x4C_0099412D(uint32_t value) = 0;   // +0x4C
	virtual void imeSlot_0x50_0099412D() = 0;   // +0x50
	virtual void vfn_0x54_0099412D(); virtual void vfn_0x58_0099412D(); virtual void vfn_0x5C_0099412D(); virtual void vfn_0x60_0099412D();
	virtual void vfn_0x64_0099412D(); virtual void vfn_0x68_0099412D(); virtual void vfn_0x6C_0099412D(); virtual void vfn_0x70_0099412D();
	virtual void vfn_0x74_0099412D();
	virtual void SetWindowPosition() = 0;   // +0x78
	virtual void imeSlot_0x7C_0099412D() = 0;   // +0x7C
	virtual void vfn_0x80_0099412D();
	virtual void imeSlot_0x84_0099412D() = 0;   // +0x84
};

class cGZWin : public cIGZWin
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	bool IsInitialized();   // 0x0099BC31
	bool WinMgrCall29();    // 0x0099BDFE
protected:
	cIGZWinMgr *winMgr;        // +0x04
	uint8_t unknown08[0x40];
	cIGZWin *parent;           // +0x48
	uint8_t unknown4C[0x8C];
};

class cGZWinTextEdit_0099412D : public cGZWin, public cIGZWinTextEdit
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();            // 0x009BFB9C
protected:
	uint8_t unknownDC[0xC4];
	cIGZUnknown *font;              // +0x1A0
	uint8_t unknown1A4[0x84];
	bool flag228;                   // +0x228
	uint8_t unknown229[0x8B];
};

class cIGZFontSystem_0099412D : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_0099412D(); virtual void vfn_0x10_0099412D();
	virtual cIGZUnknown *GetFont(uint32_t id);   // +0x14
};

typedef cRZSysServPtrGame<cIGZFontSystem_0099412D, 0x22C2EB1F, 0xC2C2EB0F> tFontSystemPtr_0099412D;
typedef cRZSysServPtrGame<cIGZMessageServer2, 0xC1085722, 0x64063387> tMessageServerPtr_0099412D;

// (the word between the interface and the window base, use not seen here)
class cGZWinIMECompositionBase_0099412D : public cIGZWinIMEComposition_0099412D
{
protected:
	uint32_t unknown04;
};

class cGZWinIMEComposition_0099412D : public cGZWinIMECompositionBase_0099412D, public cGZWinTextEdit_0099412D
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual void SetWindowPosition();
protected:
	cRZAutoRefCount<cIGZWin> targetWindow;           // +0x2BC (the window the text goes to)
	cRZAutoRefCount<cIGZWinTextEdit> targetEdit;     // +0x2C0
	int32_t state;                                   // +0x2C4
};

#pragma code_seg(".text$0099412D")
void cGZWinIMEComposition_0099412D::SetWindowPosition()
{
	if (targetWindow)
	{
		if (targetEdit)
		{
			cIGZUnknown *targetFont = targetEdit->GetFont();
			if (targetFont)
				SetFont_0099412D(targetFont);
			int32_t line, column;
			targetEdit->GetInsertionLineAndColumn(reinterpret_cast<uint32_t &>(line), reinterpret_cast<uint32_t &>(column));
			int32_t x, y;
			targetEdit->GetPositionFromLineAndColumn(line, column, x, y);
			if (x > targetWindow->GetW())
				x = targetWindow->GetW();
			if (y > targetWindow->GetH())
				y = targetWindow->GetH();
			targetWindow->WindowToWindowCoordinates(parent, x, y);
			GZWinMoveTo(x, y);
		}
		else
		{
			cRZPoint position(2, 2);   // (one 8-byte object in the frame, over the line of the other branch)
			targetWindow->WindowToWindowCoordinates(parent, position.x, position.y);
			GZWinMoveTo(position.x, position.y);
		}
	}
	else
		GZWinMoveTo(2, 2);
	imeSlot_0x50_0099412D();
	if (state != 0x14)
		SetH(GetH() + 2);
}
#pragma code_seg()


// submitted: noratheexplora; model Claude Opus 5.6
