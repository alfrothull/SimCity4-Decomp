#ifndef SC4_CISC4GROWTHDEVELOPER_H
#define SC4_CISC4GROWTHDEVELOPER_H
// cISC4GrowthDeveloper: 31 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include <vector>
#include "gzcom.h"
#include "cISC4BuildingDevelopmentSimulator.h"

class cISC4Demand;
template <class T> class cISC4SimGrid;
class cISCPropertyHolder;

class cISC4GrowthDeveloper : public cIGZUnknown
{
public:
	class GrowthItem;

	virtual bool Init(cISCPropertyHolder *pPropertyHolder) = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual int32_t GetType() = 0;
	virtual uint32_t GetSubType() = 0;
	virtual int32_t GetPurpose() = 0;
	virtual int32_t GetWealth() = 0;
	virtual void GetConstructionInfo(cISC4BuildingDevelopmentSimulator::ConstructionProfile &constructionProfile) = 0;
	virtual bool GrowthAndDeclineListsAreValid() = 0;   // slot 10
	virtual std::vector<GrowthItem> &GetGrowthList() = 0;
	virtual std::vector<GrowthItem> &GetDeclineList() = 0;
	virtual cISC4SimGrid<int16_t> *GetDesirabilityMap() = 0;
	virtual cISC4SimGrid<uint16_t> *GetCapacityMap() = 0;
	virtual cISC4SimGrid<int16_t> *GetPopulationMap() = 0;
	virtual cISC4SimGrid<uint16_t> *GetMaxCapacityMap() = 0;
	virtual uint32_t GetTotalCapacity() = 0;
	virtual cISC4Demand *GetSourceDemand() = 0;
	virtual uint8_t GetPowerSupplyCap() = 0;
	virtual uint8_t GetWaterSupplyCap() = 0;   // slot 20
	virtual uint8_t GetFireCoverageCap() = 0;
	virtual uint8_t GetParkCap() = 0;
	virtual int32_t GetDesirabilityThreshold() = 0;
	virtual float GetAbandonmentThreshold(int32_t densityType) = 0;
	virtual int32_t GetMonopolyUse() = 0;
	virtual void *GetStylePercentages() = 0;
	virtual void StartMapUpdate() = 0;
	virtual bool IsMapUpdateFinished() = 0;
	virtual int32_t EstimateDesirability(int32_t cellX, int32_t cellZ) = 0;
	virtual void GetSubjectiveThresholds(int32_t index, int32_t &min, int32_t &max) = 0;   // slot 30
};

#endif
