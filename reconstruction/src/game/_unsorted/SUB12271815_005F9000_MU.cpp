// True when no mouse button is held, no modal dialog is open and the UI of a loaded city is not locked.
// Named after script command 0x0BCE8AA5 of the matched 0x005C8830.
#include "gzcom.h"
#include "cIGZFramework.h"
#include "cIGZWinMgr.h"
#include "cISC4City.h"

extern "C" __declspec(dllimport) short __stdcall GetKeyState(int key);
const int kKeyLeftButton = 1;
const int kKeyRightButton = 2;
const int kKeyMiddleButton = 4;

cIGZFramework *RZGetFramework();                                                 // 0x008793EC

// cRZSysServPtr<cIGZWinMgr, 0x5A4, 0xA417445E> of the game, with the constructor in place
class cIGZWinMgrPtr_005F9000
{
public:
	cIGZWinMgrPtr_005F9000() : winMgr(0)
	{
		cIGZFramework *framework = RZGetFramework();
		if (framework)
			framework->GetSystemService(0xa417445e, 0x000005a4, (void **)&winMgr);
	}
	~cIGZWinMgrPtr_005F9000();                                                      // 0x004177F0
	cIGZWinMgr *operator->() const { return winMgr; }

private:
	cIGZWinMgr *winMgr;
};

extern cISC4City *DAT_00b43cec_005F9000;

#pragma code_seg(".text$005F9000")
bool SC4GetPopupModalDialogsSafe_005F9000()
{
	if (GetKeyState(kKeyLeftButton) < 0 || GetKeyState(kKeyMiddleButton) < 0 || GetKeyState(kKeyRightButton) < 0)
		return false;
	// The temporary service pointer in this condition leaves the zero store to [esp+8] at the start of the
	// function (0x005F9005): its construction flag, which is never read.
	return !cIGZWinMgrPtr_005F9000()->IsModal() && DAT_00b43cec_005F9000 && DAT_00b43cec_005F9000->UIGetLockCount() == 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
