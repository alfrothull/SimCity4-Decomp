#include <string>
#include <vector>
#include "cIGZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZWin.h"
#include "cRZString.h"   // its constructor from cIGZString is 0x0040AE00, its destructor 0x00414250
#include "cIGZWinGen.h"
#include "cISC4App.h"
#include "cISC4View3DWin.h"

class cSC4TutorialTask_00443BD0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00443BD0(); virtual void vfn_0x10_00443BD0(); virtual void vfn_0x14_00443BD0(); virtual void vfn_0x18_00443BD0(); virtual void vfn_0x1c_00443BD0();
	virtual cIGZString *GetText();   // +0x20
	virtual void vfn_0x24_00443BD0(); virtual void vfn_0x28_00443BD0(); virtual void vfn_0x2c_00443BD0(); virtual void vfn_0x30_00443BD0(); virtual void vfn_0x34_00443BD0();
	virtual void Reset();            // +0x38
	virtual void vfn_0x3c_00443BD0();
	virtual void Leave();            // +0x40
	virtual void vfn_0x44_00443BD0(); virtual void vfn_0x48_00443BD0(); virtual void vfn_0x4c_00443BD0();
	virtual int GetType();           // +0x50
	virtual void vfn_0x54_00443BD0();
	virtual uint32_t GetPictureID(); // +0x58
	virtual int GetX();              // +0x5c
	virtual int GetY();              // +0x60
};
class cSC4TutorialProgress_00443BD0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00443BD0(); virtual void vfn_0x10_00443BD0(); virtual void vfn_0x14_00443BD0(); virtual void vfn_0x18_00443BD0(); virtual void vfn_0x1c_00443BD0(); virtual void vfn_0x20(); virtual void vfn_0x24_00443BD0(); virtual void vfn_0x28_00443BD0();
	virtual int GetTaskIndex();      // +0x2c
	virtual int GetTutorialID();     // +0x30
	virtual void vfn_0x34_00443BD0(); virtual void vfn_0x38_00443BD0(); virtual void vfn_0x3c_00443BD0(); virtual void vfn_0x40_00443BD0(); virtual void vfn_0x44_00443BD0(); virtual void vfn_0x48_00443BD0(); virtual void vfn_0x4c_00443BD0();
	virtual void NextTask();         // +0x50
};
extern cSC4TutorialProgress_00443BD0 *gTutorialProgress_00443BD0;   // 0x00B20E88
struct cTutorialEntry_00443BD0 { int pad_0x00; int pad_0x04; int firstTask; int taskCount; };
class cSC4TutorialRegistry_00443BD0 { public: cTutorialEntry_00443BD0 *GetTutorial(int id); };
extern cISC4App *gSC4App_00443BD0;   // 0x00B43C94
extern cISC4View3DWin *gView3DWin_00443BD0;   // 0x00B43DC4
class cISC4Sound_00443BD0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00443BD0(); virtual void vfn_0x10_00443BD0(); virtual void vfn_0x14_00443BD0(); virtual void vfn_0x18_00443BD0(); virtual void vfn_0x1c_00443BD0(); virtual void vfn_0x20(); virtual void vfn_0x24_00443BD0(); virtual void vfn_0x28_00443BD0(); virtual void vfn_0x2c_00443BD0(); virtual void vfn_0x30_00443BD0(); virtual void vfn_0x34_00443BD0(); virtual void vfn_0x38_00443BD0(); virtual void vfn_0x3c_00443BD0(); virtual void vfn_0x40_00443BD0(); virtual void vfn_0x44_00443BD0(); virtual void vfn_0x48_00443BD0(); virtual void vfn_0x4c_00443BD0(); virtual void vfn_0x50_00443BD0();
	virtual void Stop(int volume, int a, int b);   // +0x54
};
struct cGZPoint_00443BD0 { int x, y; cGZPoint_00443BD0() {} cGZPoint_00443BD0(int x_, int y_) : x(x_), y(y_) {} };
class cSC4TutorialUIWinProc_00443BD0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00443BD0(); virtual void vfn_0x10_00443BD0(); virtual void vfn_0x14_00443BD0(); virtual void vfn_0x18_00443BD0(); virtual void vfn_0x1c_00443BD0(); virtual void vfn_0x20();
	virtual cSC4TutorialTask_00443BD0 *GetCurrentTask_00443BD0();   // +0x24
	void MoveToNextTask();                        // 0x00443BD0
	void RestartTutorial_00443BD0(bool pause);             // 0x00441E50
