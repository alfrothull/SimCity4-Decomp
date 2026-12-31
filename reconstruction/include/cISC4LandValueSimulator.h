#ifndef SC4_CISC4LANDVALUESIMULATOR_H
#define SC4_CISC4LANDVALUESIMULATOR_H
// cISC4LandValueSimulator: 12 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

template <class T> class cISC4SimGrid;

class cISC4LandValueSimulator : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual int32_t GetLandValueType(int32_t x, int32_t z) = 0;
	virtual uint8_t GetLandValue(int32_t x, int32_t z) = 0;
	virtual cISC4SimGrid<uint8_t> *GetIntrinsicLandValueMap() = 0;
	virtual cISC4SimGrid<uint8_t> *GetTotalLandValueMap() = 0;
	virtual cISC4SimGrid<float> *GetSlopeMap() = 0;
	virtual uint8_t GetAverageLandValue() = 0;   // slot 10
	virtual float GetModeAltitude() = 0;
};

#endif
