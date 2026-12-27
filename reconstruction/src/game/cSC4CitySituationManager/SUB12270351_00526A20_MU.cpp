#include <stddef.h>
#include <math.h>
#include <float.h>
#include <hash_set>
#include "cRZAutoRefCount.h"
#pragma intrinsic(sqrt)
typedef unsigned int uint32_t;

extern float DAT_00b227e0_00526A20;   // the "unset" coordinate
struct cS3DVector3_00526A20
{
	float x, y, z;
	cS3DVector3_00526A20() : x(DAT_00b227e0_00526A20), y(DAT_00b227e0_00526A20), z(DAT_00b227e0_00526A20) {}
	cS3DVector3_00526A20(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	// codegen-only: __forceinline, because a plain inline member is called out of line here.
	__forceinline float Length() const { return (float)sqrt(x * x + y * y + z * z); }
};
inline cS3DVector3_00526A20 operator-(const cS3DVector3_00526A20 &a, const cS3DVector3_00526A20 &b) { return cS3DVector3_00526A20(a.x - b.x, a.y - b.y, a.z - b.z); }
struct cS3DVector2_00526A20
{
	float x, y;
	cS3DVector2_00526A20() {}
	cS3DVector2_00526A20(float x_, float y_) : x(x_), y(y_) {}
};
bool PointInRectangle2D_00526A20(const cS3DVector2_00526A20 &point, const cS3DVector2_00526A20 &low, const cS3DVector2_00526A20 &high);   // 0x5D68B0
bool LinesIntersect2D_00526A20(const cS3DVector2_00526A20 &a0, const cS3DVector2_00526A20 &a1, const cS3DVector2_00526A20 &b0, const cS3DVector2_00526A20 &b1, cS3DVector2_00526A20 &out);   // 0x5D74D0
float LengthOfLine2D_00526A20(const cS3DVector2_00526A20 &a, const cS3DVector2_00526A20 &b);   // 0x5D76A0
inline float Smaller_00526A20(float a, float b) { return a < b ? a : b; }

struct sCellRect_00526A20 { int left, top, right, bottom; };
// The 4-byte keys of targetCells hold a cell position.
struct sCellKey_00526A20 { unsigned short x, z; };
struct cISC4Automaton_00526A20
{
	virtual void vfn_0x00_00526A20(); virtual void vfn_0x04_00526A20(); virtual void vfn_0x08_00526A20(); virtual void vfn_0x0c_00526A20(); virtual void vfn_0x10_00526A20(); virtual void vfn_0x14_00526A20(); virtual void vfn_0x18_00526A20();
	virtual void GetPosition(cS3DVector3_00526A20 *out);        // +0x1c
};
struct cISC4Occupant_00526A20
{
	virtual void vfn_0x00_00526A20(); virtual void vfn_0x04_00526A20(); virtual void vfn_0x08_00526A20(); virtual void vfn_0x0c_00526A20(); virtual void vfn_0x10_00526A20(); virtual void vfn_0x14_00526A20(); virtual void vfn_0x18_00526A20(); virtual void vfn_0x1c_00526A20();
	virtual void GetPosition(cS3DVector3_00526A20 *out);        // +0x20
};
struct cISC4Lot_00526A20
{
	virtual void vfn_0x00_00526A20(); virtual void vfn_0x04_00526A20(); virtual void vfn_0x08_00526A20(); virtual void vfn_0x0c_00526A20(); virtual void vfn_0x10_00526A20(); virtual void vfn_0x14_00526A20(); virtual void vfn_0x18_00526A20(); virtual void vfn_0x1c_00526A20(); virtual void vfn_0x20_00526A20(); virtual void vfn_0x24_00526A20(); virtual void vfn_0x28_00526A20(); virtual void vfn_0x2c_00526A20(); virtual void vfn_0x30_00526A20(); virtual void vfn_0x34_00526A20();
	virtual void GetBoundingRect(sCellRect_00526A20 *out);          // +0x38
};
struct cISC4LotManager_00526A20
{
	virtual void vfn_0x00_00526A20(); virtual void vfn_0x04_00526A20(); virtual void vfn_0x08_00526A20(); virtual void vfn_0x0c_00526A20(); virtual void vfn_0x10_00526A20(); virtual void vfn_0x14_00526A20(); virtual void vfn_0x18_00526A20(); virtual void vfn_0x1c_00526A20(); virtual void vfn_0x20_00526A20(); virtual void vfn_0x24_00526A20(); virtual void vfn_0x28_00526A20(); virtual void vfn_0x2c_00526A20(); virtual void vfn_0x30_00526A20(); virtual void vfn_0x34_00526A20();
	virtual cISC4Lot_00526A20 *GetOccupantLot(cISC4Occupant_00526A20 *occupant);   // +0x38
};
struct cISC4CitySituationAdvice_00526A20
{
	virtual void vfn_0x00_00526A20(); virtual void vfn_0x04_00526A20(); virtual void vfn_0x08_00526A20(); virtual void vfn_0x0c_00526A20();
	virtual int GetSuccessCondition();                         // +0x10
	virtual void vfn_0x14_00526A20(); virtual void vfn_0x18_00526A20(); virtual void vfn_0x1c_00526A20(); virtual void vfn_0x20_00526A20(); virtual void vfn_0x24_00526A20(); virtual void vfn_0x28_00526A20(); virtual void vfn_0x2c_00526A20(); virtual void vfn_0x30_00526A20(); virtual void vfn_0x34_00526A20(); virtual void vfn_0x38_00526A20();
	virtual bool CheckSituationFlag(uint32_t flag);               // +0x3c
};
struct cISC4City_00526A20
{
	virtual void vfn_0x00_00526A20(); virtual void vfn_0x04_00526A20(); virtual void vfn_0x08_00526A20(); virtual void vfn_0x0c_00526A20(); virtual void vfn_0x10_00526A20(); virtual void vfn_0x14_00526A20(); virtual void vfn_0x18_00526A20(); virtual void vfn_0x1c_00526A20(); virtual void vfn_0x20_00526A20(); virtual void vfn_0x24_00526A20(); virtual void vfn_0x28_00526A20(); virtual void vfn_0x2c_00526A20(); virtual void vfn_0x30_00526A20(); virtual void vfn_0x34_00526A20(); virtual void vfn_0x38_00526A20(); virtual void vfn_0x3c_00526A20(); virtual void vfn_0x40_00526A20(); virtual void vfn_0x44_00526A20(); virtual void vfn_0x48_00526A20(); virtual void vfn_0x4c_00526A20(); virtual void vfn_0x50_00526A20(); virtual void vfn_0x54_00526A20(); virtual void vfn_0x58_00526A20(); virtual void vfn_0x5c_00526A20(); virtual void vfn_0x60_00526A20(); virtual void vfn_0x64_00526A20(); virtual void vfn_0x68_00526A20(); virtual void vfn_0x6c_00526A20(); virtual void vfn_0x70_00526A20(); virtual void vfn_0x74_00526A20(); virtual void vfn_0x78_00526A20(); virtual void vfn_0x7c_00526A20(); virtual void vfn_0x80_00526A20(); virtual void vfn_0x84_00526A20(); virtual void vfn_0x88_00526A20(); virtual void vfn_0x8c_00526A20(); virtual void vfn_0x90_00526A20(); virtual void vfn_0x94_00526A20(); virtual void vfn_0x98_00526A20(); virtual void vfn_0x9c_00526A20(); virtual void vfn_0xa0_00526A20(); virtual void vfn_0xa4_00526A20(); virtual void vfn_0xa8_00526A20(); virtual void vfn_0xac_00526A20(); virtual void vfn_0xb0_00526A20(); virtual void vfn_0xb4_00526A20(); virtual void vfn_0xb8_00526A20(); virtual void vfn_0xbc_00526A20(); virtual void vfn_0xc0_00526A20(); virtual void vfn_0xc4_00526A20(); virtual void vfn_0xc8_00526A20(); virtual void vfn_0xcc_00526A20(); virtual void vfn_0xd0_00526A20(); virtual void vfn_0xd4_00526A20(); virtual void vfn_0xd8_00526A20(); virtual void vfn_0xdc_00526A20(); virtual void vfn_0xe0_00526A20(); virtual void vfn_0xe4_00526A20(); virtual void vfn_0xe8_00526A20(); virtual void vfn_0xec_00526A20(); virtual void vfn_0xf0_00526A20(); virtual void vfn_0xf4_00526A20(); virtual void vfn_0xf8_00526A20(); virtual void vfn_0xfc_00526A20(); virtual void vfn_0x100_00526A20(); virtual void vfn_0x104_00526A20(); virtual void vfn_0x108_00526A20(); virtual void vfn_0x10c_00526A20(); virtual void vfn_0x110_00526A20(); virtual void vfn_0x114_00526A20(); virtual void vfn_0x118_00526A20(); virtual void vfn_0x11c_00526A20(); virtual void vfn_0x120_00526A20(); virtual void vfn_0x124_00526A20(); virtual void vfn_0x128_00526A20(); virtual void vfn_0x12c_00526A20(); virtual void vfn_0x130_00526A20(); virtual void vfn_0x134_00526A20(); virtual void vfn_0x138_00526A20(); virtual void vfn_0x13c_00526A20(); virtual void vfn_0x140_00526A20(); virtual void vfn_0x144_00526A20(); virtual void vfn_0x148_00526A20(); virtual void vfn_0x14c_00526A20(); virtual void vfn_0x150_00526A20(); virtual void vfn_0x154_00526A20(); virtual void vfn_0x158_00526A20(); virtual void vfn_0x15c_00526A20(); virtual void vfn_0x160_00526A20(); virtual void vfn_0x164_00526A20(); virtual void vfn_0x168_00526A20(); virtual void vfn_0x16c_00526A20(); virtual void vfn_0x170_00526A20();
	virtual int CellCountX();                       // +0x174
	virtual int CellCountZ();                       // +0x178
	virtual void vfn_0x17c_00526A20(); virtual void vfn_0x180_00526A20();
	virtual void CellCenterToPosition(int cellX, int cellZ, float *x, float *z);   // +0x184
};
extern cISC4City_00526A20 *gCity_00526A20;   // 0xB43CEC
struct sTargetArea_00526A20 { int pad_0x00[3]; const sCellRect_00526A20 *cells; };   // TODO(layout)

struct cSC4CitySituationManager_00526A20
{
	char pad_0x000[0x9f4];
	cISC4CitySituationAdvice_00526A20 *situation;           // +0x9f4
	char pad_0x9f8[0x28];
	cRZAutoRefCount<cISC4LotManager_00526A20> lotManager;         // +0xa20
	char pad_0xa24[0x28];
	// smart pointers: the old object is released on assignment (0x5250AA, 0x5286DA); lotManager is released by 0x527AC0
	cRZAutoRefCount<cISC4Automaton_00526A20> activeAutomaton;     // +0xa4c
	cRZAutoRefCount<cISC4Occupant_00526A20> targetOccupant;       // +0xa50
	char pad_0xa54[4];
	const sTargetArea_00526A20 *targetArea;       // +0xa58
	char pad_0xa5c[0x4c];
	std::hash_set<int> targetCells;      // +0xaa8, packed cell keys
	bool GetActivePosition_00526A20(cS3DVector3_00526A20 *out);   // 0x5256E0
	float GetDistanceToTarget(bool useOccupantPosition);
};
#pragma code_seg(".text$00526A20")
float cSC4CitySituationManager_00526A20::GetDistanceToTarget(bool useOccupantPosition)
{
	float distance = FLT_MAX;
	if (activeAutomaton)
	{
		cS3DVector3_00526A20 position;
		cS3DVector3_00526A20 target;
		if (useOccupantPosition)
			activeAutomaton->GetPosition(&position);
		else if (!GetActivePosition_00526A20(&position))
			return FLT_MAX;
		if (targetOccupant)
		{
			targetOccupant->GetPosition(&target);
			target.y = position.y;
			if (situation->CheckSituationFlag(0x10))
			{
				if (lotManager)
				{
					sCellRect_00526A20 cells;
					bool haveCells = false;
					if (targetArea)
					{
						if (targetArea->cells)
						{
							cells = *targetArea->cells;
							haveCells = true;
						}
					}
					else
					{
						cISC4Lot_00526A20 *lot = lotManager->GetOccupantLot(targetOccupant);
						if (lot)
						{
							lot->GetBoundingRect(&cells);
							haveCells = true;
						}
					}
					if (haveCells)
					{
						cS3DVector2_00526A20 start;
					start.x = position.x;
					start.y = position.z;
						cS3DVector2_00526A20 end;
					end.x = target.x;
					end.y = target.z;
						cS3DVector2_00526A20 low;
					low.x = (float)(cells.left * 16);
					low.y = (float)(cells.top * 16);
						cS3DVector2_00526A20 high;
					high.x = (float)((cells.right + 1) * 16);
					high.y = (float)((cells.bottom + 1) * 16);
						if (PointInRectangle2D_00526A20(start, low, high))
							return 0.0f;
						cS3DVector2_00526A20 crossing;
						cS3DVector2_00526A20 corner, nextCorner;
						corner.x = low.x;
						corner.y = low.y;
						nextCorner.x = high.x;
						nextCorner.y = low.y;
						if (LinesIntersect2D_00526A20(start, end, corner, nextCorner, crossing))
							return LengthOfLine2D_00526A20(crossing, start);
						corner.x = high.x;
						corner.y = high.y;
						if (LinesIntersect2D_00526A20(start, end, nextCorner, corner, crossing))
							return LengthOfLine2D_00526A20(crossing, start);
						nextCorner.x = low.x;
						nextCorner.y = high.y;
						if (LinesIntersect2D_00526A20(start, end, corner, nextCorner, crossing))
							return LengthOfLine2D_00526A20(crossing, start);
						corner.x = low.x;
						corner.y = low.y;
						if (LinesIntersect2D_00526A20(start, end, nextCorner, corner, crossing))
							distance = LengthOfLine2D_00526A20(crossing, start);
					}
					else
						distance = (target - position).Length();
				}
			}
			else
				distance = (target - position).Length();
		}
		else switch (situation->GetSuccessCondition())
		{
		case 2:
		{
			float width = (float)(gCity_00526A20->CellCountX() * 16);
			float depth = (float)(gCity_00526A20->CellCountZ() * 16);
			float edgeX = Smaller_00526A20(position.x, width - position.x);
			float edgeZ = Smaller_00526A20(position.z, depth - position.z);
			distance = Smaller_00526A20(edgeX, edgeZ);
			break;
		}
		case 5:
			if (targetCells.size() != 0)
			{
				const sCellKey_00526A20 &cell = reinterpret_cast<const sCellKey_00526A20 &>(*targetCells.begin());
				unsigned short cellX = cell.x;
				unsigned short cellZ = cell.z;
				cS3DVector3_00526A20 center;
				gCity_00526A20->CellCenterToPosition(cellX, cellZ, &center.x, &center.z);
				center.y = position.y;
				distance = (center - position).Length();
			}
			break;
		}
	}
	return distance;
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
