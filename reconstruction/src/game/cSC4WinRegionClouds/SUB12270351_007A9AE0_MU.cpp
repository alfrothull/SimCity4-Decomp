#include <list>
#include "cRZTimer.h"
#include "cRZRandom.h"
class cGZWin
{
public:
    cGZWin();
    virtual ~cGZWin();
    unsigned int SetFlag(unsigned int flag, bool on);
    char pad_0x4[0xd4];
};
class cGDTexture_007A9AE0
{
public:
    int AddRef();
    int Release();
};
// Smart pointer whose one constructor serves as the default constructor too.
template <class T> class cRZAutoRefCount
{
public:
    cRZAutoRefCount(T *object = 0) : p(object)
    {
        if (p)
            p->AddRef();
    }
    ~cRZAutoRefCount()
    {
        if (p)
            p->Release();
    }
    T *p;
};
struct Cloud_007A9AE0
{
    char pad_0x0[0x18];   // TODO(layout): fields not needed here, the list node is 0x20 bytes
};
class cSC4WinRegionClouds_007A9AE0 : public cGZWin
{
public:
    cSC4WinRegionClouds_007A9AE0();
    virtual ~cSC4WinRegionClouds_007A9AE0();
    cRZTimer timer;             // +0xd8
    float field_0xf0_007A9AE0;
    float field_0xf4_007A9AE0;
    char pad_0xf8[0x18];
    unsigned char field_0x110_007A9AE0;
    unsigned char field_0x111_007A9AE0;
    std::list<Cloud_007A9AE0> clouds;    // +0x114
    cRZAutoRefCount<cGDTexture_007A9AE0> textures[4];   // +0x118
    cRZRandom random;           // +0x128
};
#pragma code_seg(".text$007A9AE0")
cSC4WinRegionClouds_007A9AE0::cSC4WinRegionClouds_007A9AE0()
    : timer(4), field_0xf0_007A9AE0(0.0f), field_0xf4_007A9AE0(0.0f), field_0x110_007A9AE0(0x20), field_0x111_007A9AE0(0x40), random(-1)
{
    timer.SetUnits(4);
    SetFlag(0x10000, false);
    SetFlag(0x200000, true);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
