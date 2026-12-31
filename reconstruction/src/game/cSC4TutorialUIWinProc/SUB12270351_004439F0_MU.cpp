// codegen-only: no vtable store for the string interfaces (define and novtable), both plain forms were tested in this file
#define GZ_UNKNOWN_NOVTABLE
#include <string>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZWin.h"
#include "cIGZWinGen.h"
#include "cISC424HourClock.h"
#include "cISC4Simulator.h"
#include "cISC4View3DWin.h"

class cSC4TutorialTask_004439F0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004439F0(); virtual void vfn_0x10_004439F0(); virtual void vfn_0x14(); virtual void vfn_0x18_004439F0(); virtual void vfn_0x1c_004439F0(); 
	virtual cIGZString *GetText();   // +0x20
	virtual void vfn_0x24_004439F0(); virtual void vfn_0x28_004439F0(); virtual void vfn_0x2c_004439F0(); virtual void vfn_0x30(); virtual void vfn_0x34_004439F0(); 
	virtual void Reset();            // +0x38
	virtual void vfn_0x3c(); virtual void vfn_0x40_004439F0(); virtual void vfn_0x44_004439F0(); virtual void vfn_0x48_004439F0(); virtual void vfn_0x4c_004439F0(); virtual void vfn_0x50_004439F0(); virtual void vfn_0x54_004439F0(); 
	virtual uint32_t GetPictureID(); // +0x58
};
class cISC4HTMLText_004439F0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004439F0(); virtual void vfn_0x10_004439F0(); virtual void vfn_0x14(); virtual void vfn_0x18_004439F0(); virtual void vfn_0x1c_004439F0(); virtual void vfn_0x20(); virtual void vfn_0x24_004439F0(); virtual void vfn_0x28_004439F0(); virtual void vfn_0x2c_004439F0(); virtual void vfn_0x30(); virtual void vfn_0x34_004439F0(); virtual void vfn_0x38_004439F0(); virtual void vfn_0x3c(); virtual void vfn_0x40_004439F0(); virtual void vfn_0x44_004439F0(); virtual void vfn_0x48_004439F0(); virtual void vfn_0x4c_004439F0(); virtual void vfn_0x50_004439F0(); virtual void vfn_0x54_004439F0(); 
	virtual bool SetText(const std::string &text, const char *source);   // +0x58
};
extern cISC4Simulator *gService_00B43D5C_004439F0;
extern cISC4View3DWin *gView3DWin_004439F0;   // 0x00B43DC4
extern cISC424HourClock *gService_00B43DBC_004439F0;
extern const char gText_00B213E4_004439F0[];   // zero-initialised data, type unknown

struct cGZPoint_004439F0 { int x, y; cGZPoint_004439F0() {} cGZPoint_004439F0(int x_, int y_) : x(x_), y(y_) {} };

class cSC4TutorialUIWinProc_004439F0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004439F0(); virtual void vfn_0x10_004439F0(); virtual void vfn_0x14(); virtual void vfn_0x18_004439F0(); 
	virtual void ShowUIHintsForUsers_004439F0();   // +0x1c
	virtual void vfn_0x20();
	virtual cSC4TutorialTask_004439F0 *GetCurrentTask_004439F0();   // +0x24
	bool ReStartCurrentTask();
private:
	void DoSpecialDocumentProcessing_004439F0(cRZString &text);   // 0x00443410
	char pad_0x04[0x10 - 4];
	cRZAutoRefCount<cIGZWinGen> mpWindow;             // +0x10
	cRZAutoRefCount<cISC4HTMLText_004439F0> mpTextWindow;   // +0x14
	char pad_0x18[0x3c - 0x18];
	cGZPoint_004439F0 mPosition;                            // +0x3c
};

#pragma code_seg(".text$004439F0")
bool cSC4TutorialUIWinProc_004439F0::ReStartCurrentTask()
{
	cSC4TutorialTask_004439F0 *task = GetCurrentTask_004439F0();
	if (task)
	{
		{
			cRZString text(*task->GetText());
			if (mpTextWindow)
			{
				mpTextWindow->SetText(text, gText_00B213E4_004439F0);
				DoSpecialDocumentProcessing_004439F0(text);
			}
		}
		task->Reset();
		ShowUIHintsForUsers_004439F0();
		if (gService_00B43D5C_004439F0->IsPaused())
			gService_00B43D5C_004439F0->Resume();
		cISC4View3DWin *view = gView3DWin_004439F0;
		if (view)
		{
			view->SetZoom(task->GetPictureID());
			cIGZWin *viewWindow = view->AsIGZWin();
			mPosition = cGZPoint_004439F0(viewWindow->GetW() - mpWindow->AsIGZWin()->GetW(), 0);
			mpWindow->AsIGZWin()->GZWinMoveTo(mPosition.x, mPosition.y);
		}
		gService_00B43DBC_004439F0->SetVisualTimeMode(1);
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
