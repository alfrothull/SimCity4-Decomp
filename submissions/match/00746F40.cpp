// flags: o2
// cSTETerrain::Weather: lets steep slopes slide down on the whole terrain, the pass of 0x00745DE0 for every vertex
#include <vector>

extern float DAT_00b0d5dc;      // maximum altitude (200.0)
extern float DAT_00b0d5e0;      // minimum altitude (5.0)
extern float DAT_00b4b40c;      // share of the excess height moved in one pass
extern float DAT_00b4bcf4;      // talus threshold, cross directions
extern float DAT_00b4bcf0;      // talus threshold, diagonal directions

struct cSTEVertex {
    float GetAltitude() const { return altitude; }
    void SetAltitude(float value) { altitude = value; }
    void Raise(float amount) { SetAltitude(GetAltitude() + amount); }
    void Lower(float amount) { SetAltitude(GetAltitude() - amount); }
    void LimitMinimum(float minimum)
    {
        if (GetAltitude() < minimum)
            SetAltitude(minimum);
    }
    void LimitMaximum(float maximum)
    {
        if (GetAltitude() > maximum)
            SetAltitude(maximum);
    }

    float altitude;             // 0x00
    char pad_0x4[0x22 - 4];
    unsigned short flags;       // 0x22 (8: touches a cliff, 0x800: flipped triangulation, 0x4000: altitude locked)
};

struct cSTEWaterVertex {
    float depth;                // 0x00
    char pad_0x4[0x24 - 4];
};

struct cSTEWater {
    cSTEWaterVertex &GetVertex(int index) { return vertices[index]; }

    char pad_0x0[0x18];
    std::vector<cSTEWaterVertex> vertices;  // 0x18
};

inline bool HasNeighbor(unsigned char neighbors, int side) { return (neighbors & (1 << side)) != 0; }

class cSTETerrain {
public:
    void Weather(int passCount);

    cSTEVertex &GetVertex(int index) { return vertices_[index]; }
    float GetAltitude(int index) const { return vertices_[index].GetAltitude(); }
    cSTEWater &GetWater() { return *water_; }
    cSTEWaterVertex &GetWaterVertex(int index) { return GetWater().GetVertex(index); }
    float GetSeaLevel() const { return seaLevel_; }
    float GetDepth(float altitude) const { return GetSeaLevel() - altitude; }
    // the lock test indexes the array itself, before the reference is formed (as in 0x00745E8C and 0x00746440)
    void LowerVertex(int index, float amount)
    {
        if (!(vertices_[index].flags & 0x4000)) {
            cSTEVertex &vertex = GetVertex(index);
            cSTEWaterVertex &water = GetWaterVertex(index);
            vertex.Lower(amount);
            vertex.LimitMinimum(DAT_00b0d5e0);
            water.depth = GetDepth(vertex.GetAltitude());
        }
    }
    void RaiseVertex(int index, float amount)
    {
        if (!(vertices_[index].flags & 0x4000)) {
            cSTEVertex &vertex = GetVertex(index);
            cSTEWaterVertex &water = GetWaterVertex(index);
            vertex.Raise(amount);
            vertex.LimitMaximum(DAT_00b0d5dc);
            water.depth = GetDepth(vertex.GetAltitude());
        }
    }
    int GetOffset(int side) const { return neighbourOffsets_[side]; }
    int GetNeighbour(int index, int side) const { return GetOffset(side) + index; }
    float GetTalusThreshold(int side) const { return (side & 1) ? DAT_00b4bcf0 : DAT_00b4bcf4; }
    // codegen-only: __forceinline, the original expands it eight times, as in 0x00745DE0. The accessors matter too:
    // with direct member access some registers differ; known only from the bytes
    __forceinline void Relax(int index, int other, float threshold)
    {
        float difference = GetAltitude(index) - GetAltitude(other) - threshold;
        if (difference > 0.0f) {
            float amount = difference * DAT_00b4b40c;
            LowerVertex(index, amount);
            RaiseVertex(other, amount);
        }
    }
    __forceinline void RelaxSide(int index, int side)
    {
        Relax(index, GetNeighbour(index, side), GetTalusThreshold(side));
    }

    // 0x00741710 as in the integrated source, expanded here: bit i is set when neighbour i lies inside the terrain
    unsigned char GetNeighbors(int x, int z)
    {
        unsigned char neighbors = 0xff;
        if (x < 1)
            neighbors = 0x7c;
        if (x >= cellsX_)
            neighbors &= 0xc7;
        if (z < 1)
            neighbors &= 0xf1;
        if (z >= cellsZ_)
            neighbors &= 0x1f;
        return neighbors;
    }

    char pad_0x0[0x24];
    cSTEWater *water_;              // 0x24
    unsigned int cellsX_;           // 0x28
    unsigned int cellsZ_;           // 0x2c
    char pad_0x30[8];
    unsigned int vertsX_;           // 0x38
    char pad_0x3c[0x5c - 0x3c];
    unsigned int vertexCount_;      // 0x5c
    char pad_0x60[0x6c - 0x60];
    std::vector<cSTEVertex> vertices_;  // 0x6c
    char pad_0x78[0x7c - 0x78];
    float seaLevel_;                // 0x7c
    char pad_0x80[4];
    int neighbourOffsets_[8];       // 0x84
};

#pragma code_seg(".text$00746F40")
void cSTETerrain::Weather(int passCount)
{
    for (int pass = 0; pass < passCount; ++pass) {
        for (int index = 0; index < vertexCount_; ++index) {
            int x = index % vertsX_;
            int z = index / vertsX_;
            unsigned char neighbors = GetNeighbors(x, z);
            if (HasNeighbor(neighbors, 0))
                RelaxSide(index, 0);
            if (HasNeighbor(neighbors, 1))
                RelaxSide(index, 1);
            if (HasNeighbor(neighbors, 2))
                RelaxSide(index, 2);
            if (HasNeighbor(neighbors, 3))
                RelaxSide(index, 3);
            if (HasNeighbor(neighbors, 4))
                RelaxSide(index, 4);
            if (HasNeighbor(neighbors, 5))
                RelaxSide(index, 5);
            if (HasNeighbor(neighbors, 6))
                RelaxSide(index, 6);
            if (HasNeighbor(neighbors, 7))
                RelaxSide(index, 7);
        }
    }
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
