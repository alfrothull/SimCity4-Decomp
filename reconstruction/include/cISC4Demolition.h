#ifndef SC4_CISC4DEMOLITION_H
#define SC4_CISC4DEMOLITION_H
// cISC4Demolition: 12 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include <list>
#include "gzcom.h"

class cISC4Lot;
class cISC4Occupant;
class cISC4OccupantFilter;
template <class T> class SC4CellRegion;
template <class T> struct SC4Rect;

class cISC4Demolition : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual void SetDefaultOccupantFilter(cISC4OccupantFilter *pFilter) = 0;
	virtual bool DemolishRegion(bool demolish, const SC4CellRegion<int32_t> &cellRegion, int32_t privilegeType, uint32_t flags, bool clearZonedArea, cISC4OccupantFilter *pOccupantFilter, int64_t *totalCost, void *demolishedOccupantSet, cISC4Occupant *unknown9, int32_t unknown10, int32_t unknown11) = 0;
	virtual bool DemolishLots(bool demolish, const std::list<cISC4Lot *> &lots, int32_t privilegeType, uint32_t flags, bool clearZonedArea, cISC4OccupantFilter *pOccupantFilter, int64_t *totalCost, void *demolishedOccupantSet) = 0;
	virtual bool DemolishOccupant(bool demolish, cISC4Occupant *pOccupant, int32_t privilegeType, uint32_t flags, int64_t *totalCost, bool excludeNetworks, std::list<cISC4Occupant *> *demolishedOccupants) = 0;
	virtual int32_t ModifyTerrainHeight(bool unknown1, bool unknown2, int32_t unknown3, int32_t unknown4, int32_t unknown5, int32_t unknown6, float unknown7, cISC4Lot *unknown8, uint32_t unknown9, int64_t *totalCost) = 0;
	virtual void DoDemolishOccupantEffect(cISC4Occupant *unknown1, uint32_t unknown2, cISC4Lot *unknown3, bool unknown4, int32_t unknown5, int32_t unknown6) = 0;   // slot 10
	virtual void DoDemolishGroupEffect(uint32_t unknown1, int32_t unknown2, int32_t unknown3, const SC4Rect<int32_t> &unknown4) = 0;
};

#endif
