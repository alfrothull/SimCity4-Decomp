#include "cRZAutoRefCount.h"
#include "cIGZMessage2Standard.h"
#include "cISC4App.h"
class cIGZMessageTarget2_007B0AF0
{
public:
    virtual bool QueryInterface(unsigned int riid, void **object);    // +0x0
    virtual unsigned int AddRef();    // +0x4
    virtual unsigned int Release();    // +0x8
    virtual bool DoMessage(cIGZMessage2Standard *message);    // +0xc
};
class cGZWin
{
public:
    virtual bool QueryInterface(unsigned int riid, void **object);    // +0x0
    virtual unsigned int AddRef();    // +0x4
    virtual unsigned int Release();    // +0x8
    virtual void vfn_0xc_007B0AF0(); virtual void vfn_0x10_007B0AF0(); virtual void vfn_0x14_007B0AF0(); virtual void vfn_0x18_007B0AF0(); virtual void vfn_0x1c_007B0AF0(); virtual void vfn_0x20_007B0AF0();
    virtual void vfn_0x24_007B0AF0(); virtual void vfn_0x28_007B0AF0(); virtual void vfn_0x2c_007B0AF0(); virtual void vfn_0x30_007B0AF0(); virtual void vfn_0x34_007B0AF0(); virtual void vfn_0x38_007B0AF0();
    virtual void vfn_0x3c_007B0AF0(); virtual void vfn_0x40_007B0AF0(); virtual void vfn_0x44_007B0AF0(); virtual void vfn_0x48_007B0AF0(); virtual void vfn_0x4c_007B0AF0(); virtual void vfn_0x50_007B0AF0();
    virtual void vfn_0x54_007B0AF0(); virtual void vfn_0x58_007B0AF0(); virtual void vfn_0x5c_007B0AF0(); virtual void vfn_0x60_007B0AF0(); virtual void vfn_0x64_007B0AF0(); virtual void vfn_0x68_007B0AF0();
    virtual void vfn_0x6c_007B0AF0(); virtual void vfn_0x70_007B0AF0(); virtual void vfn_0x74_007B0AF0(); virtual void vfn_0x78_007B0AF0(); virtual void vfn_0x7c_007B0AF0(); virtual void vfn_0x80_007B0AF0();
    virtual void vfn_0x84_007B0AF0(); virtual void vfn_0x88_007B0AF0(); virtual void vfn_0x8c_007B0AF0(); virtual void vfn_0x90_007B0AF0(); virtual void vfn_0x94_007B0AF0(); virtual void vfn_0x98_007B0AF0();
    virtual void vfn_0x9c_007B0AF0(); virtual void vfn_0xa0_007B0AF0(); virtual void vfn_0xa4_007B0AF0(); virtual void vfn_0xa8_007B0AF0(); virtual void vfn_0xac_007B0AF0(); virtual void vfn_0xb0_007B0AF0();
    virtual void vfn_0xb4_007B0AF0(); virtual void vfn_0xb8_007B0AF0(); virtual void vfn_0xbc_007B0AF0(); virtual void vfn_0xc0_007B0AF0(); virtual void vfn_0xc4_007B0AF0(); virtual void vfn_0xc8_007B0AF0();
    virtual void vfn_0xcc_007B0AF0(); virtual void vfn_0xd0_007B0AF0(); virtual void vfn_0xd4_007B0AF0(); virtual void vfn_0xd8_007B0AF0(); virtual void vfn_0xdc_007B0AF0(); virtual void vfn_0xe0_007B0AF0();
    virtual void vfn_0xe4_007B0AF0(); virtual void vfn_0xe8_007B0AF0(); virtual void vfn_0xec_007B0AF0(); virtual void vfn_0xf0_007B0AF0(); virtual void vfn_0xf4_007B0AF0(); virtual void vfn_0xf8_007B0AF0();
    virtual void vfn_0xfc_007B0AF0(); virtual void vfn_0x100_007B0AF0(); virtual void vfn_0x104_007B0AF0(); virtual void vfn_0x108_007B0AF0(); virtual void vfn_0x10c_007B0AF0();
    virtual unsigned int SetFlag(unsigned int flag, bool on);    // +0x110
    char pad_0x04[0xd4];
};
struct SC4Preferences
{
    char pad_0x000[0xf11];
    unsigned char showClouds;   // +0xf11, name inferred
};
extern cISC4App *gApp_007B0AF0;   // 0xB43C94
class cSC4CameraControl_007B0AF0
{
public:
    void SendViewChangeMessage();   // 0x7CC5B0
};
class cSC4WinRegionView_007B0AF0 : public cGZWin
{
};
class cSC4WinRegionClouds_007B0AF0 : public cGZWin
{
};
class cISC4CommandTarget_007B0AF0
{
public:
    virtual void vfn_0x0_007B0AF0();
};
class cSC4WinRegionScreen_007B0AF0 : public cGZWin, public cISC4CommandTarget_007B0AF0, public cIGZMessageTarget2_007B0AF0
{
public:
    virtual bool DoMessage(cIGZMessage2Standard *message);
    bool ProcessCommand_007B0AF0(unsigned int command, void *arguments, void *result);   // 0x7AF720

    cRZAutoRefCount<cSC4WinRegionView_007B0AF0> mRegionView;   // +0xe0
    cRZAutoRefCount<cSC4WinRegionClouds_007B0AF0> mClouds;     // +0xe4
    cRZAutoRefCount<cGZWin> mBackdrop;                // +0xe8
    char pad_0xec[0x164 - 0xec];
    cSC4CameraControl_007B0AF0 *mCameraControl;                // +0x164
};
#pragma code_seg(".text$007B0AF0")
bool cSC4WinRegionScreen_007B0AF0::DoMessage(cIGZMessage2Standard *message)
{
    unsigned int type = message->GetType();
    cRZAutoRefCount<cIGZMessage2Standard> command;
    if (message->QueryInterface(0x4b99446a, command.AsPPVoid()))
    {
        void *arguments = message->GetVoid1();
        void *result = message->GetVoid2();
        ProcessCommand_007B0AF0(type, arguments, result);
        return true;
    }
    switch (type)
    {
    case 0x231bbf91:
    {
        SC4Preferences *preferences = gApp_007B0AF0->GetPreferences();
        if (mClouds)
            mClouds->SetFlag(1, preferences->showClouds != 0);
        break;
    }
    case 0x2b96b3ea:
        mCameraControl->SendViewChangeMessage();
        mBackdrop->SetFlag(1, true);
        break;
    }
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
