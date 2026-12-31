#ifndef SC4_CISC4DEMANDSIMULATOR_H
#define SC4_CISC4DEMANDSIMULATOR_H
// cISC4DemandSimulator: 12 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include <map>
#include "gzcom.h"

class cISC4Demand;
class SC4Percentage;

class cISC4DemandSimulator : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual uint32_t GetSimulatorType() = 0;
	virtual cISC4Demand *GetDemand(uint32_t demandID, uint32_t demandIndex) = 0;
	virtual void UpdateOccupantEffects(SC4Percentage unknown1, const SC4Percentage &unknown2, const SC4Percentage &unknown3) = 0;
	virtual void CalculateJobsPerUnitOfDemand(float *jobsArray, uint32_t demandID, uint32_t demandIndex) = 0;
	virtual uint32_t GetJobsBySensus(uint32_t type) = 0;
	virtual float GetNeutralTaxRate() = 0;   // slot 10
	virtual void GetLocalPopulationSummary(std::map<uint32_t, int32_t> &map) const = 0;
};

#endif
