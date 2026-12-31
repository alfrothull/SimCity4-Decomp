// Ages the occupants of a list: raises their age property by curve values and marks their lots above two thresholds.
#include <list>
#include "cS3DVector3.h"
#include "cISC4City.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"

class cISCPropertyHolder;
typedef std::list<cISC4Occupant *> tOccupantList_006E3D00;
bool __cdecl GetIntProp_006E3D00_006E3D00(cISCPropertyHolder *h, int id, int *out);
char __cdecl GetFloatProp_006E3D00_006E3D00(cISCPropertyHolder *h, unsigned int id, float *out);
char __cdecl SetFloatProp_006E3D00_006E3D00(cISCPropertyHolder *h, unsigned int id, float v);
class cResponseCurve_006E3D00 { public: float F(float x); char pad[0x10]; };
class cClock_006E3D00 {
public:
    virtual void v0_006E3D00(); virtual void v1_006E3D00(); virtual void v2_006E3D00(); virtual void v3(); virtual void v4();
    virtual void v5_006E3D00(); virtual void v6_006E3D00(); virtual void v7_006E3D00(); virtual void v8_006E3D00(); virtual void v9_006E3D00();
    virtual float *GetAge();
};
extern cISC4City *g_city_006E3D00_006E3D00;
extern cISC4LotManager *g_lots_006E3D00_006E3D00;
// one-float class: keeps a slot of its own beside the temporary of the unsigned conversion
struct SC4Percentage_006E3D00
{
	float value;
	SC4Percentage_006E3D00(float v) : value(v) {}
	operator float() const { return value; }
};
extern SC4Percentage_006E3D00 g_defRatio_006E3D00_006E3D00;
#pragma pack(push, 4)
class cSC4OccupantAger_006E3D00 {
public:
    virtual void v00_006E3D00(); virtual void v01_006E3D00(); virtual void v02_006E3D00(); virtual void v03_006E3D00(); virtual void v04_006E3D00();
    virtual void v05_006E3D00(); virtual void v06_006E3D00(); virtual void v07_006E3D00(); virtual void v08_006E3D00(); virtual void v09_006E3D00();
    virtual void v10_006E3D00(); virtual void v11_006E3D00(); virtual void v12_006E3D00(); virtual void v13_006E3D00(); virtual void v14_006E3D00();
    virtual void v15_006E3D00(); virtual void v16_006E3D00(); virtual void v17_006E3D00(); virtual void v18_006E3D00(); virtual void v19_006E3D00();
    virtual void v20_006E3D00(); virtual void v21_006E3D00(); virtual void v22_006E3D00(); virtual void v23_006E3D00(); virtual void v24_006E3D00();
    virtual void v25_006E3D00(); virtual void v26_006E3D00(); virtual void v27_006E3D00(); virtual void v28_006E3D00(); virtual void v29_006E3D00();
    virtual void v30_006E3D00(); virtual void v31_006E3D00(); virtual void v32_006E3D00(); virtual void v33_006E3D00(); virtual void v34_006E3D00();
    virtual void v35_006E3D00(); virtual void v36_006E3D00(); virtual void v37_006E3D00(); virtual void v38_006E3D00(); virtual void v39_006E3D00();
    virtual void v40_006E3D00(); virtual void v41_006E3D00(); virtual void v42_006E3D00(); virtual void v43_006E3D00(); virtual void v44_006E3D00();
    virtual void v45_006E3D00(); virtual void v46_006E3D00(); virtual void v47_006E3D00(); virtual void v48_006E3D00(); virtual void v49_006E3D00();
    virtual void v50_006E3D00(); virtual void v51_006E3D00(); virtual void v52_006E3D00();
    virtual void CountCells_006E3D00(unsigned int type, cISC4Occupant *occ, unsigned int *out);
    void AgeOccupantList(tOccupantList_006E3D00 *list, int prop, unsigned int type);
    char pad04[0xd8 - 4];
    cClock_006E3D00 *clock;     // +0xd8
    cResponseCurve_006E3D00 curveAge;   // +0xdc
    cResponseCurve_006E3D00 curveRatio; // +0xec
    unsigned int total;        // +0xfc
    char pad100[0x158 - 0x100];
    double sum;                // +0x158
};
#pragma pack(pop)
#pragma code_seg(".text$006E3D00")
void cSC4OccupantAger_006E3D00::AgeOccupantList(tOccupantList_006E3D00 *list, int prop, unsigned int type)
{
    tOccupantList_006E3D00::iterator end = list->end();
    for (tOccupantList_006E3D00::iterator it = list->begin(); it != end; ++it)
    {
        cISC4Occupant *occ = *it;
        cISCPropertyHolder *h = occ->AsPropertyHolder();
        unsigned int cells = 0;
        int count = 0;
        SC4Percentage_006E3D00 ratio = g_defRatio_006E3D00_006E3D00;
        float value = 0.0f;
        float rate = 0.0f;
        float loThresh = 99.0f;
        float hiThresh = 99.0f;
        float *age = clock->GetAge();
        if (prop != 0)
        {
            GetIntProp_006E3D00_006E3D00(h, prop, &count);
            CountCells_006E3D00(type, occ, &cells);
            if (cells > 0 && count > 0)
                ratio = (float)count / (float)cells;
        }
        else if (total > 0)
        {
            ratio = (float)sum / (float)total;
        }
        GetFloatProp_006E3D00_006E3D00(h, 0xc910b4cf, &value);
        GetFloatProp_006E3D00_006E3D00(h, 0xea1cf220, &rate);
        GetFloatProp_006E3D00_006E3D00(h, 0xea1cf221, &loThresh);
        GetFloatProp_006E3D00_006E3D00(h, 0xea1cf222, &hiThresh);
        float a = *age;
        ratio = curveRatio.F(ratio);
        value += curveAge.F(a) * rate * ratio;
        SetFloatProp_006E3D00_006E3D00(h, 0xc910b4cf, value);
        if (value >= hiThresh || value >= loThresh)
        {
            cS3DVector3 position;
            occ->GetPosition(reinterpret_cast<cS3DVector3 *>(&position));
            int cx, cz;
            g_city_006E3D00_006E3D00->PositionToCell(position.x, position.z, cx, cz);
            cISC4Lot *lot = g_lots_006E3D00_006E3D00->GetLot(cx, cz, 0);
            if (lot)
            {
                if (value >= hiThresh)
                    lot->SetCondition(4);
                else if (value >= loThresh)
                    lot->SetCondition(2);
            }
        }
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
