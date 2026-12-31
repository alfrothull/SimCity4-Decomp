#include <algorithm>
#include <vector>
#include "cRZRect.h"
#include "cS3DVector3.h"
#include "cRZAutoRefCount.h"
#include "cISTETerrain.h"

class cISC4NetworkOccupant_00628390
{
public:
    virtual bool QueryInterface(unsigned iid, void **out);
    virtual unsigned AddRef();
    virtual unsigned Release();            // +0x08
    virtual void vfn_0x0C_00628390();
    virtual void vfn_0x10_00628390();
    virtual void vfn_0x14_00628390();
    virtual void vfn_0x18_00628390();
    virtual void vfn_0x1C_00628390();
    virtual void vfn_0x20_00628390();
    virtual void vfn_0x24_00628390();
    virtual void vfn_0x28(int flag);       // +0x28
    virtual void vfn_0x2C(int flag);       // +0x2c
    virtual void vfn_0x30_00628390(); virtual void vfn_0x34_00628390(); virtual void vfn_0x38_00628390(); virtual void vfn_0x3C_00628390();
    virtual void vfn_0x40_00628390(); virtual void vfn_0x44_00628390(); virtual void vfn_0x48_00628390(); virtual void vfn_0x4C_00628390();
    virtual void vfn_0x50(); virtual void vfn_0x54_00628390(); virtual void vfn_0x58_00628390(); virtual void vfn_0x5C_00628390();
    virtual void vfn_0x60_00628390(); virtual void vfn_0x64_00628390(); virtual void vfn_0x68_00628390(); virtual void vfn_0x6C_00628390();
    virtual void vfn_0x70_00628390(); virtual void vfn_0x74_00628390(); virtual void vfn_0x78_00628390(); virtual void vfn_0x7C_00628390();
    virtual void vfn_0x80_00628390(); virtual void vfn_0x84_00628390(); virtual void vfn_0x88_00628390(); virtual void vfn_0x8C_00628390();
    virtual void vfn_0x90_00628390(); virtual void vfn_0x94_00628390(); virtual void vfn_0x98_00628390(); virtual void vfn_0x9C_00628390();
    virtual void vfn_0xA0_00628390(); virtual void vfn_0xA4_00628390(); virtual void vfn_0xA8_00628390(); virtual void vfn_0xAC_00628390();
    virtual void vfn_0xB0_00628390(); virtual void vfn_0xB4_00628390(); virtual void vfn_0xB8_00628390(); virtual void vfn_0xBC_00628390();
    virtual int vfn_0xC0();                // +0xc0
};

class cNetworkManager_00628390
{
public:
    virtual void vfn_0x00_00628390(); virtual void vfn_0x04_00628390(); virtual void vfn_0x08_00628390(); virtual void vfn_0x0C_00628390();
    virtual void vfn_0x10_00628390(); virtual void vfn_0x14_00628390(); virtual void vfn_0x18_00628390(); virtual void vfn_0x1C_00628390();
    virtual void vfn_0x20_00628390(); virtual void vfn_0x24_00628390(); virtual void vfn_0x28(); virtual void vfn_0x2C();
    virtual void vfn_0x30_00628390(); virtual void vfn_0x34_00628390(); virtual void vfn_0x38_00628390(); virtual void vfn_0x3C_00628390();
    virtual void vfn_0x40_00628390(); virtual void vfn_0x44_00628390(); virtual void vfn_0x48_00628390(); virtual void vfn_0x4C_00628390();
    virtual unsigned char vfn_0x50(int value, int networkType);   // +0x50
};

#define SLOTS4_00628390(a, b, c, d) virtual void vfn_##a(); virtual void vfn_##b(); virtual void vfn_##c(); virtual void vfn_##d();

struct cNetworkCell_00628390
{
    int x, z;
    char pad_0x08[0x4c];
    unsigned char slopeFlags;   // +0x54
    char pad_0x55[3];
    float cornerHeights[4];     // +0x58
    char pad_0x68[0x40];
    unsigned cornerVertices[4];   // +0xa8
};

struct cCellPlacement_00628390 { char pad_0x00[0x30]; };   // TODO(layout): only its size is known

class cSC4NetworkTool_00628390
{
public:
    SLOTS4_00628390(0x00, 0x04, 0x08, 0x0C) SLOTS4_00628390(0x10, 0x14, 0x18, 0x1C) SLOTS4_00628390(0x20, 0x24, 0x28, 0x2C) SLOTS4_00628390(0x30, 0x34, 0x38, 0x3C)
    SLOTS4_00628390(0x40, 0x44, 0x48, 0x4C) SLOTS4_00628390(0x50, 0x54, 0x58, 0x5C) SLOTS4_00628390(0x60, 0x64, 0x68, 0x6C) SLOTS4_00628390(0x70, 0x74, 0x78, 0x7C)
    SLOTS4_00628390(0x80, 0x84, 0x88, 0x8C) SLOTS4_00628390(0x90, 0x94, 0x98, 0x9C) SLOTS4_00628390(0xA0, 0xA4, 0xA8, 0xAC) SLOTS4_00628390(0xB0, 0xB4, 0xB8, 0xBC)
    SLOTS4_00628390(0xC0, 0xC4, 0xC8, 0xCC)
    virtual void vfn_0xD0_00628390(); virtual void vfn_0xD4_00628390();
    virtual void vfn_0xD8_00628390(cNetworkCell_00628390 *cell, cISC4NetworkOccupant_00628390 **occupant, cCellPlacement_00628390 &placement, unsigned iid);   // +0xd8

