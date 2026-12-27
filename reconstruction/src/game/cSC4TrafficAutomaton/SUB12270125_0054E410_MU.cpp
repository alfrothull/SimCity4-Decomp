// 0x0054E410 (names inferred): walks from this occupant along at most 50 neighbours with the flags 0x10 and 0x20. When more than
// two of them are free of flag 0x01, the last one of a watched type decides: false when fewer than `count` fit there.
class cISC4OccupantType_0054E410
{
public:
    virtual void vfn_0x00_0054E410(); virtual void vfn_0x04_0054E410(); virtual void vfn_0x08_0054E410(); virtual void vfn_0x0c_0054E410();
    virtual void vfn_0x10_0054E410(); virtual void vfn_0x14_0054E410(); virtual void vfn_0x18_0054E410();
    virtual unsigned int GetType();                                         // +0x1c
};
struct sOccupantCell_0054E410;
class cISC4FlowSimulator_0054E410
{
public:
    virtual void vfn_0x00_0054E410(); virtual void vfn_0x04_0054E410(); virtual void vfn_0x08_0054E410(); virtual void vfn_0x0c_0054E410();
    virtual void vfn_0x10_0054E410(); virtual void vfn_0x14_0054E410(); virtual void vfn_0x18_0054E410(); virtual void vfn_0x1c_0054E410();
    virtual void vfn_0x20_0054E410(); virtual void vfn_0x24_0054E410(); virtual void vfn_0x28_0054E410(); virtual void vfn_0x2c_0054E410();
    virtual void vfn_0x30_0054E410(); virtual void vfn_0x34_0054E410(); virtual void vfn_0x38_0054E410(); virtual void vfn_0x3c_0054E410();
    virtual void vfn_0x40_0054E410(); virtual void vfn_0x44_0054E410(); virtual void vfn_0x48_0054E410(); virtual void vfn_0x4c_0054E410();
    virtual void vfn_0x50_0054E410(); virtual void vfn_0x54_0054E410(); virtual void vfn_0x58_0054E410(); virtual void vfn_0x5c_0054E410();
    virtual void vfn_0x60_0054E410(); virtual void vfn_0x64_0054E410(); virtual void vfn_0x68_0054E410(); virtual void vfn_0x6c_0054E410();
    virtual void vfn_0x70_0054E410(); virtual void vfn_0x74_0054E410(); virtual void vfn_0x78_0054E410(); virtual void vfn_0x7c_0054E410();
    virtual void vfn_0x80_0054E410(); virtual void vfn_0x84_0054E410(); virtual void vfn_0x88_0054E410(); virtual void vfn_0x8c_0054E410();
    virtual void vfn_0x90_0054E410(); virtual void vfn_0x94_0054E410(); virtual void vfn_0x98_0054E410(); virtual void vfn_0x9c_0054E410();
    virtual void vfn_0xa0_0054E410(); virtual void vfn_0xa4_0054E410();
    virtual float vfn_0xa8(int id);                                         // +0xa8
    virtual void vfn_0xac_0054E410(); virtual void vfn_0xb0_0054E410(); virtual void vfn_0xb4_0054E410(); virtual void vfn_0xb8_0054E410();
    virtual void vfn_0xbc_0054E410(); virtual void vfn_0xc0_0054E410(); virtual void vfn_0xc4_0054E410(); virtual void vfn_0xc8_0054E410();
    virtual void vfn_0xcc_0054E410(); virtual void vfn_0xd0_0054E410(); virtual void vfn_0xd4_0054E410(); virtual void vfn_0xd8_0054E410();
    virtual void vfn_0xdc_0054E410(); virtual void vfn_0xe0_0054E410(); virtual void vfn_0xe4_0054E410(); virtual void vfn_0xe8_0054E410();
    virtual void vfn_0xec_0054E410(); virtual void vfn_0xf0_0054E410(); virtual void vfn_0xf4_0054E410(); virtual void vfn_0xf8_0054E410();
    virtual void vfn_0xfc_0054E410(); virtual void vfn_0x100_0054E410(); virtual void vfn_0x104_0054E410(); virtual void vfn_0x108_0054E410();
    virtual void vfn_0x10c_0054E410(); virtual void vfn_0x110_0054E410(); virtual void vfn_0x114_0054E410(); virtual void vfn_0x118_0054E410();
    virtual void vfn_0x11c_0054E410();
    virtual void GetFlow(sOccupantCell_0054E410 *cell, int kind, int id, float factor, float *flow);      // +0x120, 4x4 values
    virtual void vfn_0x124_0054E410(); virtual void vfn_0x128_0054E410();
    virtual double GetScale(int id);                                        // +0x12c
};
class cISC4TrafficNetwork_0054E410
{
public:
    virtual void vfn_0x00_0054E410(); virtual void vfn_0x04_0054E410(); virtual void vfn_0x08_0054E410(); virtual void vfn_0x0c_0054E410();
    virtual void vfn_0x10_0054E410(); virtual void vfn_0x14_0054E410(); virtual void vfn_0x18_0054E410(); virtual void vfn_0x1c_0054E410();
    virtual void vfn_0x20_0054E410(); virtual void vfn_0x24_0054E410(); virtual void vfn_0x28_0054E410(); virtual void vfn_0x2c_0054E410();
    virtual void vfn_0x30_0054E410(); virtual void vfn_0x34_0054E410(); virtual void vfn_0x38_0054E410(); virtual void vfn_0x3c_0054E410();
    virtual int GetTileInfoByNetwork(sOccupantCell_0054E410 *cell);                               // +0x40
};
class cISC4City_0054E410
{
public:
    virtual void vfn_0x00_0054E410(); virtual void vfn_0x04_0054E410(); virtual void vfn_0x08_0054E410(); virtual void vfn_0x0c_0054E410();
    virtual void vfn_0x10_0054E410(); virtual void vfn_0x14_0054E410(); virtual void vfn_0x18_0054E410(); virtual void vfn_0x1c_0054E410();
    virtual void vfn_0x20_0054E410(); virtual void vfn_0x24_0054E410(); virtual void vfn_0x28_0054E410(); virtual void vfn_0x2c_0054E410();
    virtual void vfn_0x30_0054E410(); virtual void vfn_0x34_0054E410(); virtual void vfn_0x38_0054E410(); virtual void vfn_0x3c_0054E410();
    virtual void vfn_0x40_0054E410(); virtual void vfn_0x44_0054E410(); virtual void vfn_0x48_0054E410(); virtual void vfn_0x4c_0054E410();
    virtual void vfn_0x50_0054E410(); virtual void vfn_0x54_0054E410(); virtual void vfn_0x58_0054E410(); virtual void vfn_0x5c_0054E410();
    virtual void vfn_0x60_0054E410(); virtual void vfn_0x64_0054E410(); virtual void vfn_0x68_0054E410(); virtual void vfn_0x6c_0054E410();
    virtual void vfn_0x70_0054E410(); virtual void vfn_0x74_0054E410(); virtual void vfn_0x78_0054E410(); virtual void vfn_0x7c_0054E410();
    virtual void vfn_0x80_0054E410(); virtual void vfn_0x84_0054E410(); virtual void vfn_0x88_0054E410(); virtual void vfn_0x8c_0054E410();
    virtual void vfn_0x90_0054E410(); virtual void vfn_0x94_0054E410(); virtual void vfn_0x98_0054E410(); virtual void vfn_0x9c_0054E410();
    virtual cISC4TrafficNetwork_0054E410 *GetTrafficNetwork();                                 // +0xa0
};
extern cISC4City_0054E410 *g_b43cec_0054E410;
extern const float DAT_00a84d2c_0054E410;            // 0.5f
extern const float DAT_00a9bcf8_0054E410;            // 1.5 * 2^23
extern float DAT_00a94d50_0054E410;                  // 10.0f; a literal swaps the two factors

