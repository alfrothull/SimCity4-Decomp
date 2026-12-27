#include <algorithm>
#include <list>
#include <set>

struct cSTETerrainVertex_0073DFF0_0073DFF0 {
    float height;
    char pad_0x4[0x20];
};
class cSTETerrain_0073DFF0_0073DFF0 {
public:
    virtual void vfn_0x00_0073DFF0(); virtual void vfn_0x04_0073DFF0(); virtual void vfn_0x08_0073DFF0(); virtual void vfn_0x0c_0073DFF0();
    virtual void vfn_0x10_0073DFF0(); virtual void vfn_0x14_0073DFF0(); virtual void vfn_0x18_0073DFF0(); virtual void vfn_0x1c_0073DFF0();
    virtual void vfn_0x20_0073DFF0(); virtual void vfn_0x24_0073DFF0();
    virtual void GetVertex(long index, int *x, int *z);
    unsigned char GetNeighborFlags(int x, int z);
    float GetVertexHeight_0073DFF0(long index) const { return vertices[index].height; }

    char pad_0x4[0x6c - 4];
    cSTETerrainVertex_0073DFF0_0073DFF0 *vertices;
    char pad_0x70[0x84 - 0x70];
    int neighborOffsets[8];
};
// The game has a second copy of the set<long> helpers (tree erase at 0065E740, besides 00418B10); a comparator of its
// own gives the set its own names, as in the integrated 0065FDB0. It compares exactly like std::less<long>.
struct cVertexIndexLess_0073DFF0_0073DFF0 {
    bool operator()(long a, long b) const { return a < b; }
};
class cSTESurfaceWater_0073DFF0_0073DFF0 {
public:
    void Flood(long start, int unused, float level, std::list<long> &open, std::list<long> &shore, std::list<long> &spill);

    char pad_0x0[0x14];
    cSTETerrain_0073DFF0_0073DFF0 *terrain;
    cSTETerrain_0073DFF0_0073DFF0 *GetTerrain_0073DFF0() const { return terrain; }
};
#pragma code_seg(".text$0073DFF0")
void cSTESurfaceWater_0073DFF0_0073DFF0::Flood(long start, int, float level, std::list<long> &open, std::list<long> &shore, std::list<long> &spill)
{
    open.clear();
    spill.clear();
    std::set<long, cVertexIndexLess_0073DFF0_0073DFF0> visited;
    float lowest = level;
    if (GetTerrain_0073DFF0()->vertices[start].height <= level)
        open.push_back(start);
    for (std::list<long>::iterator it = open.begin(); it != open.end(); ++it) {
        long current = *it;
        float height = GetTerrain_0073DFF0()->vertices[current].height;
        if (height <= level) {
            int x, z;
            GetTerrain_0073DFF0()->GetVertex(current, &x, &z);
            unsigned char neighbors = GetTerrain_0073DFF0()->GetNeighborFlags(x, z);
            unsigned char mask = 1;
            for (int i = 0; i < 8; ++i, mask <<= 1) {
                if (neighbors & mask) {
                    long next = GetTerrain_0073DFF0()->neighborOffsets[i] + current;
                    float nextHeight = GetTerrain_0073DFF0()->vertices[next].height;
                    if (height < nextHeight) {
                        int nextX, nextZ;
                        GetTerrain_0073DFF0()->GetVertex(next, &nextX, &nextZ);
                        unsigned char nextNeighbors = GetTerrain_0073DFF0()->GetNeighborFlags(nextX, nextZ);
                        if ((nextNeighbors & static_cast<unsigned char>(1 << i)) &&
                            GetTerrain_0073DFF0()->vertices[GetTerrain_0073DFF0()->neighborOffsets[i] + next].height < nextHeight) {
                            if (std::find(spill.begin(), spill.end(), next) == spill.end())
                                spill.push_back(next);
                            if (height < lowest)
                                lowest = height;
                            continue;
                        }
                    }
                    if (visited.find(next) == visited.end()) {
                        open.push_back(next);
                        visited.insert(next);
                    }
                }
            }
        } else {
            shore.push_back(current);
        }
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
