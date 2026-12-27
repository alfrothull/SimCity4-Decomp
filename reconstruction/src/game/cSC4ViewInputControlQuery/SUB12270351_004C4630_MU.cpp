#include "gzcom.h"
#include "cRZAutoRefCount.h"
#define VFN4_004C4630(a) virtual void vfn_##a##0(); virtual void vfn_##a##4(); virtual void vfn_##a##8(); virtual void vfn_##a##c();
class cIGZWin
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object); virtual uint32_t AddRef(); virtual uint32_t Release(); virtual void vfn_0x0c_004C4630(); VFN4_004C4630(0x1) VFN4_004C4630(0x2) VFN4_004C4630(0x3) VFN4_004C4630(0x4) VFN4_004C4630(0x5) VFN4_004C4630(0x6) VFN4_004C4630(0x7) VFN4_004C4630(0x8) VFN4_004C4630(0x9)
	virtual void vfn_0xa0_004C4630();
	virtual int GetW();                                   // +0xa4
	virtual int GetH();                                   // +0xa8
	virtual int GetL();                                   // +0xac
	virtual int GetT();                                   // +0xb0
	virtual int GetR();                                   // +0xb4
	virtual int GetB();                                   // +0xb8
	virtual void vfn_0xbc_004C4630();
	VFN4_004C4630(0xc) VFN4_004C4630(0xd)
	virtual bool GZWinMoveTo(int x, int y);               // +0xe0
	virtual void vfn_0xe4_004C4630(); virtual void vfn_0xe8_004C4630(); virtual void vfn_0xec_004C4630();
	VFN4_004C4630(0xf) VFN4_004C4630(0x10)
	virtual void vfn_0x110_004C4630();
	virtual bool ShowWindow();                            // +0x114
	virtual bool HideWindow();                            // +0x118
};

class cSC4LegendDialogWinProc_004C4630                             // TODO(layout): class inferred from the neighbouring functions
{
public:
	void ShowSecondWindow(bool show);                     // 0x004C4630
private:
	char pad_0x00[0x48];
	cRZAutoRefCount<cIGZWin> mFirstWindow;                                // +0x48
	cRZAutoRefCount<cIGZWin> mSecondWindow;                               // +0x4c
};

#pragma code_seg(".text$004C4630")
void cSC4LegendDialogWinProc_004C4630::ShowSecondWindow(bool show)
{
	if (show)
	{
		if (mFirstWindow && mSecondWindow)
		{
			mFirstWindow->HideWindow();
			mSecondWindow->ShowWindow();
			// right edges aligned, same top
			mSecondWindow->GZWinMoveTo(mFirstWindow->GetR() - mSecondWindow->GetW(), mFirstWindow->GetT());
		}
	}
	else if (mFirstWindow && mSecondWindow)
	{
		mFirstWindow->ShowWindow();
		mSecondWindow->HideWindow();
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
