// based on the earlier real-type version by ploppable-llama (dec/sub12180121_004E6340_nm.cpp)
#include <vector>
#include <list>
#include <math.h>
#include "cS3DVector3.h"
#include "cRZAutoRefCount.h"
#include "cISC4ResidentialSimulator.h"

extern const float DAT_00b09818_004E6340;   // 1.0f

inline cS3DVector3 & operator/=(cS3DVector3 &v, float k) { float inv = DAT_00b09818_004E6340 / k; v.x *= inv; v.y *= inv; v.z *= inv; return v; }
inline void Normalize(cS3DVector3 &v) { float inv = DAT_00b09818_004E6340 / v.Length(); v.x *= inv; v.y *= inv; v.z *= inv; }
inline cS3DVector3 operator*(float k, const cS3DVector3 &a) { return cS3DVector3(k * a.x, k * a.y, k * a.z); }

typedef std::list<cS3DVector3> PositionList_004E6340;

class cISC4City_004E6340 {
public:
    virtual void vfn_0x00_004E6340();
    virtual unsigned AddRef();
    virtual unsigned Release();
    unsigned CellCount();   // 0x4E82A0
};
class cSC4CityLayer_004E6340 {   // returned by 0x4ECD60
public:
    char pad_0x0[0x54];
    cRZAutoRefCount<cISC4City_004E6340> city;
};
cSC4CityLayer_004E6340 *GetCityLayer_004E6340();               // 0x4ECD60

struct cSC4Counts_004E6340 { int a, b, c, n; };
extern cISC4ResidentialSimulator *gResidentialSimulator_004E6340;   // 0xB43DA4
extern cSC4Counts_004E6340 *g_pCounts_004E6340;          // 0xB43DD8
extern float g_fAmbienceBias_004E6340;                    // 0xB2194C

class cSC4OccupantLayer_004E6340 {
public:
    void Intersect(cSC4OccupantLayer_004E6340 *a, cSC4OccupantLayer_004E6340 *b, bool sub);                    // 0x4F0EA0
    void GetPositions(void *filter, PositionList_004E6340 *out, int *maxCount, int *count, int flags);                   // 0x4F0B40
};

struct ObList_004E6340 { void **items; char pad_0x4[8]; int count; };

class cSC4AudioAmbienceLayer_004E6340 {
public:
    virtual void v00_004E6340(); virtual void v04_004E6340(); virtual void v08_004E6340(); virtual void v0c_004E6340();
    virtual void v10_004E6340(); virtual void v14_004E6340(); virtual void v18_004E6340(); virtual void v1c_004E6340();
    virtual void v20_004E6340(); virtual void v24_004E6340(); virtual void v28_004E6340(); virtual void v2c_004E6340();
    virtual void v30_004E6340(); virtual void v34_004E6340(); virtual void v38_004E6340(); virtual void v3c_004E6340();
    virtual void v40_004E6340(); virtual void v44_004E6340(); virtual void v48_004E6340();
    virtual bool CanHandle_004E6340();   // 0x4c

    void SelectPositions_004E6340(PositionList_004E6340 *list, int count, cS3DVector3 *out, int *outCount);   // 0x4E6070
    void UpdateScores_004E6340(unsigned dt);   // 0x4E5920
    void UpdateLoops_004E6340(unsigned dt);    // 0x4E5D50
    void Update(unsigned dt, cS3DVector3 &listener, cS3DVector3 &camera);

