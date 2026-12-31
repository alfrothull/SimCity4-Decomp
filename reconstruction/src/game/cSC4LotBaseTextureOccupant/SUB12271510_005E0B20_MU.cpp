// cSC4LotBaseTextureOccupant_005E0B20::SetTextureSpecification: takes over the texture list of the lot base,
// or only refreshes the textures when the same cells are used again.
// the original calls the two-argument range constructor (0x5E0550)
#define _STLP_NEEDS_EXTRA_TEMPLATE_CONSTRUCTORS 1
#include <vector>
#include "gzcom.h"
#include "cRZRandom.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantFilter.h"
#include "cISC4View3DWin.h"

extern cRZRandom gLotTextureRandom_005E0B20;   // 0xB23078

int GetFrameCountInLotBaseTexture_005E0B20(uint32_t iid);   // 0x5E08F0

// cISC4LotBaseTextureOccupant_005E0B20::LotBaseTextureSpecification_005E0B20 (16 bytes)
struct LotBaseTextureSpecification_005E0B20 {
	uint32_t textureIID;
	unsigned char x, z;
	unsigned char b6, b7, b8, b9, ba, bb, bc;
	unsigned char frame;      // +0xD, 0xFF: pick one at random
	unsigned char be, bf;
};

extern cISC4View3DWin *DAT_00b43dc4_005E0B20;   // slot name of GetCurrentViewFilterInfo inferred

class cISC4LotBaseTextureOccupant_005E0B20 {
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void *AsOccupant_005E0B20();
	virtual uint32_t GetUsage_005E0B20();
	virtual void SetUsage_005E0B20(uint32_t);
	virtual int GetCellCoverage_005E0B20(void *, void *);
	virtual bool IsCellCovered_005E0B20(int, int, int);
	virtual void SetTextureSpecification(const LotBaseTextureSpecification_005E0B20 *specs, uint32_t count, bool b);
	virtual void UpdateVertexAltitudes_005E0B20(int, int, int);
	virtual bool LoadModels_005E0B20(bool visible);     // +0x28
	virtual void UnloadModels_005E0B20();              // +0x2c
};

class cSC4LotBaseTextureOccupant_005E0B20 : public cISC4LotBaseTextureOccupant_005E0B20, public cISC4Occupant
{
public:
	virtual void SetTextureSpecification(const LotBaseTextureSpecification_005E0B20 *specs, uint32_t count, bool b);
	void UpdateTextures_005E0B20(bool b);              // 0x5DF640
	void UpdateFlags_005E0B20(bool b);                 // 0x5DF370

	char pad_0x08[0x4c];
	std::vector<LotBaseTextureSpecification_005E0B20> mSpecs;   // +0x54
};

#pragma code_seg(".text$005E0B20")
void cSC4LotBaseTextureOccupant_005E0B20::SetTextureSpecification(const LotBaseTextureSpecification_005E0B20 *specs, uint32_t count, bool b)
{
	uint32_t oldCount = mSpecs.size();
	if (count == 0)
		return;

	std::vector<LotBaseTextureSpecification_005E0B20> newSpecs_005E0B20(specs, specs + count);
	uint32_t i;
	for (i = 0; i < count; i++) {
		LotBaseTextureSpecification_005E0B20 &spec = newSpecs_005E0B20[i];
		if (spec.frame == 0xff) {
			int frames = GetFrameCountInLotBaseTexture_005E0B20(spec.textureIID);
			if (frames > 1)
				spec.frame = (unsigned char)gLotTextureRandom_005E0B20.RandomUint32Uniform(frames);
			else
				spec.frame = 0;
		}
	}

	if (oldCount == 0) {
		for (i = 0; i < count; i++)
			mSpecs.push_back(newSpecs_005E0B20[i]);
	}
	else {
		bool same = count == oldCount;
		if (same) {
			std::vector<bool> used(count, false);
			for (i = 0; i < count; i++) {
				if (!same)
					break;
				const LotBaseTextureSpecification_005E0B20 &spec = newSpecs_005E0B20[i];
				uint32_t x = spec.x;
				uint32_t z = spec.z;
				uint32_t j;
				for (j = 0; j < oldCount; j++) {
					if (!used[j]) {
						LotBaseTextureSpecification_005E0B20 &cur = mSpecs[j];
						if (cur.x == x && cur.z == z) {
							cur = newSpecs_005E0B20[i];
							used[j] = true;
							break;
						}
					}
				}
				if (j == oldCount)
					same = false;
			}
		}
		if (same)
			UpdateTextures_005E0B20(true);
		else {
			UnloadModels_005E0B20();
			mSpecs.clear();
			for (i = 0; i < count; i++)
				mSpecs.push_back(newSpecs_005E0B20[i]);
			cISC4OccupantFilter *filter = 0;
			DAT_00b43dc4_005E0B20->GetCurrentViewFilterInfo(reinterpret_cast<cSC4ViewFilterInformation &>(filter));
			if (filter) {
				LoadModels_005E0B20(filter->IsOccupantIncluded(static_cast<cISC4Occupant *>(this)));
				filter->Release();
			}
		}
	}
	UpdateFlags_005E0B20(b);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
