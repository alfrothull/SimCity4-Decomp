#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cIGZWin.h"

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
