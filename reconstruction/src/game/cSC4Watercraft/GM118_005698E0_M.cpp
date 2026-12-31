// flags: o2
// cSC4Watercraft: collision test of a moving boat, with the two small tests it uses.
// The three functions stand in one file: cl keeps the speed on the x87 stack across
// Engine_MovementPossible only when it has seen that body and the one of OutOfBounds.
#include <math.h>
#pragma intrinsic(fabs)
#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct tBounds_0056C090 { int left, top, right, bottom; };
// the occupant interface of the boat, at +4
class cISC4Occupant_0056C090
{
public:
    V4 V4 V1 V1 V1 virtual void GetBounds(tBounds_0056C090 *bounds);   // 0x2c
};
class cSC4Watercraft_0056C090 {
public:
    V16 V4 V4 V4 V1 V1 V1 virtual bool HasFlag(int flag);   // 0x7c
    V16 V4 virtual void SetState(int state, int, float duration, bool, int, int, int);   // 0xd0
    V4 V1 V1 virtual int GetState();   // 0xec
    V16 V16 V4 V4 V1 V1 virtual void PlayAnimation(int animation, int);   // 0x198
    cISC4Occupant_0056C090 occupant;        // 0x4
    char pad_0x8[0x2b2 - 8];
    bool isHit;                    // 0x2b2
    char pad_0x2b3[0x2dc - 0x2b3];
    float speed;                   // 0x2dc
    char pad_0x2e0[0x360 - 0x2e0];
    float maxSpeed;                // 0x360
    char pad_0x364[0x380 - 0x364];
    float boatCrashRatio;          // 0x380
    float obstacleCrashRatio;      // 0x384
    char pad_0x388[0x398 - 0x388];
    float crashDuration;           // 0x398
    char pad_0x39c[0x3b0 - 0x39c];
    float playerBoatCrashRatio;    // 0x3b0
    float playerObstacleCrashRatio;   // 0x3b4
    float bumpSlowdown;            // 0x3b8
    bool OutOfBounds();
    int BoatSize();
    void Crash_RegressToPreviousLocation();
    bool Engine_MovementPossible();
    bool Crash_InanimateCollisionDetection();
    void Crash_DetermineCase();
    bool Engine_DetectCollision();
};
struct cWatercraftRegistry_0056C090 { cSC4Watercraft_0056C090 *Find(cSC4Watercraft_0056C090 *self, cS3DVector3 offset, float radius); };
struct cAutomataManager_0056C090
{
    V16 V16 V4 V4 V4 V1 V1 virtual cWatercraftRegistry_0056C090 *vfn_0xb8();
    V16 V16 V16 V4 virtual bool Contains(int x, int z);   // 0x18c
};
struct cVehicleAudio_0056C090 { V4 V1 virtual void vfn_0x14(int sound); virtual void vfn_0x18(int sound); };
extern cAutomataManager_0056C090 *DAT_00b43cec_0056C090;
extern bool DAT_00b22a7c_0056C090;
cVehicleAudio_0056C090 *__cdecl FUN_00602640_0056C090();
#pragma code_seg(".text$005681B0")
bool cSC4Watercraft_0056C090::OutOfBounds()
{
    tBounds_0056C090 bounds;
    occupant.GetBounds(&bounds);
    int cornerZ[4];
    int cornerX[4];
    int bottom = bounds.bottom;
    int right = bounds.right;
    int top = bounds.top;
    int left = bounds.left;
    cornerX[0] = left;
    cornerZ[0] = top;
    cornerX[1] = left;
    cornerZ[1] = bottom;
    cornerX[2] = right;
    cornerZ[2] = top;
    cornerX[3] = right;
    cornerZ[3] = bottom;
    for (int i = 0; i < 4; i++)
    {
        if (!DAT_00b43cec_0056C090->Contains(cornerX[i], cornerZ[i]))
            return true;
    }
    return false;
}
#pragma code_seg(".text$005698E0")
bool cSC4Watercraft_0056C090::Engine_MovementPossible()
{
    if (HasFlag(1))
        return false;
    if (OutOfBounds())
    {
        SetState(0x48, 0, -1.0f, false, 0, 0, 0);
        return false;
    }
    if (GetState() != 0x46 && GetState() != 0x47)
        return true;
    return false;
}
#pragma code_seg(".text$0056C090")
bool cSC4Watercraft_0056C090::Engine_DetectCollision()
{
    if (OutOfBounds())
    {
        SetState(0x48, 0, -1.0f, false, 0, 0, 0);
        return true;
    }
    if (GetState() == 0x10 || (GetState() != 0x10 && !DAT_00b22a7c_0056C090))
    {
        cWatercraftRegistry_0056C090 *registry = DAT_00b43cec_0056C090->vfn_0xb8();
        cSC4Watercraft_0056C090 *other = registry->Find(this, cS3DVector3(0.0f, 0.0f, 0.0f), 1.0f);
        if (other)
        {
            float impact = (float)fabs(speed - other->speed) / maxSpeed;
            if (impact > (GetState() == 0x10 ? playerBoatCrashRatio : boatCrashRatio))
            {
                if (GetState() == 0x10)
                {
                    FUN_00602640_0056C090()->vfn_0x18(7);
                    FUN_00602640_0056C090()->vfn_0x14(7);
                }
                if (GetState() != 0x10 && other->GetState() != 0x10)
                {
                    int otherSize = other->BoatSize();
                    if (BoatSize() <= otherSize)
                    {
                        if (GetState() != 0x10)
                            SetState(0x49, 0, -1.0f, false, 0, 0, 0);
                        else
                        {
                            PlayAnimation(0xb, 0);
                            SetState(0x47, 0, crashDuration, true, 0, 0, 0);
                        }
                    }
                    otherSize = other->BoatSize();
                    if (BoatSize() >= otherSize)
                    {
                        if (other->GetState() != 0x10)
                            other->SetState(0x49, 0, -1.0f, false, 0, 0, 0);
                        else
                        {
                            other->PlayAnimation(0xb, 0);
                            other->SetState(0x47, 0, other->crashDuration, true, 0, 0, 0);
                        }
                    }
                }
                else if (GetState() == 0x10)
                {
                    int otherSize = other->BoatSize();
                    if (BoatSize() <= otherSize)
                    {
                        isHit = true;
                        PlayAnimation(0xb, 0);
                        SetState(0x47, 0, crashDuration, true, 0, 0, 0);
                    }
                    otherSize = other->BoatSize();
                    if (BoatSize() >= otherSize)
                    {
                        other->PlayAnimation(0xb, 0);
                        other->SetState(0x47, 0, other->crashDuration, true, 0, 0, 0);
                    }
                }
                else
                {
                    int otherSize = other->BoatSize();
                    if (BoatSize() <= otherSize)
                    {
                        PlayAnimation(0xb, 0);
                        SetState(0x47, 0, crashDuration, true, 0, 0, 0);
                    }
                    otherSize = other->BoatSize();
                    if (BoatSize() >= otherSize)
                    {
                        other->isHit = true;
                        other->PlayAnimation(0xb, 0);
                        other->SetState(0x47, 0, other->crashDuration, true, 0, 0, 0);
                    }
                }
                return true;
            }
            Crash_RegressToPreviousLocation();
            float bumpSpeed = speed;
            if (other->Engine_MovementPossible())
                other->speed = bumpSpeed;
            speed = bumpSlowdown * speed;
        }
    }
    if (Crash_InanimateCollisionDetection())
    {
        if ((float)fabs(speed) / maxSpeed > (GetState() == 0x10 ? playerObstacleCrashRatio : obstacleCrashRatio))
        {
            if (GetState() == 0x10)
            {
                FUN_00602640_0056C090()->vfn_0x18(7);
                FUN_00602640_0056C090()->vfn_0x14(7);
            }
            Crash_DetermineCase();
            return true;
        }
        Crash_RegressToPreviousLocation();
    }
    return false;
}
#pragma code_seg()
