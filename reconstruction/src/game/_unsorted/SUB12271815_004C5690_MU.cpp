#include "cRZAutoRefCount.h"
#include "cIGZWinGen.h"
#include "cIGZWinMgr.h"
#include "gzcom.h"

cIGZWinMgr *RZGetWinMgr();   // 0x00913C46

class cSC4QueryDialogWinProc_004C5690
{
public:
	void CloseDialog(uint32_t buttonID);

	uint32_t field_0x00[4];     // vtables 0x00A90B6C, 0x00A90B58 (+8), 0x00A90B48 (+0xc) and the count of the bases
	cRZAutoRefCount<cIGZWinGen> window;   // +0x10, two references: the constructor 0x004C5620 calls AddRef twice
	cIGZUnknown *occupant;                // +0x14, set by slot 6 (0x004C4530)
};

// Tells the window manager that the dialog ended with this button, and lets go of the window.
#pragma code_seg(".text$004C5690")
void cSC4QueryDialogWinProc_004C5690::CloseDialog(uint32_t buttonID)
{
	RZGetWinMgr()->GZWinMsgPost(15, (unsigned long)window->AsIGZWin(), buttonID);
	window->Release();
	window = 0;
	if (occupant)
	{
		occupant->Release();
		occupant = 0;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
