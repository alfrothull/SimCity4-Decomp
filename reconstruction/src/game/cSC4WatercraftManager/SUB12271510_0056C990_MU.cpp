#include <math.h>
#pragma intrinsic(sqrt, fabs)
#include <hash_map>
#include "cRZAutoRefCount.h"
#include "cISC4City.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"
#include "cISC4PropOccupant.h"
#include "cISTESurfaceWater.h"
#include "cISTETerrain.h"

extern float gVectorInit_0056C990;            // 0x00B22A80

struct cS3DVector3
{
	float x, y, z;
	cS3DVector3() {}
	cS3DVector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3(const cS3DVector3 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3 &operator=(const cS3DVector3 &o) { (*this)[0] = o[0]; (*this)[1] = o[1]; (*this)[2] = o[2]; return *this; }
	float &operator[](int i) { return (&x)[i]; }
	float operator[](int i) const { return (&x)[i]; }
	cS3DVector3 operator-() const { return cS3DVector3(-x, -y, -z); }
	cS3DVector3 operator*(float s) const { return cS3DVector3(x * s, y * s, z * s); }
	cS3DVector3 operator-(const cS3DVector3 &o) const { return cS3DVector3(x - o.x, y - o.y, z - o.z); }
	cS3DVector3 &operator+=(const cS3DVector3 &o) { x += o.x; y += o.y; z += o.z; return *this; }
	float Length() const;
};
inline float cS3DVector3::Length() const { return (float)sqrt(x * x + y * y + z * z); }

#define SLOTS4_0056C990(n) virtual void vfn_##n##0(); virtual void vfn_##n##4(); virtual void vfn_##n##8(); virtual void vfn_##n##c();
struct cSC4SimGridUint16_0056C990
{
	SLOTS4_0056C990(0x0)
	virtual void vfn_0x10_0056C990(); virtual void vfn_0x14_0056C990(); virtual void vfn_0x18_0056C990();
	virtual unsigned short vfn_0x1c(int cellX, int cellZ);                             // 0x0045E470: the value of the cell
};
extern cISC4City *gCity_0056C990;                 // 0x00B43CEC
extern cISTESurfaceWater *gSurfaceWater_0056C990; // 0x00B43CF0
extern cISTETerrain *gTerrain_0056C990;           // 0x00B43CF4
// called twice in one argument list, as in the matched 0x0057D4C0 and 0x00610120: the binary reads the global once for both size calls
inline cISC4City *City_0056C990() { return gCity_0056C990; }

struct LotHash_0056C990 { size_t operator()(const cRZAutoRefCount<cISC4Lot> &lot) const { return (size_t)lot.p; } };
struct LotEqual_0056C990
{
	bool operator()(const cRZAutoRefCount<cISC4Lot> &a, const cRZAutoRefCount<cISC4Lot> &b) const { return a.p == b.p; }
};
// both maps are keyed by the lot; their names in the game are not known
struct tLotRecord_0xa8c_0056C990 { char pad_0x0[0x14]; cISC4Occupant *occupant; };
typedef std::hash_map<cRZAutoRefCount<cISC4Lot>, tLotRecord_0xa8c_0056C990, LotHash_0056C990, LotEqual_0056C990> LotRecordMap_0056C990;
typedef std::hash_map<cRZAutoRefCount<cISC4Lot>, cISC4Occupant *, LotHash_0056C990, LotEqual_0056C990> LotOccupantMap_0056C990;

struct cCellRect_0056C990
{
	cCellRect_0056C990(int newLeft, int newTop, int newRight, int newBottom) : left(newLeft), top(newTop), right(newRight), bottom(newBottom) {}
	int left, top, right, bottom;
};

class SpiralIterator_0056C990
{
public:
	SpiralIterator_0056C990() : range(0x80000000, 0x80000000, 0x7fffffff, 0x7fffffff), clockwise_0056C990(true), steps(0) { Reset(0, 0); }
	// by value: the binary keeps left and top in ebx and ebp across the calls that compute the other corner
	void SetBounds(cCellRect_0056C990 bounds)
	{
		range = bounds;
		if (range.right < range.left)
			range.right = range.left;
		if (range.bottom < range.top)
			range.bottom = range.top;
	}
	void Reset(int x, int z);            // 0x0043FE10
	void DoXZEnd_0056C990();                     // 0x00440420
	// 0x00440850, visible body (compiles to the bytes of the binary): the original keeps cell values
	// in registers although their addresses went to this call; with only the declaration the rel is 0.378
	bool GetNext(int &cellX, int &cellZ)
	{
		if (state == 2)
			return false;
		if (state == 0)
		{
			state = 1;
		}
		else
		{
			if (alongX != 0)
			{
				if (direction > 0)
				{
					if (++x > range.right) x = ringX;
					if (x != ringX) goto done;
				}
				else
				{
					if (--x < range.left) x = ringX;
					if (x != ringX) goto done;
				}
			}
			else if (direction > 0)
			{
				if (++z > range.bottom) z = ringZ;
				if (z != ringZ) goto done;
			}
			else
			{
				if (--z < range.top) z = ringZ;
				if (z != ringZ) goto done;
			}
			DoXZEnd_0056C990();
		}
	done:
		if (finished == 0xf)
		{
			state = 2;
			return false;
		}
		cellX = x;
		cellZ = z;
		return true;
	}

