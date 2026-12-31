#include <math.h>
#include "cISC4NetworkOccupant.h"

extern float gUndefinedCoordinate_004AF260;                            // 0xB217F0
class cS3DVector3_004AF260
{
public:
	cS3DVector3_004AF260() : x(gUndefinedCoordinate_004AF260), y(gUndefinedCoordinate_004AF260), z(gUndefinedCoordinate_004AF260) {}
	cS3DVector3_004AF260 &operator=(const cS3DVector3_004AF260 &other) { x = other.x; y = other.y; z = other.z; return *this; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
	float x, y, z;
};
// a cell of the network, 16 units wide
// codegen-only: the position is passed around as one struct; two ints give other bytes
struct sNetworkCell_004AF260
{
	int x, z;
	sNetworkCell_004AF260(int cellX, int cellZ) : x(cellX), z(cellZ) {}
};
inline sNetworkCell_004AF260 GetNetworkCell_004AF260(float x, float z) { return sNetworkCell_004AF260((int)(x * 0.0625f), (int)(z * 0.0625f)); }
inline float Sign_004AF260(float value) { return value < 0.0f ? -1.0f : 1.0f; }
inline float Clamp_004AF260(float value, float low, float high) { return value < low ? low : (value > high ? high : value); }
// codegen-only: assigning the result of Clamp directly gives other bytes
inline void ClampTo_004AF260(float &value, float low, float high) { value = Clamp_004AF260(value, low, high); }
class cSC4TrafficNetworkMap_004AF260
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual cISC4NetworkOccupant **SafeGetTileInfoAtCell(int x, int z);       // +0x38
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
	virtual float GetRoadAltitude(float x, float z);                            // +0x48
	virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
	virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
	virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
	virtual void vfn_0x7c(); virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88();
	virtual void vfn_0x8c(); virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98();
	virtual void vfn_0x9c(); virtual void vfn_0xa0(); virtual void vfn_0xa4(); virtual void vfn_0xa8();
	virtual bool ConstrainPointToNetworkTile(cS3DVector3_004AF260 &position, uint32_t networkMask);   // +0xac
	virtual bool ConstrainVectorToNetworkTile(const cS3DVector3_004AF260 &from, cS3DVector3_004AF260 &position, uint32_t networkMask);   // +0xb0
};
#pragma code_seg(".text$004AF260")
// Keeps a moving point on the network. If its new cell has no such network, the point is held at the inner side of each
// edge of its old cell that it crossed, and moved along that edge by the distance it went too far. The first such point in
// a cell with the network is taken, otherwise the point is clamped to its old cell; both put it at the road altitude.
// A point that hardly moved, or crossed no edge, goes to the nearest point of the network.
bool cSC4TrafficNetworkMap_004AF260::ConstrainVectorToNetworkTile(const cS3DVector3_004AF260 &from, cS3DVector3_004AF260 &position, uint32_t networkMask)
{
	bool result = false;
	sNetworkCell_004AF260 cell = GetNetworkCell_004AF260(position.x, position.z);
	cISC4NetworkOccupant **tile = SafeGetTileInfoAtCell(cell.x, cell.z);
	if (tile && *tile && (*tile)->HasAnyNetworkFlag(networkMask))
		return true;
	cS3DVector3_004AF260 delta;
	delta.x = position.x - from.x;
	delta.y = position.y - from.y;
	delta.z = position.z - from.z;
	if (delta.Length() > 1e-05f)
	{
		sNetworkCell_004AF260 fromCell = GetNetworkCell_004AF260(from.x, from.z);
		// bounds of the network cell that holds the start point
		cS3DVector3_004AF260 low, high;
		low.x = (float)(fromCell.x * 16);
		low.z = (float)(fromCell.z * 16);
		high.x = (float)(fromCell.x * 16 + 16);
		high.z = (float)(fromCell.z * 16 + 16);
		cS3DVector3_004AF260 crossings[2];
		int count = 0;
		float signX = Sign_004AF260(delta.x);
		float signZ = Sign_004AF260(delta.z);
		if (position.x < low.x)
		{
			crossings[count] = position;
			crossings[count].z += (low.x - position.x) * signZ;
			crossings[count++].x = low.x;
		}
		else if (position.x >= high.x)
		{
			crossings[count] = position;
			crossings[count].z += (position.x - high.x) * signZ;
			crossings[count++].x = high.x - 0.01f;
		}
		if (position.z < low.z)
		{
			crossings[count] = position;
			crossings[count].x += (low.z - position.z) * signX;
			crossings[count++].z = low.z;
		}
		else if (position.z >= high.z)
		{
			crossings[count] = position;
			crossings[count].x += (position.z - high.z) * signX;
			crossings[count++].z = high.z - 0.01f;
		}
		if (count == 0)
			return ConstrainPointToNetworkTile(position, networkMask);
		for (int i = 0; i < count; ++i)
		{
			sNetworkCell_004AF260 crossedCell = GetNetworkCell_004AF260(crossings[i].x, crossings[i].z);
			cISC4NetworkOccupant **crossed = SafeGetTileInfoAtCell(crossedCell.x, crossedCell.z);
			if (crossed && *crossed && (*crossed)->HasAnyNetworkFlag(networkMask))
			{
				position = crossings[i];
				result = true;
				break;
			}
		}
		if (!result)
		{
			ClampTo_004AF260(position.x, low.x, high.x - 0.01f);
			ClampTo_004AF260(position.z, low.z, high.z - 0.01f);
		}
		position.y = GetRoadAltitude(position.x, position.z);
	}
	else
		result = ConstrainPointToNetworkTile(position, networkMask);
	return result;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
