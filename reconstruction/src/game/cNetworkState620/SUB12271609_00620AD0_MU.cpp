// flags: game
#include <map>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZUnknown.h"
#include "SC4DrawContext.h"

// a packed render state word and the mask of its valid bits (packed by 0x007D2B50)
struct cSC4PackedRenderState_00620AD0
{
	cSC4PackedRenderState_00620AD0() : low(0), high(0) {}
	uint32_t low, high;
};

// (class and default values as in the matched 0x007D5F10)
struct sTexCombiner_00620AD0                // 12 bytes, passed to 0x007D3030
{
	uint8_t rgbOperation, rgbFirst, rgbSecond, rgbThird;
	uint8_t alphaOperation, alphaFirst, alphaSecond, alphaThird;
	uint8_t rgbScale, alphaScale;
	uint16_t flags;
	sTexCombiner_00620AD0()
	{
		rgbOperation = 1;
		rgbFirst = 0;
		rgbSecond = 3;
		rgbThird = 1;
		alphaOperation = 1;
		alphaFirst = 0;
		alphaSecond = 3;
		alphaThird = 1;
		rgbScale = 0;
		alphaScale = 0;
		flags = 0;
	}
};

struct cUntexturedCell_00620AD0 { char data[0x68]; };   // nodes of 0x7c bytes
struct cTexturedCell_00620AD0 { char data[0x6c]; };     // nodes of 0x80 bytes

class cISC4ViewObject3D_00620AD0 : public cIGZUnknown
{
public:
	virtual bool Update_00620AD0(SC4DrawContext *context) = 0;   // 0x00620500 draws both cell maps
	virtual bool vfn_0x10_00620AD0(int, int, int, int) = 0;
};

class cSC4NetworkPreview_00620AD0 : public cISC4ViewObject3D_00620AD0, public cRZUnknown
{
public:
	cSC4NetworkPreview_00620AD0();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Update_00620AD0(SC4DrawContext *context);
	virtual bool vfn_0x10_00620AD0(int, int, int, int);
	virtual ~cSC4NetworkPreview_00620AD0();
private:
	cRZAutoRefCount<cIGZUnknown> mObject;      // +0x0c, created by Init
	std::multimap<unsigned long, cUntexturedCell_00620AD0> mUntexturedCells;   // +0x10
	std::multimap<unsigned long, cTexturedCell_00620AD0> mTexturedCells;       // +0x1c
	cSC4PackedRenderState_00620AD0 mUntexturedStates[2];                  // +0x28
	cSC4PackedRenderState_00620AD0 mTexturedStates[2];                    // +0x38
	sTexCombiner_00620AD0 mCombiner;                    // +0x48, passed to SetTexCombiner (0x007D3030) by DrawCells
	bool mInitialized_00620AD0;                         // +0x54
};

#pragma code_seg(".text$00620AD0")
cSC4NetworkPreview_00620AD0::cSC4NetworkPreview_00620AD0()
	: mInitialized_00620AD0(false)
{
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
