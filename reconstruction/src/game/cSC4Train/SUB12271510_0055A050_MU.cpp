// cSC4Train_0055A050, slot 198 (+0x318): moves the cars along the path the train has
// already travelled. Every car takes two steps: first its front hitch is placed
// behind the car ahead of it, then its rear hitch behind its own front hitch.
#include <math.h>
#include <deque>
#include <vector>
#pragma intrinsic(sqrt, fabs)
#include "cS3DVector3.h"
#include "cISC4City.h"
#include "cISC4NetworkOccupant.h"

extern float kVectorDefault_0055A050;                // 00B22964

inline bool IsNear_0055A050(float a, float b) { return (float)fabs(a - b) < 0.0001f; }

inline bool operator==(const cS3DVector3 &v, const cS3DVector3 &other)
{
        return IsNear_0055A050(v.x, other.x) && IsNear_0055A050(v.y, other.y) && IsNear_0055A050(v.z, other.z);
    }

extern const cS3DVector3 kNoDirection_0055A050;      // 00B09A04
extern const float kUnitLength_0055A050;             // 00B0A090, 1.0f

typedef std::vector<cS3DVector3> tPathPoints_0055A050;

class cISC4PathInfo_0055A050
{
public:
	virtual void vfn_0x00_0055A050(); virtual void vfn_0x04_0055A050(); virtual void vfn_0x08_0055A050();
	virtual const tPathPoints_0055A050 *GetPath(unsigned long pathKey, float *length);   // +0x0C
};

class cSC4TrafficAutomaton_0055A050;

class cISC4TrafficNetwork
{
public:
	virtual void vfn_0x00_0055A050(); virtual void vfn_0x04_0055A050(); virtual void vfn_0x08_0055A050(); virtual void vfn_0x0C_0055A050();
	virtual void vfn_0x10_0055A050(); virtual void vfn_0x14_0055A050(); virtual void vfn_0x18_0055A050(); virtual void vfn_0x1C_0055A050();
	virtual void vfn_0x20_0055A050(); virtual void vfn_0x24_0055A050(); virtual void vfn_0x28_0055A050(); virtual void vfn_0x2C_0055A050();
	virtual void vfn_0x30_0055A050(); virtual void vfn_0x34_0055A050(); virtual void vfn_0x38_0055A050(); virtual void vfn_0x3C_0055A050();
	virtual void vfn_0x40_0055A050(); virtual void vfn_0x44_0055A050(); virtual void vfn_0x48_0055A050(); virtual void vfn_0x4C_0055A050();
	virtual void vfn_0x50_0055A050(); virtual void vfn_0x54_0055A050(); virtual void vfn_0x58_0055A050(); virtual void vfn_0x5C_0055A050();
	virtual void vfn_0x60_0055A050(); virtual void vfn_0x64_0055A050(); virtual void vfn_0x68_0055A050(); virtual void vfn_0x6C_0055A050();
	virtual void vfn_0x70_0055A050(); virtual void vfn_0x74_0055A050(); virtual void vfn_0x78_0055A050(); virtual void vfn_0x7C_0055A050();
	virtual void vfn_0x80_0055A050(); virtual void vfn_0x84_0055A050(); virtual void vfn_0x88_0055A050(); virtual void vfn_0x8C_0055A050();
	virtual void vfn_0x90_0055A050(); virtual void vfn_0x94_0055A050(); virtual void vfn_0x98_0055A050();
	virtual void UnmarkTrainInCell(cSC4TrafficAutomaton_0055A050 *train, int x, int z);   // +0x9C
};

extern cISC4City *gCity_0055A050;                    // 00B43CEC

struct tTrailSegment_0055A050
{
    cISC4NetworkOccupant *occupant;
    unsigned long pathKey;
};