	int x, z;
	int ringX, ringZ;
	cCellRect_0056C990 range;                     // +0x10
	bool clockwise_0056C990;                      // +0x20
	int direction;                       // +0x24
	char state, alongX, finished;        // +0x28
	int steps;                           // +0x2c
};

class cSC4WatercraftManager_0056C990
{
public:
	SLOTS4_0056C990(0x0) SLOTS4_0056C990(0x1) SLOTS4_0056C990(0x2) SLOTS4_0056C990(0x3) SLOTS4_0056C990(0x4) SLOTS4_0056C990(0x5) SLOTS4_0056C990(0x6)
	virtual void vfn_0x70_0056C990(); virtual void vfn_0x74_0056C990();
	virtual bool CanCreateGroup_0056C990(unsigned long type);                                   // +0x78

	// 0x00568CE0, visible in the original, own name not known; same source as submissions/match/00568CE0.cpp, compiles to the bytes of the binary
	bool GetFrontPoint_0056C990(cISC4Occupant *occupant, cS3DVector3 &position, cS3DVector3 &direction, bool atSide)
	{
		if (!occupant)
			return false;
		occupant->GetPosition(&position);
		position.y = gTerrain_0056C990->GetSeaLevel();
		cS3DVector3 facings[4] = { cS3DVector3(0.0f, 0.0f, 1.0f), cS3DVector3(-1.0f, 0.0f, 0.0f),
			cS3DVector3(0.0f, 0.0f, -1.0f), cS3DVector3(1.0f, 0.0f, 0.0f) };
		cRZAutoRefCount<cISC4PropOccupant> prop;
		if (occupant->QueryInterface(0xe9793a65, (void **)&prop.p) && prop.p)
		{
			int orientation = prop->GetOrientation();
			cS3DVector3 low, high;
			prop->AsOccupant()->GetBoundingBox(&low, &high);
			cS3DVector3 facing = facings[orientation];
			direction = facing;
			float width;
			if (fabs(direction.x) > fabs(direction.z))
				width = high.x - low.x;
			else
				width = high.z - low.z;
			float inverse = 1.0f / facing.Length();
			float normalX = facing.x * inverse;
			direction[0] = normalX;
			float normalY = facing.y * inverse;
			direction[1] = normalY;
			float normalZ = facing.z * inverse;
			direction[2] = normalZ;
			if (atSide)
			{
				facing = -cS3DVector3(-direction.z, 0.0f, direction.x);
				facing = facing * (1.0f / facing.Length());
				width *= 1.0f / 3.0f;
				position += facing * width;
			}
			else
			{
				width *= 0.5f;
				position += cS3DVector3(normalX, normalY, normalZ) * width;
			}
			return true;
		}
		return false;
	}

	unsigned short GetWaterBodyAt_0056C990(cISC4Lot *lot);                                      // 0x00567CE0, name inferred
	bool ClearToLaunchBoat_0056C990(int cellX, int cellZ, int radius);                          // 0x00568FD0
	bool GetRandomCreationPoint(unsigned long type, const cS3DVector3 &nearPosition, float minDistance, float maxDistance,
		cS3DVector3 &position, unsigned long flags, cS3DVector3 *direction);

