// flags: o2
// The pair unsigned char rotation and int facing for one value was found by trying: one variable alone is not exact.
#include "cS3DVector3.h"
#include "cISC4NetworkLot.h"
#include "cISC4NetworkOccupant.h"

// One object of a lot configuration.
struct cLotConfigurationObject_0060C9B0
{
	unsigned char kind;
	unsigned char field_0x01;
	unsigned char orientation;   // +0x02
	unsigned char field_0x03;
	cS3DVector3 position;        // +0x04
};
extern const int DAT_00aa78a0[4][4];
class cSC4NetworkLotManager_0060C9B0
{
public:
	void GetObjectPlacement(cISC4NetworkLot *lot, const cLotConfigurationObject_0060C9B0 &object, cS3DVector3 &position, int &orientation);
};

#pragma code_seg(".text$0060C9B0")
void cSC4NetworkLotManager_0060C9B0::GetObjectPlacement(cISC4NetworkLot *lot, const cLotConfigurationObject_0060C9B0 &object, cS3DVector3 &position, int &orientation)
{
	unsigned int cellX, cellZ;
	lot->GetNetworkOccupant()->GetOccupiedCell(cellX, cellZ);
	float minX = (float)(cellX * 16);
	float minZ = (float)(cellZ * 16);
	float maxX = minX + 16.0f;
	float maxZ = minZ + 16.0f;
	unsigned char rotation = lot->GetNetworkOccupant()->GetRotation();
	int facing = rotation;
	cS3DVector3 local(object.position);
	switch (rotation)
	{
	case 0:
		position.x = maxX - local.x;
		position.z = maxZ - local.z;
		break;
	case 1:
		position.x = local.z + minX;
		position.z = maxZ - local.x;
		break;
	case 2:
		position.x = local.x + minX;
		position.z = local.z + minZ;
		break;
	case 3:
		position.x = maxX - local.z;
		position.z = local.x + minZ;
		break;
	default:
		position.x = 0.0f;
		position.z = 0.0f;
		break;
	}
	position.y = lot->GetNetworkOccupant()->GetAltitude(position.x, position.z) + local.y;
	if (lot->GetNetworkOccupant()->GetFlip())
	{
		position.x += 16.0f - (position.x - minX) * 2.0f;
		orientation = DAT_00aa78a0[object.orientation][facing];
	}
	else
	{
		orientation = facing;
		orientation = (object.orientation + facing) % 4;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
