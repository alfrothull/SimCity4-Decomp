#ifndef SC4_CISC4AURASIMULATOR_H
#define SC4_CISC4AURASIMULATOR_H
// cISC4AuraSimulator: 16 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

template <class T> class cISC4SimGrid;
template <class T> struct SC4Point;

class cISC4AuraSimulator : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual int8_t GetAuraValue(int32_t x, int32_t z) = 0;
	virtual void AddTransientEffect(float unknown1, float param_2, float param_3, float param_4) = 0;   // slot 7
	virtual void AddTransientEffect(float param_1, float param_2, uint32_t transientAuraEffect) = 0;   // slot 6
	virtual int8_t GetMayorRating() const = 0;
	virtual int8_t GetMaxMayorRating(SC4Point<int32_t> &location) const = 0;
	virtual int8_t GetMinMayorRating(SC4Point<int32_t> &location) const = 0;   // slot 10
	virtual void BustStrike(int32_t type) = 0;
	virtual cISC4SimGrid<int8_t> *GetAuraGrid() = 0;
	virtual cISC4SimGrid<int8_t> *GetTransientAuraGrid() = 0;
	virtual cISC4SimGrid<int16_t> *GetParkMap() const = 0;
	virtual cISC4SimGrid<int16_t> *GetLandmarkMap() const = 0;
};

#endif
