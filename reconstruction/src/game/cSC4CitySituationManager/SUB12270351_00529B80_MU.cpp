#include <hash_map>
#include <hash_set>
#include "cS3DVector3.h"
#include "cRZAutoRefCount.h"
#include "cISC4City.h"
#include "cISC4EffectsManager.h"
#include "gzcom.h"

// cRZAutoRefCount.h with an operator=(T *) that reads the old pointer only after the compare (as in 00563970 and 00416030)

#define V4_00529B80(n) virtual void vfn_0x##n##0(); virtual void vfn_0x##n##4(); virtual void vfn_0x##n##8(); virtual void vfn_0x##n##c();

extern float kUnsetCoordinate_00529B80;                            // 0x00B227E0

template <class T> struct SC4Rect_00529B80
{
	T left, top, right, bottom;
	SC4Rect_00529B80(T left_, T top_, T right_, T bottom_) : left(left_), top(top_), right(right_), bottom(bottom_) {}
};
class cISC4VisualEffect_00529B80 : public cIGZUnknown
{
public:
	virtual bool Start(int transition);                   // +0x0c
	virtual bool Stop(int transition);                    // +0x10
	virtual void vfn_0x14_00529B80(); virtual void vfn_0x18_00529B80(); virtual void vfn_0x1c_00529B80();
	V4_00529B80(2)
	virtual void SetFloatParams_00529B80(uint32_t id, const float *values, uint32_t count);   // +0x30
	// inline member (name inferred): the vtable is loaded before the four integers are converted (0x00529DDD)
	void SetArea(const SC4Rect_00529B80<int> &area)
	{
		SC4Rect_00529B80<float> bounds((float)area.left, (float)area.top, (float)area.right, (float)area.bottom);
		SetFloatParams_00529B80(0xc, &bounds.left, 4);
	}
};
extern cISC4EffectsManager *gEffectsManager_00529B80;              // 0x00B43D1C
extern const char *kWaterCellShrinkEffect_00529B80;                // 0x00B09AEC, "mission_selection_water_yellow_shrink"
extern const char *kCellShrinkEffect_00529B80;                     // 0x00B09AE4, "mission_selection_yellow_shrink"

extern cISC4City *gCity_00529B80;                                  // 0x00B43CEC

struct sPercent_00529B80
{
	float v;
	sPercent_00529B80() {}
};
// slot names from cSC4CitySituationAdvice (vtable 0x00A845B8)
class cISC4CitySituationAdvice_00529B80 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00529B80();
	V4_00529B80(1) V4_00529B80(2) V4_00529B80(3) V4_00529B80(4) V4_00529B80(5) V4_00529B80(6) V4_00529B80(7) V4_00529B80(8)
	virtual int GetCoverageType();                         // +0x90
	virtual void vfn_0x94_00529B80(); virtual void vfn_0x98_00529B80(); virtual void vfn_0x9c_00529B80();
	V4_00529B80(a)
	virtual uint32_t GetCoverageSuccessCount();           // +0xb0
	virtual sPercent_00529B80 GetCoverageSuccessPct();             // +0xb4
	virtual void vfn_0xb8_00529B80(); virtual void vfn_0xbc_00529B80();
	V4_00529B80(c)
	virtual float GetActiveRadius();                      // +0xd0
};
struct cDispatchIndicator_00529B80;
class cSC4DispatchVehicleView_00529B80
{
public:
	void FlashIndicator(cDispatchIndicator_00529B80 *indicator, bool flash, float period);   // 0x0046BF00
};

struct cCellKey_00529B80
{
	uint16_t x, z;
	cCellKey_00529B80(uint16_t x_, uint16_t z_) : x(x_), z(z_) {}
	bool operator==(const cCellKey_00529B80 &other) const { return x == other.x && z == other.z; }
};
struct cCellKeyHash_00529B80
{
	size_t operator()(const cCellKey_00529B80 &key) const { return (key.z << 16) | key.x; }
};
typedef std::hash_set<cCellKey_00529B80, cCellKeyHash_00529B80> CellSet_00529B80;
typedef std::hash_map<cCellKey_00529B80, cRZAutoRefCount<cISC4VisualEffect_00529B80>, cCellKeyHash_00529B80> CellEffectMap_00529B80;