    char pad_0x4[8];
    bool mEnabled;                              // 0x0c
    char pad_0xd[3];
    char mFilter[0x18];                         // 0x10
    cSC4OccupantLayer_004E6340 *mLayerA;        // 0x28
    cSC4OccupantLayer_004E6340 *mLayerB;        // 0x2c
    cSC4OccupantLayer_004E6340 *mWork;          // 0x30
    unsigned mPositionMode;                     // 0x34
    int mScoreMode;                             // 0x38
    cS3DVector3 mPositions[9];                  // 0x3c
    int mPositionCount;                         // 0xa8
    float mScore;                               // 0xac
    cS3DVector3 mListener;                      // 0xb0
    cS3DVector3 mCamera;                        // 0xbc
    cS3DVector3 mAveragePosition;               // 0xc8
    char pad_0xd4[0x144 - 0xd4];
    std::vector<bool> mA;                       // 0x144
    std::vector<bool> mB;                       // 0x158
    std::vector<bool> mC;                       // 0x16c
    char pad_0x180[0x200 - 0x180];
    float mFalloff;                             // 0x200
    char pad_0x204[0x214 - 0x204];
    ObList_004E6340 mLA;                        // 0x214
    char pad_0x224[0x230 - 0x224];
    ObList_004E6340 mLB;                        // 0x230
    char pad_0x240[0x24c - 0x240];
    ObList_004E6340 mLC;                        // 0x24c
};

#pragma code_seg(".text$004E6340")
void cSC4AudioAmbienceLayer_004E6340::Update(unsigned dt, cS3DVector3 &listener, cS3DVector3 &camera)
{
    mListener = listener;
    mCamera = camera;
    int i;
    for (i = 0; i < mLA.count; i++)
    {
        if (!mA[i])
            mEnabled = false;
    }
    for (i = 0; i < mLB.count; i++)
    {
        if (!mB[i])
            mEnabled = false;
    }
    for (i = 0; i < mLC.count; i++)
    {
        if (mC[i])
            mEnabled = true;
    }
    mEnabled = CanHandle_004E6340();
    if (mEnabled)
    {
        PositionList_004E6340 positions;
        int count = 0;
        switch (mPositionMode)
        {
        case 1:
            mPositionCount = 9;
            mLayerA->GetPositions(mFilter, &positions, &mPositionCount, &count, 0);
            break;
        case 2:
        case 3:
            mWork->Intersect(mLayerA, mLayerB, mPositionMode == 2);
            mPositionCount = 9;
            mWork->GetPositions(mFilter, &positions, &mPositionCount, &count, 0);
            break;
        }
        switch (mScoreMode)
        {
        case 1:
            mScore = (float)count;
            break;
        case 2:
            mScore = (float)(gResidentialSimulator_004E6340 == 0 ? 0 : gResidentialSimulator_004E6340->GetPopulation());
            break;
        case 3:
            mScore = 3.4028235e38f;
            break;
        case 4:
            mScore = (float)g_pCounts_004E6340->n;
            break;
        case 5:
            mScore = mPositionCount ? (float)count / mPositionCount : 0.0f;
            break;
        case 6:
            {
                cSC4CityLayer_004E6340 *layer = GetCityLayer_004E6340();
                cISC4City_004E6340 *city = (layer ? layer->city : cRZAutoRefCount<cISC4City_004E6340>()).p;
                mScore = (float)city->CellCount();
            }
            break;
        }
        if (mPositionCount)
        {
            SelectPositions_004E6340(&positions, mPositionCount, mPositions, &mPositionCount);
            cS3DVector3 sum(g_fAmbienceBias_004E6340, g_fAmbienceBias_004E6340, g_fAmbienceBias_004E6340);
            float totalWeight = 0.0f;
            float nearest = 3.4028235e38f;
            cS3DVector3 dir = mListener - mCamera;
            Normalize(dir);
            for (int k = 0; k < mPositionCount; ++k)
            {
                const cS3DVector3 &p = mPositions[k];
                cS3DVector3 d = p - mCamera;
                float len = d.Length();
                if (len < nearest)
                    nearest = len;
                Normalize(d);
                float dot = fabsf(d.Dot(dir));
                float weight = dot * (1.0f / (mFalloff - dot));
                totalWeight += weight;
                sum += weight * p;
            }
            sum /= totalWeight;
            mAveragePosition = sum;
        }
    }
    UpdateScores_004E6340(dt);
    UpdateLoops_004E6340(dt);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
