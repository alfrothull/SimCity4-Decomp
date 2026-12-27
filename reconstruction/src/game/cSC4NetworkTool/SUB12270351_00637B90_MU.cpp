//@@block 00637B90
#include <vector>
struct HeightRange_00637B90 {
    float low, high;
    HeightRange_00637B90() {}
    HeightRange_00637B90(float l, float h) : low(l), high(h) {}
    void Include(const float &height)
    {
        if (height < low)
            low = height;
        else if (high < height)
            high = height;
    }
    void Clamp(const HeightRange_00637B90 &limits)
    {
        if (low < limits.low)
            low = limits.low;
        if (high > limits.high)
            high = limits.high;
        if (high < low && low - high <= 0.01f)
            high = low;
    }
    // the range between two heights given in any order
    void SetSpan(float a, const float &b)
    {
        if (a > b) { low = b; high = a; }
        else { high = b; low = a; }
    }
};
struct Plane_00637B90 { float a, b, c, d; };    // a*x + b*y + c*z + d = 0
struct NetworkCell_00637B90 {
    unsigned x, z;
    char pad_0x08[0x58 - 0x08];
    float cornerHeights[4];       // +0x58
    HeightRange_00637B90 allowed[4];       // +0x68
    HeightRange_00637B90 spans[4];         // +0x88
};
struct CellRun_00637B90 { unsigned first, last; int type; };
struct CellPosition_00637B90 { int x, z; };
extern const unsigned DAT_00aa8b30_00637B90[4];   // corner x offsets
extern const unsigned DAT_00aa8b20_00637B90[4];   // corner z offsets
struct cSC4NetworkTool_00637B90 {
    struct tImmovablePortion_00637B90 { int firstRun, lastRun, startHeight, endHeight; };
    char pad_0x00[0x54];
    std::vector<CellRun_00637B90> mRuns;              // +0x54
    std::vector<CellPosition_00637B90> mPositions;    // +0x60
    char pad_0x6c[0x78 - 0x6c];
    int mRunCount;               // +0x78
    char pad_0x7c[0x238 - 0x7c];
    float mCellSize;             // +0x238
    char pad_0x23c[0x2b0 - 0x23c];
    float mHeightTolerance;      // +0x2b0
    void FUN_00637780_00637B90(Plane_00637B90 *plane, int lowRun, int highRun, int lowHeight, int highHeight);
    NetworkCell_00637B90 *FUN_00633220_00637B90(int key);
    void ApplyPlaneConstraintToRegularCells(std::vector<tImmovablePortion_00637B90> &portions);
};
#pragma code_seg(".text$00637B90")
void cSC4NetworkTool_00637B90::ApplyPlaneConstraintToRegularCells(std::vector<tImmovablePortion_00637B90> &portions)
{
    int high = -1;
    bool valid = false;
    int lowHeight, highHeight;
    float scale;
    Plane_00637B90 plane;
    for (int i = 0; i < mRunCount; ++i)
    {
        if (mRuns[i].type != 0)
            continue;
        if (i > high || !valid)
        {
            int low = -1;
            high = 0x7fffffff;
            for (std::vector<tImmovablePortion_00637B90>::iterator it = portions.begin(); it != portions.end(); ++it)
            {
                if (it->lastRun < i && low < it->lastRun)
                {
                    low = it->lastRun;
                    lowHeight = it->endHeight;
                }
                if (it->firstRun > i && high > it->firstRun)
                {
                    high = it->firstRun;
                    highHeight = it->startHeight;
                }
            }
            if (low == -1)
            {
                low = i;
                lowHeight = 0;
            }
            if (high == 0x7fffffff)
            {
                high = mRunCount - 1;
                highHeight = 0;
            }
            FUN_00637780_00637B90(&plane, low, high, lowHeight, highHeight);
            if (plane.b == 0.0f)
                return;
            valid = true;
            scale = -1.0f / plane.b;
        }
        for (unsigned j = mRuns[i].first; j <= mRuns[i].last; ++j)
        {
            const CellPosition_00637B90 &position = mPositions[j];
            unsigned key = (position.z << 16) + position.x;
            NetworkCell_00637B90 *cell = FUN_00633220_00637B90(key);
            float *height = cell->cornerHeights;
            HeightRange_00637B90 *allowed = cell->allowed;
            for (int k = 0; k < 4; ++k, ++height, ++allowed)
            {
                float x = (float)(DAT_00aa8b30_00637B90[k] + cell->x) * mCellSize;
                float z = (float)(DAT_00aa8b20_00637B90[k] + cell->z) * mCellSize;
                float y = (x * plane.a + z * plane.c + plane.d) * scale;
                HeightRange_00637B90 limits(y - mHeightTolerance, y + mHeightTolerance);
                limits.Include(*height);
                allowed[0].Clamp(limits);
                allowed[4].SetSpan(y, *height);   // the spans follow the four allowed ranges
            }
        }
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
