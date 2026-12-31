#include <math.h>
#include "cRZRect.h"
#pragma intrinsic(sqrt)
#include "cS3DVector3.h"
#include "cISC4City.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"

struct Vec2_0055C480 { float x, z; };
extern cISC4City *gCity_0055C480;   // 0xB43CEC
class cSC4Vehicle_0055C480
{
public:
	void Check2DIntersection_0055C480(float x0, float z0, float x1, float z1, const cS3DVector3 &from, float length, cS3DVector3 &to, float &nearest);   // 0x55C350
	void RestrictPlayerDrivePosition(const cS3DVector3 &from, cS3DVector3 &to);
};
#pragma code_seg(".text$0055C480")
void cSC4Vehicle_0055C480::RestrictPlayerDrivePosition(const cS3DVector3 &from, cS3DVector3 &to)
{
	cISC4City *city = gCity_0055C480;
	cISC4LotManager *lotManager = city->GetLotManager();
	float dx = to.x - from.x;
	float dy = to.y - from.y;
	float dz = to.z - from.z;
	float planar = dz * dz + dx * dx;
	float length = (float)sqrt(planar + dy * dy);
	if (length > 1e-5f)
	{
		Vec2_0055C480 low, high;
		cISC4Lot *lot;
		{
			int cellX, cellZ;
			city->PositionToCell(to.x, to.z, cellX, cellZ);
			lot = lotManager->GetLot(cellX, cellZ, false);
		}
		if (lot)
		{
			cRZRect rect;
			lot->GetBoundingRect(reinterpret_cast<SC4Rect<int32_t> &>(rect));
			city->CellCornerToPosition(rect.left, rect.top, low.x, low.z);
			city->CellCornerToPosition(rect.right + 1, rect.bottom + 1, high.x, high.z);
			float nearest = 3.4028235e38f;
			Check2DIntersection_0055C480(low.x, low.z, high.x, low.z, from, length, to, nearest);
			Check2DIntersection_0055C480(high.x, low.z, high.x, high.z, from, length, to, nearest);
			Check2DIntersection_0055C480(high.x, high.z, low.x, high.z, from, length, to, nearest);
			Check2DIntersection_0055C480(low.x, high.z, low.x, low.z, from, length, to, nearest);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
