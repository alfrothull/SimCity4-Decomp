// starts the disaster at a random spot: the first occupant of the wanted type found on a spiral around a random cell
#include "cRZRandom.h"
#include "cISC4City.h"
#include "cISC4Occupant.h"

#include "cRZRect.h"

class SpiralIterator_0057D040
{
public:
	SpiralIterator_0057D040() : range(0x80000000, 0x80000000, 0x7fffffff, 0x7fffffff), clockwise_0057D040(true), steps(0)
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
	bool clockwise_0057D040;                 // +0x20
	bool boundsChanged;             // +0x21
	int direction;                  // +0x24
	char state, alongX, finished;   // +0x28
	int steps;                      // +0x2c
};
class cISC4OccupantManager_0057D040
{
public:
	virtual void vfn_0x00_0057D040(); virtual void vfn_0x04_0057D040(); virtual void vfn_0x08_0057D040(); virtual void vfn_0x0c_0057D040();
	virtual void vfn_0x10_0057D040(); virtual void vfn_0x14_0057D040(); virtual void vfn_0x18_0057D040(); virtual void vfn_0x1c_0057D040();
	virtual void vfn_0x20_0057D040(); virtual void vfn_0x24_0057D040(); virtual void vfn_0x28_0057D040(); virtual void vfn_0x2c_0057D040();
	virtual void vfn_0x30_0057D040(); virtual void vfn_0x34_0057D040(); virtual void vfn_0x38_0057D040(); virtual void vfn_0x3c_0057D040();
	virtual void vfn_0x40_0057D040(); virtual void vfn_0x44_0057D040(); virtual void vfn_0x48_0057D040(); virtual void vfn_0x4c_0057D040();
	virtual void vfn_0x50_0057D040(); virtual void vfn_0x54_0057D040(); virtual void vfn_0x58_0057D040(); virtual void vfn_0x5c_0057D040();
	virtual void vfn_0x60_0057D040(); virtual void vfn_0x64_0057D040(); virtual void vfn_0x68_0057D040(); virtual void vfn_0x6c_0057D040();
	virtual void vfn_0x70_0057D040(); virtual void vfn_0x74_0057D040(); virtual void vfn_0x78_0057D040(); virtual void vfn_0x7c_0057D040();
	virtual bool GetOccupantByType(cISC4Occupant **occupant, int x, int z, uint32_t type);   // +0x80
};
extern cISC4City *gCity_0057D040;
extern cISC4OccupantManager_0057D040 *gOccupantManager_0057D040;

// (names of this class, its bases and members inferred from the integrated neighbour 0x0057CF90)
class cSC4DisasterManagerBase_0057D040
{
public:
	virtual void vfn_0x00_0057D040();
	int pad_0x04;
};
class cISC4DisasterManager_0057D040
{
public:
	virtual void *AttemptDisasterStart();
};
class cSC4DisasterManagerPipeBurst_0057D040 : public cSC4DisasterManagerBase_0057D040, public cISC4DisasterManager_0057D040
{
public:
	virtual void *AttemptDisasterStart();
	void *CreateDisaster_0057D040(cISC4Occupant *occupant);   // 0x0057CF90
	char pad_0x0c[0x24 - 0x0c];
	uint32_t occupantType;                           // +0x24
};

#pragma code_seg(".text$0057D040")
void *cSC4DisasterManagerPipeBurst_0057D040::AttemptDisasterStart()
{
	cISC4City *city = gCity_0057D040;
	int countX = city->CellCountX();
	int countZ = city->CellCountZ();
	cRZRandom random(0xffffffff);
	int startX = random.RandomUint32Uniform(countX);
	int startZ = random.RandomUint32Uniform(countZ);
	SpiralIterator_0057D040 spiral;
	spiral.SetBounds(0, 0, countX - 1, countZ - 1);
	spiral.Reset(startX, startZ);
	cISC4OccupantManager_0057D040 *occupants = gOccupantManager_0057D040;
	cISC4Occupant *occupant;
	for (;;)
	{
		int cellX, cellZ;
		if (!spiral.GetNext(cellX, cellZ))
			return 0;
		if (occupants->GetOccupantByType(&occupant, cellX, cellZ, occupantType))
		{
			void *disaster = CreateDisaster_0057D040(occupant);
			occupant->Release();
			return disaster;
		}
	}
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