class cSC4TrafficAutomaton_0055A050
{
public:
	virtual void vfn_0x00_0055A050(); virtual void vfn_0x04_0055A050(); virtual void vfn_0x08_0055A050(); virtual void vfn_0x0C_0055A050();
	virtual void vfn_0x10_0055A050(); virtual void vfn_0x14_0055A050(); virtual void vfn_0x18_0055A050(); virtual void vfn_0x1C_0055A050();
	virtual void vfn_0x20_0055A050(); virtual void vfn_0x24_0055A050(); virtual void vfn_0x28_0055A050(); virtual void vfn_0x2C_0055A050();
	virtual void vfn_0x30_0055A050(); virtual void vfn_0x34_0055A050(); virtual void vfn_0x38_0055A050(); virtual void vfn_0x3C_0055A050();
	virtual void MoveTo(const cS3DVector3 &position, const cS3DVector3 &direction);   // +0x40
	virtual float GetRadius();   // +0x44
	virtual void vfn_0x48_0055A050(); virtual void vfn_0x4C_0055A050(); virtual void vfn_0x50_0055A050(); virtual void vfn_0x54_0055A050();
	virtual void vfn_0x58_0055A050(); virtual void vfn_0x5C_0055A050(); virtual void vfn_0x60_0055A050(); virtual void vfn_0x64_0055A050();
	virtual void vfn_0x68_0055A050(); virtual void vfn_0x6C_0055A050(); virtual void vfn_0x70_0055A050(); virtual void vfn_0x74_0055A050();
	virtual void vfn_0x78_0055A050();
	virtual bool CheckAutomataFlag_0055A050(unsigned long flag);   // +0x7C
	virtual float GetOpacity_0055A050();   // +0x80
	virtual void SetOpacity(float opacity, float step);   // +0x84
	virtual void vfn_0x88_0055A050(); virtual void vfn_0x8C_0055A050(); virtual void vfn_0x90_0055A050(); virtual void vfn_0x94_0055A050();
	virtual void vfn_0x98_0055A050(); virtual void vfn_0x9C_0055A050(); virtual void vfn_0xA0_0055A050(); virtual void vfn_0xA4_0055A050();
	virtual void vfn_0xA8_0055A050(); virtual void vfn_0xAC_0055A050(); virtual void vfn_0xB0_0055A050(); virtual void vfn_0xB4_0055A050();
	virtual void vfn_0xB8_0055A050(); virtual void vfn_0xBC_0055A050(); virtual void vfn_0xC0_0055A050();
	virtual void SetLeader(cSC4TrafficAutomaton_0055A050 *leader);   // +0xC4
	virtual void vfn_0xC8_0055A050(); virtual void vfn_0xCC_0055A050(); virtual void vfn_0xD0_0055A050(); virtual void vfn_0xD4_0055A050();
	virtual void vfn_0xD8_0055A050(); virtual void vfn_0xDC_0055A050(); virtual void vfn_0xE0_0055A050(); virtual void vfn_0xE4_0055A050();
	virtual void vfn_0xE8_0055A050(); virtual void vfn_0xEC_0055A050(); virtual void vfn_0xF0_0055A050(); virtual void vfn_0xF4_0055A050();
	virtual void vfn_0xF8_0055A050(); virtual void vfn_0xFC_0055A050(); virtual void vfn_0x100_0055A050(); virtual void vfn_0x104_0055A050();
	virtual void vfn_0x108_0055A050(); virtual void vfn_0x10C_0055A050(); virtual void vfn_0x110_0055A050(); virtual void vfn_0x114_0055A050();
	virtual void vfn_0x118_0055A050(); virtual void vfn_0x11C_0055A050(); virtual void vfn_0x120_0055A050(); virtual void vfn_0x124_0055A050();
	virtual void vfn_0x128_0055A050(); virtual void vfn_0x12C_0055A050(); virtual void vfn_0x130_0055A050(); virtual void vfn_0x134_0055A050();
	virtual void vfn_0x138_0055A050(); virtual void vfn_0x13C_0055A050(); virtual void vfn_0x140_0055A050(); virtual void vfn_0x144_0055A050();
	virtual void vfn_0x148_0055A050();
	virtual void UpdateOpacity(float elapsed);   // +0x14C
	virtual void vfn_0x150_0055A050(); virtual void vfn_0x154_0055A050(); virtual void vfn_0x158_0055A050(); virtual void vfn_0x15C_0055A050();
	virtual void vfn_0x160_0055A050(); virtual void vfn_0x164_0055A050(); virtual void vfn_0x168_0055A050(); virtual void vfn_0x16C_0055A050();
	virtual void vfn_0x170_0055A050(); virtual void vfn_0x174_0055A050(); virtual void vfn_0x178_0055A050(); virtual void vfn_0x17C_0055A050();
	virtual void vfn_0x180_0055A050(); virtual void vfn_0x184_0055A050(); virtual void vfn_0x188_0055A050(); virtual void vfn_0x18C_0055A050();
	virtual void vfn_0x190_0055A050(); virtual void vfn_0x194_0055A050(); virtual void vfn_0x198_0055A050(); virtual void vfn_0x19C_0055A050();
	virtual void vfn_0x1A0_0055A050(); virtual void vfn_0x1A4_0055A050(); virtual void vfn_0x1A8_0055A050(); virtual void vfn_0x1AC_0055A050();
	virtual void vfn_0x1B0_0055A050(); virtual void vfn_0x1B4_0055A050(); virtual void vfn_0x1B8_0055A050(); virtual void vfn_0x1BC_0055A050();
	virtual void vfn_0x1C0_0055A050(); virtual void vfn_0x1C4_0055A050(); virtual void vfn_0x1C8_0055A050(); virtual void vfn_0x1CC_0055A050();
	virtual void vfn_0x1D0_0055A050(); virtual void vfn_0x1D4_0055A050(); virtual void vfn_0x1D8_0055A050(); virtual void vfn_0x1DC_0055A050();
	virtual void vfn_0x1E0_0055A050(); virtual void vfn_0x1E4_0055A050(); virtual void vfn_0x1E8_0055A050(); virtual void vfn_0x1EC_0055A050();
	virtual void vfn_0x1F0_0055A050(); virtual void vfn_0x1F4_0055A050(); virtual void vfn_0x1F8_0055A050(); virtual void vfn_0x1FC_0055A050();
	virtual void vfn_0x200_0055A050(); virtual void vfn_0x204_0055A050(); virtual void vfn_0x208_0055A050(); virtual void vfn_0x20C_0055A050();
	virtual void SetPath(cISC4NetworkOccupant *occupant, unsigned long pathKey, const tPathPoints_0055A050 *path, bool);   // +0x210
	virtual void vfn_0x214_0055A050(); virtual void vfn_0x218_0055A050(); virtual void vfn_0x21C_0055A050(); virtual void vfn_0x220_0055A050();
	virtual cISC4NetworkOccupant *GetNetworkOccupant();   // +0x224
};

