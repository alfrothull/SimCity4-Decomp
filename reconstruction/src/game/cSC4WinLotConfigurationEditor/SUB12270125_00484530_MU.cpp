#include <vector>

struct LotRect_00484530
{
    float minX, minZ, maxX, maxZ;
    LotRect_00484530() {}
    LotRect_00484530(const LotRect_00484530 &other)
    {
        minX = 0; minZ = 0; maxX = 0; maxZ = 0;
        minX = other.minX; minZ = other.minZ; maxX = other.maxX; maxZ = other.maxZ;
    }
};
// one object of the lot configuration (0x34 bytes)
struct LotConfigObject_00484530
{
    unsigned char type, value1, value2, value3;
    float posX, posY, posZ;                        // +0x04
    LotRect_00484530 bounds;                                // +0x10
    int id;                                        // +0x20
    int value24;
    std::vector<int> iids;                         // +0x28
    LotConfigObject_00484530(int objectID) : id(objectID)
    {
        type = 3; value1 = 0; value2 = 0; value3 = 0;
        posX = 0; posY = 0; posZ = 0;
        bounds.maxX = 0; bounds.maxZ = 0; bounds.minX = 0; bounds.minZ = 0;
    }
    // 0x004788D0 (not byte-verified here), visible: the binary loads mLot (0x48458F) after the argument of the constructor
    // although this function gets the address of the new object
    LotConfigObject_00484530(const LotConfigObject_00484530 &other)
        : type(other.type), value1(other.value1), value2(other.value2), value3(other.value3),
          posX(other.posX), posY(other.posY), posZ(other.posZ), bounds(other.bounds),
          id(other.id), value24(other.value24), iids(other.iids)
    {
    }
    LotConfigObject_00484530 &operator=(const LotConfigObject_00484530 &other);
};

// one edge entry of the lot (4 bytes)
struct LotFence_00484530
{
    signed char value0, value1;
    signed char x, z;                              // tile
};

class cSC4LotConfiguration_00484530
{
public:
    char pad_0x00[0x20];
    unsigned char mWidth, mDepth;                  // +0x20, in tiles
    char pad_0x22[0x90 - 0x22];
    std::vector<LotConfigObject_00484530> mObjects;         // +0x90
    char pad_0x9c[0xb4 - 0x9c];
    std::vector<LotFence_00484530> mFences;                 // +0xb4
};

class cSC4WinLotConfigurationEditor_00484530
{
public:
    void SetSpecialObject(int objectID, bool add);
private:
    void UpdateTitle_00484530();                            // 0x0047F0B0
    char pad_0x00[0x12c];
    bool mModified;                                // +0x12c
    char pad_0x12d[0x190 - 0x12d];
    cSC4LotConfiguration_00484530 *mLot;                    // +0x190
};

#pragma code_seg(".text$00484530")
void cSC4WinLotConfigurationEditor_00484530::SetSpecialObject(int objectID, bool add)
{
    for (int i = 0, count = mLot->mObjects.size(); i < count; ++i)
    {
        if (mLot->mObjects[i].type == 3)
        {
            if (add)
            {
                if (mLot->mObjects[i].id == objectID)
                    return;
                mLot->mObjects.erase(mLot->mObjects.begin() + i);
                break;
            }
            mLot->mObjects.erase(mLot->mObjects.begin() + i);
            return;
        }
    }
    if (add)
        mLot->mObjects.push_back(LotConfigObject_00484530(objectID));
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
