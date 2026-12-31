#include <vector>
#include "cIGZBuffer.h"

struct cHeightVertex_00756B00
{
    float height;
    char pad_0x04[0x20];
};
struct cWaterVertex_00756B00
{
    float depth;
    char pad_0x04[0x20];
};
class cSTESurfaceWater_00756B00
{
public:
    char pad_0x00[0x18];
    std::vector<cWaterVertex_00756B00> vertices;   // +0x18
};

#define V1_00756B00(n) virtual void vfn_##n();
class cISTETerrain_00756B00
{
public:
    V1_00756B00(0x00) V1_00756B00(0x04) V1_00756B00(0x08) V1_00756B00(0x0c) V1_00756B00(0x10) V1_00756B00(0x14) V1_00756B00(0x18) V1_00756B00(0x1c) V1_00756B00(0x20) V1_00756B00(0x24)
    V1_00756B00(0x28) V1_00756B00(0x2c) V1_00756B00(0x30) V1_00756B00(0x34) V1_00756B00(0x38) V1_00756B00(0x3c) V1_00756B00(0x40) V1_00756B00(0x44) V1_00756B00(0x48) V1_00756B00(0x4c)
    V1_00756B00(0x50) V1_00756B00(0x54) V1_00756B00(0x58) V1_00756B00(0x5c) V1_00756B00(0x60) V1_00756B00(0x64) V1_00756B00(0x68) V1_00756B00(0x6c) V1_00756B00(0x70)
    virtual float GetSeaLevel();          // +0x74
    char pad_0x04[0x68];
    cHeightVertex_00756B00 *vertices;              // +0x6c
};
struct cWaterSurfaceVertex_00756B00
{
    float x, y, z;
    unsigned char blue, green, red, alpha;   // +0x0c
    char pad_0x10[0x10];
};
struct cBaseVertex_00756B00
{
    float x, y, z;
    unsigned char blue, green, red, alpha;   // +0x0c
};
struct SC4Rect_00756B00 { int left, top, right, bottom; };

extern int DAT_00b4c74c_00756B00;                       // vertices along x (sides 0 and 2)
extern int DAT_00b4c750_00756B00;                       // vertices along z (sides 1 and 3)
extern cWaterSurfaceVertex_00756B00 *DAT_00b4c75c_00756B00;      // water surface
extern int DAT_00b4c720_00756B00[4];                    // first surface vertex of each side
extern int DAT_00b4c710_00756B00[4];                    // step to the next one
extern cBaseVertex_00756B00 *DAT_00b4c790_00756B00[4];           // two rows for each side
extern unsigned DAT_00b4c7a4_00756B00;                  // last entry of the palette
extern cIGZBuffer *DAT_00b4c7a8_00756B00;               // water palette
extern float DAT_00b0d714_00756B00;                     // palette entries per height unit

class cSTETerrainView3D_00756B00
{
public:
    char pad_0x00[0x20];
    cISTETerrain_00756B00 *terrain;                     // +0x20
    cSTESurfaceWater_00756B00 *water;                   // +0x24
    void SetWaterColorUpdateRect_00756B00(const SC4Rect_00756B00 *area);   // 0x00756000
    void ObtainWaterSurfaceInfo(const SC4Rect_00756B00 *area);
};
// Inferred inline helper. The binary forms the address of the bottom vertex in a register of its own (0x00756C42). That the channels
// are three pointers was found by trying: with one reference to the vertex cl adds into the same register (410 bytes, 4 rows).
// cSTEVolcanoLava::PrepareForDisplay (0x0075F090) also compiles to its bytes with this helper inside its own GetLavaColor.
inline void GetColorChannels_00756B00(unsigned color, unsigned char *red, unsigned char *green, unsigned char *blue)
{
    *red = (unsigned char)(color >> 16);
    *green = (unsigned char)(color >> 8);
    *blue = (unsigned char)color;
}

#pragma code_seg(".text$00756B00")
// Sets the height of the water surface in the area, then height and colour of the vertices along the four sides of the city.
void cSTETerrainView3D_00756B00::ObtainWaterSurfaceInfo(const SC4Rect_00756B00 *area)
{
    cHeightVertex_00756B00 *heights = terrain->vertices;
    std::vector<cWaterVertex_00756B00> &waterVertices = water->vertices;
    float seaLevel = terrain->GetSeaLevel();
    for (int z = area->top; z <= area->bottom; z++)
    {
        int idx = DAT_00b4c74c_00756B00 * z + area->left;
        for (int x = area->left; x <= area->right; x++, idx++)
        {
            if (waterVertices[idx].depth > 0.0f)
                DAT_00b4c75c_00756B00[idx].y = heights[idx].height + waterVertices[idx].depth;
            else
                DAT_00b4c75c_00756B00[idx].y = seaLevel;
        }
    }
    for (int side = 0; side < 4; side++)
    {
        int count = (side & 1) ? DAT_00b4c750_00756B00 : DAT_00b4c74c_00756B00;
        int idx = DAT_00b4c720_00756B00[side];
        for (int i = 0; i < count; i++, idx += DAT_00b4c710_00756B00[side])
        {
            int bottomIndex = count + i;   // the row below, as in matched 0x00755B60
            DAT_00b4c790_00756B00[side][i].y = DAT_00b4c75c_00756B00[idx].y;
            float depth = DAT_00b4c790_00756B00[side][i].y - DAT_00b4c790_00756B00[side][bottomIndex].y;
            if (depth > 0.0f)
            {
                unsigned entry = (unsigned)(DAT_00b0d714_00756B00 * depth);
                if (entry > DAT_00b4c7a4_00756B00)
                    entry = DAT_00b4c7a4_00756B00;
                unsigned pixel = DAT_00b4c7a8_00756B00->GetPixel(0, entry);
                GetColorChannels_00756B00(pixel, &DAT_00b4c790_00756B00[side][bottomIndex].red, &DAT_00b4c790_00756B00[side][bottomIndex].green, &DAT_00b4c790_00756B00[side][bottomIndex].blue);
            }
        }
    }
    SetWaterColorUpdateRect_00756B00(area);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
