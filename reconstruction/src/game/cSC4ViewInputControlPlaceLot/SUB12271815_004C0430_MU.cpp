//@@block 004C0430
#include <string>
#include <vector>
#include <hash_set>
#include "cRZString.h"
#include "cS3DVector3.h"
#include "cRZAutoRefCount.h"

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class cIGZUnknown_004C0430
{
public:
    virtual bool QueryInterface(uint32_t riid, void **object);
    virtual uint32_t AddRef();
    virtual uint32_t Release();
};
class cSC4ViewInputControl_004C0430
{
public:
    cSC4ViewInputControl_004C0430();                        // 0x005FB320
    virtual bool QueryInterface(uint32_t riid, void **object);
private:
    char pad_0x04[0x24];
};
class cIGZMessage2_004C0430;
class cIGZMessageTarget_004C0430 : public cIGZUnknown_004C0430             // vtable 0x00A81174, 4 slots
{
public:
    virtual bool DoMessage(cIGZMessage2_004C0430 *message);
};

class cSC4LocalGridHelper_004C0430                          // one pointer, cleared by its constructor
{
public:
    cSC4LocalGridHelper_004C0430();                         // 0x005FB290
private:
    void *mObject;
};

extern float gZero_004C1740;                                // 0x00B2183C
struct tCellRect_004C0430
{
    int left, top, right, bottom;
    tCellRect_004C0430(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
};
class cSC4Material_004C0430
{
public:
    uint32_t Release();                            // 0x008090E0
};
struct cPreviewProp_004C0430
{
	cPreviewProp_004C0430() : position(gZero_004C1740) { }
    uint8_t orientation;
    cS3DVector3 position;
    cIGZUnknown_004C0430 *occupant;
};
typedef std::vector<cRZAutoRefCount<cIGZUnknown_004C0430> > EffectVector_004C0430;

// Members as in the matched functions 0x004C0680, 0x004C1740, 0x004C2660 and 0x004C3300. The destructor 0x004BF9E0 frees the
// four vectors, the hash set, the strings and the smart pointers; 0x004C0300 releases +0x4c and +0x68 as plain pointers.
class cSC4ViewInputControlPlaceLot_004C0430 : public cSC4ViewInputControl_004C0430, public cIGZMessageTarget_004C0430
{
public:
    cSC4ViewInputControlPlaceLot_004C0430(uint32_t mode, uint32_t lotID, uint32_t buildingID, bool flag);
    virtual bool QueryInterface(uint32_t riid, void **object);
    virtual bool DoMessage(cIGZMessage2_004C0430 *message);
private:
    uint32_t mMode;                                // +0x2c, 0: place a lot, otherwise a building
    uint32_t mLotID, mBuildingID;                  // +0x30
    int mOrientation, mPlacedOrientation, mShownOrientation;   // +0x38
    int mCursorX, mCursorY;                        // +0x44
    cIGZUnknown_004C0430 *mpLotConfigurations;        // +0x4c
    bool mFlag50;
    std::hash_set<uint32_t> mLotIDs;               // +0x54
    cIGZUnknown_004C0430 *mpBuildings;    // +0x68
    std::vector<uint32_t> mBuildingIDs;           // +0x6c
    tCellRect_004C0430 mHoverCells;                         // +0x78
    cS3DVector3 mShownPosition;                    // +0x88
    bool mShownPlaceable, mShownState;             // +0x94
    cRZString mToolTip;                            // +0x98
    cSC4LocalGridHelper_004C0430 mGridHelper;               // +0xac
    cRZString mInactiveEffect, mBuildingEffect;    // +0xb0
    cRZAutoRefCount<cIGZUnknown_004C0430> mRadiusEffect, mFootprintEffect, mArrowEffect, mBuilding;   // +0xd8
    EffectVector_004C0430 mBuildingEffects, mCoverageEffects;           // +0xe8
    cRZAutoRefCount<cSC4Material_004C0430> mFootprint;      // +0x100
    float mFootprintSize;                          // +0x104
    uint8_t mBuildingOrientation;                  // +0x108
    cS3DVector3 mBuildingPosition;                 // +0x10c
    bool mEffectShown;                             // +0x118
    float mStrength, mRadius;                      // +0x11c
    uint32_t mCoverageCategories;                  // +0x124
    __int64 mLotCost;                              // +0x128, -100000: not computed yet
    __int64 mValue130;                             // not set here
    __int64 mCost;                                 // +0x138
    int mPushedView;                               // +0x140, for cISC4ViewManager::PushView/PopView, 0: none
    std::vector<cPreviewProp_004C0430> mProps;              // +0x144
    bool mIsNetworkLot;                            // +0x150
    int mMaxCount;                                 // +0x154
};

#pragma code_seg(".text$004C0430")
cSC4ViewInputControlPlaceLot_004C0430::cSC4ViewInputControlPlaceLot_004C0430(uint32_t mode, uint32_t lotID, uint32_t buildingID, bool flag) : mMode(mode), mLotID(lotID), mBuildingID(buildingID), mOrientation(0), mPlacedOrientation(0), mShownOrientation(-1), mCursorX(0), mCursorY(0), mpLotConfigurations(0), mFlag50(flag), mpBuildings(0), mHoverCells(0, 0, -1, -1), mShownPosition(0.0f, -3.4028235e38f, 0.0f), mShownPlaceable(false), mShownState(false), mFootprintSize(0.0f), mBuildingOrientation(0), mBuildingPosition(gZero_004C1740), mEffectShown(false), mStrength(0.0f), mRadius(0.0f), mCoverageCategories(0), mLotCost(-100000), mCost(-100000), mPushedView(0), mIsNetworkLot(false), mMaxCount(1000) {
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
