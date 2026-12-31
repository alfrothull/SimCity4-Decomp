#ifndef SC4_CISC4POWERSIMULATOR_H
#define SC4_CISC4POWERSIMULATOR_H
// cISC4PowerSimulator (IID 0xE9E7BFF5): 52 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 32, 33 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <list>
#include <vector>
#include "gzcom.h"

class cISC4Occupant;
template <class T> class cISC4SimGrid;
class SC4Percentage;

class cISC4PowerSimulator : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual void PositionToCell(float unknown1, float unknown2, int32_t &unknown3, int32_t &unknown4) = 0;
	virtual void CellToPosition(int32_t unknown1, int32_t unknown2, float &unknown3, float &unknown4) = 0;
	virtual void CellToStandardCityCell(int32_t unknown1, int32_t unknown2, int32_t &unknown3, int32_t &unknown4) = 0;
	virtual void StandardCityCellToCell(int32_t unknown1, int32_t unknown2, int32_t &unknown3, int32_t &unknown4) = 0;
	virtual uint32_t GetAnnualConsumption() = 0;
	virtual uint32_t GetAnnualConsumptionByPowerType(int32_t powerType) = 0;   // slot 10
	virtual int32_t GetMonthlyRequirement() = 0;
	virtual int32_t GetMonthlyProduction() = 0;
	virtual int32_t GetMonthlyImport() = 0;
	virtual int32_t GetMonthlyExport() = 0;
	virtual int32_t GetMonthlyDemand() = 0;
	virtual int32_t GetMonthlyConsumption() = 0;   // slot 17
	virtual int32_t GetMonthlyConsumption(int32_t x, int32_t z) = 0;   // slot 16
	virtual void GetMonthlyConsumptionMapPtr(std::vector<std::vector<int16_t> > *&vector) = 0;
	virtual bool GetSupplyValue(int32_t x, int32_t z) = 0;
	virtual void GetSupplyValueMapPtr(cISC4SimGrid<uint8_t> *&grid) = 0;   // slot 20
	virtual int32_t GetUnpoweredConsumerCount() = 0;
	virtual int32_t GetPoweredConsumerCount() = 0;
	virtual int32_t GetPowerPlantCount() = 0;   // slot 24
	virtual int32_t GetPowerPlantCount(int32_t powerType) = 0;   // slot 23
	virtual void GetPowerPlants(std::list<cISC4Occupant *> &list) = 0;
	virtual uint32_t GetPowerPoleCount() = 0;
	virtual int32_t GetOverworkedPowerPlantCount() = 0;
	virtual int32_t GetAgedPowerPlantCount() = 0;
	virtual int32_t GetDistressedPowerPlantCount() = 0;
	virtual void FindPowerPlants(cISC4Occupant **unknown1, SC4Percentage &unknown2, cISC4Occupant **unknown3, int32_t &unknown4) = 0;   // slot 30
	virtual bool IsOccupantPowered(cISC4Occupant *occupant) = 0;
	virtual bool GetOccupantPowerConsumed(cISC4Occupant *occupant, uint32_t &powerConsumed) = 0;
	virtual bool GetOccupantPowerProduced(cISC4Occupant *occupant, uint32_t &powerProduced, uint32_t &powerUsed) = 0;
	virtual void GetOccupantMaxPowerProduced(cISC4Occupant *occupant, uint32_t &maxPowerProduced) = 0;
	virtual cISC4SimGrid<uint8_t> *GetPoweredGrid() const = 0;   // slot 36
	virtual cISC4SimGrid<uint8_t> *GetPoweredGrid() = 0;   // slot 35
	virtual bool IsPowered(int32_t x, int32_t z) = 0;
	virtual bool IsWired(int32_t x, int32_t z) = 0;
	virtual bool IsOnStrike() = 0;
	virtual void GetChanceOfStrike(SC4Percentage &chance) = 0;   // slot 40
	virtual bool BeginStrike() = 0;
	virtual bool EndStrike() = 0;
	virtual int32_t GetStrikeStartDate() = 0;
	virtual int32_t GetStrikeLength() = 0;
	virtual SC4Percentage GetCurrentPlantEfficiencyPercent(cISC4Occupant *occupant) = 0;
	virtual SC4Percentage GetCurrentPlantConditionPercent(cISC4Occupant *occupant) = 0;
	virtual SC4Percentage *GetStrikeEfficiencyPercent() = 0;
	virtual SC4Percentage *GetFundingPercent() = 0;
	virtual bool GetMonthlyPowerGenerationCost(cISC4Occupant *occupant, int64_t &cost) = 0;
	virtual bool GetPowerPlantFundingPercentage(cISC4Occupant *occupant, SC4Percentage &fundingPercentage) = 0;   // slot 50
	virtual bool SetPowerPlantFundingPercentage(cISC4Occupant *occupant, const SC4Percentage &fundingPercentage) = 0;
};

#endif
