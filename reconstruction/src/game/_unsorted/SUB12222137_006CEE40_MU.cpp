#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cISC4City.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"

class cSC4NeighborsSimulator_006CEE40
{
public:
	virtual void vfn_0x00_006CEE40(); virtual void vfn_0x04_006CEE40(); virtual void vfn_0x08_006CEE40(); virtual void vfn_0x0c_006CEE40();
	virtual void vfn_0x10_006CEE40(); virtual void vfn_0x14_006CEE40(); virtual void vfn_0x18_006CEE40();
	virtual void DeleteConnection_006CEE40(int connectionType, int cellX, int cellZ);   // +0x1c
	void DeleteOccupantConnection(cISC4Occupant *occupant);
	char pad_0x04[0x14 - 0x04];
	cISC4City *city;   // +0x14
};

#pragma code_seg(".text$006CEE40")
void cSC4NeighborsSimulator_006CEE40::DeleteOccupantConnection(cISC4Occupant *occupant)
{
	uint32_t type = occupant->GetType();
	int connectionType = 0;
	if (type == 0xc772bf98)
	{
		cRZAutoRefCount<cISC4NetworkOccupant> network;
		if (occupant->QueryInterface(0xa821ef94, (void **)&network.p))
		{
			if (network->IsOfType(4))
				connectionType = 5;
			if (network->IsOfType(11))
				connectionType = 10;
			if (network->IsOfType(0))
				connectionType = 2;
			if (network->IsOfType(6))
				connectionType = 8;
			if (network->IsOfType(12))
				connectionType = 12;
			if (network->IsOfType(2))
				connectionType = 3;
			if (network->IsOfType(7))
				connectionType = 6;
			if (network->IsOfType(8))
				connectionType = 7;
			if (network->IsOfType(9))
				connectionType = 11;
			if (network->IsOfType(1))
				connectionType = 1;
		}
	}
	else if (type == 0x2890d4de)
	{
		connectionType = 4;
	}
	if (connectionType != 0)
	{
		cS3DVector3 position;
		occupant->GetPosition(&position);
		int cellX, cellZ;
		city->PositionToCell(position.x, position.z, cellX, cellZ);
		if (cellX == 0)
		{
			cellX = -1;
			DeleteConnection_006CEE40(connectionType, cellX, cellZ);
			++cellX;
		}
		else if (cellX == city->CellCountX() - 1)
		{
			++cellX;
			DeleteConnection_006CEE40(connectionType, cellX, cellZ);
			--cellX;
		}
		if (cellZ == 0)
		{
			cellZ = -1;
			DeleteConnection_006CEE40(connectionType, cellX, cellZ);
		}
		else if (cellZ == city->CellCountZ() - 1)
		{
			++cellZ;
			DeleteConnection_006CEE40(connectionType, cellX, cellZ);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
