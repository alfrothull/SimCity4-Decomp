// cSC4WeatherSimulator_00729350::GetNewCurrentAmbientValues: seasonal temperature and rain, and the wind of the next month.
// The wind blows from the city side with the most water, turned by a random angle.
#include <algorithm>
#include <math.h>
#include <vector>
#pragma intrinsic(sqrt, cos, fabs)
#include "cRZRandom.h"
typedef unsigned int uint32_t;

class cISC4Terrain_00729350
{
public:
	virtual void vfn_0x00_00729350(); virtual void vfn_0x04_00729350(); virtual void vfn_0x08_00729350(); virtual void vfn_0x0c_00729350();
	virtual void vfn_0x10_00729350(); virtual void vfn_0x14_00729350(); virtual void vfn_0x18_00729350();
	virtual int GetCellCountX();                    // +0x1c
	virtual int GetCellCountZ();                    // +0x20
	virtual void vfn_0x24_00729350(); virtual void vfn_0x28_00729350(); virtual void vfn_0x2c_00729350();
	virtual void vfn_0x30_00729350(); virtual void vfn_0x34_00729350(); virtual void vfn_0x38_00729350(); virtual void vfn_0x3c_00729350();
	virtual void vfn_0x40_00729350(); virtual void vfn_0x44_00729350(); virtual void vfn_0x48_00729350(); virtual void vfn_0x4c_00729350();
	virtual void vfn_0x50_00729350(); virtual void vfn_0x54_00729350(); virtual void vfn_0x58_00729350(); virtual void vfn_0x5c_00729350();
	virtual void vfn_0x60_00729350(); virtual void vfn_0x64_00729350(); virtual void vfn_0x68_00729350(); virtual void vfn_0x6c_00729350();
	virtual void vfn_0x70_00729350(); virtual void vfn_0x74_00729350(); virtual void vfn_0x78_00729350(); virtual void vfn_0x7c_00729350();
	virtual void vfn_0x80_00729350(); virtual void vfn_0x84_00729350();
	virtual bool IsWater(int x, int z);             // +0x88
};
extern cISC4Terrain_00729350 *gTerrain_00729350;                      // 0xB43CF4

struct cVector2_00729350
{
	float x, y;
	cVector2_00729350() : x(0.0f), y(0.0f) {}
	cVector2_00729350(const cVector2_00729350 &other) : x(other.x), y(other.y) {}
	cVector2_00729350 &operator=(const cVector2_00729350 &other) { x = other.x; y = other.y; return *this; }
	bool operator<(const cVector2_00729350 &other) const
	{
		if (x < other.x)
			return true;
		if (other.x < x)
			return false;
		return y < other.y;
	}
};
struct cWind_00729350
{
	float speed;
	cVector2_00729350 direction;
};
struct tCitySide_00729350
{
	int waterCells;
	cVector2_00729350 direction;                             // the wind blows this way
	tCitySide_00729350() : waterCells(0) {}
	tCitySide_00729350(const tCitySide_00729350 &other) : waterCells(other.waterCells), direction(other.direction) {}
	bool operator<(const tCitySide_00729350 &other) const
	{
		if (waterCells < other.waterCells)
			return true;
		if (other.waterCells < waterCells)
			return false;
		return direction < other.direction;
	}
};

class cSC4WeatherSimulator_00729350
{
public:
	void GetNewCurrentAmbientValues(int month);
private:
	char pad_0x000[0x64];
	float mAverageTemperature;                      // +0x064
	float mTemperatureVariation;                    // +0x068
	float mTemperatureScale;                        // +0x06c
	float mTemperature;                             // +0x070
	char pad_0x074[0xf4 - 0x74];
	float mMoisture;                                // +0x0f4
	float mAverageMoisture;                         // +0x0f8
	float mMoistureVariation;                       // +0x0fc
	float mMoistureScale;                           // +0x100
	char pad_0x104[0x124 - 0x104];
	cWind_00729350 mWind;                                    // +0x124
	cWind_00729350 mMonthStartWind;                          // +0x130
	cWind_00729350 mMonthEndWind;                            // +0x13c
	cRZRandom mRandom;                              // +0x148
	int mWindMonth;                                 // +0x160
	float mWindTurn;                                // +0x164
};

#pragma code_seg(".text$00729350")
void cSC4WeatherSimulator_00729350::GetNewCurrentAmbientValues(int month)
{
	--month;
	// Both swings are multiplied before the cosine (0x72935A, 0x729398); without the locals cl takes the cosine first.
	// The product is a float again: 1.0 is added from its float constant (0x72938C, 0x7293B2).
	float temperatureSwing = mTemperatureScale * mTemperatureVariation;
	mTemperature = (static_cast<float>(temperatureSwing * cos(static_cast<double>((month - 7) * 0.5235988f))) + 1.0f) * mAverageTemperature;
	mMonthStartWind.speed = mMonthEndWind.speed;
	float moistureSwing = mMoistureScale * mMoistureVariation;
	mMoisture = (static_cast<float>(moistureSwing * cos(static_cast<double>(month * 0.5235988f))) + 1.0f) * mAverageMoisture;
	mMonthStartWind.direction = mMonthEndWind.direction;
	mMonthEndWind.speed = mRandom.RandomDoubleRangeUniform(2.0, 4.0);

	cISC4Terrain_00729350 *terrain = gTerrain_00729350;
	int cellCountX = terrain->GetCellCountX();
	int cellCountZ = terrain->GetCellCountZ();
	std::vector<tCitySide_00729350> sides(4);
	for (int z = 0; z < cellCountZ; z++)
	{
		sides[0].waterCells += terrain->IsWater(0, z);
		sides[2].waterCells += terrain->IsWater(cellCountX - 1, z);
	}
	for (int x = 0; x < cellCountX; x++)
	{
		sides[1].waterCells += terrain->IsWater(x, 0);
		sides[3].waterCells += terrain->IsWater(x, cellCountZ - 1);
	}
	sides[0].direction.x = 1.0f;
	sides[0].direction.y = 0.0f;
	sides[1].direction.x = 0.0f;
	sides[1].direction.y = 1.0f;
	sides[2].direction.x = -1.0f;
	sides[2].direction.y = 0.0f;
	sides[3].direction.x = 0.0f;
	sides[3].direction.y = -1.0f;
	std::sort(sides.begin(), sides.end());

	float sine;
	do
	{
		sine = mRandom.RandomDoubleGaussian() * mWindTurn;
	} while (fabs(sine) > 1.0f);
	float cosine = sqrt(1.0 - sine * sine);
	cVector2_00729350 direction = sides[3].direction;
	cWind_00729350 &wind = mMonthEndWind;
	wind.direction.x = direction.x * cosine - direction.y * sine;
	wind.direction.y = direction.y * cosine + direction.x * sine;
	mWindMonth = month + 1;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
