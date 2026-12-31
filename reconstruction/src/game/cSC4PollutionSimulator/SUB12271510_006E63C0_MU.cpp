#include <vector>
#include "gzcom.h"
#include "cRZRandom.h"
#include "cS3DTransform.h"
#include "cISC4City.h"
#include "cISC4EffectsManager.h"
#include "cISC4VisualEffect.h"
#include "cISTETerrain.h"

// changeFlags_006E63C0: 1 = translated, 2 = scaled

struct cCellRect_006E63C0
{
	int32_t left, top, right, bottom;
	int32_t GetWidth() const { return right - left + 1; }
};

// Visits the cells of a rectangle in random order.
class cRandomCellIterator_006E63C0
{
public:
	void Reset(bool reshuffle);   // 0x0049D1C0

	// Body of 0x0049CB10, compiles to the bytes of the binary; used as in 006EE110 and 006F6A70.
	// The body is visible here: with a declaration only, cl keeps the tract coordinates in memory (tested: 0.526).
	bool GetNext(int32_t *x, int32_t *z)
	{
		if (mState == 2)
			return false;
		if (!mbUseStep)
		{
			int32_t size = mCells.size();
			if (mIndex < size)
			{
				uint16_t cell = mCells[mIndex++];
				*x = (uint8_t)(cell >> 8);
				*z = (uint8_t)cell;
				if (mIndex == size)
					mState = 2;
				return true;
			}
		}
		else if (++mIndex <= mCellCount)
		{
			mCurrent = (mStep + mCurrent) % mCellCount;
			*x = mCurrent % mRect.GetWidth() + mRect.left;
			*z = mCurrent / mRect.GetWidth() + mRect.top;
			if (mIndex == mCellCount)
				mState = 2;
			return true;
		}
		mState = 2;
		return false;
	}

private:
	uint8_t mState;                 // 2 = finished
	bool mbUseStep;                 // too many cells for the list
	bool mbRectChanged;
	cCellRect_006E63C0 mRect;                // +0x04
	int32_t mCellCount;             // +0x14
	std::vector<uint16_t> mCells;   // +0x18
	int32_t mIndex;                 // +0x24
	int32_t mCurrent;               // +0x28
	int32_t mStep;                  // +0x2C
};

extern cRZRandomSuper gRandom_006E63C0;   // 0x00B49BD0

class cSC4ResponseCurve_006E63C0
{
public:
	float GetOutputValue(float input); // 0x005F4250
};
extern cSC4ResponseCurve_006E63C0 *gWaterEffectCurve_006E63C0;     // 0x00B49BB0
extern cSC4ResponseCurve_006E63C0 *gAirEffectCurve_006E63C0;       // 0x00B49BB4
extern cSC4ResponseCurve_006E63C0 *gRadiationEffectCurve_006E63C0; // 0x00B49BB8
extern cSC4ResponseCurve_006E63C0 *gGarbageEffectCurve_006E63C0; // 0x00B49BBC

extern cISC4City *gCity_006E63C0;   // 0x00B43CEC

extern cISTETerrain *gTerrain_006E63C0;   // 0x00B43CF4

class cISC4ShortGrid_006E63C0
{
public:
	virtual void vfn_0x00_006E63C0(); virtual void vfn_0x04_006E63C0(); virtual void vfn_0x08_006E63C0(); virtual void vfn_0x0C_006E63C0();
	virtual void vfn_0x10_006E63C0(); virtual void vfn_0x14_006E63C0(); virtual void vfn_0x18_006E63C0();
	virtual int16_t GetValue(int32_t x, int32_t z);   // +0x1C
};

struct sWorstCell_006E63C0
{
	int16_t x, z;
	uint32_t level;
};