    char pad_0x04[0x40];
    cISTETerrain *terrain;            // +0x44
    cNetworkManager_00628390 *networkManager;  // +0x48
    char pad_0x4c[0x1bc];
    int networkType;                  // +0x208
    char pad_0x20c[0x3c];
    unsigned vertexCountX;            // +0x248
    unsigned vertexCountZ;            // +0x24c
    char pad_0x250[0x94];
    std::vector<unsigned> tunnelExemplars;   // +0x2e4
    std::vector<int> tunnelRotations;        // +0x2f0
    std::vector<float> tunnelHeights;        // +0x2fc
    char pad_0x308[0x5c];
    int occupantMask;                 // +0x364

    bool SetExemplarForOccupant_00628390(cISC4NetworkOccupant_00628390 *occupant, unsigned exemplar, const cS3DVector3 &offset, unsigned char rotation, int flags);   // 0x00624860
    void ClearNetworkOccsFromCell_00628390(int x, int z, int mask);   // 0x006272F0
    cISC4NetworkOccupant_00628390 *InsertTunnelPiece(unsigned char direction, unsigned char piece, cNetworkCell_00628390 *cell);
};
#pragma code_seg(".text$00628390")
cISC4NetworkOccupant_00628390 *cSC4NetworkTool_00628390::InsertTunnelPiece(unsigned char direction, unsigned char piece, cNetworkCell_00628390 *cell)
{
    cRZAutoRefCount<cISC4NetworkOccupant_00628390> occupant;
    if (tunnelExemplars.empty())
        return 0;
    cCellPlacement_00628390 placement;
    vfn_0xD8_00628390(cell, occupant.AsPPObj(), placement, 0x8a4bd52b);
    occupant->vfn_0x2C(0x2000000);
    occupant->vfn_0x2C(0x4000000);
    occupant->vfn_0x2C(0x4000);
    occupant->vfn_0x28(0x10000000);
    cS3DVector3 offset;
    offset.x = offset.y = offset.z = 0.0f;
    SetExemplarForOccupant_00628390(occupant, tunnelExemplars[piece], offset, (unsigned char)(tunnelRotations[piece] + direction) & 3, 0);
    ClearNetworkOccsFromCell_00628390(cell->x, cell->z, occupantMask);
    if (networkManager)
        cell->slopeFlags = networkManager->vfn_0x50(occupant->vfn_0xC0(), networkType);

    int first = (-1 - direction) & 3;
    int second = (first + 1) & 3;
    float height = tunnelHeights[piece];
    cell->cornerHeights[first] += height;
    cell->cornerHeights[second] += height;

    unsigned secondVertex = cell->cornerVertices[second];
    int minX = std::min<int>(cell->cornerVertices[first] % vertexCountX, secondVertex % vertexCountX);
    int maxX = std::max<int>(cell->cornerVertices[first] % vertexCountX, secondVertex % vertexCountX);
    int minZ = std::min<int>(cell->cornerVertices[first] / vertexCountZ, secondVertex / vertexCountZ);
    int maxZ = std::max<int>(cell->cornerVertices[first] / vertexCountZ, secondVertex / vertexCountZ);
    for (int i = 0; i < 4; i++)
        terrain->SetAltitude(cell->cornerVertices[i], cell->cornerHeights[i]);

    unsigned beyondFirst = cell->cornerVertices[first] * 2 - cell->cornerVertices[(first - 1) & 3];
    unsigned beyondSecond = cell->cornerVertices[second] * 2 - cell->cornerVertices[(second + 1) & 3];
    if (terrain->GetAltitude(beyondFirst) < cell->cornerHeights[first])
    {
        terrain->SetAltitude(beyondFirst, cell->cornerHeights[first]);
        minX = std::min<int>(minX, beyondFirst % vertexCountX);
        maxX = std::max<int>(maxX, beyondFirst % vertexCountX);
        minZ = std::min<int>(minZ, beyondFirst / vertexCountZ);
        maxZ = std::max<int>(maxZ, beyondFirst / vertexCountZ);
    }
    if (terrain->GetAltitude(beyondSecond) < cell->cornerHeights[second])
    {
        terrain->SetAltitude(beyondSecond, cell->cornerHeights[second]);
        minX = std::min<int>(minX, beyondSecond % vertexCountX);
        maxX = std::max<int>(maxX, beyondSecond % vertexCountX);
        minZ = std::min<int>(minZ, beyondSecond / vertexCountZ);
        maxZ = std::max<int>(maxZ, beyondSecond / vertexCountZ);
    }
    cRZRect area;
    area.left = minX;
    area.top = minZ;
    area.right = maxX;
    area.bottom = maxZ;
    terrain->BeginLongTerrainOperation();
    terrain->RedisplayTerrain(1, 1, reinterpret_cast<const SC4Rect<int32_t> &>(area), 6);
    terrain->EndLongTerrainOperation();
    return occupant;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
