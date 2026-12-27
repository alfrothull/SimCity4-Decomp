//@@block 004BA1B0
#define V4_004BA1B0(n) virtual void vfn_0x##n##0(); virtual void vfn_0x##n##4(); virtual void vfn_0x##n##8(); virtual void vfn_0x##n##c();

struct cS3DVector3_004BA1B0 { float x, y, z; };
struct CellRect_004BA1B0 { int x0, z0, x1, z1; };

class cISC4Occupant_004BA1B0
{
public:
    V4_004BA1B0(0) V4_004BA1B0(1) virtual void GetPosition(cS3DVector3_004BA1B0 *position); virtual void vfn_0x24_004BA1B0(); virtual void vfn_0x28_004BA1B0();
    virtual void GetBoundingCityCells(CellRect_004BA1B0 *bounds);
};
class cISC4PylonOccupant_004BA1B0
{
public:
    virtual void vfn_0x00_004BA1B0(); virtual void vfn_0x04_004BA1B0(); virtual void vfn_0x08_004BA1B0();
    virtual cISC4Occupant_004BA1B0 *AsOccupant();
    V4_004BA1B0(1) V4_004BA1B0(2) V4_004BA1B0(3)
    virtual void vfn_0x40_004BA1B0(); virtual void vfn_0x44_004BA1B0();
    virtual cISC4Occupant_004BA1B0 *GetSourceOccupant();
};
class cISC4DispatchManager_004BA1B0
{
public:
    V4_004BA1B0(0) virtual void vfn_0x10_004BA1B0();
    virtual bool CanDispatch(int type, float x, float z);
    virtual int Dispatch(int type, float x, float z);
    virtual void vfn_0x1c_004BA1B0();
    virtual void RevokeDispatchByPylon(cISC4PylonOccupant_004BA1B0 *vehicle);
    virtual void vfn_0x24_004BA1B0(); virtual void vfn_0x28_004BA1B0(); virtual void vfn_0x2c_004BA1B0();
    V4_004BA1B0(3) virtual void vfn_0x40_004BA1B0(); virtual void vfn_0x44_004BA1B0();
    virtual cISC4PylonOccupant_004BA1B0 *GetActivePylon();
    virtual void SetActivePylon(cISC4PylonOccupant_004BA1B0 *vehicle);
};
class cISC4City_004BA1B0
{
public:
    V4_004BA1B0(0) V4_004BA1B0(1) V4_004BA1B0(2) V4_004BA1B0(3) V4_004BA1B0(4) V4_004BA1B0(5) V4_004BA1B0(6) V4_004BA1B0(7) V4_004BA1B0(8) V4_004BA1B0(9) V4_004BA1B0(a) V4_004BA1B0(b) V4_004BA1B0(c) V4_004BA1B0(d) V4_004BA1B0(e) V4_004BA1B0(f)
    V4_004BA1B0(10) V4_004BA1B0(11) V4_004BA1B0(12) V4_004BA1B0(13) V4_004BA1B0(14) V4_004BA1B0(15) V4_004BA1B0(16) V4_004BA1B0(17)
    virtual void CellCornerToPosition(int cellX, int cellZ, float *x, float *z);
};
extern cISC4DispatchManager_004BA1B0 *gDispatchManager_004BA1B0;     // 0x00B43D04
extern cISC4City_004BA1B0 *gCity_004BA1B0;                           // 0x00B43CEC

class cSC4ViewInputControlDispatch_004BA1B0
{
public:
    bool DropVehicle();
private:
    char pad_0x00[0x2c];
    int mDispatchType;                             // +0x2c
};

// own result variable: the original clears bl a second time before the type test (004BA2D0)
// codegen-only: __forceinline, cl leaves the plain inline form out of line (0.177), plain form tested
__forceinline bool DispatchTo_004BA1B0(int type, float x, float z)
{
    bool result = false;
    if (type == 8)
        return result;
    if (gDispatchManager_004BA1B0 && gDispatchManager_004BA1B0->Dispatch(type, x, z))
        result = true;
    return result;
}
#pragma code_seg(".text$004BA1B0")
bool cSC4ViewInputControlDispatch_004BA1B0::DropVehicle()
{
    bool dispatched = false;
    cISC4PylonOccupant_004BA1B0 *vehicle = gDispatchManager_004BA1B0->GetActivePylon();
    if (!vehicle)
        return false;
    cS3DVector3_004BA1B0 position;
    vehicle->AsOccupant()->GetPosition(&position);
    cISC4Occupant_004BA1B0 *station = vehicle->GetSourceOccupant();
    if (station)
    {
        CellRect_004BA1B0 cells;
        station->GetBoundingCityCells(&cells);
        float minX, minZ, maxX, maxZ;
        gCity_004BA1B0->CellCornerToPosition(cells.x0, cells.z0, &minX, &minZ);
        gCity_004BA1B0->CellCornerToPosition(cells.x1 + 1, cells.z1 + 1, &maxX, &maxZ);
        if (position.x >= minX && position.x <= maxX && position.z >= minZ && position.z <= maxZ)
        {
            gDispatchManager_004BA1B0->RevokeDispatchByPylon(vehicle);
            goto release;
        }
    }
    if (gDispatchManager_004BA1B0)
    {
        int type = mDispatchType;   // same local as in the integrated sibling OnMouseMove (004BA320)
        if (gDispatchManager_004BA1B0->CanDispatch(type, position.x, position.z))
            dispatched = DispatchTo_004BA1B0(mDispatchType, position.x, position.z);
    }
release:
    gDispatchManager_004BA1B0->SetActivePylon(0);
    return dispatched;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
