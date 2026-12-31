#include <vector>
#include <hash_map>
#pragma intrinsic(sqrt)
#include "cS3DVector3.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"

struct cSC4Path_0053FD70
{
    std::vector<cS3DVector3> points;   // push_back 0x0050DA30
    float length;                      // +0x0c
};
typedef std::hash_map<unsigned long, cSC4Path_0053FD70> PathMap_0053FD70;
struct CellRect_0053FD70 { int x0, z0, x1, z1; };
struct cISC4PathInfo_0053FD70 {
    virtual void vfn_0x00_0053FD70(); virtual void vfn_0x04_0053FD70(); virtual void vfn_0x08_0053FD70();
    virtual std::vector<cS3DVector3> *GetPath(unsigned long key, float *length);
};
struct cSC4PathInfo_0053FD70 {
    char pad_0x00[0x1c];
    PathMap_0053FD70 paths;
    void MakeTunnelPaths(cISC4NetworkOccupant *from, cISC4NetworkOccupant *to);
};
#pragma code_seg(".text$0053FD70")
void cSC4PathInfo_0053FD70::MakeTunnelPaths(cISC4NetworkOccupant *from, cISC4NetworkOccupant *to)
{
    CellRect_0053FD70 fromRect, toRect;
    from->AsOccupant()->GetBoundingCityCells(reinterpret_cast<SC4Rect<int32_t> &>(fromRect));
    to->AsOccupant()->GetBoundingCityCells(reinterpret_cast<SC4Rect<int32_t> &>(toRect));
    unsigned char direction = 0;
    if (fromRect.x0 < toRect.x0) direction = 2;
    else if (fromRect.z0 < toRect.z0) direction = 3;
    else if (fromRect.x0 > toRect.x0) direction = 0;
    else if (fromRect.z0 > toRect.z0) direction = 1;
    cISC4PathInfo_0053FD70 *otherInfo = reinterpret_cast<cISC4PathInfo_0053FD70 *>(to->GetPathInfo());
    if (otherInfo)
    {
        PathMap_0053FD70::iterator it;
        for (it = paths.begin(); it != paths.end(); ++it)
        {
            unsigned long key = (*it).first;
            if ((unsigned char)key == direction)
            {
                std::vector<cS3DVector3> &points = (*it).second.points;
                std::vector<cS3DVector3> *other = otherInfo->GetPath(key, 0);
                if (other && !other->empty())
                {
                    cS3DVector3 first = other->front();
                    cS3DVector3 last = points.back();
                    cS3DVector3 d = last - first;
                    if ((float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z) > 1.0f)
                        points.push_back(first);
                }
            }
        }
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
