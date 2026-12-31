#include "cRZTimer.h"
struct cSC4AnimationTickManager_00447EE0 { char pad_0xad[0x84]; int cnt; char pad_0x88[0x8d-0x88]; bool flag; char pad_0x8e[0x98-0x8e]; cRZTimer t; int PauseAnimationSystem(bool on); };
#pragma code_seg(".text$00447EE0")
int cSC4AnimationTickManager_00447EE0::PauseAnimationSystem(bool on)
{
    if (on)
    {
        if (flag && cnt <= 0)
            t.Restart();
        return ++cnt;
    }
    return --cnt;
}
#pragma code_seg()
