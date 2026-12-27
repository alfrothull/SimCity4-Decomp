//@@block 00484330
#include <vector>

// bounds of a lot object as they lie in the object (see 0x00484850)
struct sObjectBounds_00484330
{
    float maxX, maxZ, minX, minZ;
};

// one object of the lot configuration (0x34 bytes)
struct LotConfigObject_00484330
{
    unsigned char type, value1, value2, value3;
    float posX, posY, posZ;                        // +0x04
    sObjectBounds_00484330 bounds;                          // +0x10
    int id;                                        // +0x20
    int value24;
    std::vector<int> iids;                         // +0x28
    LotConfigObject_00484330(const LotConfigObject_00484330 &other);              // 0x004788D0
    LotConfigObject_00484330 &operator=(const LotConfigObject_00484330 &other);
};

// one edge entry of the lot (4 bytes)
struct LotFence_00484330
{
    signed char value0, value1;
    signed char x, z;                              // tile
};

class cSC4LotConfiguration_00484330
{
public:
    char pad_0x00[0x20];
    unsigned char mWidth, mDepth;                  // +0x20, in tiles
    char pad_0x22[0x90 - 0x22];
    std::vector<LotConfigObject_00484330> mObjects;         // +0x90
    char pad_0x9c[0xb4 - 0x9c];
    std::vector<LotFence_00484330> mFences;                 // +0xb4
};

class cSC4WinLotConfigurationEditor_00484330
{
public:
    int RemoveObjectsOutsideLot();
private:
    void UpdateTitle_00484330();                            // 0x0047F0B0
    char pad_0x00[0x12c];
    bool mModified;                                // +0x12c
    char pad_0x12d[0x190 - 0x12d];
    cSC4LotConfiguration_00484330 *mLot;                    // +0x190
};

// an axis-aligned rectangle on the lot
struct LotRect_00484330
{
    float minX, minZ, maxX, maxZ;
    LotRect_00484330(float x0, float z0, float x1, float z1) : minX(x0), minZ(z0), maxX(x1), maxZ(z1) {}
    bool IsOutside(const LotRect_00484330 &other) const { return maxX < other.minX || minX > other.maxX || maxZ < other.minZ || minZ > other.maxZ; }
};

#pragma code_seg(".text$00484330")
int cSC4WinLotConfigurationEditor_00484330::RemoveObjectsOutsideLot()
{
    int removed = 0;
    if (!mLot->mObjects.empty())
    {
        const LotRect_00484330 lotRect_00484330(0.0f, 0.0f, (float)(mLot->mWidth * 16), (float)(mLot->mDepth * 16));
        std::vector<LotConfigObject_00484330>::iterator object = mLot->mObjects.begin();
        while (object != mLot->mObjects.end())
        {
            if ((object->type == 0 || object->type == 4 || object->type == 1)
                && lotRect_00484330.IsOutside(LotRect_00484330(object->bounds.minX, object->bounds.minZ, object->bounds.maxX, object->bounds.maxZ)))
            {
                object = mLot->mObjects.erase(object);
                ++removed;
            }
            else
                ++object;
        }
    }
    if (!mLot->mFences.empty())
    {
        std::vector<LotFence_00484330>::iterator fence = mLot->mFences.begin();
        while (fence != mLot->mFences.end())
        {
            if (fence->x > mLot->mWidth || fence->z > mLot->mDepth)
            {
                fence = mLot->mFences.erase(fence);
                ++removed;
            }
            else
                ++fence;
        }
    }
    if (removed)
    {
        mModified = true;
        UpdateTitle_00484330();
    }
    return removed;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
