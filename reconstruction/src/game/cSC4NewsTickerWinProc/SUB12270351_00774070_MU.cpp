#include <string>
#include <list>
#include <string.h>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZString.h"
#include "cISC4Advice.h"

// the flipper control of the ticker window; its interface is not identified
struct cNewsTickerFlipper_00774070
{
    virtual void vfn_0x00_00774070();
    virtual void vfn_0x04_00774070();
    virtual void vfn_0x08_00774070();
    virtual void vfn_0x0c_00774070();
    virtual void vfn_0x10_00774070();
    virtual void vfn_0x14(int);
    virtual void vfn_0x18(unsigned long);
    virtual void vfn_0x1c();
};

template <class T> struct cRZAutoRefCount
{
    T *p;
    cRZAutoRefCount() : p(0) {}
    cRZAutoRefCount(const cRZAutoRefCount &o) : p(o.p) { if (p) p->AddRef(); }
    ~cRZAutoRefCount() { if (p) p->Release(); }
    cRZAutoRefCount &operator=(const cRZAutoRefCount &o)
    {
        if (&o != this)
        {
            T *n = o.p;
            if (n != p)
            {
                T *old = p;
                if (n)
                    n->AddRef();
                p = n;
                if (old)
                    old->Release();
            }
        }
        return *this;
    }
    cRZAutoRefCount &operator=(T *n)
    {
        T *old = p;
        if (n != old)
        {
            if (n)
                n->AddRef();
            p = n;
            if (old)
                old->Release();
        }
        return *this;
    }
    operator T *() const { return p; }
    T *operator->() const { return p; }
};

typedef cRZAutoRefCount<cISC4Advice> AdviceRef_00774070;

class cSC4NewsTickerWinProc_00774070
{
public:
    char pad_0x00[0x3c];
    cNewsTickerFlipper_00774070 *flipper;
    std::list<AdviceRef_00774070> messages;
    char pad_0x44[8];
    AdviceRef_00774070 shown[3];
    char pad_0x58[0x74 - 0x58];
    int shownCount;
    int changed;
    int needsShow;

    void SetFlipperMessage_00774070(cISC4Advice *);
    void DoFlipperMessage();
};

#pragma code_seg(".text$00774070")
void cSC4NewsTickerWinProc_00774070::DoFlipperMessage()
{
    cRZString unused;
    bool found = false;
    AdviceRef_00774070 current;
    AdviceRef_00774070 next;
    unsigned currentPriority = 0;
    unsigned threshold = 0;
    int i;

    shownCount = 0;
    changed = 0;
    if (flipper)
    {
        flipper->vfn_0x1c();
        flipper->vfn_0x18(0x14416265);
        for (i = 0; i < 3; i++)
        {
            if (shown[i])
            {
                current = shown[i];
                currentPriority = current->GetPriority();
                shownCount++;
            }
        }
        if (!messages.empty())
        {
            std::list<AdviceRef_00774070>::iterator it;
            std::list<AdviceRef_00774070>::iterator end;
            for (end = messages.end(), it = messages.begin(); it != end; ++it)
            {
                AdviceRef_00774070 item(*it);
                if (item->CheckFlags(2) && item->GetPriority() > 59)
                {
                    threshold = 59;
                    break;
                }
            }
            if (currentPriority >= threshold)
            {
                bool started = false;
                for (end = messages.end(), it = messages.begin(); it != end; ++it)
                {
                    AdviceRef_00774070 item(*it);
                    if (started)
                    {
                        if (item->CheckFlags(2) && item->GetPriority() >= threshold)
                        {
                            if (shownCount == 0)
                            {
                                shown[shownCount++] = item;
                                goto after;
                            }
                            if (item != shown[shownCount - 1])
                            {
                                next = item;
                                goto replace;
                            }
                            found = true;
                        }
                    }
                    else if (item == current)
                        started = true;
                }
            }
            for (end = messages.end(), it = messages.begin(); it != end; ++it)
            {
                AdviceRef_00774070 item(*it);
                if (item->CheckFlags(2) && item->GetPriority() >= threshold)
                {
                    if (shownCount == 0 || item != shown[shownCount - 1])
                    {
                        next = item;
                        goto replace;
                    }
                    found = true;
                }
            }
        }
        goto after;
replace:
        if (next)
        {
            if (shown[2])
            {
                for (i = 0; i < 2; i++)
                {
                    shown[i] = shown[i + 1];
                    changed = 1;
                }
                shownCount--;
            }
            shown[shownCount++] = next;
            goto show;
        }
after:
        if (shown[1] || !found)
        {
            for (i = 0; i < 2; i++)
            {
                shown[i] = shown[i + 1];
                changed = 1;
            }
        }
        shown[2] = 0;
show:
        for (i = 0; i < 3; i++)
        {
            if (shown[i])
                SetFlipperMessage_00774070(shown[i]);
            else
                SetFlipperMessage_00774070(0);
        }
        if (needsShow)
        {
            flipper->vfn_0x14(1);
            needsShow = 0;
        }
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
