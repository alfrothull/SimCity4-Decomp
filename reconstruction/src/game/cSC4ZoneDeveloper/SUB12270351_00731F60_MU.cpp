// cSC4ZoneDeveloper_00729F90 (00731F60): when a street is placed next to the end of another one, draws the piece that joins them.
#include "cRZAutoRefCount.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4NetworkTool.h"
#include "cISC4Occupant.h"
#include "gzcom.h"

struct SC4CellRect_00729F90 { int left, top, right, bottom; };

// network types, and the mask of the four that carry cars: 1 << 0 | 1 << 3 | 1 << 10 | 1 << 11 == 0xC09
enum
{
	kNetworkRoad = 0,
	kNetworkStreet = 3,
	kNetworkOneWayRoad = 10,
	kNetworkDirtRoad = 11
};

extern bool DAT_00b4b391_00729F90;   // all four types join, not only streets and dirt roads

class cSC4ZoneDeveloper_00729F90
{
public:
	void ConnectStreets(cISC4Occupant *occupant);
	cISC4NetworkOccupant *GetNetwork_00729F90(int x, int y, uint32_t types);   // 0x0072FCA0

private:
	char pad_0x00[0x44];
	cISC4NetworkTool *mDirtRoadTool;   // +0x44
	cISC4NetworkTool *mStreetTool;     // +0x48
	cISC4NetworkTool *mRoadTool;       // +0x4C
};

#pragma code_seg(".text$00729F90")
static __declspec(noinline) bool CanConnectTo_00729F90(cISC4NetworkOccupant *network)
{
	if (DAT_00b4b391_00729F90)
		return network->IsOfType(kNetworkStreet) || network->IsOfType(kNetworkDirtRoad)
			|| network->IsOfType(kNetworkOneWayRoad) || network->IsOfType(kNetworkRoad);
	return (network->IsOfType(kNetworkStreet) || network->IsOfType(kNetworkDirtRoad))
		&& !network->IsOfType(kNetworkOneWayRoad) && !network->IsOfType(kNetworkRoad);
}
#pragma code_seg()

