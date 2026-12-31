#ifndef SC4_CISC4PLUMBINGSIMULATOR_H
#define SC4_CISC4PLUMBINGSIMULATOR_H
// cISC4PlumbingSimulator: 29 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slot 6 is not the one of gzcom-dll: the program returns something else, or nothing.
#include <list>
#include "gzcom.h"

class cISC4Occupant;
template <class T> class cISC4SimGrid;
class SC4Percentage;

class cISC4PlumbingSimulator : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual uint8_t GetSupplyValue(int32_t cX, int32_t cZ) = 0;
	virtual void GetSupplyValueMapPtr(cISC4SimGrid<uint8_t> *&grid) = 0;
	virtual cISC4SimGrid<uint8_t> *GetWateredGrid() = 0;
	virtual bool AreWateredBuildingsInCell(int32_t cX, int32_t cZ) = 0;
	virtual bool IsBuildingWatered(cISC4Occupant *occupant) = 0;
	virtual uint32_t GetWaterProduction(cISC4Occupant *occupant) = 0;   // slot 10
	virtual bool IsCellWatered(int32_t cX, int32_t cZ) = 0;
	virtual uint32_t GetNumWaterSources() = 0;
	virtual uint32_t GetNumPollutedWaterSources() = 0;
	virtual int64_t GetWaterProductionCapacity() = 0;
	virtual int64_t GetWaterConsumed() = 0;
	virtual int64_t GetWaterImported() = 0;
	virtual int64_t GetWaterExported() = 0;
	virtual uint32_t GetNumPipes() = 0;
	virtual uint32_t GetNumDistressedPipes() = 0;
	virtual uint32_t GetNumBurstPipes() = 0;   // slot 20
	virtual uint32_t GetNumWateredBuildings() = 0;
	virtual uint32_t GetNumUnwateredBuildings() = 0;
	virtual int64_t GetWaterDemand() = 0;
	virtual bool GetWaterProducerInfo(cISC4Occupant *producer, uint32_t *currentCapacity, uint32_t *maxCapacity, SC4Percentage *efficiency, bool *shutDownByPollution, uint32_t *waterUsed) = 0;
	virtual bool GetWaterProducerConditionPercent(cISC4Occupant *producer, SC4Percentage &conditionPercent) = 0;
	virtual bool GetOccupantMonthlyUpkeepCost(cISC4Occupant *occupant, int64_t &monthlyUpkeepCost) = 0;
	virtual bool FindWaterBuildings(cISC4Occupant **unknown1, SC4Percentage &unknown2, cISC4Occupant **unknown3, int32_t &unknown4) = 0;
	virtual void GetWaterProducers(std::list<cISC4Occupant *> &list) = 0;
};

#endif