private:
	void SetTutorialText_00443BD0(const cRZString &text);  // 0x00443930
	void ShowImage_00443BD0(int type, int a, int b, int c, int d);   // 0x00442200
	char pad_0x04[0x10 - 4];
	cRZAutoRefCount<cIGZWinGen> mpWindow;      // +0x10
	cRZAutoRefCount<cIGZWin> mpTextWindow;  // +0x14
	cRZAutoRefCount<cIGZWin> mpNextButton;  // +0x18
	char pad_0x1c[0x2c - 0x1c];
	cRZAutoRefCount<cISC4Sound_00443BD0> mpSound;    // +0x2c
	int mTaskNumber;                        // +0x30
	char pad_0x34[0x3b - 0x34];
	bool mbLastTask;                        // +0x3b
	cGZPoint_00443BD0 mPosition;                     // +0x3c
	char pad_0x44[4];
	std::vector<void *> mTasks;             // +0x48
};
#pragma code_seg(".text$00443BD0")
void cSC4TutorialUIWinProc_00443BD0::MoveToNextTask()
{
	cRZAutoRefCount<cSC4TutorialTask_00443BD0> task_00443BD0(GetCurrentTask_00443BD0());
	if (task_00443BD0)
	{
		if (mpNextButton)
			mpNextButton->HideWindow();
		cRZAutoRefCount<cSC4TutorialProgress_00443BD0> progress(gTutorialProgress_00443BD0);
		if (progress)
		{
			int tutorialID = progress->GetTutorialID();
			cSC4TutorialRegistry_00443BD0 *registry = reinterpret_cast<cSC4TutorialRegistry_00443BD0 *>(gSC4App_00443BD0->GetTutorialRegistry());
			cTutorialEntry_00443BD0 *entry = registry->GetTutorial(tutorialID);
			int last = entry->taskCount + entry->firstTask - 1;
			int first = entry->firstTask - 1;
			int next = progress->GetTaskIndex() + first + 1;
			uint32_t count = mTasks.size();
			if (next < count && next > 0 && next < last)
			{
				if (task_00443BD0->GetType() != 8)
					gView3DWin_00443BD0->RemoveCurrentViewInputControl(0);
				if (mpSound)
				{
					mpSound->Stop(-1, 0, 0);
					mpSound = 0;
				}
				task_00443BD0->Leave();
				if (task_00443BD0->GetType() == 4 && mpNextButton)
					mpNextButton->HideWindow();
				gTutorialProgress_00443BD0->NextTask();
				mTaskNumber = gTutorialProgress_00443BD0->GetTaskIndex() + first;
				task_00443BD0 = GetCurrentTask_00443BD0();
				if (task_00443BD0)
				{
					{
						cRZString text(*task_00443BD0->GetText());
						SetTutorialText_00443BD0(text);
					}
					cISC4View3DWin *view = gView3DWin_00443BD0;
					view->SetZoom(task_00443BD0->GetPictureID());
					task_00443BD0->Reset();
				}
				int x = task_00443BD0->GetX() + mPosition.x;
				int y = task_00443BD0->GetY() + mPosition.y;
				if (x < 0)
					x = 0;
				if (y < 0)
					y = 0;
				mpWindow->AsIGZWin()->GZWinMoveTo(x, y);
				ShowImage_00443BD0(2, 0, 0, 0, 0);
				mbLastTask = !(next + 1 < last && next + 1 < count);
			}
			else
				RestartTutorial_00443BD0(true);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
