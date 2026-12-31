// cSC4TutorialUIWinProc_00442430::HighlightArea (00442430), declared so in the matched caller 00444480; interface names from the
// class tables, member names inferred. The meaning of the task_00442430 types 4 and 0x10 is unknown.
#include "cRZRect.h"
#include "cIGZMessageTarget2.h"
#include "cIGZWin.h"
#include "cIGZWinBtn.h"
#include "cIGZWinMgr.h"
#include "cIGZWinProc.h"
#include "gzcom.h"

#define V4_00442430(n) virtual void vfn_0x##n##0(); virtual void vfn_0x##n##4(); virtual void vfn_0x##n##8(); virtual void vfn_0x##n##c();

// smart pointer; the copy assignment is out of line (0x0054DB10)
template <class T> class cRZAutoRefCount
{
public:
    cRZAutoRefCount() : mObject_00442430(0) {}
    cRZAutoRefCount(T *object) : mObject_00442430(object) { if (mObject_00442430) mObject_00442430->AddRef(); }
    ~cRZAutoRefCount() { if (mObject_00442430) mObject_00442430->Release(); }
    cRZAutoRefCount &operator=(const cRZAutoRefCount &other);
    T *operator->() const { return mObject_00442430; }
    operator T *() const { return mObject_00442430; }
    T **AsPPObj() { Clear(); return &mObject_00442430; }
    void Clear()
    {
        if (mObject_00442430)
        {
            T *object = mObject_00442430;
            mObject_00442430 = 0;
            object->Release();
        }
    }
private:
    T *mObject_00442430;
};

class cSC4TutorialTask_00442430 : public cIGZUnknown
{
public:
    virtual void vfn_0x0c_00442430();
    V4_00442430(1) V4_00442430(2) V4_00442430(3)
    virtual void vfn_0x40_00442430(); virtual void vfn_0x44_00442430();
    virtual int GetCount();                        // +0x48
    virtual void vfn_0x4c_00442430();
    virtual int GetTaskType();                     // +0x50
};
class cSC4TutorialUIWinProcBase_00442430 : public cIGZUnknown
{
public:
    virtual void vfn_0x0c_00442430(); virtual void vfn_0x10_00442430(); virtual void vfn_0x14_00442430(); virtual void vfn_0x18_00442430();
    virtual void ShowUIHintsForUsers_00442430();            // +0x1c
    virtual void HandleCatalogView_00442430();              // +0x20
    virtual cSC4TutorialTask_00442430 *GetCurrentTask_00442430();    // +0x24
};
class cSC4TutorialUIWinProcRoot_00442430 : public cSC4TutorialUIWinProcBase_00442430 { protected: uint32_t mRefCount; };
class cSC4TutorialUIWinProc_00442430 : public cSC4TutorialUIWinProcRoot_00442430, public cIGZWinProc, public cIGZMessageTarget2
{
public:
    void HighlightArea(int left, int top, int right, int bottom);
private:
    char pad_0x10[8];
    cRZAutoRefCount<cIGZWin> mCurrentArrow;          // +0x18
    cRZAutoRefCount<cIGZWin> mRightArrow;            // +0x1c
    cRZAutoRefCount<cIGZWin> mLeftArrow;             // +0x20
};

#pragma code_seg(".text$00442430")
// shows an arrow window (loaded by LoadArrow 0x00441B50) above and beside the area, on the side with more room in the main window,
// and flashes its button
void cSC4TutorialUIWinProc_00442430::HighlightArea(int left, int top, int right, int)
{
    if (mCurrentArrow)
        mCurrentArrow->HideWindow();
    mCurrentArrow.Clear();
    if (!mRightArrow || !mLeftArrow)
        return;

    cRZAutoRefCount<cSC4TutorialTask_00442430> task_00442430(GetCurrentTask_00442430());
    int taskType = task_00442430->GetTaskType();
    if ((taskType == 4 && task_00442430->GetCount()) || taskType == 0x10)
    {
        cRZRect area;
        mRightArrow->GetWindowManager()->GetMainWindow()->GetAreaAbsolute(area);
        int x;
        if (left + right < area.left + area.right)
        {
            x = right;
            mCurrentArrow = mRightArrow;
        }
        else
        {
            mCurrentArrow = mLeftArrow;
            x = left - mCurrentArrow->GetW();
        }
        int y = top - mCurrentArrow->GetH();
        int arrowIndex = mCurrentArrow != mRightArrow;
        cRZAutoRefCount<cIGZWinBtn> button;
        mCurrentArrow->GetChildAsRecursive(0xea496354 + arrowIndex, 0x8810, (void **)button.AsPPObj());
        if (button)
        {
            button->Flash(0x7fffffff, 200);
            mCurrentArrow->GZWinMoveTo(x, y);
        }
        if (mCurrentArrow)
        {
            mCurrentArrow->PullToFront();
            mCurrentArrow->ShowWindow();
        }
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
