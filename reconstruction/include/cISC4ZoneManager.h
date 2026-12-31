#ifndef SC4_CISC4ZONEMANAGER_H
#define SC4_CISC4ZONEMANAGER_H
// cISC4ZoneManager: 21 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

struct cGZPersistResourceKey;
template <class T> class cISC4SimGrid;
template <class T> class SC4CellRegion;

class cISC4ZoneManager : public cIGZUnknown
{
public:
	class ZoneType;
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual cISC4SimGrid<int8_t> *GetZoneGrid() const = 0;
	virtual int32_t GetZoneCount(int32_t type) = 0;
	virtual int32_t GetUndevelopedTileCount() = 0;   // slot 8
	virtual int32_t GetUndevelopedTileCount(int32_t type) = 0;   // slot 7
	virtual int32_t GetDevelopmentFailureCount(int32_t x, int32_t z) = 0;
	virtual int32_t GetAbandonedTileCount() = 0;   // slot 10
	virtual bool PlaceZone(SC4CellRegion<int32_t> &cellRegion, int32_t zoneType, bool placeZone, bool skipFundsCheck, bool checkAreaSlope, bool skipZoneSizeCheck, bool checkLotSize, int64_t *outZonedCellCount, int32_t *outErrorCode, void *outLotsDemolishedSet) = 0;
	virtual int32_t GetZoneType(int32_t x, int32_t z) = 0;
	virtual bool IsRCIZone(int32_t type) = 0;
	virtual bool GetTextureForZone(int32_t type, cGZPersistResourceKey &key) = 0;
	virtual uint32_t GetZoneDragColor(int32_t type) const = 0;
	virtual uint8_t GetZoneDisplayAlpha() const = 0;
	virtual uint8_t GetDefaultZoneDisplayAlpha() const = 0;
	virtual void SetZoneDisplayAlpha(uint8_t value) = 0;
	virtual int32_t GetMinZoneSize(int32_t type) = 0;
	virtual int32_t GetMaxZoneSize(int32_t type) = 0;   // slot 20
};

#endif
