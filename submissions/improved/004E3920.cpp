#include "cRZAutoRefCount.h"

typedef unsigned char uint8_t;

class cISC4LotConfiguration
{
public:
	virtual bool QueryInterface(unsigned int id, void **object);
	virtual unsigned int AddRef();
	virtual unsigned int Release();
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual uint8_t GetGrowthStage();   // +0x2c
};

class cISC4Lot
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual cISC4LotConfiguration *GetLotConfiguration();   // +0x24
	virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
	virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
	virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
	virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
	virtual void vfn_0x78();
	virtual int GetZoneType();   // +0x7c
};

class cISC4LotManager
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual cISC4Lot *GetLot(int x, int z, bool);   // +0x18
};
extern cISC4LotManager *DAT_00b43d08;

// Cell filter that remembers its last answer (class name inferred).
class cMediumDensityFilter
{
public:
	bool Test(int cellX, int cellZ);

	int field_0x00;
	int x, z;       // 0x04, 0x08: the cell of the last answer
	bool result;    // 0x0c
};

#pragma code_seg(".text$004E3920")
// Tells whether the lot on the cell is of medium density: growth stage 1 in an industrial zone (7 to 9),
// stages 3 to 6 in any zone.
bool cMediumDensityFilter::Test(int cellX, int cellZ)
{
	if (cellX == x && cellZ == z)
		return result;

	bool matches = false;
	cISC4Lot *lot = DAT_00b43d08->GetLot(cellX, cellZ, false);
	if (lot)
	{
		cRZAutoRefCount<cISC4LotConfiguration> configuration(lot->GetLotConfiguration());
		if (configuration)
		{
			uint8_t stage = configuration->GetGrowthStage();
			int zoneType = lot->GetZoneType();
			if ((zoneType == 7 || zoneType == 8 || zoneType == 9) && stage >= 1 && stage < 2)
			{
				z = cellZ;
				x = cellX;
				result = true;
				matches = true;
			}
			else if (stage >= 3 && stage < 7)
			{
				z = cellZ;
				x = cellX;
				result = true;
				matches = true;
			}
			if (matches)
				return true;
		}
	}
	x = cellX;
	z = cellZ;
	result = false;
	return false;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 004E3920
