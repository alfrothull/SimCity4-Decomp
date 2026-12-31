#include "cRZTimer.h"
//@@block 0042DC90
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct WM836k_0042DC90 { V16 V16 V4 V4 V1 V1 virtual char MA8(); };
struct Fw836k_0042DC90 { V4 V1 virtual void M14(unsigned a, unsigned b, WM836k_0042DC90 **out); };
Fw836k_0042DC90 *__cdecl RZGetFramework_008793ec_0042DC90();
struct SP836k_0042DC90 { WM836k_0042DC90 *p; void Dtor_004177f0_0042DC90();
    __forceinline SP836k_0042DC90() { p = 0; Fw836k_0042DC90 *fw = RZGetFramework_008793ec_0042DC90(); if (fw) fw->M14(0xa417445e, 0x5a4, &p); }
    __forceinline ~SP836k_0042DC90() { Dtor_004177f0_0042DC90(); } };
struct B8_836k_0042DC90 { V64 V4 virtual void M110(); };
struct T248_836k_0042DC90 { V16 virtual char M40(); };
struct This836k_0042DC90 {
	char pad_u1[0x5c]; int f5c; char pad_0x60[0x58]; char fb8[8]; int fc0; char pad_0xc4[0x1c]; int fe0, fe4; char pad_0xe8[0x14]; int ffc; char pad_0x100[0x58];
	char f158; char pad_0x159[7]; char f160; char pad_0x161[0xe7]; T248_836k_0042DC90 *f248; char pad_0x24c[0x18]; int f264; cRZTimer f268;
	char FindNewJob_00425a30_0042DC90(); char CheckCommute_0042d9e0_0042DC90(); void simulate_balloons_00428590_0042DC90(int); void AdvSimDay_0040f460_0042DC90();
	void UpdateTrip_00427770_0042DC90(int, int, int, int, int); char DispatchPylon_00426480_0042DC90();
	void simulate_day();
};
#pragma code_seg(".text$0042DC90")
void This836k_0042DC90::simulate_day()
{
    bool skip = !fc0 || SP836k_0042DC90().p->MA8();
    if (skip)
    {
        return;
    }
    if (!fe0 && !fe4 && !f158 && fc0 == 2 && !FindNewJob_00425a30_0042DC90())
    {
        ffc++;
    }
    if (f160)
    {
        CheckCommute_0042d9e0_0042DC90();
        f160 = 0;
    }
    ((B8_836k_0042DC90 *)fb8)->M110();
    simulate_balloons_00428590_0042DC90(0);
    AdvSimDay_0040f460_0042DC90();
    if (f5c - f264 > 0)
    {
        f264 = f5c;
        int a_9 = -1;
        UpdateTrip_00427770_0042DC90(a_9, -1, -1, -1, 0);
    }
    if (f248 && f268.IsTimerRunning())
    {
        if (f248->M40())
        {
            f268.Stop();
        }
        else if (f268.GetElapsedTime() > 5)
        {
            DispatchPylon_00426480_0042DC90();
            f268.Stop();
        }
    }
}
#pragma code_seg()




