#include <math.h>
#include <stddef.h>
#include <list>
#include <vector>
#include <algorithm>
#include "cS3DVector3.h"
#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cISC4PylonOccupant.h"
#include "cISTETerrain.h"
#include "gzcom.h"

#define V4_0046AA20(n) virtual void vfn_0x##n##0(); virtual void vfn_0x##n##4(); virtual void vfn_0x##n##8(); virtual void vfn_0x##n##c();

extern float kUnsetCoordinate_0046AA20;                     // 0x00B215F8
struct SC4CellRect_0046AA20 { int left, top, right, bottom; };

// what a dispatch station can send out
class cISC4DispatchStation_0046AA20
{
public:
    V4_0046AA20(0) virtual void vfn_0x10_0046AA20(); virtual void vfn_0x14_0046AA20(); virtual void vfn_0x18_0046AA20();
    virtual bool GetVehicleInfo(cISC4Occupant *source, uint32_t *availableMask, int *firstNumber, uint32_t *count);
};

class cSC4DispatchManager_0046AA20
{
public:
    void ReturnPylonToStation(cISC4DispatchStation_0046AA20 *station, cISC4PylonOccupant *pylon);
private:
    char pad_0x00[0x1c];
    cISC4City *mCity;                              // +0x1c
    char pad_0x20[0x10];
    std::vector<cISC4PylonOccupant *> mAvailablePylons;   // +0x30
};

#pragma code_seg(".text$0046AA20")
void cSC4DispatchManager_0046AA20::ReturnPylonToStation(cISC4DispatchStation_0046AA20 *station, cISC4PylonOccupant *pylon)
{
    if (pylon && station)
    {
        cISC4Occupant *source = pylon->GetSourceOccupant();
        if (source)
        {
            uint32_t availableMask = 0;
            int firstNumber = 0;
            uint32_t count = 0;
            cS3DVector3 start(kUnsetCoordinate_0046AA20, kUnsetCoordinate_0046AA20, kUnsetCoordinate_0046AA20);
            cS3DVector3 end(kUnsetCoordinate_0046AA20, kUnsetCoordinate_0046AA20, kUnsetCoordinate_0046AA20);
            if (station->GetVehicleInfo(source, &availableMask, &firstNumber, &count))
            {
                SC4CellRect_0046AA20 cells;
                source->GetBoundingCityCells(reinterpret_cast<SC4Rect<int32_t> &>(cells));
                mCity->CellCornerToPosition(cells.left, cells.top, start.x, start.z);
                mCity->CellCornerToPosition(cells.right + 1, cells.bottom + 1, end.x, end.z);
                start.y = mCity->GetTerrain()->GetAltitude(start.x, start.z);
                end.y = mCity->GetTerrain()->GetAltitude(end.x, end.z);

                cS3DVector3 delta = end - start;
                cS3DVector3 direction = delta;
                float length = delta.Length();
                float spacing = direction.Length() / (count + 1);
                if (direction.Length() > 0.0f)
                {
                    float scale = 1.0f / length;
                    direction.x *= scale;
                    direction.y *= scale;
                    direction.z *= scale;
                }
                delta = direction * spacing;
                uint8_t index = pylon->GetCallNumber() - firstNumber;
                end = delta * (float)(index + 1) + start;

                pylon->AsOccupant()->SetPosition(&end);
                pylon->SetDispatchState(0);
                pylon->SetUIState(1);
            }
            if (mAvailablePylons.end() == std::find(mAvailablePylons.begin(), mAvailablePylons.end(), pylon))
            {
                mAvailablePylons.push_back(pylon);
                pylon->AddRef();
            }
        }
        else
        {
            pylon->Shutdown();
            pylon->Release();
        }
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// improves: 0046AA20
// submitted: alfrothull; model claude-opus-5-6
