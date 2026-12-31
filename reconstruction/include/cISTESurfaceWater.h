#ifndef SC4_CISTESURFACEWATER_H
#define SC4_CISTESURFACEWATER_H
// cISTESurfaceWater: 14 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cISC4Lot;
template <class T> class cISC4SimGrid;
struct cS3DVector3;

class cISTESurfaceWater : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual float GetWaterDepthAtVertex(int32_t index) const = 0;
	virtual float GetWaterDepthForCell(int32_t x, int32_t z) const = 0;
	virtual bool IsNavigable(int32_t cellX, int32_t cellZ, int32_t radius, cISC4Lot *lot) const = 0;   // slot 8
	virtual bool IsNavigable(cS3DVector3 position, int32_t radius, cISC4Lot *lot) const = 0;   // slot 7
	virtual cISC4SimGrid<uint16_t> *GetBodyOfWaterMap() const = 0;
	virtual float AltitudeAtWhichFloodingWillOccur(int32_t x, int32_t z) = 0;   // slot 10
	virtual float GetWaterVelocity(int32_t x, int32_t z) = 0;   // open: 0x0073D7C0 returns an address, of what is not known
	virtual int32_t GetWaterType(int32_t x, int32_t z) = 0;
	virtual bool HasDraftClearance(int32_t x, int32_t z) = 0;
};

#endif
