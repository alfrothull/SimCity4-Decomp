#ifndef SC4_CISC4LANDFILLDEVELOPER_H
#define SC4_CISC4LANDFILLDEVELOPER_H
// cISC4LandfillDeveloper: 13 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

template <class T> class SC4CellRegion;
class SC4Percentage;

class cISC4LandfillDeveloper : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual SC4Percentage GetEfficiency() = 0;
	virtual uint32_t GetSimulatorType() = 0;
	virtual int64_t GetMaintenanceCosts() = 0;
	virtual int64_t GetCurrentBudget() = 0;
	virtual int32_t GetZoningCost(const SC4CellRegion<int32_t> *cellRegion) = 0;
	virtual void GetLandfillUsage(uint32_t &usage, uint32_t &capacity) = 0;   // slot 10
	virtual int32_t GetLandfillTileCount() const = 0;
	virtual void *GetLandfillZoneFromCell(int32_t cellX, int32_t cellZ) = 0;
};

#endif
