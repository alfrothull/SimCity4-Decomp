#include "cIGZCOM.h"
#include "cIGZWin.h"
#include "gzcom.h"
class cGZWin : public cIGZWin {
public:
	bool IsInitialized();                                              // 0x0099BC31
private:
	uint8_t pad_0x04[0xd8 - 0x04];
};
// window created from class 0xC2AFA76E, interface 0xC2AFA76F
class cIGZChildControl_00675B00 : public cIGZUnknown {
public:
	virtual cIGZWin *AsIGZWin();                                       // +0x0c
	virtual void vfn_0x10_00675B00(); virtual void vfn_0x14_00675B00(); virtual void vfn_0x18_00675B00(); virtual void vfn_0x1c_00675B00();
	virtual void SetColor(uint32_t color);                             // +0x20
	virtual void vfn_0x24_00675B00(); virtual void vfn_0x28_00675B00(); virtual void vfn_0x2c_00675B00();
	virtual void vfn_0x30(uint32_t value);
	virtual void vfn_0x34_00675B00(); virtual void vfn_0x38_00675B00(); virtual void vfn_0x3c_00675B00(); virtual void vfn_0x40_00675B00();
	virtual void vfn_0x44_00675B00();
	virtual void vfn_0x48(uint32_t value);
};
cIGZCOM *__cdecl RZGetCOM_00675B00();                                           // 0x0090DDF1
class cSCResCatBaseView_00675B00 : public cGZWin {
public:
	virtual bool Init();
private:
	uint32_t mBlack, mDarkBlue, mWhite;                                // +0xd8
};
#pragma code_seg(".text$00675B00")
bool cSCResCatBaseView_00675B00::Init()
{
	if (IsInitialized())
		return true;
	mBlack = MakeFillColor(0, 0, 0);
	mDarkBlue = MakeFillColor(0, 0, 0x80);
	mWhite = MakeFillColor(0xff, 0xff, 0xff);
	uint32_t background = MakeFillColor(0xe0, 0xe0, 0xe0);
	uint32_t foreground = MakeFillColor(0, 0, 0);
	SetFillColor(background);
	SetFlag(0x800, false);
	SetFlag(0x10000, true);
	cIGZChildControl_00675B00 *control = 0;
	if (RZGetCOM_00675B00()->GetClassObject(0xc2afa76e, 0xc2afa76f, (void **)&control))
	{
		cIGZWin *win = control->AsIGZWin();
		win->SetArea(0, 0, GetW(), GetH());
		win->SetFillColor(background);
		win->SetFlag(0x800, false);
		control->SetColor((uint16_t)foreground);
		control->vfn_0x48(0);
		control->vfn_0x30(0xf);
		ChildAdd(win);
		control->Release();
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
