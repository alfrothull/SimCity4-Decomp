#include "cS3DVector3.h"
#include "cRZRandom.h"
#include "cISC4Occupant.h"
#include "cISC4PropManager.h"
#include "cISC4PropOccupant.h"

extern cRZRandom gRandom_006C4BD0;   // 0xB49AF0
extern cISC4PropManager *gPropManager_006C4BD0;   // 0xB43D10
extern const uint32_t gLargeRubbleTypes_006C4BD0[6];     // 0xAB1AD4
extern const uint32_t gRubbleTypesB_006C4BD0[2];         // 0xAB1AEC
extern const uint32_t gCornerTypesB_006C4BD0[8];         // 0xAB1AF4
extern const int gCornerUsesHighZ_006C4BD0[4];           // 0xAB1B44
extern const int gCornerUsesHighX_006C4BD0[4];           // 0xAB1B54
inline cISC4PropManager *PropManager_006C4BD0() { return gPropManager_006C4BD0; }
#pragma code_seg(".text$006C4BD0")
void __stdcall AddLotRubbleProps_006C4BD0(void *lot, const cS3DVector3 &low, const cS3DVector3 &high, bool flag)
{
	float width = high.x - low.x;
	float depth = high.z - low.z;
	float area = depth * width;
	cS3DVector3 position;
	position.y = low.y;
	bool narrow = width < 10.0f || depth < 10.0f;
	bool large = width > 12.0f && depth > 12.0f;
	int extraCount = (int)(area * 0.0078125);
	for (int i = 0; i < extraCount + 4; i++)
	{
		int orientation;
		uint32_t type;
		if (i < 4)
		{
			if (narrow || !gRandom_006C4BD0.RandomUint32Uniform(2))
				continue;
			uint32_t pick = 0;
			if (large)
				pick = gRandom_006C4BD0.RandomUint32Uniform(flag ? 2 : 6);
			orientation = i;
			if (pick == 0)
				orientation = (i + 2) % 4;
			if (flag)
				type = gCornerTypesB_006C4BD0[pick];
			else
				type = gLargeRubbleTypes_006C4BD0[pick];
			if (gCornerUsesHighX_006C4BD0[i])
				position.x = high.x;
			else
				position.x = low.x;
			if (gCornerUsesHighZ_006C4BD0[i])
				position.z = high.z;
			else
				position.z = low.z;
		}
		else
		{
			orientation = gRandom_006C4BD0.RandomUint32Uniform(4);
			if (flag)
				type = gRubbleTypesB_006C4BD0[gRandom_006C4BD0.RandomUint32Uniform(2)];
			else
				type = gLargeRubbleTypes_006C4BD0[gRandom_006C4BD0.RandomUint32Uniform(6)];
			position.x = (float)gRandom_006C4BD0.RandomDoubleRangeGaussian(low.x, high.x);
			position.z = (float)gRandom_006C4BD0.RandomDoubleRangeGaussian(low.z, high.z);
		}
		if (type)
		{
			cISC4PropOccupant *prop;
			if (PropManager_006C4BD0()->CreateProp(type, prop))
			{
				if (prop->AsOccupant()->Init())
				{
					prop->AsOccupant()->SetFlag(0x40);
					prop->SetOrientation(orientation);
					prop->AsOccupant()->SetPosition(reinterpret_cast<const cS3DVector3 *>(&position));
					cS3DVector3 boundsLow, boundsHigh;
					prop->AsOccupant()->GetBoundingBox(&boundsLow, &boundsHigh);
					if (boundsLow.x < low.x)
						position.x += low.x - boundsLow.x;
					else if (boundsHigh.x > high.x)
						position.x += high.x - boundsHigh.x;
					if (boundsLow.z < low.z)
						position.z += low.z - boundsLow.z;
					else if (boundsHigh.z > high.z)
						position.z += high.z - boundsHigh.z;
					prop->AsOccupant()->SetPosition(reinterpret_cast<const cS3DVector3 *>(&position));
					PropManager_006C4BD0()->AddLotProp(reinterpret_cast<cISC4Lot *>(lot), prop->AsOccupant());
				}
				prop->Release();
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
