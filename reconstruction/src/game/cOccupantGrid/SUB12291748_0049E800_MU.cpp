// flags: DEFAULT
// First occupant in a range of city cells that passes the filter.
#include <list>
#include <vector>
#include "cS3DVector3.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantFilter.h"

class cLock_0049E800
{
public:
	virtual void vfn_0x00();
	virtual void Lock();        // 0x04
	virtual void Unlock();      // 0x08
};

class cLockHolder_0049E800
{
public:
	cLockHolder_0049E800(cLock_0049E800 *newLock) : lock(newLock) { lock->Lock(); }
	~cLockHolder_0049E800() { lock->Unlock(); }
private:
	int field_0x00;             // TODO(layout): never read here, the binary leaves the slot unused
	cLock_0049E800 *lock;
};

struct tCell_0049E800 { int x, z; };

typedef std::list<unsigned int> tOccupantList_0049E800;   // occupant pointers, bit 0 is a flag

class cSC4OccupantManager_0049E800
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void PositionToWorldCell(float x, float z, int *cellX, int *cellZ);   // 0x3c

	bool GetFirstOccupantByStandardCityCells(cISC4Occupant **result, const tCell_0049E800 *first, const tCell_0049E800 *last, cISC4OccupantFilter *filter);

private:
	int pad_0x04[2];
	bool hasOccupants;                                   // +0x0c
	int pad_0x10;
	cLock_0049E800 lock;                                          // +0x14
	int pad_0x18[5];
	int cellCountX;                                      // +0x2c
	int cellCountZ;                                      // +0x30
	int pad_0x34;
	std::vector<std::vector<tOccupantList_0049E800 *> > cells;    // +0x38
};

#pragma code_seg(".text$0049E800")
bool cSC4OccupantManager_0049E800::GetFirstOccupantByStandardCityCells(cISC4Occupant **result, const tCell_0049E800 *first, const tCell_0049E800 *last, cISC4OccupantFilter *filter)
{
	cLockHolder_0049E800 holder(&lock);
	if (hasOccupants)
	{
		int x0, z0, x1, z1;
		if (first)
		{
			x0 = first->x;
			z0 = first->z;
			if (x0 < 0)
				x0 = 0;
			if (z0 < 0)
				z0 = 0;
			if (x0 >= cellCountX)
				x0 = cellCountX - 1;
			if (z0 >= cellCountZ)
				z0 = cellCountZ - 1;
		}
		else
		{
			x0 = 0;
			z0 = 0;
		}
		if (last)
		{
			x1 = last->x;
			z1 = last->z;
			if (x1 < 0)
				x1 = 0;
			if (z1 < 0)
				z1 = 0;
			if (x1 >= cellCountX)
				x1 = cellCountX - 1;
			if (z1 >= cellCountZ)
				z1 = cellCountZ - 1;
		}
		else
		{
			x1 = cellCountX;
			z1 = cellCountZ;
		}

		cS3DVector3 areaLow, areaHigh;
		areaLow.Set((float)(x0 << 4), 0.0f, (float)(z0 << 4));
		areaHigh.Set((float)((x1 + 1) << 4), 0.0f, (float)((z1 + 1) << 4));
		areaLow.x += 0.1f;
		areaLow.z += 0.1f;
		areaHigh.x -= 0.1f;
		areaHigh.z -= 0.1f;
		PositionToWorldCell(areaLow.x, areaLow.z, &x0, &z0);
		PositionToWorldCell(areaHigh.x, areaHigh.z, &x1, &z1);
		for (int x = x0; x <= x1; x++)
		{
			for (int z = z0; z <= z1; z++)
			{
				tOccupantList_0049E800 *occupants = cells[x][z];
				if (occupants && !occupants->empty())
				{
					for (tOccupantList_0049E800::iterator it = occupants->begin(), end = occupants->end(); it != end; ++it)
					{
						cISC4Occupant *occupant = reinterpret_cast<cISC4Occupant *>(*it & ~1u);
						if (filter && !filter->IsOccupantIncluded(occupant))
							continue;
						cS3DVector3 low, high;
						occupant->GetBoundingBox(&low, &high);
						if (!(low.x >= areaHigh.x || areaLow.x >= high.x || low.z >= areaHigh.z || areaLow.z >= high.z))
						{
							*result = occupant;
							occupant->AddRef();
							return true;
						}
					}
				}
			}
		}
	}
	return false;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
