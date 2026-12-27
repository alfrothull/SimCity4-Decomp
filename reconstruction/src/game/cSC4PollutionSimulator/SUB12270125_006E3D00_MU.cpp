// Ages the occupants of a list: raises their age property by curve values and marks their lots above two thresholds.
#include <list>
struct cS3DVector3_006E3D00
{
	float x, y, z;
};
class cISCPropertyHolder_006E3D00;
class cISC4Occupant_006E3D00 {
public:
    virtual void v0_006E3D00(); virtual void v1_006E3D00(); virtual void v2_006E3D00(); virtual void v3(); virtual void v4(); virtual void v5_006E3D00();
    virtual cISCPropertyHolder_006E3D00 *AsPropertyHolder();
    virtual void v7_006E3D00();
    virtual void GetPosition(cS3DVector3_006E3D00 &position);   // +0x20
};
typedef std::list<cISC4Occupant_006E3D00 *> tOccupantList_006E3D00;
bool __cdecl GetIntProp_006E3D00_006E3D00(cISCPropertyHolder_006E3D00 *h, int id, int *out);
char __cdecl GetFloatProp_006E3D00_006E3D00(cISCPropertyHolder_006E3D00 *h, unsigned int id, float *out);
char __cdecl SetFloatProp_006E3D00_006E3D00(cISCPropertyHolder_006E3D00 *h, unsigned int id, float v);
class cResponseCurve_006E3D00 { public: float F(float x); char pad[0x10]; };
class cClock_006E3D00 {
public:
    virtual void v0_006E3D00(); virtual void v1_006E3D00(); virtual void v2_006E3D00(); virtual void v3(); virtual void v4();
    virtual void v5_006E3D00(); virtual void v6_006E3D00(); virtual void v7_006E3D00(); virtual void v8_006E3D00(); virtual void v9_006E3D00();
    virtual float *GetAge();
};
class cISC4Lot_006E3D00 {
public:
    virtual void v00_006E3D00(); virtual void v01_006E3D00(); virtual void v02_006E3D00(); virtual void v03_006E3D00(); virtual void v04_006E3D00();
    virtual void v05_006E3D00(); virtual void v06_006E3D00(); virtual void v07_006E3D00(); virtual void v08_006E3D00(); virtual void v09_006E3D00();
    virtual void v10_006E3D00(); virtual void v11_006E3D00(); virtual void v12_006E3D00(); virtual void v13_006E3D00(); virtual void v14_006E3D00();
    virtual void v15_006E3D00(); virtual void v16_006E3D00(); virtual void v17_006E3D00(); virtual void v18_006E3D00(); virtual void v19_006E3D00();
    virtual void v20_006E3D00(); virtual void v21_006E3D00(); virtual void v22_006E3D00(); virtual void v23_006E3D00(); virtual void v24_006E3D00();
    virtual void v25_006E3D00(); virtual void v26_006E3D00(); virtual void v27_006E3D00(); virtual void v28_006E3D00(); virtual void v29_006E3D00();
    virtual void v30_006E3D00(); virtual void v31_006E3D00(); virtual void v32_006E3D00(); virtual void v33_006E3D00(); virtual void v34_006E3D00();
    virtual void v35_006E3D00();
    virtual void SetCondition(int s);
};
class cISC4LotManager_006E3D00 {
public:
    virtual void v0_006E3D00(); virtual void v1_006E3D00(); virtual void v2_006E3D00(); virtual void v3(); virtual void v4(); virtual void v5_006E3D00();
    virtual cISC4Lot_006E3D00 *GetLot(int x, int z, int n);
};
class cISC4City_006E3D00 {
public:
    virtual void w0_006E3D00(); virtual void w1_006E3D00(); virtual void w2_006E3D00(); virtual void w3_006E3D00(); virtual void w4_006E3D00(); virtual void w5_006E3D00(); virtual void w6_006E3D00(); virtual void w7_006E3D00(); virtual void w8_006E3D00(); virtual void w9_006E3D00(); virtual void w10_006E3D00(); virtual void w11_006E3D00(); virtual void w12_006E3D00(); virtual void w13_006E3D00(); virtual void w14_006E3D00(); virtual void w15_006E3D00(); virtual void w16_006E3D00(); virtual void w17_006E3D00(); virtual void w18_006E3D00(); virtual void w19_006E3D00(); virtual void w20_006E3D00(); virtual void w21_006E3D00(); virtual void w22_006E3D00(); virtual void w23_006E3D00(); virtual void w24_006E3D00(); virtual void w25_006E3D00(); virtual void w26_006E3D00(); virtual void w27_006E3D00(); virtual void w28_006E3D00(); virtual void w29_006E3D00(); virtual void w30_006E3D00(); virtual void w31_006E3D00(); virtual void w32_006E3D00(); virtual void w33_006E3D00(); virtual void w34_006E3D00(); virtual void w35_006E3D00(); virtual void w36_006E3D00(); virtual void w37_006E3D00(); virtual void w38_006E3D00(); virtual void w39_006E3D00(); virtual void w40_006E3D00(); virtual void w41_006E3D00(); virtual void w42_006E3D00(); virtual void w43_006E3D00(); virtual void w44_006E3D00(); virtual void w45_006E3D00(); virtual void w46_006E3D00(); virtual void w47_006E3D00(); virtual void w48_006E3D00(); virtual void w49_006E3D00(); virtual void w50_006E3D00(); virtual void w51_006E3D00(); virtual void w52_006E3D00(); virtual void w53_006E3D00(); virtual void w54_006E3D00(); virtual void w55_006E3D00(); virtual void w56_006E3D00(); virtual void w57_006E3D00(); virtual void w58_006E3D00(); virtual void w59_006E3D00(); virtual void w60_006E3D00(); virtual void w61_006E3D00(); virtual void w62_006E3D00(); virtual void w63_006E3D00(); virtual void w64_006E3D00(); virtual void w65_006E3D00(); virtual void w66_006E3D00(); virtual void w67_006E3D00(); virtual void w68_006E3D00(); virtual void w69_006E3D00(); virtual void w70_006E3D00(); virtual void w71_006E3D00(); virtual void w72_006E3D00(); virtual void w73_006E3D00(); virtual void w74_006E3D00(); virtual void w75_006E3D00(); virtual void w76_006E3D00(); virtual void w77_006E3D00(); virtual void w78_006E3D00(); virtual void w79_006E3D00(); virtual void w80_006E3D00(); virtual void w81_006E3D00(); virtual void w82_006E3D00(); virtual void w83_006E3D00(); virtual void w84_006E3D00(); virtual void w85_006E3D00(); virtual void w86_006E3D00(); virtual void w87_006E3D00(); virtual void w88_006E3D00(); virtual void w89_006E3D00(); virtual void w90_006E3D00(); virtual void w91_006E3D00(); virtual void w92_006E3D00(); virtual void w93_006E3D00(); virtual void w94_006E3D00(); 
    virtual void PositionToCell(float x, float z, int *cx, int *cz);
};
extern cISC4City_006E3D00 *g_city_006E3D00_006E3D00;
extern cISC4LotManager_006E3D00 *g_lots_006E3D00_006E3D00;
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
    virtual void CountCells_006E3D00(unsigned int type, cISC4Occupant_006E3D00 *occ, unsigned int *out);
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
        cISC4Occupant_006E3D00 *occ = *it;
        cISCPropertyHolder_006E3D00 *h = occ->AsPropertyHolder();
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
            cS3DVector3_006E3D00 position;
            occ->GetPosition(position);
            int cx, cz;
            g_city_006E3D00_006E3D00->PositionToCell(position.x, position.z, &cx, &cz);
            cISC4Lot_006E3D00 *lot = g_lots_006E3D00_006E3D00->GetLot(cx, cz, 0);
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