// codegen-only: __forceinline (tested: plain inline leaves a call, 24 lines off)
__forceinline int FloorToInt_0054E410(double x)
{
    float shifted = (float)(x - DAT_00a84d2c_0054E410 + DAT_00a9bcf8_0054E410);
    int result = *reinterpret_cast<int *>(&shifted) - 0x4b400000;
    int next = result + 1;
    if (x == (double)next)
        result = next;
    return result;
}

class cSC4ChainOccupant_0054E410
{
public:
    virtual void vfn_0x00_0054E410(); virtual void vfn_0x04_0054E410(); virtual void vfn_0x08_0054E410(); virtual void vfn_0x0c_0054E410();
    virtual void vfn_0x10_0054E410();
    virtual cISC4OccupantType_0054E410 *GetOccupantType();                           // +0x14
    virtual void vfn_0x18_0054E410(); virtual void vfn_0x1c_0054E410(); virtual void vfn_0x20_0054E410(); virtual void vfn_0x24_0054E410();
    virtual void vfn_0x28_0054E410(); virtual void vfn_0x2c_0054E410(); virtual void vfn_0x30_0054E410(); virtual void vfn_0x34_0054E410();
    virtual void vfn_0x38_0054E410(); virtual void vfn_0x3c_0054E410(); virtual void vfn_0x40_0054E410(); virtual void vfn_0x44_0054E410();
    virtual void vfn_0x48_0054E410(); virtual void vfn_0x4c_0054E410(); virtual void vfn_0x50_0054E410(); virtual void vfn_0x54_0054E410();
    virtual void vfn_0x58_0054E410(); virtual void vfn_0x5c_0054E410(); virtual void vfn_0x60_0054E410(); virtual void vfn_0x64_0054E410();
    virtual void vfn_0x68_0054E410(); virtual void vfn_0x6c_0054E410(); virtual void vfn_0x70_0054E410(); virtual void vfn_0x74_0054E410();
    virtual void vfn_0x78_0054E410();
    virtual bool HasFlag(int flag);                                         // +0x7c
    virtual void vfn_0x80_0054E410(); virtual void vfn_0x84_0054E410(); virtual void vfn_0x88_0054E410(); virtual void vfn_0x8c_0054E410();
    virtual void vfn_0x90_0054E410(); virtual void vfn_0x94_0054E410(); virtual void vfn_0x98_0054E410(); virtual void vfn_0x9c_0054E410();
    virtual void vfn_0xa0_0054E410(); virtual void vfn_0xa4_0054E410(); virtual void vfn_0xa8(); virtual void vfn_0xac_0054E410();
    virtual void vfn_0xb0_0054E410(); virtual void vfn_0xb4_0054E410(); virtual void vfn_0xb8_0054E410(); virtual void vfn_0xbc_0054E410();
    virtual cSC4ChainOccupant_0054E410 *GetNext();                                   // +0xc0
    virtual void vfn_0xc4_0054E410(); virtual void vfn_0xc8_0054E410(); virtual void vfn_0xcc_0054E410(); virtual void vfn_0xd0_0054E410();
    virtual void vfn_0xd4_0054E410(); virtual void vfn_0xd8_0054E410(); virtual void vfn_0xdc_0054E410(); virtual void vfn_0xe0_0054E410();
    virtual void vfn_0xe4_0054E410(); virtual void vfn_0xe8_0054E410(); virtual void vfn_0xec_0054E410(); virtual void vfn_0xf0_0054E410();
    virtual void vfn_0xf4_0054E410(); virtual void vfn_0xf8_0054E410(); virtual void vfn_0xfc_0054E410(); virtual void vfn_0x100_0054E410();
    virtual void vfn_0x104_0054E410(); virtual void vfn_0x108_0054E410(); virtual void vfn_0x10c_0054E410(); virtual void vfn_0x110_0054E410();
    virtual void vfn_0x114_0054E410(); virtual void vfn_0x118_0054E410(); virtual void vfn_0x11c_0054E410(); virtual void vfn_0x120_0054E410();
    virtual void vfn_0x124_0054E410(); virtual void vfn_0x128_0054E410(); virtual void vfn_0x12c_0054E410(); virtual void vfn_0x130_0054E410();
    virtual void vfn_0x134_0054E410(); virtual void vfn_0x138_0054E410(); virtual void vfn_0x13c_0054E410(); virtual void vfn_0x140_0054E410();
    virtual void vfn_0x144_0054E410(); virtual void vfn_0x148_0054E410(); virtual void vfn_0x14c_0054E410(); virtual void vfn_0x150_0054E410();
    virtual void vfn_0x154_0054E410(); virtual void vfn_0x158_0054E410(); virtual void vfn_0x15c_0054E410(); virtual void vfn_0x160_0054E410();
    virtual void vfn_0x164_0054E410(); virtual void vfn_0x168_0054E410(); virtual void vfn_0x16c_0054E410(); virtual void vfn_0x170_0054E410();
    virtual void vfn_0x174_0054E410(); virtual void vfn_0x178_0054E410(); virtual void vfn_0x17c_0054E410(); virtual void vfn_0x180_0054E410();
    virtual void vfn_0x184_0054E410(); virtual void vfn_0x188_0054E410(); virtual void vfn_0x18c_0054E410(); virtual void vfn_0x190_0054E410();
    virtual void vfn_0x194_0054E410(); virtual void vfn_0x198_0054E410(); virtual void vfn_0x19c_0054E410(); virtual void vfn_0x1a0_0054E410();
    virtual void vfn_0x1a4_0054E410(); virtual void vfn_0x1a8_0054E410(); virtual void vfn_0x1ac_0054E410(); virtual void vfn_0x1b0_0054E410();
    virtual void vfn_0x1b4_0054E410(); virtual void vfn_0x1b8_0054E410(); virtual void vfn_0x1bc_0054E410(); virtual void vfn_0x1c0_0054E410();
    virtual void vfn_0x1c4_0054E410(); virtual void vfn_0x1c8_0054E410(); virtual void vfn_0x1cc_0054E410(); virtual void vfn_0x1d0_0054E410();
    virtual void vfn_0x1d4_0054E410(); virtual void vfn_0x1d8_0054E410(); virtual void vfn_0x1dc_0054E410(); virtual void vfn_0x1e0_0054E410();
    virtual void vfn_0x1e4_0054E410(); virtual void vfn_0x1e8_0054E410(); virtual void vfn_0x1ec_0054E410(); virtual void vfn_0x1f0_0054E410();
    virtual void vfn_0x1f4_0054E410(); virtual void vfn_0x1f8_0054E410(); virtual void vfn_0x1fc_0054E410(); virtual void vfn_0x200_0054E410();
    virtual void vfn_0x204_0054E410(); virtual void vfn_0x208_0054E410(); virtual void vfn_0x20c_0054E410(); virtual void vfn_0x210_0054E410();
    virtual void vfn_0x214_0054E410(); virtual void vfn_0x218_0054E410(); virtual void vfn_0x21c_0054E410();
    virtual unsigned int GetEdges();                                        // +0x220
    virtual sOccupantCell_0054E410 *GetCell();                                       // +0x224
    virtual void vfn_0x228_0054E410(); virtual void vfn_0x22c_0054E410(); virtual void vfn_0x230_0054E410(); virtual void vfn_0x234_0054E410();
    virtual void vfn_0x238_0054E410(); virtual void vfn_0x23c_0054E410(); virtual void vfn_0x240_0054E410(); virtual void vfn_0x244_0054E410();
    virtual void vfn_0x248_0054E410(); virtual void vfn_0x24c_0054E410(); virtual void vfn_0x250_0054E410(); virtual void vfn_0x254_0054E410();
    virtual void vfn_0x258_0054E410(); virtual void vfn_0x25c_0054E410(); virtual void vfn_0x260_0054E410(); virtual void vfn_0x264_0054E410();
    virtual void vfn_0x268_0054E410(); virtual void vfn_0x26c_0054E410(); virtual void vfn_0x270_0054E410(); virtual void vfn_0x274_0054E410();
    virtual void vfn_0x278_0054E410(); virtual void vfn_0x27c_0054E410(); virtual void vfn_0x280_0054E410(); virtual void vfn_0x284_0054E410();
    virtual void vfn_0x288_0054E410(); virtual void vfn_0x28c_0054E410(); virtual void vfn_0x290_0054E410(); virtual void vfn_0x294_0054E410();
    virtual void vfn_0x298_0054E410(); virtual void vfn_0x29c_0054E410(); virtual void vfn_0x2a0_0054E410(); virtual void vfn_0x2a4_0054E410();
    virtual void vfn_0x2a8_0054E410(); virtual void vfn_0x2ac_0054E410(); virtual void vfn_0x2b0_0054E410(); virtual void vfn_0x2b4_0054E410();
    virtual cISC4FlowSimulator_0054E410 *GetSimulator_0054E410();                             // +0x2b8

