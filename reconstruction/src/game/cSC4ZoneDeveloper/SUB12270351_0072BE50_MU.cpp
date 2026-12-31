
#include <vector>
#include "cRZRect.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4Lot.h"
#include "cISC4LotConfiguration.h"
#include "cISC4LotConfigurationManager.h"
#include "cISC4LotDeveloper.h"
#include "gzcom.h"

class SpiralIterator_0072BE50
{
public:
	SpiralIterator_0072BE50() : range(0x80000000, 0x80000000, 0x7fffffff, 0x7fffffff), clockwise_0072BE50(true), steps(0)
	{
		Reset(0, 0);
	}
	void SetBounds(int left, int top, int right, int bottom)
	{
		range = cRZRect(left, top, right, bottom);
		if (range.right < range.left)
			range.right = range.left;
		if (range.bottom < range.top)
			range.bottom = range.top;
	}
	void Reset(int x, int z);              // 0x0043FE10
	bool GetNext(int &cellX, int &cellZ);  // 0x00440850
private:
	int x, z;
	int ringX, ringZ;
	cRZRect range;                  // +0x10
	bool clockwise_0072BE50;                 // +0x20
	bool boundsChanged;             // +0x21
	int direction;                  // +0x24
	char state, alongX, finished;   // +0x28
	int steps;                      // +0x2c
};
extern cISC4LotConfigurationManager *gLotConfigurationManager_0072BE50;   // 0x00B43D18
extern cISC4BuildingDevelopmentSimulator *gBuildingDevelopmentSimulator_0072BE50;           // 0x00B43D68
void __cdecl PumpMessages_0072BE50(int milliseconds, int flags);          // 0x005F9140

// (names of these classes, their methods and members are guesses from the use)
class cIPlopperBase_0072BE50
{
public:
	virtual void vfn_0x00_0072BE50();
};
class cILotPlacer_0072BE50
{
public:
	virtual void vfn_0x00_0072BE50();
	virtual void vfn_0x04_0072BE50();
	virtual void vfn_0x08_0072BE50();
	virtual void vfn_0x0c_0072BE50();
	virtual void vfn_0x10_0072BE50();
	virtual void vfn_0x14_0072BE50();
	virtual void vfn_0x18_0072BE50();
	virtual void vfn_0x1c_0072BE50();
	virtual void vfn_0x20_0072BE50();
	virtual void vfn_0x24_0072BE50();
	virtual void vfn_0x28_0072BE50();
	virtual void vfn_0x2c_0072BE50();
	virtual void vfn_0x30_0072BE50();
	virtual void vfn_0x34_0072BE50();
	virtual void vfn_0x38_0072BE50();
	virtual void vfn_0x3c_0072BE50();
	virtual void vfn_0x40_0072BE50();
	virtual void vfn_0x44_0072BE50();
	virtual void vfn_0x48_0072BE50();
	virtual void vfn_0x4c_0072BE50();
	virtual void vfn_0x50_0072BE50();
	virtual void vfn_0x54_0072BE50();
	virtual bool PlaceLot_0072BE50(int cellX, int cellZ, uint32_t sizeX, uint32_t sizeZ, int facing, cISC4Lot **lot, int plop, int zone,
	                      cISC4LotConfiguration *configuration);   // 0x58
};
class cLotPlopper_0072BE50 : public cIPlopperBase_0072BE50, public cILotPlacer_0072BE50
{
public:
	void PlopAllBuildings();

	char pad_0x08[0x20 - 0x08];
	cISC4BuildingDevelopmentSimulator *developmentSimulator;   // 0x20
	int pad_0x24;
	int cellCountX;                                       // 0x28
	int cellCountZ;                                       // 0x2c
};

#pragma code_seg(".text$0072BE50")
void cLotPlopper_0072BE50::PlopAllBuildings()
{
	cISC4LotConfigurationManager *configurations = gLotConfigurationManager_0072BE50;
	std::vector<unsigned long> types;
	SpiralIterator_0072BE50 spiral;
	spiral.SetBounds(0, 0, cellCountX - 1, cellCountZ - 1);
	spiral.Reset(cellCountX / 2, cellCountZ / 2);
	int count = 0;
	gBuildingDevelopmentSimulator_0072BE50->GetAllBuildingTypes(reinterpret_cast<std::vector<uint32_t> &>(types));
	for (std::vector<unsigned long>::iterator it = types.begin(); it != types.end(); ++it)
	{
		uint32_t type = *it;
		cISC4LotConfiguration *configuration;
		configurations->CreateGenericLotConfiguration(configuration, type);
		uint32_t sizeX, sizeZ;
		configuration->GetSize(sizeX, sizeZ);
		int cellX, cellZ;
		bool found = spiral.GetNext(cellX, cellZ);
		while (found)
		{
			cISC4Lot *lot = 0;
			if (PlaceLot_0072BE50(cellX, cellZ, sizeX, sizeZ, 0, &lot, 1, 0, configuration))
			{
				developmentSimulator->GetLotDeveloper()->ConstructDefaultLot(lot, configuration, type, 0);
				lot->Release();
				for (uint32_t i = sizeX + 1; i > 0; i--)
					spiral.GetNext(cellX, cellZ);
				if (++count % 16 == 0)
					PumpMessages_0072BE50(100, 1);
				break;
			}
			found = spiral.GetNext(cellX, cellZ);
		}
		if (!found)
			break;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