	char pad_0x4[0xa88];
	LotRecordMap_0056C990 lots_0xa8c;       // +0xa8c
	LotOccupantMap_0056C990 lots_0xaa0;                       // +0xaa0
};

#pragma code_seg(".text$0056C990")
bool cSC4WatercraftManager_0056C990::GetRandomCreationPoint(unsigned long type, const cS3DVector3 &nearPosition, float minDistance,
	float maxDistance, cS3DVector3 &position, unsigned long flags, cS3DVector3 *direction)
{
	if (!CanCreateGroup_0056C990(type))
		return false;
	unsigned short waterBody = 0;
	cSC4SimGridUint16_0056C990 *waterBodies = reinterpret_cast<cSC4SimGridUint16_0056C990 *>(gSurfaceWater_0056C990->GetBodyOfWaterMap());
	cISC4Lot *lot = gCity_0056C990->GetLotManager()->GetLot(nearPosition);
	if (lot)
	{
		cS3DVector3 frontDirection_0056C990(gVectorInit_0056C990, gVectorInit_0056C990, gVectorInit_0056C990);
		cS3DVector3 frontPosition_0056C990(gVectorInit_0056C990, gVectorInit_0056C990, gVectorInit_0056C990);
		bool found = false;
		LotRecordMap_0056C990::iterator record = lots_0xa8c.find(cRZAutoRefCount<cISC4Lot>(lot));
		if (record != lots_0xa8c.end())
		{
			GetFrontPoint_0056C990(record->second.occupant, frontPosition_0056C990, frontDirection_0056C990, false);
			cS3DVector3 offset = frontDirection_0056C990 * 2.0f;
			frontPosition_0056C990 += offset * gCity_0056C990->CellWidthX();
			waterBody = GetWaterBodyAt_0056C990(record->first);
			found = true;
		}
		else
		{
			LotOccupantMap_0056C990::iterator entry = lots_0xaa0.find(cRZAutoRefCount<cISC4Lot>(lot));
			if (entry != lots_0xaa0.end())
			{
				GetFrontPoint_0056C990(entry->second, frontPosition_0056C990, frontDirection_0056C990, false);
				cS3DVector3 offset = frontDirection_0056C990 * 2.0f;
				frontPosition_0056C990 += offset * gCity_0056C990->CellWidthX();
				waterBody = GetWaterBodyAt_0056C990(entry->first);
				found = true;
			}
		}
		if (found)
		{
			int cellX, cellZ;
			gCity_0056C990->PositionToCell(frontPosition_0056C990.x, frontPosition_0056C990.z, cellX, cellZ);
			if (ClearToLaunchBoat_0056C990(cellX, cellZ, 2))
			{
				gCity_0056C990->CellCenterToPosition(cellX, cellZ, position.x, position.z);
				position.y = gTerrain_0056C990->GetSeaLevel();
				if (direction)
					*direction = frontDirection_0056C990;
				return true;
			}
		}
	}

	int fallbackX = -1, fallbackZ = -1;
	int startX, startZ;
	gCity_0056C990->PositionToCell(nearPosition.x, nearPosition.z, startX, startZ);
	int cellX = startX, cellZ = startZ;
	SpiralIterator_0056C990 cells;
	cells.Reset(cellX, cellZ);
	cells.SetBounds(cCellRect_0056C990(0, 0, City_0056C990()->CellCountX(), City_0056C990()->CellCountZ()));
	bool found = false;
	while (cells.GetNext(cellX, cellZ))
	{
		cS3DVector3 cellPosition_0056C990(gVectorInit_0056C990, gVectorInit_0056C990, gVectorInit_0056C990);
		gCity_0056C990->CellCenterToPosition(cellX, cellZ, cellPosition_0056C990.x, cellPosition_0056C990.z);
		if (!lot && (cellPosition_0056C990 - nearPosition).Length() < minDistance)
			continue;
		if (!gCity_0056C990->CellIsInBounds(cellX, cellZ))
			continue;
		if (waterBody == 0 && waterBodies->vfn_0x1c(cellX, cellZ) != 0)
			waterBody = waterBodies->vfn_0x1c(cellX, cellZ);
		if (!ClearToLaunchBoat_0056C990(cellX, cellZ, 2))
			continue;
		if (waterBody == waterBodies->vfn_0x1c(cellX, cellZ))
		{
			found = true;
			break;
		}
		if (fallbackX == -1)
		{
			fallbackX = cellX;
			fallbackZ = cellZ;
		}
	}
	if (!found)
	{
		if (fallbackX == -1)
			return false;
		cellX = fallbackX;
		cellZ = fallbackZ;
	}
	if (gCity_0056C990->LocationIsInBounds((float)cellX, (float)cellZ))
	{
		float x, z;
		gCity_0056C990->CellCenterToPosition(cellX, cellZ, x, z);
		position.x = x;
		position.y = gTerrain_0056C990->GetSeaLevel();
		position.z = z;
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
