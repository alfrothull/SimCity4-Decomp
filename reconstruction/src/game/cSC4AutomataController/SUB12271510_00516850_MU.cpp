// cSC4AutomataController_00516850::Init: takes the simulation's time source, places the controller at the centre of its lot (or at its
// occupant) and starts it.
#include "cRZAutoRefCount.h"
#include "gzcom.h"
#include "cS3DVector3.h"
#include "cISC4Lot.h"
#include "cISC4Occupant.h"

// Cell coordinates, both ends included.
struct cSC4CellRect_00516850
{
	int left, top, right, bottom;
	int Width() const { return right - left + 1; }
	int Height() const { return bottom - top + 1; }
};

class cISC4LotManager_00516850
{
public:
	virtual void vfn_0x00_00516850(); virtual void vfn_0x04_00516850(); virtual void vfn_0x08_00516850(); virtual void vfn_0x0c_00516850(); virtual void vfn_0x10_00516850();
	virtual void vfn_0x14_00516850(); virtual void vfn_0x18_00516850(); virtual void vfn_0x1c_00516850(); virtual void vfn_0x20_00516850(); virtual void vfn_0x24_00516850();
	virtual void vfn_0x28_00516850(); virtual void vfn_0x2c_00516850(); virtual void vfn_0x30_00516850(); virtual void vfn_0x34_00516850();
	virtual cISC4Lot *GetOccupantLot(cISC4Occupant *occupant);   // +0x38
};
class cISC4City_00516850
{
public:
	virtual void vfn_0x00_00516850(); virtual void vfn_0x04_00516850(); virtual void vfn_0x08_00516850(); virtual void vfn_0x0c_00516850(); virtual void vfn_0x10_00516850();
	virtual void vfn_0x14_00516850(); virtual void vfn_0x18_00516850(); virtual void vfn_0x1c_00516850(); virtual void vfn_0x20_00516850(); virtual void vfn_0x24_00516850();
	virtual void vfn_0x28_00516850(); virtual void vfn_0x2c_00516850(); virtual void vfn_0x30_00516850(); virtual void vfn_0x34_00516850(); virtual void vfn_0x38_00516850();
	virtual void vfn_0x3c_00516850(); virtual void vfn_0x40_00516850(); virtual void vfn_0x44_00516850(); virtual void vfn_0x48_00516850(); virtual void vfn_0x4c_00516850();
	virtual void vfn_0x50_00516850(); virtual void vfn_0x54_00516850(); virtual void vfn_0x58_00516850(); virtual void vfn_0x5c_00516850(); virtual void vfn_0x60_00516850();
	virtual void vfn_0x64_00516850(); virtual void vfn_0x68_00516850(); virtual void vfn_0x6c_00516850(); virtual void vfn_0x70_00516850(); virtual void vfn_0x74_00516850();
	virtual void vfn_0x78_00516850(); virtual void vfn_0x7c_00516850(); virtual void vfn_0x80_00516850();
	virtual cISC4LotManager_00516850 *GetLotManager();   // +0x84
	virtual void vfn_0x88_00516850(); virtual void vfn_0x8c_00516850(); virtual void vfn_0x90_00516850(); virtual void vfn_0x94_00516850(); virtual void vfn_0x98_00516850();
	virtual void vfn_0x9c_00516850(); virtual void vfn_0xa0_00516850(); virtual void vfn_0xa4_00516850(); virtual void vfn_0xa8_00516850(); virtual void vfn_0xac_00516850();
	virtual void vfn_0xb0_00516850(); virtual void vfn_0xb4_00516850(); virtual void vfn_0xb8_00516850(); virtual void vfn_0xbc_00516850();
	virtual cIGZUnknown *GetAutomataScriptSystem();   // +0xc0
	virtual void vfn_0xc4_00516850(); virtual void vfn_0xc8_00516850(); virtual void vfn_0xcc_00516850(); virtual void vfn_0xd0_00516850(); virtual void vfn_0xd4_00516850();
	virtual void vfn_0xd8_00516850(); virtual void vfn_0xdc_00516850(); virtual void vfn_0xe0_00516850(); virtual void vfn_0xe4_00516850(); virtual void vfn_0xe8_00516850();
	virtual void vfn_0xec_00516850(); virtual void vfn_0xf0_00516850(); virtual void vfn_0xf4_00516850(); virtual void vfn_0xf8_00516850(); virtual void vfn_0xfc_00516850();
	virtual void vfn_0x100_00516850(); virtual void vfn_0x104_00516850(); virtual void vfn_0x108_00516850(); virtual void vfn_0x10c_00516850(); virtual void vfn_0x110_00516850();
	virtual void vfn_0x114_00516850(); virtual void vfn_0x118_00516850(); virtual void vfn_0x11c_00516850(); virtual void vfn_0x120_00516850(); virtual void vfn_0x124_00516850();
	virtual void vfn_0x128_00516850(); virtual void vfn_0x12c_00516850(); virtual void vfn_0x130_00516850(); virtual void vfn_0x134_00516850(); virtual void vfn_0x138_00516850();
	virtual void vfn_0x13c_00516850(); virtual void vfn_0x140_00516850(); virtual void vfn_0x144_00516850(); virtual void vfn_0x148_00516850(); virtual void vfn_0x14c_00516850();
	virtual void vfn_0x150_00516850(); virtual void vfn_0x154_00516850(); virtual void vfn_0x158_00516850(); virtual void vfn_0x15c_00516850(); virtual void vfn_0x160_00516850();
	virtual void vfn_0x164_00516850(); virtual void vfn_0x168_00516850(); virtual void vfn_0x16c_00516850(); virtual void vfn_0x170_00516850(); virtual void vfn_0x174_00516850();
	virtual void vfn_0x178_00516850(); virtual void vfn_0x17c_00516850(); virtual void vfn_0x180_00516850(); virtual void vfn_0x184_00516850();
	virtual bool LocationIsInBounds(float x, float z);   // +0x188
};
class cISTETerrain_00516850
{
public:
	virtual void vfn_0x00_00516850(); virtual void vfn_0x04_00516850(); virtual void vfn_0x08_00516850(); virtual void vfn_0x0c_00516850(); virtual void vfn_0x10_00516850();
	virtual void vfn_0x14_00516850(); virtual void vfn_0x18_00516850(); virtual void vfn_0x1c_00516850(); virtual void vfn_0x20_00516850(); virtual void vfn_0x24_00516850();
	virtual void vfn_0x28_00516850(); virtual void vfn_0x2c_00516850(); virtual void vfn_0x30_00516850();
	virtual float GetAltitude(float x, float z);   // +0x34
};
extern cISC4City_00516850 *gCity_00516850;          // 0x00B43CEC
extern cISTETerrain_00516850 *gTerrain_00516850;    // 0x00B43CF4
extern float DAT_00b227cc_00516850;    // 0x00B227CC

