#include <math.h>
#include "gzcom.h"
#pragma intrinsic(fabs)
#include "cS3DVector3.h"
#include "cISC4Automaton.h"
#include "cISC4City.h"
#include "cISC4LotManager.h"

struct SC4CellRect_005687C0
{
	int minX, minZ, maxX, maxZ;
};

class cISC4Region
{
public:
	virtual void vfn_0x00_005687C0();
	virtual void vfn_0x04_005687C0();
	virtual void vfn_0x08_005687C0();
	virtual void vfn_0x0c_005687C0();
	virtual void vfn_0x10_005687C0();
	virtual void vfn_0x14_005687C0();
	virtual void vfn_0x18();
	virtual void vfn_0x1c_005687C0();
	virtual bool vfn_0x20(int x, int z, int, int);
};
extern cISC4City *DAT_00b43cec_005687C0;
extern cISC4Region *DAT_00b43cf0_005687C0;

class cISC4Occupant_005687C0
{
public:
	virtual void vfn_0x00_005687C0();
	virtual void vfn_0x04_005687C0();
	virtual void vfn_0x08_005687C0();
	virtual void vfn_0x0c_005687C0();
	virtual void vfn_0x10_005687C0();
	virtual void vfn_0x14_005687C0();
	virtual void vfn_0x18();
	virtual void vfn_0x1c_005687C0();
	virtual void vfn_0x20();
	virtual void vfn_0x24_005687C0();
	virtual void vfn_0x28_005687C0();
	virtual void GetBoundingCityCells_005687C0(SC4CellRect_005687C0 *cells);   // 0x2c
	char pad_0x04[0x58 - 0x08];
};
class cSC4Watercraft_005687C0 : public cISC4Automaton, public cISC4Occupant_005687C0
{
public:
	bool Crash_InanimateCollisionDetection();
	// codegen-only: plain inline tested (532 B with four calls); the original contains four expanded copies
	__forceinline int GetDirectionSector() const;

	cS3DVector3 direction;         // 0x58
	char pad_0x64[0x2b0 - 0x64];
	bool field_0x2b0;
	char pad_0x2b1[0x2c8 - 0x2b1];
	bool field_0x2c8;              // the two flags are set to one of four combinations after a collision
	bool field_0x2c9;
};

// 0..7: which axis is the longer one, then the signs of x and z
__forceinline int cSC4Watercraft_005687C0::GetDirectionSector() const
{
	int sector;
	float lengthX = fabs(direction.x);
	float lengthZ = fabs(direction.z);
	if (lengthX > lengthZ)
	{
		if (direction.x > 0.0f)
			sector = direction.z < 0.0f ? 0 : 1;
		else
			sector = direction.z < 0.0f ? 2 : 3;
	}
	else
	{
		if (direction.x > 0.0f)
			sector = direction.z < 0.0f ? 4 : 5;
		else
			sector = direction.z < 0.0f ? 6 : 7;
	}
	return sector;
}

#pragma code_seg(".text$005687C0")
// tests the four corners of the boat's cell rectangle and picks the way to turn from the first blocked one
bool cSC4Watercraft_005687C0::Crash_InanimateCollisionDetection()
{
	SC4CellRect_005687C0 cells;
	GetBoundingCityCells_005687C0(&cells);
	int xs[4], zs[4];
	xs[0] = cells.minX;
	zs[0] = cells.minZ;
	xs[1] = cells.minX;
	zs[1] = cells.maxZ;
	xs[2] = cells.maxX;
	zs[2] = cells.minZ;
	xs[3] = cells.maxX;
	zs[3] = cells.maxZ;
	uint32_t corner = (uint32_t)-1;
	for (int i = 0; i < 4; i++)
	{
		if (DAT_00b43cec_005687C0->GetLotManager()->GetLot(xs[i], zs[i], 0))
		{
			corner = i;
			break;
		}
	}
	if (!field_0x2b0 && corner == (uint32_t)-1)
	{
		for (int i = 0; i < 4; i++)
		{
			if (!DAT_00b43cf0_005687C0->vfn_0x20(xs[i], zs[i], 0, 0))
			{
				corner = i;
				break;
			}
		}
	}
	if (corner != (uint32_t)-1)
	{
		switch (corner)
		{
		case 0:
			switch (GetDirectionSector())
			{
			case 0:
				field_0x2c9 = false;
				field_0x2c8 = true;
				break;
			case 1:
				field_0x2c9 = false;
				field_0x2c8 = true;
				break;
			case 2:
				field_0x2c8 = false;
				field_0x2c9 = true;
				break;
			case 3:
				field_0x2c8 = false;
				field_0x2c9 = true;
				break;
			case 4:
				field_0x2c8 = false;
				field_0x2c9 = false;
				break;
			case 5:
				field_0x2c8 = true;
				field_0x2c9 = true;
				break;
			case 6:
				field_0x2c8 = false;
				field_0x2c9 = false;
				break;
			case 7:
				field_0x2c8 = true;
				field_0x2c9 = true;
				break;
			}
			break;
		case 1:
			switch (GetDirectionSector())
			{
			case 0:
				field_0x2c8 = true;
				field_0x2c9 = true;
				break;
			case 1:
				field_0x2c8 = true;
				field_0x2c9 = true;
				break;
			case 2:
				field_0x2c8 = false;
				field_0x2c9 = false;
				break;
			case 3:
				field_0x2c8 = false;
				field_0x2c9 = false;
				break;
			case 4:
				field_0x2c9 = false;
				field_0x2c8 = true;
				break;
			case 5:
				field_0x2c8 = false;
				field_0x2c9 = true;
				break;
			case 6:
				field_0x2c9 = false;
				field_0x2c8 = true;
				break;
			case 7:
				field_0x2c8 = false;
				field_0x2c9 = true;
				break;
			}
			break;
		case 2:
			switch (GetDirectionSector())
			{
			case 0:
				field_0x2c8 = false;
				field_0x2c9 = false;
				break;
			case 1:
				field_0x2c8 = false;
				field_0x2c9 = false;
				break;
			case 2:
				field_0x2c8 = true;
				field_0x2c9 = true;
				break;
			case 3:
				field_0x2c8 = true;
				field_0x2c9 = true;
				break;
			// sectors 4 and 6 have the same result as 2 and 3 of corner 0, but the original keeps a second copy of these
			// two stores (0x00568A49 next to 0x00568AE1), so they were written differently here.
			case 4:
				field_0x2c9 = true;
				field_0x2c8 = false;
				break;
			case 5:
				field_0x2c9 = false;
				field_0x2c8 = true;
				break;
			case 6:
				field_0x2c9 = true;
				field_0x2c8 = false;
				break;
			case 7:
				field_0x2c9 = false;
				field_0x2c8 = true;
				break;
			}
			break;
		case 3:
			switch (GetDirectionSector())
			{
			case 0:
				field_0x2c8 = false;
				field_0x2c9 = true;
				break;
			case 1:
				field_0x2c8 = false;
				field_0x2c9 = true;
				break;
			case 2:
				field_0x2c9 = false;
				field_0x2c8 = true;
				break;
			case 3:
				field_0x2c9 = false;
				field_0x2c8 = true;
				break;
			case 4:
				field_0x2c8 = true;
				field_0x2c9 = true;
				break;
			case 5:
				field_0x2c8 = false;
				field_0x2c9 = false;
				break;
			case 6:
				field_0x2c8 = true;
				field_0x2c9 = true;
				break;
			case 7:
				field_0x2c8 = false;
				field_0x2c9 = false;
				break;
			}
			break;
		}
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
