#include <list>
#include "cRZAutoRefCount.h"
#include "cISC4App.h"
struct cIGZUnknownLike_004F99F0 {
    virtual bool QueryInterface(unsigned iid, void **out);
    virtual unsigned AddRef();
    virtual unsigned Release();
};
struct FocusData_004F99F0 : cIGZUnknownLike_004F99F0 {   // TODO(layout): message payload; slot names guessed
    virtual void vfn_0x0c_004F99F0(); virtual void vfn_0x10_004F99F0(); virtual void vfn_0x14_004F99F0(); virtual void vfn_0x18_004F99F0();
    virtual void vfn_0x1c_004F99F0(); virtual void vfn_0x20_004F99F0();
    virtual int HasFocus();   // +0x24
};
struct cIGZMessage2 {
    virtual void vfn_0x00_004F99F0(); virtual void vfn_0x04_004F99F0(); virtual void vfn_0x08_004F99F0(); virtual void vfn_0x0c_004F99F0();
    virtual void vfn_0x10_004F99F0(); virtual void vfn_0x14_004F99F0();
    virtual FocusData_004F99F0 *GetVoid1();   // +0x18
};
struct SoundStream_004F99F0 {
    virtual void vfn_0x00_004F99F0(); virtual void vfn_0x04_004F99F0(); virtual void vfn_0x08_004F99F0(); virtual void vfn_0x0c_004F99F0();
    virtual void vfn_0x10_004F99F0(); virtual void vfn_0x14_004F99F0(); virtual void vfn_0x18_004F99F0(); virtual void vfn_0x1c_004F99F0();
    virtual void vfn_0x20_004F99F0();
    virtual void Pause();   // +0x24
};
struct Sound_004F99F0 {
    char pad_0x0[0xc];
    SoundStream_004F99F0 *stream;
    char pad_0x10[0x3c - 0x10];
    int pauseCount;
    char pad_0x40[0x50 - 0x40];
    int m50;
    char Stop_004F99F0(int fade);   // 0x004F8130
    int Resume();          // 0x004F9750
    int Pause()            // counterpart of Resume
    {
        if (++pauseCount == 1 && !m50)
        {
            Stop_004F99F0(0);
            stream->Pause();
        }
        return pauseCount;
    }
};
struct SC4Preferences { int pad_0x0; bool enabled; int volume; };
extern cISC4App *DAT_00b43c94_004F99F0;
class cSC4AudioSoundManager_004F99F0 {
public:
    char pad_0x0[0x30];
    int m30;
    char pad_0x34[0x48 - 0x34];
    std::list<Sound_004F99F0 *> sounds;
    char pad_0x4c[0x5c - 0x4c];
    int m5c;
    void SetMusicVolume_004F99F0(int volume);   // 0x004F7CB0
    bool _HandleFocusChangeEvent(cIGZMessage2 *msg);
};
#pragma code_seg(".text$004F99F0")
bool cSC4AudioSoundManager_004F99F0::_HandleFocusChangeEvent(cIGZMessage2 *msg)
{
    if (!msg || !m5c)
        return false;
    cRZAutoRefCount<FocusData_004F99F0> data(msg->GetVoid1());
    if (!data)
        return false;
    bool lost = !data->HasFocus();
    for (std::list<Sound_004F99F0 *>::iterator it = sounds.begin(), end = sounds.end(); it != end; ++it)
    {
        Sound_004F99F0 *sound = *it;
        if (lost)
            sound->Pause();
        else
            sound->Resume();
    }
    SC4Preferences *cfg = DAT_00b43c94_004F99F0->GetPreferences();
    if (cfg->enabled && !lost)
        SetMusicVolume_004F99F0(cfg->volume);
    else
        SetMusicVolume_004F99F0(0);
    if (!lost)
        m30 = 50;
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