class cSC4CitySituationManager_00529B80
{
public:
	int CheckCellCoverageSuccess(uint32_t deltaTime);
	float GetDistanceToTarget_00529B80(int target);                // 0x00526A20
	float GetFlashPeriod_00529B80(float distance);                 // 0x00524660
	bool GetActivePosition_00529B80(cS3DVector3 *position);        // 0x005256E0
	void UpdateCoverageTarget_00529B80();                          // 0x00529560
	void HandleStatusChanged_00529B80(int status);                 // 0x00524C40
private:
	char pad_0x000[0x9f4];
	cISC4CitySituationAdvice_00529B80 *mSituation;                 // +0x9f4
	char pad_0x9f8[0x34];
	cSC4DispatchVehicleView_00529B80 *mVehicleView;                // +0xa2c
	cDispatchIndicator_00529B80 *mIndicator;                       // +0xa30
	char pad_0xa34[0x14];
	int mStatus;                                          // +0xa48
	char pad_0xa4c[0x5c];
	CellSet_00529B80 mUncoveredCells;                              // +0xaa8
	uint32_t mCoveredCellCount;                           // +0xabc
	uint32_t mDefaultCellCount;                           // +0xac0
	CellEffectMap_00529B80 mCellEffects;                           // +0xac4
};

#pragma code_seg(".text$00529B80")
int cSC4CitySituationManager_00529B80::CheckCellCoverageSuccess(uint32_t deltaTime)
{
	int status = mStatus;
	if (mVehicleView && mIndicator)
	{
		float period = GetFlashPeriod_00529B80(GetDistanceToTarget_00529B80(0));
		mVehicleView->FlashIndicator(mIndicator, true, period);
	}

	cISC4City *city = gCity_00529B80;
	cS3DVector3 position(kUnsetCoordinate_00529B80, kUnsetCoordinate_00529B80, kUnsetCoordinate_00529B80);
	float radius = mSituation->GetActiveRadius();
	int minX, minZ, maxX, maxZ;
	if (GetActivePosition_00529B80(&position))
	{
		city->PositionToCell(position.x - radius, position.z - radius, minX, minZ);
		city->PositionToCell(position.x + radius, position.z + radius, maxX, maxZ);
		for (int z = minZ; z <= maxZ; ++z)
		{
			for (int x = minX; x <= maxX; ++x)
			{
				cCellKey_00529B80 key(x, z);
				if (mUncoveredCells.count(key) > 0)
				{
					CellEffectMap_00529B80::iterator it = mCellEffects.find(key);
					if (it != mCellEffects.end())
					{
						cRZAutoRefCount<cISC4VisualEffect_00529B80> &effect = (*it).second;
						effect->Stop(1);
						effect = 0;
						cISC4EffectsManager *effectsManager = gEffectsManager_00529B80;
						const char *effectName;
						if (mSituation->GetCoverageType() == 6)
							effectName = kWaterCellShrinkEffect_00529B80;
						else
							effectName = kCellShrinkEffect_00529B80;
						if (effectsManager && effectsManager->CreateVisualEffect(effectName, reinterpret_cast<cISC4VisualEffect **>(effect.AsPPVoid())))
						{
							// the binary builds the four integers next to each other (0x00529DDF)
							SC4Rect_00529B80<int> cell(key.x, key.z, key.x + 1, key.z + 1);
							effect->SetArea(cell);
							effect->Start(0);
						}
					}
					mUncoveredCells.erase(key);
					++mCoveredCellCount;
				}
			}
		}

		uint32_t requiredCells = mSituation->GetCoverageSuccessCount();
		if (!requiredCells)
			requiredCells = mDefaultCellCount;
		mSituation->GetCoverageSuccessPct();
		if (mCoveredCellCount >= requiredCells)
			status = 1;
		else
			UpdateCoverageTarget_00529B80();
	}
	HandleStatusChanged_00529B80(status);
	return status;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
