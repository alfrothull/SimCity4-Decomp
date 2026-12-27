#include <string>
#include <vector>
#include "cIGZString.h"
#include "cRZAutoRefCount.h"

class cRZString : public cIGZString, public std::string
{
public:
	cRZString(const cIGZString &src);   // 0x0040AE00
	virtual ~cRZString();               // 0x00414250
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};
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
class cISC4App_00443BD0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00443BD0(); virtual void vfn_0x10_00443BD0(); virtual void vfn_0x14_00443BD0(); virtual void vfn_0x18_00443BD0(); virtual void vfn_0x1c_00443BD0(); virtual void vfn_0x20(); virtual void vfn_0x24_00443BD0(); virtual void vfn_0x28_00443BD0(); virtual void vfn_0x2c_00443BD0();
	virtual void vfn_0x30_00443BD0(); virtual void vfn_0x34_00443BD0(); virtual void vfn_0x38_00443BD0(); virtual void vfn_0x3c_00443BD0(); virtual void vfn_0x40_00443BD0(); virtual void vfn_0x44_00443BD0(); virtual void vfn_0x48_00443BD0(); virtual void vfn_0x4c_00443BD0(); virtual void vfn_0x50_00443BD0(); virtual void vfn_0x54_00443BD0(); virtual void vfn_0x58_00443BD0(); virtual void vfn_0x5c_00443BD0();
	virtual void vfn_0x60_00443BD0(); virtual void vfn_0x64_00443BD0(); virtual void vfn_0x68(); virtual void vfn_0x6c_00443BD0(); virtual void vfn_0x70_00443BD0(); virtual void vfn_0x74_00443BD0(); virtual void vfn_0x78_00443BD0(); virtual void vfn_0x7c_00443BD0(); virtual void vfn_0x80_00443BD0(); virtual void vfn_0x84_00443BD0(); virtual void vfn_0x88_00443BD0(); virtual void vfn_0x8c_00443BD0();
	virtual void vfn_0x90_00443BD0(); virtual void vfn_0x94_00443BD0(); virtual void vfn_0x98_00443BD0(); virtual void vfn_0x9c_00443BD0(); virtual void vfn_0xa0_00443BD0(); virtual void vfn_0xa4_00443BD0(); virtual void vfn_0xa8_00443BD0(); virtual void vfn_0xac_00443BD0(); virtual void vfn_0xb0_00443BD0(); virtual void vfn_0xb4_00443BD0(); virtual void vfn_0xb8_00443BD0(); virtual void vfn_0xbc_00443BD0();
	virtual void vfn_0xc0_00443BD0();
	virtual cSC4TutorialRegistry_00443BD0 *GetTutorialRegistry();   // +0xc4
};
extern cISC4App_00443BD0 *gSC4App_00443BD0;   // 0x00B43C94
class cISC4View3DWin_00443BD0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00443BD0(); virtual void vfn_0x10_00443BD0(); virtual void vfn_0x14_00443BD0(); virtual void vfn_0x18_00443BD0(); virtual void vfn_0x1c_00443BD0();
	virtual void vfn_0x20(uint32_t id);   // +0x20
	virtual void vfn_0x24_00443BD0(); virtual void vfn_0x28_00443BD0(); virtual void vfn_0x2c_00443BD0(); virtual void vfn_0x30_00443BD0(); virtual void vfn_0x34_00443BD0(); virtual void vfn_0x38_00443BD0(); virtual void vfn_0x3c_00443BD0(); virtual void vfn_0x40_00443BD0(); virtual void vfn_0x44_00443BD0(); virtual void vfn_0x48_00443BD0(); virtual void vfn_0x4c_00443BD0(); virtual void vfn_0x50_00443BD0(); virtual void vfn_0x54_00443BD0(); virtual void vfn_0x58_00443BD0(); virtual void vfn_0x5c_00443BD0(); virtual void vfn_0x60_00443BD0(); virtual void vfn_0x64_00443BD0();
	virtual void vfn_0x68(uint32_t id);   // +0x68
};
extern cISC4View3DWin_00443BD0 *gView3DWin_00443BD0;   // 0x00B43DC4
class cIGZWin;
class cIGZWinGen_00443BD0 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();   // +0x0c
};
class cIGZWin : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00443BD0();
	virtual void vfn_0x10_00443BD0(); virtual void vfn_0x14_00443BD0(); virtual void vfn_0x18_00443BD0(); virtual void vfn_0x1c_00443BD0(); virtual void vfn_0x20(); virtual void vfn_0x24_00443BD0(); virtual void vfn_0x28_00443BD0(); virtual void vfn_0x2c_00443BD0(); virtual void vfn_0x30_00443BD0(); virtual void vfn_0x34_00443BD0(); virtual void vfn_0x38_00443BD0(); virtual void vfn_0x3c_00443BD0(); virtual void vfn_0x40_00443BD0(); virtual void vfn_0x44_00443BD0(); virtual void vfn_0x48_00443BD0(); virtual void vfn_0x4c_00443BD0(); virtual void vfn_0x50_00443BD0(); virtual void vfn_0x54_00443BD0(); virtual void vfn_0x58_00443BD0(); virtual void vfn_0x5c_00443BD0(); virtual void vfn_0x60_00443BD0(); virtual void vfn_0x64_00443BD0(); virtual void vfn_0x68(); virtual void vfn_0x6c_00443BD0(); virtual void vfn_0x70_00443BD0(); virtual void vfn_0x74_00443BD0(); virtual void vfn_0x78_00443BD0(); virtual void vfn_0x7c_00443BD0(); virtual void vfn_0x80_00443BD0(); virtual void vfn_0x84_00443BD0(); virtual void vfn_0x88_00443BD0(); virtual void vfn_0x8c_00443BD0(); virtual void vfn_0x90_00443BD0(); virtual void vfn_0x94_00443BD0(); virtual void vfn_0x98_00443BD0(); virtual void vfn_0x9c_00443BD0(); virtual void vfn_0xa0_00443BD0(); virtual void vfn_0xa4_00443BD0(); virtual void vfn_0xa8_00443BD0(); virtual void vfn_0xac_00443BD0(); virtual void vfn_0xb0_00443BD0(); virtual void vfn_0xb4_00443BD0(); virtual void vfn_0xb8_00443BD0(); virtual void vfn_0xbc_00443BD0(); virtual void vfn_0xc0_00443BD0(); virtual void vfn_0xc4_00443BD0(); virtual void vfn_0xc8_00443BD0(); virtual void vfn_0xcc_00443BD0(); virtual void vfn_0xd0_00443BD0(); virtual void vfn_0xd4_00443BD0(); virtual void vfn_0xd8_00443BD0(); virtual void vfn_0xdc_00443BD0();
	virtual bool GZWinMoveTo(int x, int y);   // +0xe0
	virtual void vfn_0xe4_00443BD0(); virtual void vfn_0xe8_00443BD0(); virtual void vfn_0xec_00443BD0(); virtual void vfn_0xf0_00443BD0(); virtual void vfn_0xf4_00443BD0(); virtual void vfn_0xf8_00443BD0(); virtual void vfn_0xfc_00443BD0(); virtual void vfn_0x100_00443BD0(); virtual void vfn_0x104_00443BD0(); virtual void vfn_0x108_00443BD0(); virtual void vfn_0x10c_00443BD0(); virtual void vfn_0x110_00443BD0(); virtual void vfn_0x114_00443BD0();
	virtual void HideWindow();   // +0x118
};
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
	cRZAutoRefCount<cIGZWinGen_00443BD0> mpWindow;      // +0x10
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
			cSC4TutorialRegistry_00443BD0 *registry = gSC4App_00443BD0->GetTutorialRegistry();
			cTutorialEntry_00443BD0 *entry = registry->GetTutorial(tutorialID);
			int last = entry->taskCount + entry->firstTask - 1;
			int first = entry->firstTask - 1;
			int next = progress->GetTaskIndex() + first + 1;
			uint32_t count = mTasks.size();
			if (next < count && next > 0 && next < last)
			{
				if (task_00443BD0->GetType() != 8)
					gView3DWin_00443BD0->vfn_0x68(0);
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
					cISC4View3DWin_00443BD0 *view = gView3DWin_00443BD0;
					view->vfn_0x20(task_00443BD0->GetPictureID());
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
