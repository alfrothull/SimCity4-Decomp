#include <stddef.h>
#include <list>
#include <vector>
#include "cISC4City.h"

extern cISC4City *DAT_00b43cec_0051C090;

class cSC4Occupant_0051C090;
typedef std::list<cSC4Occupant_0051C090 *> OccupantList_0051C090;
struct OccupantCell_0051C090
{
	OccupantList_0051C090 occupants;
};

// The game's vector takes the fill value of resize by reference (0x0051B350).
class CellVector_0051C090 : public std::vector<OccupantCell_0051C090>
{
public:
	void Resize(size_t count, const OccupantCell_0051C090 &value)
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), value);
	}
	void Resize(size_t count) { Resize(count, OccupantCell_0051C090()); }
};

class cSC4CellGrid_0051C090
{
public:
	CellVector_0051C090 cells;       // +0x00
	uint8_t cellCountX;     // +0x0c
	uint8_t cellCountZ;     // +0x0d
	uint8_t shift;          // +0x0e
	float worldSizeX;       // +0x10
	float worldSizeZ;       // +0x14

	bool Init();
};

// Makes one empty occupant list per grid cell; a grid cell covers 8 x 8 city cells.
#pragma code_seg(".text$0051C090")
bool cSC4CellGrid_0051C090::Init()
{
	int cityCells = DAT_00b43cec_0051C090->CellCountX();
	uint8_t size = (uint8_t)(cityCells / 8);
	cellCountX = size;
	cellCountZ = size;
	shift = 0;
	while (shift < 32 && (1 << shift) != size)
		++shift;
	cells.Resize(cellCountX * cellCountZ);
	worldSizeX = (float)(cityCells * 16);
	worldSizeZ = (float)(DAT_00b43cec_0051C090->CellCountZ() * 16);
	return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
