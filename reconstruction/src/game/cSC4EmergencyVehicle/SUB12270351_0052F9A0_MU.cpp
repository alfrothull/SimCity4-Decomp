#include <math.h>
#pragma intrinsic(sqrt)
struct Occupant_0052F9A0_0052F9A0
{
    virtual void vfn_0x00_0052F9A0(); virtual void vfn_0x04_0052F9A0(); virtual void vfn_0x08_0052F9A0(); virtual void vfn_0x0c_0052F9A0();
    virtual void vfn_0x10_0052F9A0(); virtual void vfn_0x14_0052F9A0(); virtual void vfn_0x18_0052F9A0(); virtual void vfn_0x1c_0052F9A0();
    virtual void vfn_0x20_0052F9A0();
    virtual bool vfn_0x24(int type);
};
struct OccupantNode_0052F9A0_0052F9A0
{
    Occupant_0052F9A0_0052F9A0 *occupant;
    char pad_0x04[0x50];
    OccupantNode_0052F9A0_0052F9A0 *next;
};
struct cISC4City_0052F9A0_0052F9A0
{
    virtual void vfn_0x00_0052F9A0(); virtual void vfn_0x04_0052F9A0(); virtual void vfn_0x08_0052F9A0(); virtual void vfn_0x0c_0052F9A0();
    virtual void vfn_0x10_0052F9A0(); virtual void vfn_0x14_0052F9A0(); virtual void vfn_0x18_0052F9A0(); virtual void vfn_0x1c_0052F9A0();
    virtual void vfn_0x20_0052F9A0(); virtual void vfn_0x24(); virtual void vfn_0x28_0052F9A0(); virtual void vfn_0x2c_0052F9A0();
    virtual void vfn_0x30_0052F9A0(); virtual void vfn_0x34_0052F9A0(); virtual void vfn_0x38_0052F9A0(); virtual void vfn_0x3c_0052F9A0();
    virtual void vfn_0x40_0052F9A0(); virtual void vfn_0x44_0052F9A0(); virtual void vfn_0x48_0052F9A0(); virtual void vfn_0x4c_0052F9A0();
    virtual void vfn_0x50_0052F9A0(); virtual void vfn_0x54_0052F9A0(); virtual void vfn_0x58_0052F9A0(); virtual void vfn_0x5c_0052F9A0();
    virtual void vfn_0x60_0052F9A0(); virtual void vfn_0x64_0052F9A0(); virtual void vfn_0x68_0052F9A0(); virtual void vfn_0x6c_0052F9A0();
    virtual void vfn_0x70_0052F9A0(); virtual void vfn_0x74_0052F9A0(); virtual void vfn_0x78_0052F9A0(); virtual void vfn_0x7c_0052F9A0();
    virtual void vfn_0x80_0052F9A0(); virtual void vfn_0x84_0052F9A0(); virtual void vfn_0x88_0052F9A0(); virtual void vfn_0x8c_0052F9A0();
    virtual void vfn_0x90_0052F9A0(); virtual void vfn_0x94_0052F9A0(); virtual void vfn_0x98_0052F9A0(); virtual void vfn_0x9c_0052F9A0();
    virtual void vfn_0xa0_0052F9A0(); virtual void vfn_0xa4_0052F9A0(); virtual void vfn_0xa8_0052F9A0(); virtual void vfn_0xac_0052F9A0();
    virtual void vfn_0xb0_0052F9A0(); virtual void vfn_0xb4_0052F9A0(); virtual void vfn_0xb8_0052F9A0(); virtual void vfn_0xbc_0052F9A0();
    virtual void vfn_0xc0_0052F9A0(); virtual void vfn_0xc4_0052F9A0(); virtual void vfn_0xc8_0052F9A0(); virtual void vfn_0xcc_0052F9A0();
    virtual void vfn_0xd0_0052F9A0(); virtual void vfn_0xd4_0052F9A0(); virtual void vfn_0xd8_0052F9A0(); virtual void vfn_0xdc_0052F9A0();
    virtual void vfn_0xe0_0052F9A0(); virtual void vfn_0xe4_0052F9A0(); virtual void vfn_0xe8_0052F9A0(); virtual void vfn_0xec_0052F9A0();
    virtual void vfn_0xf0_0052F9A0(); virtual void vfn_0xf4_0052F9A0(); virtual void vfn_0xf8_0052F9A0(); virtual void vfn_0xfc_0052F9A0();
    virtual void vfn_0x100_0052F9A0(); virtual void vfn_0x104_0052F9A0(); virtual void vfn_0x108_0052F9A0(); virtual void vfn_0x10c_0052F9A0();
    virtual void vfn_0x110_0052F9A0(); virtual void vfn_0x114_0052F9A0(); virtual void vfn_0x118_0052F9A0(); virtual void vfn_0x11c_0052F9A0();
    virtual void vfn_0x120_0052F9A0(); virtual void vfn_0x124_0052F9A0(); virtual void vfn_0x128_0052F9A0(); virtual void vfn_0x12c_0052F9A0();
    virtual void vfn_0x130_0052F9A0(); virtual void vfn_0x134_0052F9A0(); virtual void vfn_0x138_0052F9A0(); virtual void vfn_0x13c_0052F9A0();
    virtual void vfn_0x140_0052F9A0(); virtual void vfn_0x144_0052F9A0(); virtual void vfn_0x148_0052F9A0(); virtual void vfn_0x14c_0052F9A0();
    virtual void vfn_0x150_0052F9A0(); virtual void vfn_0x154_0052F9A0(); virtual void vfn_0x158_0052F9A0(); virtual void vfn_0x15c_0052F9A0();
    virtual void vfn_0x160_0052F9A0(); virtual void vfn_0x164_0052F9A0(); virtual void vfn_0x168_0052F9A0(); virtual void vfn_0x16c_0052F9A0();
    virtual void vfn_0x170_0052F9A0(); virtual void vfn_0x174_0052F9A0(); virtual void vfn_0x178_0052F9A0();
    virtual void PositionToCell(float x, float z, int *cellX, int *cellZ);
};
struct cISC4TrafficNetwork_0052F9A0_0052F9A0
{
    virtual void vfn_0x00_0052F9A0(); virtual void vfn_0x04_0052F9A0(); virtual void vfn_0x08_0052F9A0(); virtual void vfn_0x0c_0052F9A0();
    virtual void vfn_0x10_0052F9A0(); virtual void vfn_0x14_0052F9A0(); virtual void vfn_0x18_0052F9A0(); virtual void vfn_0x1c_0052F9A0();
    virtual void vfn_0x20_0052F9A0(); virtual void vfn_0x24(); virtual void vfn_0x28_0052F9A0(); virtual void vfn_0x2c_0052F9A0();
    virtual void vfn_0x30_0052F9A0(); virtual void vfn_0x34_0052F9A0();
    virtual OccupantNode_0052F9A0_0052F9A0 *SafeGetTileInfoAtCell(int cellX, int cellZ);
};
struct cSC4EmergencyVehicle_0052F9A0_0052F9A0
{
    virtual void vfn_0x00_0052F9A0(); virtual void vfn_0x04_0052F9A0(); virtual void vfn_0x08_0052F9A0(); virtual void vfn_0x0c_0052F9A0();
    virtual void vfn_0x10_0052F9A0(); virtual void vfn_0x14_0052F9A0(); virtual void vfn_0x18_0052F9A0(); virtual void vfn_0x1c_0052F9A0();
    virtual void vfn_0x20_0052F9A0(); virtual void vfn_0x24(); virtual void vfn_0x28_0052F9A0(); virtual void vfn_0x2c_0052F9A0();
    virtual void vfn_0x30_0052F9A0(); virtual void vfn_0x34_0052F9A0(); virtual void vfn_0x38_0052F9A0(); virtual void vfn_0x3c_0052F9A0();
    virtual void vfn_0x40_0052F9A0(); virtual void vfn_0x44_0052F9A0(); virtual void vfn_0x48_0052F9A0(); virtual void vfn_0x4c_0052F9A0();
    virtual void vfn_0x50_0052F9A0(); virtual void vfn_0x54_0052F9A0(); virtual void vfn_0x58_0052F9A0(); virtual void vfn_0x5c_0052F9A0();
    virtual void vfn_0x60_0052F9A0(); virtual void vfn_0x64_0052F9A0(); virtual void vfn_0x68_0052F9A0(); virtual void vfn_0x6c_0052F9A0();
    virtual void vfn_0x70_0052F9A0(); virtual void vfn_0x74_0052F9A0(); virtual void vfn_0x78_0052F9A0(); virtual void vfn_0x7c_0052F9A0();
    virtual void vfn_0x80_0052F9A0(); virtual void vfn_0x84_0052F9A0(); virtual void vfn_0x88_0052F9A0(); virtual void vfn_0x8c_0052F9A0();
    virtual void vfn_0x90_0052F9A0(); virtual void vfn_0x94_0052F9A0(); virtual void vfn_0x98_0052F9A0(); virtual void vfn_0x9c_0052F9A0();
    virtual void vfn_0xa0_0052F9A0(); virtual void vfn_0xa4_0052F9A0(); virtual void vfn_0xa8_0052F9A0(); virtual void vfn_0xac_0052F9A0();
    virtual void vfn_0xb0_0052F9A0(); virtual void vfn_0xb4_0052F9A0(); virtual void vfn_0xb8_0052F9A0(); virtual void vfn_0xbc_0052F9A0();
    virtual void vfn_0xc0_0052F9A0(); virtual void vfn_0xc4_0052F9A0(); virtual void vfn_0xc8_0052F9A0(); virtual void vfn_0xcc_0052F9A0();
    virtual void vfn_0xd0_0052F9A0(); virtual void vfn_0xd4_0052F9A0(); virtual void vfn_0xd8_0052F9A0(); virtual void vfn_0xdc_0052F9A0();
    virtual void vfn_0xe0_0052F9A0(); virtual void vfn_0xe4_0052F9A0(); virtual void vfn_0xe8_0052F9A0(); virtual void vfn_0xec_0052F9A0();
    virtual void vfn_0xf0_0052F9A0(); virtual void vfn_0xf4_0052F9A0(); virtual void vfn_0xf8_0052F9A0(); virtual void vfn_0xfc_0052F9A0();
    virtual void vfn_0x100_0052F9A0(); virtual void vfn_0x104_0052F9A0(); virtual void vfn_0x108_0052F9A0(); virtual void vfn_0x10c_0052F9A0();
    virtual void vfn_0x110_0052F9A0(); virtual void vfn_0x114_0052F9A0(); virtual void vfn_0x118_0052F9A0(); virtual void vfn_0x11c_0052F9A0();
    virtual void vfn_0x120_0052F9A0(); virtual void vfn_0x124_0052F9A0(); virtual void vfn_0x128_0052F9A0(); virtual void vfn_0x12c_0052F9A0();
    virtual void vfn_0x130_0052F9A0(); virtual void vfn_0x134_0052F9A0(); virtual void vfn_0x138_0052F9A0(); virtual void vfn_0x13c_0052F9A0();
    virtual void vfn_0x140_0052F9A0(); virtual void vfn_0x144_0052F9A0(); virtual void vfn_0x148_0052F9A0(); virtual void vfn_0x14c_0052F9A0();
    virtual void vfn_0x150_0052F9A0(); virtual void vfn_0x154_0052F9A0(); virtual void vfn_0x158_0052F9A0(); virtual void vfn_0x15c_0052F9A0();
    virtual void vfn_0x160_0052F9A0(); virtual void vfn_0x164_0052F9A0(); virtual void vfn_0x168_0052F9A0(); virtual void vfn_0x16c_0052F9A0();
    virtual void vfn_0x170_0052F9A0(); virtual void vfn_0x174_0052F9A0(); virtual void vfn_0x178_0052F9A0(); virtual void vfn_0x17c_0052F9A0();
    virtual void vfn_0x180_0052F9A0(); virtual void vfn_0x184_0052F9A0(); virtual void vfn_0x188_0052F9A0(); virtual void vfn_0x18c_0052F9A0();
    virtual void vfn_0x190_0052F9A0(); virtual void vfn_0x194_0052F9A0(); virtual void vfn_0x198_0052F9A0(); virtual void vfn_0x19c_0052F9A0();
    virtual void vfn_0x1a0_0052F9A0(); virtual void vfn_0x1a4_0052F9A0(); virtual void vfn_0x1a8_0052F9A0(); virtual void vfn_0x1ac_0052F9A0();
    virtual void vfn_0x1b0_0052F9A0(); virtual void vfn_0x1b4_0052F9A0(); virtual void vfn_0x1b8_0052F9A0(); virtual void vfn_0x1bc_0052F9A0();
    virtual void vfn_0x1c0_0052F9A0(); virtual void vfn_0x1c4_0052F9A0(); virtual void vfn_0x1c8_0052F9A0(); virtual void vfn_0x1cc_0052F9A0();
    virtual void vfn_0x1d0_0052F9A0(); virtual void vfn_0x1d4_0052F9A0(); virtual void vfn_0x1d8_0052F9A0(); virtual void vfn_0x1dc_0052F9A0();
    virtual void vfn_0x1e0_0052F9A0(); virtual void vfn_0x1e4_0052F9A0(); virtual void vfn_0x1e8_0052F9A0(); virtual void vfn_0x1ec_0052F9A0();
    virtual void vfn_0x1f0_0052F9A0(); virtual void vfn_0x1f4_0052F9A0(); virtual void vfn_0x1f8_0052F9A0(); virtual void vfn_0x1fc_0052F9A0();
    virtual void vfn_0x200_0052F9A0(); virtual void vfn_0x204_0052F9A0(); virtual void vfn_0x208_0052F9A0(); virtual void vfn_0x20c_0052F9A0();
    virtual void vfn_0x210_0052F9A0(); virtual void vfn_0x214_0052F9A0(); virtual void vfn_0x218_0052F9A0(); virtual void vfn_0x21c_0052F9A0();
    virtual void vfn_0x220_0052F9A0(); virtual void vfn_0x224_0052F9A0(); virtual void vfn_0x228_0052F9A0(); virtual void vfn_0x22c_0052F9A0();
    virtual void vfn_0x230_0052F9A0(); virtual void vfn_0x234_0052F9A0(); virtual void vfn_0x238_0052F9A0();
    virtual float *GetDispatchDestination_0052F9A0();
    char pad_0x04[0x3c];
    float destinationX, destinationY, destinationZ; // +0x40
    bool CloseEnoughToDispatchDestination();
};
extern cISC4City_0052F9A0_0052F9A0 *DAT_00b43cec_0052F9A0;
extern cISC4TrafficNetwork_0052F9A0_0052F9A0 *DAT_00b43d54_0052F9A0;
extern unsigned char DAT_00b21cb8_0052F9A0;
#pragma code_seg(".text$0052F9A0")
bool cSC4EmergencyVehicle_0052F9A0_0052F9A0::CloseEnoughToDispatchDestination()
{
    float *position = GetDispatchDestination_0052F9A0();
    float dx = position[0] - destinationX;
    float dy = position[1] - destinationY;
    float dz = position[2] - destinationZ;
    bool closeEnough = static_cast<float>(sqrt(dx * dx + dy * dy + dz * dz)) <= static_cast<float>(DAT_00b21cb8_0052F9A0 << 4);
    if (closeEnough)
    {
        int cellX, cellZ;
        DAT_00b43cec_0052F9A0->PositionToCell(destinationX, destinationZ, &cellX, &cellZ);
        for (OccupantNode_0052F9A0_0052F9A0 *node = DAT_00b43d54_0052F9A0->SafeGetTileInfoAtCell(cellX, cellZ); node; node = node->next)
        {
            if (node->occupant->vfn_0x24(0x304))
            {
                closeEnough = false;
                break;
            }
        }
    }
    return closeEnough;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// fixes-bug: the recorded draft passes the two cell indices swapped to the occupant lookup
