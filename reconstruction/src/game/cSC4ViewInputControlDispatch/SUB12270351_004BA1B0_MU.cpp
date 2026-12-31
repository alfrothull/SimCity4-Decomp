//@@block 004BA1B0
#include "cS3DVector3.h"
#include "cISC4City.h"
#include "cISC4DispatchManager.h"
#include "cISC4Occupant.h"
#include "cISC4PylonOccupant.h"

struct CellRect_004BA1B0 { int x0, z0, x1, z1; };

extern cISC4DispatchManager *gDispatchManager_004BA1B0;     // 0x00B43D04
extern cISC4City *gCity_004BA1B0;                           // 0x00B43CEC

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
    cISC4PylonOccupant *vehicle = gDispatchManager_004BA1B0->GetActivePylon();
    if (!vehicle)
        return false;
    cS3DVector3 position;
    vehicle->AsOccupant()->GetPosition(&position);
    cISC4Occupant *station = vehicle->GetSourceOccupant();
    if (station)
    {
        CellRect_004BA1B0 cells;
        station->GetBoundingCityCells(reinterpret_cast<SC4Rect<int32_t> &>(cells));
        float minX, minZ, maxX, maxZ;
        gCity_004BA1B0->CellCornerToPosition(cells.x0, cells.z0, minX, minZ);
        gCity_004BA1B0->CellCornerToPosition(cells.x1 + 1, cells.z1 + 1, maxX, maxZ);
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
