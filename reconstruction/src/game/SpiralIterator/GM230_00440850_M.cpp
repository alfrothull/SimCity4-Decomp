// Distance in cells from a cell to the nearest water inside a square around it, walking outwards in a spiral.
#include "cRZRect.h"
#include "cISC4City.h"
#include "cISTETerrain.h"

class SpiralIterator
{
public:
	SpiralIterator() : range(0x80000000, 0x80000000, 0x7fffffff, 0x7fffffff), clockwise(true), steps(0)
	{
		Reset(0, 0);
	}
	void SetBounds(const cRZRect &bounds)
	{
		range = bounds;
		if (range.right < range.left)
			range.right = range.left;
		if (range.bottom < range.top)
			range.bottom = range.top;
	}
	void Reset(int startX, int startZ);    // 0x0043FE10
	bool GetNext(int &cellX, int &cellZ);  // 0x00440850
	int Steps() const { return steps; }

private:
	void Turn();                           // 0x00440420

	int x, z;
	int ringX, ringZ;               // where the walk turns next
	cRZRect range;                  // +0x10
	unsigned char clockwise;        // +0x20
	int direction;                  // +0x24
	unsigned char state;            // +0x28: 0 at the start, 1 walking, 2 done
	bool alongX;                    // +0x29
	unsigned char finished;         // +0x2a: one bit per side that left the range
	int steps;                      // +0x2c
};

class cSC4PlumbingSimulator
{
public:
	int GetDistanceToWater(int x, int z, int type, int radius);

	char pad_0x00[0x18];
	cISC4City *city;
};

#pragma code_seg(".text$00440850")
bool SpiralIterator::GetNext(int &cellX, int &cellZ)
{
	if (state == 2)
		return false;
	if (state == 0)
	{
		state = 1;
	}
	else
	{
		if (alongX)
		{
			if (direction > 0)
			{
				if (++x > range.right)
					x = ringX;
				if (x == ringX)
					Turn();
			}
			else
			{
				if (--x < range.left)
					x = ringX;
				if (x == ringX)
					Turn();
			}
		}
		else
		{
			if (direction > 0)
			{
				if (++z > range.bottom)
					z = ringZ;
				if (z == ringZ)
					Turn();
			}
			else
			{
				if (--z < range.top)
					z = ringZ;
				if (z == ringZ)
					Turn();
			}
		}
	}
	if (finished == 0xf)
	{
		state = 2;
		return false;
	}
	cellX = x;
	cellZ = z;
	return true;
}
#pragma code_seg()

#pragma code_seg(".text$006DB2B0")
int cSC4PlumbingSimulator::GetDistanceToWater(int x, int z, int type, int radius)
{
	if (type == 2)
		return 0;
	cISTETerrain *terrain = city->GetTerrain();
	if (terrain)
	{
		int countX = terrain->CellCountX();
		int countZ = terrain->CellCountZ();
		cRZRect bounds(x - radius, z - radius, x + radius, z + radius);
		if (bounds.left < 0)
			bounds.left = 0;
		if (bounds.top < 0)
			bounds.top = 0;
		if (bounds.right >= countX)
			bounds.right = countX - 1;
		if (bounds.bottom >= countZ)
			bounds.bottom = countZ - 1;
		SpiralIterator spiral;
		spiral.SetBounds(bounds);
		spiral.Reset(x, z);
		while (spiral.GetNext(x, z))
		{
			if (terrain->CellHasWater(x, z))
				return spiral.Steps();
		}
	}
	return -1;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/SpiralIterator/GM230_00440850_M.cpp
// merge-vas: 006DB2B0
