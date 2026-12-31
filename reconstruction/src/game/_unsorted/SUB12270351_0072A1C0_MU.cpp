#include "cS3DVector3.h"

class cISC4Lot_0072A1C0;
#define V4_0072A1C0(n) virtual void v##n##0(); virtual void v##n##4(); virtual void v##n##8(); virtual void v##n##c();
#define V16_0072A1C0(n) V4_0072A1C0(n##0) V4_0072A1C0(n##1) V4_0072A1C0(n##2) V4_0072A1C0(n##3)
class cSC4City_0072A1C0 {
public:
    V16_0072A1C0(a) V16_0072A1C0(b) V16_0072A1C0(c) V16_0072A1C0(d) V16_0072A1C0(e) V4_0072A1C0(f0) V4_0072A1C0(f1) V4_0072A1C0(f2)
    virtual void vfn_0x170_0072A1C0(); virtual void vfn_0x174_0072A1C0(); virtual void vfn_0x178_0072A1C0();
    virtual bool PositionToCell(float x, float z, int& cellX, int& cellZ) const;      // +0x17c
    virtual void vfn_0x180_0072A1C0(); virtual void vfn_0x184_0072A1C0();
    virtual bool LocationIsInBounds(float x, float z) const;                          // +0x188
};
class cSC4LotManager_0072A1C0 {
public:
    virtual void vfn_0x00_0072A1C0(); virtual void vfn_0x04_0072A1C0(); virtual void vfn_0x08_0072A1C0();
    virtual void vfn_0x0c_0072A1C0(); virtual void vfn_0x10_0072A1C0();
    virtual cISC4Lot_0072A1C0* GetLot(int cellX, int cellZ, bool flag);                        // +0x18 (cl lays out overloads in reverse)
    virtual cISC4Lot_0072A1C0* GetLot(const cS3DVector3& position);                            // +0x14
    char pad_0x04[0x1c];
    cSC4City_0072A1C0* city;                                                                   // +0x20
};
#pragma code_seg(".text$0072A1C0")
cISC4Lot_0072A1C0* cSC4LotManager_0072A1C0::GetLot(const cS3DVector3& position)
{
    float z = position.z;
    float x = position.x;
    if (city->LocationIsInBounds(x, z)) {
        int cellX, cellZ;
        city->PositionToCell(position.x, position.z, cellX, cellZ);
        return GetLot(cellX, cellZ, false);
    }
    return 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
