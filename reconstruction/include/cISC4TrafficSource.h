#ifndef SC4_CISC4TRAFFICSOURCE_H
#define SC4_CISC4TRAFFICSOURCE_H
// cISC4TrafficSource: 6 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// Not compared with the program: no vtable of a class that implements it is known.
#include <list>
#include "gzcom.h"

class cSC4TripData;
template <class T> struct SC4Rect;

class cISC4TrafficSource : public cIGZUnknown
{
public:
	virtual std::list<cSC4TripData> *GetTripDataList() = 0;   // slot 3
	virtual bool UpdateTrafficVolume() = 0;
	virtual bool GetSourceCells(SC4Rect<uint32_t> &sCellRect) = 0;
};

#endif