    int GetId_0054E410() { return id; }
    bool HasRoom();

    char pad_0x04[0x1e0];
    int id;                                 // +0x1e4
};
#pragma code_seg(".text$0054E410")
bool cSC4ChainOccupant_0054E410::HasRoom()
{
    bool result = true;
    unsigned int count = 0;
    cSC4ChainOccupant_0054E410 *found = 0;
    cSC4ChainOccupant_0054E410 *occupant = this;
    cISC4FlowSimulator_0054E410 *simulator = GetSimulator_0054E410();
    if (simulator)
    {
        do
        {
            if (count >= 50 || !occupant->HasFlag(0x10) || !occupant->HasFlag(0x20))
                break;
            if (!occupant->HasFlag(0x01))
                ++count;
            if (occupant->GetOccupantType()->GetType() == 0xc7cc75f1 || occupant->GetOccupantType()->GetType() == 0x496e5783)
                found = occupant;
            occupant = occupant->GetNext();
        }
        while (occupant);
        if (found && count > 2)
        {
            double scale = simulator->GetScale(GetId_0054E410());
            sOccupantCell_0054E410 *cell = found->GetCell();
            if (cell)
            {
                float flow[4][4];
                int kind = g_b43cec_0054E410->GetTrafficNetwork()->GetTileInfoByNetwork(cell);
                float factor = simulator->vfn_0xa8(GetId_0054E410());
                simulator->GetFlow(cell, kind, GetId_0054E410(), factor, &flow[0][0]);
                unsigned int from = found->GetEdges();
                unsigned int to = found->GetEdges();
                double room = flow[(unsigned char)(from >> 8)][(unsigned char)to] * scale;
                room *= DAT_00a94d50_0054E410;
                if ((unsigned int)FloorToInt_0054E410(room) < count)
                    result = false;
            }
        }
    }
    return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
