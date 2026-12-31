// cSC4View3DWin_007E9390::RemoveCurrentViewInputControl: takes the current input control off the stack and
// restores the cursor of the control below it, or the default cursor.
#include <vector>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cIGZCursor.h"
#include "cISC4ViewInputControl.h"

#define SLOT_(n) virtual void vfn_##n();
#define SLOT_007E9390(n) SLOT_(n)
#define SLOT4_007E9390(n) SLOT_007E9390(n##0) SLOT_007E9390(n##4) SLOT_007E9390(n##8) SLOT_007E9390(n##c)

class cIGZCursor;

class cISC4View3DWin_007E9390
{
public:
	SLOT4_007E9390(0x0) SLOT4_007E9390(0x1) SLOT4_007E9390(0x2) SLOT4_007E9390(0x3) SLOT4_007E9390(0x4) SLOT4_007E9390(0x5)
	virtual cISC4ViewInputControl *GetCurrentViewInputControl_007E9390();    // +0x60
	uint32_t pad_0x04[2];
};

class cGZWin
{
public:
	SLOT4_007E9390(0x0) SLOT4_007E9390(0x1) SLOT4_007E9390(0x2) SLOT4_007E9390(0x3) SLOT4_007E9390(0x4) SLOT4_007E9390(0x5) SLOT4_007E9390(0x6) SLOT4_007E9390(0x7)
	SLOT4_007E9390(0x8) SLOT4_007E9390(0x9) SLOT4_007E9390(0xa) SLOT4_007E9390(0xb) SLOT4_007E9390(0xc) SLOT4_007E9390(0xd) SLOT4_007E9390(0xe) SLOT4_007E9390(0xf)
	SLOT4_007E9390(0x10) SLOT4_007E9390(0x11) SLOT4_007E9390(0x12) SLOT4_007E9390(0x13) SLOT4_007E9390(0x14) SLOT_007E9390(0x150)
	virtual void SetCursor(cIGZCursor *cursor, int flag);           // +0x154, the name is a guess

	bool WinMgrCall30();                                            // 0x0099BE1E
	cIGZCursorManager *GetCursorManager();                          // 0x0099BF14
	char pad_0x04[0x128 - 4];
};

class cSC4View3DWin_007E9390 : public cISC4View3DWin_007E9390, public cGZWin
{
public:
	virtual bool RemoveCurrentViewInputControl(bool keepCursor);
private:
	void SendViewInputControlChanged_007E9390(cISC4ViewInputControl *oldControl, cISC4ViewInputControl *newControl);   // 0x007E8090, the name is a guess
	std::vector<cISC4ViewInputControl *> inputControls;             // +0x134
};

#pragma code_seg(".text$007E9390")
bool cSC4View3DWin_007E9390::RemoveCurrentViewInputControl(bool keepCursor)
{
	cRZAutoRefCount<cISC4ViewInputControl> control(GetCurrentViewInputControl_007E9390());
	if (control)
	{
		WinMgrCall30();
		inputControls.pop_back();
		control->Deactivate();
		control->Shutdown();
		control->Release();
		if (!keepCursor)
		{
			cRZAutoRefCount<cISC4ViewInputControl> next(GetCurrentViewInputControl_007E9390());
			if (next)
			{
				cIGZCursor *cursor = next->GetCursor();
				SetCursor(cursor, 1);
				SendViewInputControlChanged_007E9390(control, next);
			}
			else
			{
				cIGZCursor *cursor = GetCursorManager()->GetCursor(0xc16c4e1b);
				if (cursor)
					SetCursor(cursor, 1);
			}
		}
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
