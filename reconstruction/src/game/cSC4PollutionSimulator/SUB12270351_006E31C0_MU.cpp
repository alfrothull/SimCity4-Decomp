#include "cISC4ZoneManager.h"
#define VFN4_006E31C0(a) virtual void vfn_##a##0(); virtual void vfn_##a##4(); virtual void vfn_##a##8(); virtual void vfn_##a##c();
class cISC4SimGridUint16_006E31C0
{
public:
	VFN4_006E31C0(0x0)
	virtual void vfn_0x10_006E31C0(); virtual void vfn_0x14_006E31C0(); virtual void vfn_0x18_006E31C0();
	virtual uint16_t GetCellValue(int cellX, int cellZ);  // +0x1c
	VFN4_006E31C0(0x2) VFN4_006E31C0(0x3) VFN4_006E31C0(0x4) VFN4_006E31C0(0x5)
	virtual void vfn_0x60_006E31C0(); virtual void vfn_0x64_006E31C0();
	virtual bool SetCellValue(int cellX, int cellZ, uint16_t value);   // +0x68
};
class cSC4PollutionSimulator_006E31C0
{
public:
	VFN4_006E31C0(0x0) VFN4_006E31C0(0x1) VFN4_006E31C0(0x2) VFN4_006E31C0(0x3) VFN4_006E31C0(0x4) VFN4_006E31C0(0x5) VFN4_006E31C0(0x6) VFN4_006E31C0(0x7) VFN4_006E31C0(0x8) VFN4_006E31C0(0x9) VFN4_006E31C0(0xa) VFN4_006E31C0(0xb)
	virtual void vfn_0xc0_006E31C0();
	virtual bool IsActiveLandfill_006E31C0(int cellX, int cellZ);  // +0xc4
	virtual void SetIsActiveLandfill(int cellX, int cellZ, bool active);   // +0xc8
private:
	char pad_0x04[0x20];
	cISC4ZoneManager *mZoneManager;                       // +0x24
	char pad_0x28[0x30];
	cISC4SimGridUint16_006E31C0 *mLandfillGrid;                    // +0x58, bit 15: active landfill
	char pad_0x5c[0x160];
	uint32_t mActiveLandfillCells;                        // +0x1bc
	char pad_0x1c0[0x4b];
	bool mLandfillChanged;                                // +0x20b
};

#pragma code_seg(".text$006E31C0")
void cSC4PollutionSimulator_006E31C0::SetIsActiveLandfill(int cellX, int cellZ, bool active)
{
	int zoneType = mZoneManager->GetZoneType(cellX, cellZ);
		if (active && zoneType != 14)
			return;
	bool wasActive = IsActiveLandfill_006E31C0(cellX, cellZ);
	if (active)
		{
			if (!wasActive)
			{
				uint16_t value = mLandfillGrid->GetCellValue(cellX, cellZ) | 0x8000;
				++mActiveLandfillCells;
				mLandfillGrid->SetCellValue(cellX, cellZ, value);
				mLandfillChanged = true;
			}
		}
		else if (wasActive)
		{
			uint16_t value = mLandfillGrid->GetCellValue(cellX, cellZ) & 0x7fff;
			if (mActiveLandfillCells > 0)
				--mActiveLandfillCells;
			mLandfillGrid->SetCellValue(cellX, cellZ, value);
			mLandfillChanged = true;
		}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
