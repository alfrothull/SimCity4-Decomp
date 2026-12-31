#include "cS3DVector3.h"
#include "cISC4City.h"

struct cS3DVector2_00561D20 { float x, z; };
class cISC4LotManager;
extern cISC4City* g_world_b43cec_00561D20;
// 0x00561A30: false when the cell is outside the city, has water or is taken; asks the lot manager for the lot of the cell
bool __cdecl CanDriveOnCell_00561D20(int x, int z, cISC4LotManager* lotManager, unsigned int cellCountX, unsigned int cellCountZ, float worldX, float worldZ);

inline int FloorCell_00561D20(float v)
{
    float f = v * 0.0625f;
    float t = (f - 0.5f) + 12582912.0f;
    int n = *(int*)&t - 0x4b400000;
    if (f == (float)(n + 1))
        n = n + 1;
    return n;
}

struct cSC4Vehicle_00561D20 {
    bool GetPlayerDriveLotIntersection(const cS3DVector3* from, const cS3DVector3* to, cS3DVector2_00561D20* hit, cS3DVector2_00561D20* normal);
};

#pragma code_seg(".text$00561D20")
bool cSC4Vehicle_00561D20::GetPlayerDriveLotIntersection(const cS3DVector3* from, const cS3DVector3* to, cS3DVector2_00561D20* hit, cS3DVector2_00561D20* normal)
{
    cISC4LotManager* lotManager = g_world_b43cec_00561D20->GetLotManager();
    unsigned int cellCountX = g_world_b43cec_00561D20->CellCountX();
    unsigned int cellCountZ = g_world_b43cec_00561D20->CellCountZ();
    bool result = false;
    int fromCellX = FloorCell_00561D20(from->x);
    int fromCellZ = FloorCell_00561D20(from->z);
    int toCellX = FloorCell_00561D20(to->x);
    int toCellZ = FloorCell_00561D20(to->z);
    if (fromCellX == toCellX && fromCellZ == toCellZ)
        return false;
    float startZ = from->z;
    float startX = from->x;
    if (!CanDriveOnCell_00561D20(fromCellX, fromCellZ, lotManager, cellCountX, cellCountZ, startX, startZ))
        return false;
    if (CanDriveOnCell_00561D20(toCellX, toCellZ, lotManager, cellCountX, cellCountZ, to->x, to->z))
        return false;
    int stepX = 1, edgeX = 0, stepZ = 1, edgeZ = 0;
    if (fromCellX > toCellX) { stepX = -1; edgeX = 1; }
    if (fromCellZ > toCellZ) { stepZ = -1; edgeZ = 1; }
    int x = fromCellX;
    int z = fromCellZ;
    float dx = to->x - from->x;
    float dz = to->z - from->z;
    while (x != toCellX || z != toCellZ) {
        float timeX = 3.4028235e+38f;
        float timeZ = 3.4028235e+38f;
        float hitX, hitZ;
        if (x != toCellX) {
            hitX = (float)((x + edgeX + stepX) * 16);
            timeX = (hitX - from->x) / dx;
            hitZ = timeX * dz + from->z;
        }
        if (z != toCellZ) {
            hitZ = (float)((z + edgeZ + stepZ) * 16);
            timeZ = (hitZ - from->z) / dz;
            hitX = timeZ * dz + from->x;   // the binary multiplies by dz here too, not by dx
        }
        if (timeX < timeZ) {
            x += stepX;
            if (!CanDriveOnCell_00561D20(x, z, lotManager, cellCountX, cellCountZ, hitX, hitZ)) {
                float fromZ = from->z;
                hit->x = hitX;
                hit->z = timeX * dz + fromZ;
                result = true;
                normal->x = (float)-stepX;
                normal->z = 0.0f;
                if (stepX == 1)
                    hit->x -= 0.1f;
                break;
            }
        } else {
            z += stepZ;
            if (!CanDriveOnCell_00561D20(x, z, lotManager, cellCountX, cellCountZ, hitX, hitZ)) {
                hit->x = timeZ * dx + from->x;
                hit->z = hitZ;
                result = true;
                normal->x = 0.0f;
                normal->z = (float)-stepZ;
                if (stepZ == 1)
                    hit->z -= 0.1f;
                break;
            }
        }
    }
    return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