class cSC4TrainCar_0055A050 : public cSC4TrafficAutomaton_0055A050
{
public:
    bool FindHitFacingCenter_0055A050(const cS3DVector3 &start, const cS3DVector3 &end, const cS3DVector3 &center,
        float radius, cS3DVector3 &hit, float minCosine);                       // 0055CFD0

    char pad_0x04[0x58 - 0x04];
    cS3DVector3 direction;                      // +0x058
    char pad_0x64[0x1ec - 0x64];
    cISC4NetworkOccupant *currentOccupant;      // +0x1ec
    int field_0x1f0;
    unsigned long currentPathKey;                         // +0x1f4
    const tPathPoints_0055A050 *currentPath;             // +0x1f8
    char pad_0x1fc[0x264 - 0x1fc];
    cS3DVector3 frontHitch;                     // +0x264
    cS3DVector3 hitchDirection;                 // +0x270
    std::deque<tTrailSegment_0055A050> trail;            // +0x27c
    char pad_0x2a4[0x2bc - 0x2a4];
    cS3DVector3 rearHitch;                      // +0x2bc
};

class cSC4Train_0055A050 : public cSC4TrainCar_0055A050
{
public:
    void MoveCars(float elapsed);

    unsigned int carCount;                      // +0x2c8
    int field_0x2cc;
    std::vector<cSC4TrainCar_0055A050 *> cars;           // +0x2d0
};

