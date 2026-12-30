// Cell filter: is there a lot of a medium growth stage on the cell?
// The answer for the last cell is cached.
#include "cRZAutoRefCount.h"

class cISC4LotConfiguration
{
public:
	virtual bool QueryInterface(unsigned int id, void **object);
	virtual unsigned int AddRef();
	virtual unsigned int Release();
	virtual void vfn_0xc();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual unsigned char GetGrowthStage();
};

class cISC4Lot
{
public:
	virtual void vfn_0x0();
	virtual void vfn_0x4();
	virtual void vfn_0x8();
	virtual void vfn_0xc();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual cISC4LotConfiguration *GetLotConfiguration();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual void vfn_0x58();
	virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual void vfn_0x64();
	virtual void vfn_0x68();
	virtual void vfn_0x6c();
	virtual void vfn_0x70();
	virtual void vfn_0x74();
	virtual void vfn_0x78();
	virtual int GetZoneType();
};

class cISC4LotManager
{
public:
	virtual void vfn_0x0();
	virtual void vfn_0x4();
	virtual void vfn_0x8();
	virtual void vfn_0xc();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual cISC4Lot *GetLot(int x, int z, int flag);
};

extern cISC4LotManager *gLotManager;

class cMediumGrowthStageFilter
{
public:
	virtual void vfn_0x0();
	virtual void vfn_0x4();
	virtual void vfn_0x8();
	virtual void vfn_0xc();
	virtual void vfn_0x10();
	virtual bool Matches(int cellX, int cellZ);

	int lastX;
	int lastZ;
	bool lastResult;
};

#pragma code_seg(".text$004E3920")
bool cMediumGrowthStageFilter::Matches(int cellX, int cellZ)
{
	if (cellX == lastX && cellZ == lastZ)
		return lastResult;

	cISC4Lot *lot = gLotManager->GetLot(cellX, cellZ, 0);
	if (lot)
	{
		cRZAutoRefCount<cISC4LotConfiguration> configuration(lot->GetLotConfiguration());
		// codegen-only: an exit of its own with the same stores as the last one; known only from the bytes
		if (!configuration)
		{
			lastX = cellX;
			lastZ = cellZ;
			lastResult = false;
			return false;
		}

		unsigned char stage = configuration->GetGrowthStage();
		int zoneType = lot->GetZoneType();
		// zone types 7 to 9 are the industrial ones: there stage 1 is the medium one too
		if ((zoneType == 7 || zoneType == 8 || zoneType == 9) && stage >= 1 && stage < 2)
		{
			lastX = cellX;
			lastZ = cellZ;
			lastResult = true;
			return true;
		}
		if (stage >= 3 && stage < 7)
		{
			lastX = cellX;
			lastZ = cellZ;
			lastResult = true;
			return true;
		}
	}

	lastX = cellX;
	lastZ = cellZ;
	lastResult = false;
	return false;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
