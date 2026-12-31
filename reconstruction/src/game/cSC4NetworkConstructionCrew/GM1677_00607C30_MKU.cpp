#include "cRZTimer.h"
//@@block 00607C30
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4

struct cISCPropertyHolder_00607C30;
bool __cdecl GetPropertyValue_00607C30(cISCPropertyHolder_00607C30*, unsigned long, int&);
struct IObj18_00607C30 { V4 V1 V1 virtual cISCPropertyHolder_00607C30* GetPropertyHolder(); };
struct INetOcc_00607C30 { V16 V16 V16 virtual IObj18_00607C30* fc0(); };
__forceinline int GP607_00607C30(IObj18_00607C30* o, unsigned long id, int def) { cISCPropertyHolder_00607C30* ph = o->GetPropertyHolder(); if (ph) GetPropertyValue_00607C30(ph, id, def); return def; }
struct Crew_00607C30 {
    unsigned dur; int f4; INetOcc_00607C30* occ; char pad_0xc[0x14];
    cRZTimer timer; char pad_after_timer[0x1C - 0x18];
    char a3c[8]; int f44; char pad_0x48[0xc]; bool f54; char pad_0x55[3]; INetOcc_00607C30* f58;
    char a5c[8]; int f64; char pad_0x68[0xc]; bool f74; char pad_0x75[0xb];
};
struct cSC4NetworkConstructionCrew_00607C30 {
    V4 V1 virtual void Finish();
    char pad_u1[0x44];
    Crew_00607C30* begin;
    Crew_00607C30* end;
    void AnimateVehicle_00607C30(int, void*, Crew_00607C30*);
    bool MoveConstructionCrewToNextCell_00607C30(Crew_00607C30*);
    void StartLeadVehicleMoving_00607C30(Crew_00607C30*);
    static void __cdecl RemoveCrewFromNetworkOccupant_00607C30(INetOcc_00607C30*);
    void DoAnimationTick(int);
};

#pragma code_seg(".text$00607C30")
void cSC4NetworkConstructionCrew_00607C30::DoAnimationTick(int dt)
{

    bool any = false;
    for (unsigned i = 0; i < (unsigned)(end - begin); i++)
    {
        Crew_00607C30* c_15 = begin;
        Crew_00607C30* c = &begin[i];
        if (c->f4 > 0 && c->dur != 0)
        {
            bool slow = false;
            if (c->f44 && !c->f54)
            {
                AnimateVehicle_00607C30(dt, c->a3c, c);
                slow = !c->f54;
            }
            if (c->f64 && !c->f74)
            {
                AnimateVehicle_00607C30(dt, c->a5c, c);
                slow |= !c->f74;
            }
            unsigned el = c->timer.GetElapsedTime();
            if ((!slow && el >= c->dur) || (slow && el >= c->dur * 2))
            {
                RemoveCrewFromNetworkOccupant_00607C30(c->occ);
            }
            int v = GP607_00607C30(c->occ->fc0(), 0xaa24ae57, 0);
            if (v == 0)
            {
                any |= MoveConstructionCrewToNextCell_00607C30(c);
            }
            else
            {
                any = true;
                if (c->f54 && c->occ == c->f58)
                {
                    StartLeadVehicleMoving_00607C30(c);
                }
            }


        }
    }
    if (!any)
    {
        Finish();
    }
}
#pragma code_seg()