#pragma code_seg(".text$0055A050")
void cSC4Train_0055A050::MoveCars(float elapsed)
{
    cISC4TrafficNetwork *trafficNetwork = gCity_0055A050->GetTrafficNetwork();
    const tPathPoints_0055A050 *path = currentPath;
    bool onPath = false;
    bool placeFront = true;
    unsigned int pointIndex;
    cS3DVector3 pathPoint(kVectorDefault_0055A050);
    cS3DVector3 previousPoint(kVectorDefault_0055A050);
    cS3DVector3 center(kVectorDefault_0055A050);
    cS3DVector3 hit(kVectorDefault_0055A050);
    std::deque<tTrailSegment_0055A050>::reverse_iterator segment = trail.rend();
    float opacity = GetOpacity_0055A050();
    cISC4NetworkOccupant *occupant = currentOccupant;
    unsigned long pathKey = currentPathKey;
    if (path)
    {
        previousPoint = path->back();
        pointIndex = path->size() - 2;
        onPath = true;
    }
    cSC4TrainCar_0055A050 *leader = this;
    cSC4TrainCar_0055A050 *lastCar;
    if (!cars.empty())
        lastCar = cars.back();
    else
        lastCar = 0;
    center = rearHitch;

    for (std::vector<cSC4TrainCar_0055A050 *>::iterator it = cars.begin(); it != cars.end();)
    {
        cSC4TrainCar_0055A050 *car = *it;
        bool found = false;
        if (opacity < 1.0f && CheckAutomataFlag_0055A050(1))
        {
            car->SetOpacity(opacity, 0.01f);
            car->UpdateOpacity(elapsed);
        }
        float radius;
        if (placeFront)
        {
            float halfLength = car->GetRadius() * 0.5f;
            radius = halfLength + leader->GetRadius() * 0.5f;
        }
        else
            radius = car->GetRadius();

        while (onPath)
        {
            if (path && pointIndex < path->size())
            {
                pathPoint = (*path)[pointIndex];
                found = FindHitFacingCenter_0055A050(pathPoint, previousPoint, center, radius, hit, 0.1f);
                if (found)
                    break;
            }
            if (pointIndex > 0)
                pointIndex--;
            else
            {
                onPath = false;
                if (segment == trail.rend())
                    segment = trail.rbegin();
                else
                    ++segment;
                if (segment != trail.rend())
                {
                    const tTrailSegment_0055A050 &trailSegment = *(segment.base() - 1);
                    cISC4NetworkOccupant *trailOccupant = trailSegment.occupant;
                    if (trailOccupant)
                    {
                        cISC4PathInfo_0055A050 *pathInfo = reinterpret_cast<cISC4PathInfo_0055A050 *>(trailOccupant->GetPathInfo());
                        if (pathInfo)
                        {
                            path = pathInfo->GetPath(trailSegment.pathKey, 0);
                            if (path)
                            {
                                pointIndex = path->size() - 2;
                                onPath = true;
                                occupant = trailOccupant;
                                pathKey = trailSegment.pathKey;
                            }
                        }
                    }
                }
            }
            if (onPath)
                previousPoint = pathPoint;
            else
            {
                // The binary keeps this test although both outcomes leave the loop.
                cS3DVector3 gap = center - pathPoint;
                if (center == pathPoint && !(gap.Length() > radius))
                    continue;
                break;
            }
        }

        if (placeFront)
            car->frontHitch = hit;
        else
        {
            if (found)
                car->rearHitch = hit;
            else
                car->rearHitch = car->frontHitch - car->direction * radius;

            if (car == lastCar && cars.size() == carCount)
            {
                cISC4NetworkOccupant *lastOccupant = lastCar->GetNetworkOccupant();
                if (occupant != lastOccupant && lastOccupant)
                {
                    int x, z;
                    lastOccupant->GetOccupiedCell(reinterpret_cast<uint32_t &>(x), reinterpret_cast<uint32_t &>(z));
                    trafficNetwork->UnmarkTrainInCell(this, x, z);
                }
            }
            car->SetPath(occupant, pathKey, path, true);

            cS3DVector3 newDirection = car->frontHitch - car->rearHitch;
            if (newDirection.Length() < 0.00001f)
            {
                newDirection = car->hitchDirection;
                if (newDirection == kNoDirection_0055A050 || newDirection.Length() < 0.00001f)
                    newDirection = direction;
            }
            cS3DVector3 position = car->frontHitch - newDirection * 0.5f;
            newDirection *= kUnitLength_0055A050 / newDirection.Length();
            car->MoveTo(position, newDirection);
            car->hitchDirection = newDirection;
            car->SetLeader(leader);
            leader = car;
            ++it;
        }
        placeFront = !placeFront;
        center = hit;
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
