#include <stddef.h>
#include <math.h>
#include <float.h>
#include <hash_set>
#include "cRZAutoRefCount.h"
#pragma intrinsic(sqrt)
#include "cS3DVector2.h"
#include "cISC4Automaton.h"
#include "cISC4City.h"
#include "cISC4CitySituationAdvice.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"

extern float DAT_00b227e0_00526A20;   // the "unset" coordinate
struct cS3DVector3
{
	float x, y, z;
	cS3DVector3() : x(DAT_00b227e0_00526A20), y(DAT_00b227e0_00526A20), z(DAT_00b227e0_00526A20) {}
	cS3DVector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	// codegen-only: __forceinline, because a plain inline member is called out of line here.
	__forceinline float Length() const { return (float)sqrt(x * x + y * y + z * z); }
};
inline cS3DVector3 operator-(const cS3DVector3 &a, const cS3DVector3 &b) { return cS3DVector3(a.x - b.x, a.y - b.y, a.z - b.z); }
bool PointInRectangle2D_00526A20(const cS3DVector2 &point, const cS3DVector2 &low, const cS3DVector2 &high);   // 0x5D68B0
bool LinesIntersect2D_00526A20(const cS3DVector2 &a0, const cS3DVector2 &a1, const cS3DVector2 &b0, const cS3DVector2 &b1, cS3DVector2 &out);   // 0x5D74D0
float LengthOfLine2D_00526A20(const cS3DVector2 &a, const cS3DVector2 &b);   // 0x5D76A0
inline float Smaller_00526A20(float a, float b) { return a < b ? a : b; }

struct sCellRect_00526A20 { int left, top, right, bottom; };
// The 4-byte keys of targetCells hold a cell position.
struct sCellKey_00526A20 { unsigned short x, z; };
extern cISC4City *gCity_00526A20;   // 0xB43CEC
struct sTargetArea_00526A20 { int pad_0x00[3]; const sCellRect_00526A20 *cells; };   // TODO(layout)

struct cSC4CitySituationManager_00526A20
{
	char pad_0x000[0x9f4];
	cISC4CitySituationAdvice *situation;           // +0x9f4
	char pad_0x9f8[0x28];
	cRZAutoRefCount<cISC4LotManager> lotManager;         // +0xa20
	char pad_0xa24[0x28];
	// smart pointers: the old object is released on assignment (0x5250AA, 0x5286DA); lotManager is released by 0x527AC0
	cRZAutoRefCount<cISC4Automaton> activeAutomaton;     // +0xa4c
	cRZAutoRefCount<cISC4Occupant> targetOccupant;       // +0xa50
	char pad_0xa54[4];
	const sTargetArea_00526A20 *targetArea;       // +0xa58
	char pad_0xa5c[0x4c];
	std::hash_set<int> targetCells;      // +0xaa8, packed cell keys
	bool GetActivePosition_00526A20(cS3DVector3 *out);   // 0x5256E0
	float GetDistanceToTarget(bool useOccupantPosition);
};
#pragma code_seg(".text$00526A20")
float cSC4CitySituationManager_00526A20::GetDistanceToTarget(bool useOccupantPosition)
{
	float distance = FLT_MAX;
	if (activeAutomaton)
	{
		cS3DVector3 position;
		cS3DVector3 target;
		if (useOccupantPosition)
			activeAutomaton->GetPosition(position);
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
						cISC4Lot *lot = lotManager->GetOccupantLot(targetOccupant);
						if (lot)
						{
							lot->GetBoundingRect(reinterpret_cast<SC4Rect<int32_t> &>(cells));
							haveCells = true;
						}
					}
					if (haveCells)
					{
						cS3DVector2 start;
					start.x = position.x;
					start.y = position.z;
						cS3DVector2 end;
					end.x = target.x;
					end.y = target.z;
						cS3DVector2 low;
					low.x = (float)(cells.left * 16);
					low.y = (float)(cells.top * 16);
						cS3DVector2 high;
					high.x = (float)((cells.right + 1) * 16);
					high.y = (float)((cells.bottom + 1) * 16);
						if (PointInRectangle2D_00526A20(start, low, high))
							return 0.0f;
						cS3DVector2 crossing;
						cS3DVector2 corner, nextCorner;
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
				cS3DVector3 center;
				gCity_00526A20->CellCenterToPosition(cellX, cellZ, center.x, center.z);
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
