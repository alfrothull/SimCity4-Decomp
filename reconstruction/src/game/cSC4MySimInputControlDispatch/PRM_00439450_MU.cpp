#include "cRZTimer.h"
//@@block 00439450
struct Disp9450_00439450 { virtual void d0_00439450(); virtual void d1_00439450(); virtual void d2_00439450(); virtual void d3_00439450(); virtual void d4_00439450();
    virtual bool AddNotification(void* target, unsigned msg); };
struct FI0_9450_00439450 { virtual bool QueryInterface(unsigned, void**); virtual unsigned AddRef(); virtual unsigned Release(); };
struct FI1_9450_00439450 { virtual bool IsOccupantIncluded_00439450(void*); };
struct OccFilter9450_00439450 : FI0_9450_00439450, FI1_9450_00439450 { OccFilter9450_00439450(); int rc;
    bool QueryInterface(unsigned, void**); unsigned AddRef(); unsigned Release(); };
struct MySimFilter9450_00439450 : OccFilter9450_00439450 { bool IsOccupantIncluded_00439450(void*); };
struct AR9450_00439450 {
    FI0_9450_00439450* p;
    AR9450_00439450& operator=(FI0_9450_00439450* q) {
        FI0_9450_00439450* old = p;
        if (q != old) {
            if (q) q->AddRef();
            p = q;
            if (old) old->Release();
        }
        return *this;
    }
};
extern Disp9450_00439450* DAT_00b43ccc_00439450;
struct VIC9450_00439450 {
    void* vt; bool mbInit; char pad_0xad5[7]; unsigned m0c; unsigned m10; char pad_0xad14[0x14];
    char target[0x18]; cRZTimer timer; unsigned m58; char pad_0xad5c[0x18]; bool b74; AR9450_00439450 filter;
    bool Init();
};
struct MySimDispatch9450_00439450 : VIC9450_00439450 { bool Init(); };
#pragma code_seg(".text$00439450")
bool MySimDispatch9450_00439450::Init()
{
    if (!mbInit)
    {
        m0c = 0xebab04a9;
        m58 = 0x2bac4970;
        m10 = 0x2bac4970;
        timer.SetUnits(4);
        VIC9450_00439450::Init();
        Disp9450_00439450* d = DAT_00b43ccc_00439450;
        if (d)
        {
            d->AddNotification(target, 0x09c8b8ea);
            d->AddNotification(target, 0xe94671eb);
            d->AddNotification(target, 0xe94671ec);
            d->AddNotification(target, 0xe94671ed);
            d->AddNotification(target, 0x894671f6);
            d->AddNotification(target, 0xaa25827c);
        }
        b74 = true;
        filter = new MySimFilter9450_00439450;
    }
    return true;
}
#pragma code_seg()
