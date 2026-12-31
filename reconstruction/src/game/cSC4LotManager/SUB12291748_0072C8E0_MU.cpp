#include "cRZRect.h"
#include <hash_map>
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4Lot.h"
#include "cISC4LotConfiguration.h"
#include "cISC4LotConfigurationManager.h"
typedef std::hash_map<unsigned int, cISC4LotConfiguration *> LotConfigurationMap_0072C8E0;
extern cISC4LotConfigurationManager *gLotConfigurationManager_0072C8E0;   // 0x00B43D18
struct cISC4LotDeveloper
{
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual bool ConstructDefaultLot(cISC4Lot *lot, cISC4LotConfiguration *configuration, unsigned long, bool);   // +0x1c
};
struct cISC4ZoneDeveloper_0072C8E0 { virtual void vfn_0x00(); };
struct cISC4LotManager_0072C8E0
{
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54();
	virtual bool CreateLot(int x, int z, int width, int depth, unsigned int facing, cISC4Lot **lot, int, int, cISC4LotConfiguration *configuration);   // +0x58
};
void GameDelay_0072C8E0(int amount, bool isTime);   // 0x005F9140, milliseconds, or frames when isTime is false
// walks the cells of an area row by row
class cCellIterator_0072C8E0
{
public:
	cCellIterator_0072C8E0() : x(0), z(0), step(1), area((int)0x80000000, (int)0x80000000, 0x7fffffff, 0x7fffffff) { Start(0, 0); }
	void SetArea(const cRZRect &newArea)
	{
		area = newArea;
		if (area.right < area.left)
			area.right = area.left;
		if (area.bottom < area.top)
			area.bottom = area.top;
	}
	void Start(int startX, int startZ)
	{
		x = startX;
		z = startZ;
		state = 0;
		if (!area.ContainsInclusive(x, z))
			state = 2;
	}
	__forceinline bool GetNext()
	{
		if (state == 2)
			return false;
		if (state == 0)
			state = 1;
		else
		{
			x += step;
			if (x > area.right)
			{
				x = area.left;
				z += step;
				if (z > area.bottom)
				{
					state = 2;
					return false;
				}
			}
		}
		return true;
	}
	unsigned char state;      // 0 not started, 1 running, 2 done
	int x, z;                 // +0x04
	int step;                 // +0x0c
	cRZRect area;             // +0x10
};
class cSC4ZoneDeveloper_0072C8E0 : public cISC4ZoneDeveloper_0072C8E0, public cISC4LotManager_0072C8E0
{
public:
	char pad_0x08[0x20 - 8];
	cISC4BuildingDevelopmentSimulator *developmentSimulator;   // +0x20
	void *city;                                  // +0x24
	int cellCountX;                              // +0x28
	int cellCountZ;                              // +0x2c
	void CreateAllLots();
};
#pragma code_seg(".text$0072C8E0")
// Builds one lot of every known configuration, row by row, wherever there is room.
void cSC4ZoneDeveloper_0072C8E0::CreateAllLots()
{
	LotConfigurationMap_0072C8E0 *configurations = reinterpret_cast<LotConfigurationMap_0072C8E0 *>(gLotConfigurationManager_0072C8E0->GetLotConfigurationMap());
	cCellIterator_0072C8E0 cells;
	cells.SetArea(cRZRect(0, 0, cellCountX - 1, cellCountZ - 1));
	int count = 0;
	for (LotConfigurationMap_0072C8E0::iterator it = configurations->begin(); it != configurations->end(); ++it)
	{
		cISC4LotConfiguration *configuration = it->second;
		int width, depth;
		configuration->GetSize(reinterpret_cast<uint32_t &>(width), reinterpret_cast<uint32_t &>(depth));
		bool hasCell = cells.GetNext();
		if (!hasCell)
			return;
		cISC4Lot *lot;
		do
		{
			lot = 0;
			if (CreateLot(cells.x, cells.z, width, depth, 0, &lot, 1, 0, configuration))
				break;
			hasCell = cells.GetNext();
		} while (hasCell);
		if (!hasCell)
			return;
		developmentSimulator->GetLotDeveloper()->ConstructDefaultLot(lot, configuration, 0, false);
		lot->Release();
		for (int skip = width + 1; skip != 0; --skip)
			cells.GetNext();
		if (++count % 16 == 0)
			GameDelay_0072C8E0(1000, true);
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
