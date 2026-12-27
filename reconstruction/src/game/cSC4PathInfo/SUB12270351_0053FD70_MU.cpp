#include <vector>
#include <hash_map>
extern "C" double sqrt(double);
#pragma intrinsic(sqrt)
struct cS3DVector3_0053FD70 {
    float x, y, z;
    cS3DVector3_0053FD70() {}
    cS3DVector3_0053FD70(float a, float b, float c) : x(a), y(b), z(c) {}
    cS3DVector3_0053FD70(const cS3DVector3_0053FD70 &o) : x(o.x), y(o.y), z(o.z) {}
};
inline cS3DVector3_0053FD70 operator-(const cS3DVector3_0053FD70 &a, const cS3DVector3_0053FD70 &b) { return cS3DVector3_0053FD70(a.x - b.x, a.y - b.y, a.z - b.z); }
struct cSC4Path_0053FD70
{
    std::vector<cS3DVector3_0053FD70> points;   // push_back 0x0050DA30
    float length;                      // +0x0c
};
typedef std::hash_map<unsigned long, cSC4Path_0053FD70> PathMap_0053FD70;
struct CellRect_0053FD70 { int x0, z0, x1, z1; };
struct cISC4Occupant_0053FD70 {
    virtual void vfn_0x00_0053FD70(); virtual void vfn_0x04_0053FD70(); virtual void vfn_0x08_0053FD70(); virtual void vfn_0x0c_0053FD70();
    virtual void vfn_0x10_0053FD70(); virtual void vfn_0x14_0053FD70(); virtual void vfn_0x18_0053FD70(); virtual void vfn_0x1c_0053FD70();
    virtual void vfn_0x20_0053FD70(); virtual void vfn_0x24_0053FD70(); virtual void vfn_0x28_0053FD70();
    virtual void GetBoundingCityCells(CellRect_0053FD70 *rect);
};
struct cISC4PathInfo_0053FD70 {
    virtual void vfn_0x00_0053FD70(); virtual void vfn_0x04_0053FD70(); virtual void vfn_0x08_0053FD70();
    virtual std::vector<cS3DVector3_0053FD70> *GetPath(unsigned long key, float *length);
};
struct cISC4NetworkOccupant_0053FD70 {
    virtual void vfn_0x00_0053FD70(); virtual void vfn_0x04_0053FD70(); virtual void vfn_0x08_0053FD70(); virtual void vfn_0x0c_0053FD70();
    virtual void vfn_0x10_0053FD70(); virtual void vfn_0x14_0053FD70(); virtual void vfn_0x18_0053FD70(); virtual void vfn_0x1c_0053FD70();
    virtual void vfn_0x20_0053FD70(); virtual void vfn_0x24_0053FD70(); virtual void vfn_0x28_0053FD70(); virtual void vfn_0x2c_0053FD70();
    virtual void vfn_0x30_0053FD70(); virtual void vfn_0x34_0053FD70(); virtual void vfn_0x38_0053FD70(); virtual void vfn_0x3c_0053FD70();
    virtual void vfn_0x40_0053FD70(); virtual void vfn_0x44_0053FD70(); virtual void vfn_0x48_0053FD70(); virtual void vfn_0x4c_0053FD70();
    virtual void vfn_0x50_0053FD70(); virtual void vfn_0x54_0053FD70(); virtual void vfn_0x58_0053FD70(); virtual void vfn_0x5c_0053FD70();
    virtual void vfn_0x60_0053FD70(); virtual void vfn_0x64_0053FD70(); virtual void vfn_0x68_0053FD70(); virtual void vfn_0x6c_0053FD70();
    virtual void vfn_0x70_0053FD70(); virtual void vfn_0x74_0053FD70(); virtual void vfn_0x78_0053FD70(); virtual void vfn_0x7c_0053FD70();
    virtual void vfn_0x80_0053FD70(); virtual void vfn_0x84_0053FD70(); virtual void vfn_0x88_0053FD70(); virtual void vfn_0x8c_0053FD70();
    virtual void vfn_0x90_0053FD70(); virtual void vfn_0x94_0053FD70(); virtual void vfn_0x98_0053FD70(); virtual void vfn_0x9c_0053FD70();
    virtual void vfn_0xa0_0053FD70(); virtual void vfn_0xa4_0053FD70(); virtual void vfn_0xa8_0053FD70(); virtual void vfn_0xac_0053FD70();
    virtual void vfn_0xb0_0053FD70(); virtual void vfn_0xb4_0053FD70(); virtual void vfn_0xb8_0053FD70(); virtual void vfn_0xbc_0053FD70();
    virtual cISC4Occupant_0053FD70 *AsOccupant();        // +0xc0
    virtual cISC4PathInfo_0053FD70 *GetPathInfo();       // +0xc4
};
struct cSC4PathInfo_0053FD70 {
    char pad_0x00[0x1c];
    PathMap_0053FD70 paths;
    void MakeTunnelPaths(cISC4NetworkOccupant_0053FD70 *from, cISC4NetworkOccupant_0053FD70 *to);
};
#pragma code_seg(".text$0053FD70")
void cSC4PathInfo_0053FD70::MakeTunnelPaths(cISC4NetworkOccupant_0053FD70 *from, cISC4NetworkOccupant_0053FD70 *to)
{
    CellRect_0053FD70 fromRect, toRect;
    from->AsOccupant()->GetBoundingCityCells(&fromRect);
    to->AsOccupant()->GetBoundingCityCells(&toRect);
    unsigned char direction = 0;
    if (fromRect.x0 < toRect.x0) direction = 2;
    else if (fromRect.z0 < toRect.z0) direction = 3;
    else if (fromRect.x0 > toRect.x0) direction = 0;
    else if (fromRect.z0 > toRect.z0) direction = 1;
    cISC4PathInfo_0053FD70 *otherInfo = to->GetPathInfo();
    if (otherInfo)
    {
        PathMap_0053FD70::iterator it;
        for (it = paths.begin(); it != paths.end(); ++it)
        {
            unsigned long key = (*it).first;
            if ((unsigned char)key == direction)
            {
                std::vector<cS3DVector3_0053FD70> &points = (*it).second.points;
                std::vector<cS3DVector3_0053FD70> *other = otherInfo->GetPath(key, 0);
                if (other && !other->empty())
                {
                    cS3DVector3_0053FD70 first = other->front();
                    cS3DVector3_0053FD70 last = points.back();
                    cS3DVector3_0053FD70 d = last - first;
                    if ((float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z) > 1.0f)
                        points.push_back(first);
                }
            }
        }
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