class cSC4AutomataController_00516850
{
public:
	virtual void vfn_0x00_00516850(); virtual void vfn_0x04_00516850(); virtual void vfn_0x08_00516850(); virtual void vfn_0x0c_00516850(); virtual void vfn_0x10_00516850();
	virtual void vfn_0x14_00516850(); virtual void vfn_0x18_00516850(); virtual void vfn_0x1c_00516850(); virtual void vfn_0x20_00516850(); virtual void vfn_0x24_00516850();
	virtual void vfn_0x28_00516850(); virtual void vfn_0x2c_00516850();
	virtual bool CheckFlag_00516850(int flag);   // +0x30
	virtual void vfn_0x34_00516850(); virtual void vfn_0x38_00516850(); virtual void vfn_0x3c_00516850(); virtual void vfn_0x40_00516850(); virtual void vfn_0x44_00516850();
	virtual void Activate_00516850(int enabled);   // +0x48
	virtual void vfn_0x4c_00516850(); virtual void vfn_0x50_00516850(); virtual void vfn_0x54_00516850(); virtual void vfn_0x58_00516850(); virtual void vfn_0x5c_00516850();
	virtual void vfn_0x60_00516850();
	virtual void vfn_0x64_00516850();   // +0x64
	bool Init();
	void PlaySound_00516850(int on);       // 0x00515770

private:
	int field_0x04;
	bool mInitialized;            // +0x08
	cISC4Occupant *mOccupant;     // +0x0c
	int field_0x10;
	cS3DVector3 mPosition;        // +0x14
	int field_0x20;
	bool field_0x24, field_0x25, field_0x26, field_0x27;
	char pad_0x28[0x24];
	cRZAutoRefCount<cIGZUnknown> mScriptSystem;   // +0x4c
};

#pragma code_seg(".text$00516850")
bool cSC4AutomataController_00516850::Init()
{
	if (!mInitialized)
	{
		mInitialized = true;
		field_0x27 = false;
		field_0x25 = false;
		field_0x26 = false;
		field_0x24 = false;
		mScriptSystem = gCity_00516850->GetAutomataScriptSystem();
		if (CheckFlag_00516850(0x20))
		{
			cISC4LotManager_00516850 *lots = gCity_00516850->GetLotManager();
			cISC4Lot *lot;
			if (lots && mOccupant && (lot = lots->GetOccupantLot(mOccupant)) != 0)
			{
				cSC4CellRect_00516850 bounds;
				lot->GetBoundingRect(reinterpret_cast<SC4Rect<int32_t> &>(bounds));
				float width = bounds.Width() * 16, depth = bounds.Height() * 16;
				width *= 0.5f;
				depth *= 0.5f;
				mPosition[0] = width + bounds.left * 16;
				mPosition[2] = depth + bounds.top * 16;
				if (gCity_00516850->LocationIsInBounds(mPosition[0], mPosition[2]))
					mPosition[1] = gTerrain_00516850->GetAltitude(mPosition[0], mPosition[2]);
				else if (mOccupant)
				{
					cS3DVector3 position(DAT_00b227cc_00516850, DAT_00b227cc_00516850, DAT_00b227cc_00516850);
					mOccupant->GetPosition(&position);
					mPosition[1] = position.y;
				}
				else
					mPosition[1] = 0;
			}
			else if (mOccupant)
				mOccupant->GetPosition(&mPosition);
		}
		Activate_00516850(1);
		vfn_0x64_00516850();
		PlaySound_00516850(1);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