#pragma code_seg(".text$00731F60")
void cSC4ZoneDeveloper_00729F90::ConnectStreets(cISC4Occupant *occupant)
{
	cRZAutoRefCount<cISC4NetworkOccupant> network;
	if (occupant->QueryInterface(0xa821ef94, network.AsPPVoid()))
	{
		cISC4NetworkTool *tool;
		if (network->IsOfType(kNetworkRoad))
			tool = mRoadTool;
		else if (network->IsOfType(kNetworkOneWayRoad))
			tool = mRoadTool;
		else if (network->IsOfType(kNetworkStreet))
			tool = mStreetTool;
		else if (network->IsOfType(kNetworkDirtRoad))
			tool = mDirtRoadTool;
		else
			tool = 0;

		if (tool && !network->IsImmovable())
		{
			SC4CellRect_00729F90 cells;
			occupant->GetBoundingCityCells(reinterpret_cast<SC4Rect<int32_t> &>(cells));
			int x = cells.left;
			int y = cells.top;
			cISC4NetworkOccupant *neighbour;

			// west: join a neighbour that has one open end only, if that end points to this cell
			--x;
			neighbour = GetNetwork_00729F90(x, y, 0xc09);
			if (neighbour && CanConnectTo_00729F90(neighbour))
			{
				int dirtRoads = 0, streets = 0, roads = 0;
				int dirtRoadSide = -1, streetSide = -1, roadSide = -1;
				for (int side = 0; side < 4; ++side)
				{
					if (neighbour->ConnectsToNeighbor(side, kNetworkStreet))
					{
						++streets;
						streetSide = side;
					}
					else if (neighbour->ConnectsToNeighbor(side, kNetworkDirtRoad))
					{
						++dirtRoads;
						dirtRoadSide = side;
					}
					else if (DAT_00b4b391_00729F90 && neighbour->ConnectsToNeighbor(side, kNetworkRoad))
					{
						++roads;
						roadSide = side;
					}
					else if (DAT_00b4b391_00729F90 && neighbour->ConnectsToNeighbor(side, kNetworkOneWayRoad))
					{
						++roads;
						roadSide = side;
					}
				}
				if (roads + streets + dirtRoads == 1 && (dirtRoadSide == 0 || streetSide == 0 || roadSide == 0))
					tool->PlaceNetworkOccupants(x + 1, y, x, y, 0, 0, 1, -1);
			}

			// north: join a neighbour that has one open end only, if that end points to this cell
			++x;
			--y;
			neighbour = GetNetwork_00729F90(x, y, 0xc09);
			if (neighbour && CanConnectTo_00729F90(neighbour))
			{
				int dirtRoads = 0, streets = 0, roads = 0;
				int dirtRoadSide = -1, streetSide = -1, roadSide = -1;
				for (int side = 0; side < 4; ++side)
				{
					if (neighbour->ConnectsToNeighbor(side, kNetworkStreet))
					{
						++streets;
						streetSide = side;
					}
					else if (neighbour->ConnectsToNeighbor(side, kNetworkDirtRoad))
					{
						++dirtRoads;
						dirtRoadSide = side;
					}
					else if (DAT_00b4b391_00729F90 && neighbour->ConnectsToNeighbor(side, kNetworkRoad))
					{
						++roads;
						roadSide = side;
					}
					else if (DAT_00b4b391_00729F90 && neighbour->ConnectsToNeighbor(side, kNetworkOneWayRoad))
					{
						++roads;
						roadSide = side;
					}
				}
				if (roads + streets + dirtRoads == 1 && (dirtRoadSide == 1 || streetSide == 1 || roadSide == 1))
					tool->PlaceNetworkOccupants(x, y + 1, x, y, 0, 0, 1, -1);
			}

			// east: join a neighbour that has one open end only, if that end points to this cell
			++y;
			++x;
			neighbour = GetNetwork_00729F90(x, y, 0xc09);
			if (neighbour && CanConnectTo_00729F90(neighbour))
			{
				int dirtRoads = 0, streets = 0, roads = 0;
				int dirtRoadSide = -1, streetSide = -1, roadSide = -1;
				for (int side = 0; side < 4; ++side)
				{
					if (neighbour->ConnectsToNeighbor(side, kNetworkStreet))
					{
						++streets;
						streetSide = side;
					}
					else if (neighbour->ConnectsToNeighbor(side, kNetworkDirtRoad))
					{
						++dirtRoads;
						dirtRoadSide = side;
					}
					else if (DAT_00b4b391_00729F90 && neighbour->ConnectsToNeighbor(side, kNetworkRoad))
					{
						++roads;
						roadSide = side;
					}
					else if (DAT_00b4b391_00729F90 && neighbour->ConnectsToNeighbor(side, kNetworkOneWayRoad))
					{
						++roads;
						roadSide = side;
					}
				}
				if (roads + streets + dirtRoads == 1 && (dirtRoadSide == 2 || streetSide == 2 || roadSide == 2))
					tool->PlaceNetworkOccupants(x - 1, y, x, y, 0, 0, 1, -1);
			}

			// south: join a neighbour that has one open end only, if that end points to this cell
			--x;
			++y;
			neighbour = GetNetwork_00729F90(x, y, 0xc09);
			if (neighbour && CanConnectTo_00729F90(neighbour))
			{
				int dirtRoads = 0, streets = 0, roads = 0;
				int dirtRoadSide = -1, streetSide = -1, roadSide = -1;
				for (int side = 0; side < 4; ++side)
				{
					if (neighbour->ConnectsToNeighbor(side, kNetworkStreet))
					{
						++streets;
						streetSide = side;
					}
					else if (neighbour->ConnectsToNeighbor(side, kNetworkDirtRoad))
					{
						++dirtRoads;
						dirtRoadSide = side;
					}
					else if (DAT_00b4b391_00729F90 && neighbour->ConnectsToNeighbor(side, kNetworkRoad))
					{
						++roads;
						roadSide = side;
					}
					else if (DAT_00b4b391_00729F90 && neighbour->ConnectsToNeighbor(side, kNetworkOneWayRoad))
					{
						++roads;
						roadSide = side;
					}
				}
				if (roads + streets + dirtRoads == 1 && (dirtRoadSide == 3 || streetSide == 3 || roadSide == 3))
					tool->PlaceNetworkOccupants(x, y - 1, x, y, 0, 0, 1, -1);
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
