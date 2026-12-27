// flags: o2
// Class and member names are inferred. The mask value is one byte: the callee chain
// 005E5130 -> 005E4FA0 compares it with the byte cells of the source grid.
typedef unsigned char uint8_t;
typedef unsigned __int64 uint64_t;

class cRZTimer_0069ED30 {
public:
    cRZTimer_0069ED30(int mode);
    ~cRZTimer_0069ED30();
    void Restart();
    int mode;
    uint64_t start;
    uint64_t total;
};

class cISC4ByteGrid_0069ED30;

class cISC4MaskSource_0069ED30 {
public:
    virtual void vfn_0x00_0069ED30(); virtual void vfn_0x04_0069ED30(); virtual void vfn_0x08_0069ED30(); virtual void vfn_0x0c_0069ED30();
    virtual void vfn_0x10_0069ED30(); virtual void vfn_0x14_0069ED30(); virtual void vfn_0x18_0069ED30(); virtual void vfn_0x1c_0069ED30();
    virtual void vfn_0x20_0069ED30(); virtual void vfn_0x24_0069ED30(); virtual void vfn_0x28_0069ED30(); virtual void vfn_0x2c_0069ED30();
    virtual void vfn_0x30_0069ED30(); virtual void vfn_0x34_0069ED30(); virtual void vfn_0x38_0069ED30(); virtual void vfn_0x3c_0069ED30();
    virtual void vfn_0x40_0069ED30(); virtual void vfn_0x44_0069ED30(); virtual void vfn_0x48_0069ED30(); virtual void vfn_0x4c_0069ED30();
    virtual void vfn_0x50_0069ED30(); virtual void vfn_0x54_0069ED30(); virtual void vfn_0x58_0069ED30(); virtual void vfn_0x5c_0069ED30();
    virtual void vfn_0x60_0069ED30(); virtual void vfn_0x64_0069ED30(); virtual void vfn_0x68_0069ED30(); virtual void vfn_0x6c_0069ED30();
    virtual void vfn_0x70_0069ED30(); virtual void vfn_0x74_0069ED30(); virtual void vfn_0x78_0069ED30(); virtual void vfn_0x7c_0069ED30();
    virtual void vfn_0x80_0069ED30(); virtual void vfn_0x84_0069ED30(); virtual void vfn_0x88_0069ED30(); virtual void vfn_0x8c_0069ED30();
    virtual void vfn_0x90_0069ED30(); virtual void vfn_0x94_0069ED30(); virtual void vfn_0x98_0069ED30(); virtual void vfn_0x9c_0069ED30();
    virtual void vfn_0xa0_0069ED30();
    virtual cISC4ByteGrid_0069ED30 *GetGrid();             // 0xa4
    virtual uint8_t GetCellValue(int group, int kind); // 0xa8
};

void __cdecl BuildMask_0069ED30(cISC4ByteGrid_0069ED30 *mask, cISC4ByteGrid_0069ED30 *source, uint8_t value); // 005E5130

class cSC4SimStepper_0069ED30 {
public:
    void Step(int ticks);

    char pad_0x00[0x14];
    cISC4MaskSource_0069ED30 *source;     // 0x14
    char pad_0x18[8];
    bool resetRequested;         // 0x20
    int state;                   // 0x24
    char pad_0x28[0xc];
    cISC4ByteGrid_0069ED30 *firstMask;    // 0x34
    cISC4ByteGrid_0069ED30 *secondMask;   // 0x38
};

#pragma code_seg(".text$0069ED30")
void cSC4SimStepper_0069ED30::Step(int ticks)
{
    cRZTimer_0069ED30 timer(4);
    timer.Restart();
    switch (state) {
    case 3:
        if (resetRequested) {
            resetRequested = false;
            state = 0;
        }
        break;
    case 0:
        state = 1;
        // fall through
    case 1:
        BuildMask_0069ED30(firstMask, source->GetGrid(), source->GetCellValue(3, 2));
        state = 2;
        break;
    case 2:
        BuildMask_0069ED30(secondMask, source->GetGrid(), source->GetCellValue(3, 3));
        state = 3;
        break;
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
