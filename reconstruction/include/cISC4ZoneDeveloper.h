#ifndef SC4_CISC4ZONEDEVELOPER_H
#define SC4_CISC4ZONEDEVELOPER_H
// cISC4ZoneDeveloper: 10 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

template <class T> class SC4CellRegion;
template <class T> struct SC4Point;

class cISC4ZoneDeveloper : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual void HighlightParcels(const SC4CellRegion<int32_t> &region, int32_t zoneType, SC4Point<int32_t> *unknown3, SC4CellRegion<int32_t> **unknown4) = 0;
	virtual void DoParcellization(const SC4CellRegion<int32_t> &region, int32_t zoneType, bool unknown3) = 0;
	virtual void SetOptions(bool alternateOrientation, bool placeStreets, bool customZoneSize) = 0;
	virtual bool ExistsNetworkOfType(int32_t x, int32_t z, uint32_t networkFlags) = 0;
	virtual bool IsCellWater(int32_t x, int32_t z) = 0;
};

#endif