class cSC4PollutionSimulator_006E63C0
{
public:
	void UpdatePollutionVisualEffect();
private:
	uint8_t pad_0x0[0x18];
	cISC4City *mCity;                                    // +0x18
	uint8_t pad_0x1C[0x38 - 0x1c];
	cISC4EffectsManager *mEffectsManager;                // +0x38
	uint8_t pad_0x3C[0x4c - 0x3c];
	cISC4ShortGrid_006E63C0 *mRadiationMap;                       // +0x4C
	cISC4ShortGrid_006E63C0 *mAirMap;                             // +0x50
	cISC4ShortGrid_006E63C0 *mWaterMap;                           // +0x54
	cISC4ShortGrid_006E63C0 *mGarbageMap;                         // +0x58
	uint8_t pad_0x5C[0x78 - 0x5c];
	cRandomCellIterator_006E63C0 mTractIterator;                  // +0x78
	std::vector<cISC4VisualEffect *> mWaterEffects;      // +0xA8, one per tract of 8 x 8 cells
	std::vector<cISC4VisualEffect *> mAirEffects;        // +0xB4
	std::vector<cISC4VisualEffect *> mRadiationEffects;  // +0xC0
	std::vector<cISC4VisualEffect *> mGarbageEffects;    // +0xCC
	uint8_t pad_0xD8[0x20c - 0xd8];
	bool field_0x20C;                                    // +0x20C
	sWorstCell_006E63C0 mWorstAir;                                // +0x210
	sWorstCell_006E63C0 mWorstWater;                              // +0x218
	sWorstCell_006E63C0 mWorstGarbage;                            // +0x220
};

