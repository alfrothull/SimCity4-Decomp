#include "cS3DVector3.h"
#include "cRZRandom.h"
#include "cISC4City.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"

extern const float DAT_00b227cc_00516C40;
struct cCellRect_00516C40 { int left, top, right, bottom; };
extern cISC4City *gCity_00516C40;                                  // 0x00B43CEC
class cSC4AutomataController_00516C40
{
public:
	void GetLotFacingPoint(cS3DVector3 *point) const;
	int pad_0x00[3];
	cISC4Occupant *occupant;                              // +0x0c
	int pad_0x10;
	cS3DVector3 position;                                 // +0x14
};
#pragma code_seg(".text$00516C40")
void cSC4AutomataController_00516C40::GetLotFacingPoint(cS3DVector3 *point) const
{
	cRZRandom random(-1);
	cS3DVector3 start(DAT_00b227cc_00516C40);
	cS3DVector3 end(DAT_00b227cc_00516C40);
	if (occupant)
	{
		cISC4LotManager *lotManager = gCity_00516C40->GetLotManager();
		if (lotManager && occupant)
		{
			cISC4Lot *lot = lotManager->GetOccupantLot(occupant);
			if (lot)
			{
				cCellRect_00516C40 cells;
				lot->GetBoundingRect(reinterpret_cast<SC4Rect<int32_t> &>(cells));
				cS3DVector3 topLeft_00516C40(static_cast<float>(cells.left << 4), 0.0f, static_cast<float>(cells.top << 4));
				cS3DVector3 bottomRight_00516C40(static_cast<float>((cells.right + 1) << 4), 0.0f, static_cast<float>((cells.bottom + 1) << 4));
				switch (lot->GetFacing())
				{
					case 0:
						start.x = topLeft_00516C40.x;
						start.y = 0.0f;
						start.z = topLeft_00516C40.z - 1.0f;
						end.x = bottomRight_00516C40.x;
						end.y = 0.0f;
						end.z = topLeft_00516C40.z - 1.0f;
						break;
					case 1:
						start.x = bottomRight_00516C40.x + 1.0f;
						start.y = 0.0f;
						start.z = topLeft_00516C40.z;
						end.x = bottomRight_00516C40.x + 1.0f;
						end.y = 0.0f;
						end.z = bottomRight_00516C40.z;
						break;
					case 2:
						start.x = bottomRight_00516C40.x;
						start.y = 0.0f;
						start.z = bottomRight_00516C40.z + 1.0f;
						end.x = topLeft_00516C40.x;
						end.y = 0.0f;
						end.z = bottomRight_00516C40.z + 1.0f;
						break;
					case 3:
						start.x = topLeft_00516C40.x - 1.0f;
						start.y = 0.0f;
						start.z = bottomRight_00516C40.z;
						end.x = topLeft_00516C40.x - 1.0f;
						end.y = 0.0f;
						end.z = topLeft_00516C40.z;
						break;
				}
				*point = start + (end - start) * 0.5f;
				return;
			}
		}
		occupant->GetPosition(point);
		return;
	}
	*point = position;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
