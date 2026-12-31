#include "cRZTimer.h"
//@@block 007977D0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
extern void* DAT_00a80810;
void* __cdecl FUN_0090cf54(unsigned);
void __cdecl FUN_0090cf63(void*);
char __cdecl FUN_0091b6ca(void*);
char __cdecl FUN_0091b738(void*);
void __cdecl FUN_00602210(void*);
float __cdecl FUN_00910991(const char*);
struct RStr {
    void* vt; char* start; char* finish; char* eos; int x;
    RStr* FUN_00408480(const char*);
    __forceinline void init() {
        char* p;
        start = 0; finish = 0; eos = 0;
        p = (char*)FUN_0090cf54(8);
        eos = p + 8; start = p; finish = p;
        *p = 0;
        vt = &DAT_00a80810; x = 0;
    }
    __forceinline void kill() {
        vt = &DAT_00a80810;
        if (start != 0) FUN_0090cf63(start);
    }
};
struct Win {
    V16 V16 V4 V4 V4 V1 virtual void GetText(void*);
    V16 V4 V1 V1 virtual void SetFlag(int,int);
    V4 V1 virtual void SetCaption(void*);
    void FUN_00794260(int,int);
};
struct Holder { V1 V1 V1 virtual Win* Get(); };
struct App {
    V4 V4 V4 V1 V1 virtual void Notify(void*,unsigned,int,int,int);
    V16 V4 V4 V4 V1 virtual void Msg(void*,void*,int,int,int);
};
struct Tick { V4 V4 V4 virtual void A(int); V1 V1 virtual void B(int); };
struct Factory { V4 V1 virtual void Q(unsigned,unsigned,Tick**); };
Factory* __cdecl FUN_008793ec();
struct TickPtr { void FUN_005f8f20(); };
struct SV { void* start; void* finish; void FUN_004863f0(void*,void*); };
struct Rec { char pad_0x0[0x4]; App* f_0x4; char pad_0x8[0xd0]; Win* f_0xd8; char pad_0xdc[0x4]; Win* f_0xe0; char pad_0xe4[0x14]; Win* f_0xf8; char pad_0xfc[0x14]; Win* f_0x110; char pad_0x114[0x14]; Holder* f_0x128; char pad_0x12c[0x4]; Holder* f_0x130; char pad_0x134[0x18]; int f_0x14c; char pad_0x150[0x20]; int f_0x170; char pad_0x174[0x8]; char* f_0x17c; char* f_0x180; char pad_0x184[0x38]; char f_0x1bc; char pad_0x1bd[0x3]; int f_0x1c0; int f_0x1c4; int f_0x1c8; float f_0x1cc; int f_0x1d0; char pad_0x1d4[0x34]; int f_0x208; int f_0x20c; int f_0x210; 
    char Start();
    void FUN_00796210(void*); void FUN_00794700(void*);
    char FUN_00794ed0(); void UpdateStatusText_00795020();
};
#pragma code_seg(".text$007977D0")
char Rec::Start()
{
    RStr s;
    RStr t;
    Tick* tick;
    float f;
    void* d;
    void* name;
    Win* w;
    Factory* fac;
    SV* sv;

    if (((cRZTimer*)((char*)this + 0x1f0))->IsTimerRunning())
        goto out;
    if (f_0x14c != 0) {
    if (f_0x17c != f_0x180) {
        d = (char*)this + 0x178;
        if (!FUN_0091b6ca(d)) {
            FUN_0091b738(d);
            if (!FUN_0091b6ca(d))
                FUN_00602210(d);
        }
    }
    s.init();
    name = (char*)this + 0x18c;
    f_0xe0->GetText(name);
    FUN_00796210(name);
    f_0x1c0++;
    f_0x1c4 = 0;
    f_0xf8->GetText(&s);
    f_0x1c8 = (int)FUN_00910991(s.start);
    f_0x110->GetText(&s);
    f = FUN_00910991(s.start);
    f_0x1cc = f;
    f_0x1d0 = (int)(f * (1000.0f / f_0x1c8));
    sv = (SV*)((char*)this + 0x164);
    sv->FUN_004863f0(sv->start, sv->finish);
    if (f_0x1bc == 0 && f_0x1d0 > f_0x170)
        f_0x1d0 = f_0x170;
    f_0x208 = f_0x1d0;
    FUN_00794700((char*)this + 0x1d4);
    if (FUN_00794ed0()) {
    ((cRZTimer*)((char*)this + 0x1f0))->Restart();
    w = f_0x128->Get();
    w->SetCaption(t.FUN_00408480("Stop"));
    t.kill();
    f_0x130->Get()->SetFlag(2, 1);
    f_0x4->Notify(this, 0x8802d2ff, 0, 0, 0);
    UpdateStatusText_00795020();
    f_0xd8->FUN_00794260(0, 1);
    f_0xd8->SetFlag(0x200000, 1);
    tick = 0;
    fac = FUN_008793ec();
    if (fac != 0)
        fac->Q(0x86ad10ec, 0x86ad10ed, &tick);
    if (f_0x1bc != 0 && tick != 0) {
        tick->A(1);
        tick->B(f_0x1c8 * 1000);
        f_0x20c = 4;
    }
    f_0x210 = 0;
    ((TickPtr*)&tick)->FUN_005f8f20();
    s.kill();
    return 1;
    }
    s.vt = &DAT_00a80810;
    } else {
    f_0x4->Msg(t.FUN_00408480("Screencapture cIGZGDriver extension not present."),
                   s.FUN_00408480("Animation Recorder"), 0, 1, 0);
    t.kill();
    s.vt = &DAT_00a80810;
    }
    if (s.start != 0)
        FUN_0090cf63(s.start);
out:
    return 0;
}
#pragma code_seg()