#pragma code_seg(".text$006E63C0")
void cSC4PollutionSimulator_006E63C0::UpdatePollutionVisualEffect()
{
	int32_t tractSizeX = (int32_t)(mCity->CellWidthX() * 8.0f);
	int32_t tractSizeZ = (int32_t)(mCity->CellWidthZ() * 8.0f);
	int32_t tractColumns = gCity_006E63C0->CellCountX() / 8;

	mTractIterator.Reset(true);
	mWorstAir.level = 0;
	mWorstWater.level = 0;
	mWorstGarbage.level = 0;

	int32_t tractX, tractZ;
	while (mTractIterator.GetNext(&tractX, &tractZ))
	{
		int32_t water = 0, air = 0, radiation = 0, garbage = 0;
		cCellRect_006E63C0 cells;
		cells.left = tractX * 8;
		cells.top = tractZ * 8;
		cells.right = cells.left + 7;
		cells.bottom = cells.top + 7;
		for (int32_t x = cells.left; x <= cells.right; x++)
		{
			for (int32_t z = cells.top; z <= cells.bottom; z++)
			{
				water += mWaterMap->GetValue(x, z);
				air += mAirMap->GetValue(x, z);
				radiation += mRadiationMap->GetValue(x, z);
				garbage += mGarbageMap->GetValue(x, z) & 0x7fff;
			}
		}
		water /= 64u;
		air /= 64u;
		radiation /= 64u;
		garbage /= 64u;

		if (mWorstAir.level < air)
		{
			mWorstAir.level = air;
			mWorstAir.x = cells.left + 4;
			mWorstAir.z = cells.top + 4;
		}
		if (mWorstWater.level < water)
		{
			mWorstWater.level = water;
			mWorstWater.x = cells.left + 4;
			mWorstWater.z = cells.top + 4;
		}
		if (mWorstGarbage.level < garbage)
		{
			mWorstGarbage.level = garbage;
			mWorstGarbage.x = cells.left + 4;
			mWorstGarbage.z = cells.top + 4;
		}


		float waterStrength = gWaterEffectCurve_006E63C0->GetOutputValue(water * (1.0f / 32767.0f));
		cISC4VisualEffect *&waterEffect = mWaterEffects[tractZ * tractColumns + tractX];
		if (waterStrength > 0.05f)
		{
			if (!waterEffect)
			{
				cS3DTransform transform;
				double rangeX = tractSizeX / 4;
				double rangeZ = tractSizeZ / 4;
				cS3DVector3 position;
				cISC4City *city = mCity;   // read before the random number is drawn, used after it
				double offsetX = gRandom_006E63C0.RandomDoubleRangeUniform(-rangeX, rangeX);
				position.x = city->CellWidthX() * cells.left + offsetX;
				city = mCity;
				double offsetZ = gRandom_006E63C0.RandomDoubleRangeUniform(-rangeZ, rangeZ);
				position.z = city->CellWidthZ() * cells.top + offsetZ;
				position.y = 0.0f;
				transform.SetPosition(position);
				mEffectsManager->CreateVisualEffect(0xa78747a, 1, &waterEffect);
				if (waterEffect)
				{
					waterEffect->SetSourceTransform(transform);
					waterEffect->SetFloatParams(3, &waterStrength, 1);
					waterEffect->Start(0);
				}
			}
			else
				waterEffect->SetFloatParams(3, &waterStrength, 1);
		}
		else if (waterEffect)
		{
			if (waterEffect->IsStarted())
				waterEffect->Stop(0);
			waterEffect->Release();
			waterEffect = 0;
		}

		float airStrength = gAirEffectCurve_006E63C0->GetOutputValue(air * (1.0f / 32767.0f));
		cISC4VisualEffect *&airEffect = mAirEffects[tractZ * tractColumns + tractX];
		if (airStrength > 0.05f && field_0x20C)
		{
			if (!airEffect)
			{
				cS3DTransform transform;
				cS3DVector3 position;
				position.x = mCity->CellWidthX() * cells.left + tractSizeX / 2;
				position.z = mCity->CellWidthZ() * cells.top + tractSizeZ / 2;
				position.y = gTerrain_006E63C0->GetAltitude(position.x, position.z);
				transform.SetPosition(position);
				mEffectsManager->CreateVisualEffect(0xa78747a, 2, &airEffect);
				if (airEffect)
				{
					airEffect->SetSourceTransform(transform);
					airEffect->SetFloatParams(2, &airStrength, 1);
					airEffect->Start(0);
				}
			}
			else
				airEffect->SetFloatParams(2, &airStrength, 1);
		}
		else if (airEffect)
		{
			if (airEffect->IsStarted())
				airEffect->Stop(0);
			airEffect->Release();
			airEffect = 0;
		}

		float radiationStrength = gRadiationEffectCurve_006E63C0->GetOutputValue(radiation * (1.0f / 32767.0f));
		cISC4VisualEffect *&radiationEffect = mRadiationEffects[tractZ * tractColumns + tractX];
		if (radiationStrength > 0.05f && field_0x20C)
		{
			if (!radiationEffect)
			{
				cS3DTransform transform;
				cS3DVector3 position;
				position.x = mCity->CellWidthX() * cells.left + tractSizeX / 2;
				position.z = mCity->CellWidthZ() * cells.top + tractSizeZ / 2;
				position.y = gTerrain_006E63C0->GetAltitude(position.x, position.z) + 3.0f;
				transform.SetPosition(position);
				mEffectsManager->CreateVisualEffect(0xa78747a, 3, &radiationEffect);
				if (radiationEffect)
				{
					radiationEffect->SetSourceTransform(transform);
					radiationEffect->SetFloatParams(2, &radiationStrength, 1);
					radiationEffect->Start(0);
				}
			}
			else
				radiationEffect->SetFloatParams(2, &radiationStrength, 1);
		}
		else if (radiationEffect)
		{
			if (radiationEffect->IsStarted())
				radiationEffect->Stop(0);
			radiationEffect->Release();
			radiationEffect = 0;
		}

		float garbageStrength = gGarbageEffectCurve_006E63C0->GetOutputValue(garbage * (1.0f / 32767.0f));
		cISC4VisualEffect *&garbageEffect = mGarbageEffects[tractZ * tractColumns + tractX];
		if (garbageStrength > 0.05f && field_0x20C)
		{
			if (!garbageEffect)
			{
				cS3DTransform transform;
				cS3DVector3 position;
				position.x = mCity->CellWidthX() * cells.left + tractSizeX / 2;
				position.z = mCity->CellWidthZ() * cells.top + tractSizeZ / 2;
				position.y = gTerrain_006E63C0->GetAltitude(position.x, position.z);
				transform.SetPosition(position);
				mEffectsManager->CreateVisualEffect(0xa78747a, 4, &garbageEffect);
				if (garbageEffect)
				{
					garbageEffect->SetSourceTransform(transform);
					garbageEffect->SetFloatParams(2, &garbageStrength, 1);
					garbageEffect->Start(0);
				}
			}
			else
				garbageEffect->SetFloatParams(2, &garbageStrength, 1);
		}
		else if (garbageEffect)
		{
			if (garbageEffect->IsStarted())
				garbageEffect->Stop(0);
			garbageEffect->Release();
			garbageEffect = 0;
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
