#ifndef SC4_CISC4RESIDENTIALSIMULATOR_H
#define SC4_CISC4RESIDENTIALSIMULATOR_H
// cISC4ResidentialSimulator: 60 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 29, 34, 42 is not the one of gzcom-dll: the program returns something else, or nothing.
// Open: the function in slots 53, 55 may return nothing; the result here is the one of gzcom-dll.
#include <list>
#include <vector>
#include "gzcom.h"

class cISC4Occupant;
template <class T> class cISC4SimGrid;
class sBuildings;
class SC4Percentage;

class cISC4ResidentialSimulator : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual cISC4SimGrid<uint8_t> *GetProximityMap(int32_t eWealthType) = 0;
	virtual bool SchoolIsOnStrike() = 0;
	virtual bool HealthIsOnStrike() = 0;
	virtual bool EndSchoolStrike() = 0;
	virtual bool EndHealthStrike() = 0;
	virtual SC4Percentage ChanceOfSchoolStrike() = 0;   // slot 10
	virtual SC4Percentage ChanceOfHealthStrike() = 0;
	virtual SC4Percentage GetSchoolSystemRating() = 0;
	virtual SC4Percentage GetHealthSystemRating() = 0;
	virtual bool GetSchoolSystemTotals(void *tQueryData, std::vector<uint32_t> *requiredOccupantGroups = 0) = 0;
	virtual bool GetHospitalSystemTotals(void *tQueryData, std::vector<uint32_t> *requiredOccupantGroups = 0) = 0;
	virtual int32_t GetPopulation() = 0;
	virtual int32_t GetTotalCityEducationUpkeepCost() = 0;
	virtual int32_t GetTotalCityHealthUpkeepCost() = 0;
	virtual bool SetOccupantFundingPercentages(cISC4Occupant *pOccupant, const SC4Percentage &sSchoolFunding, const SC4Percentage &sHealthFunding, bool bUnknown) = 0;
	virtual bool GetOccupantFundingPercentages(cISC4Occupant *pOccupant, SC4Percentage &sSchoolFunding, SC4Percentage &sHealthFunding, bool bUnknown) = 0;   // slot 20
	virtual bool GetAverageEQGrid(cISC4SimGrid<float> *&pGrid, float *fMin, float *fMax) = 0;
	virtual bool GetAverageHQGrid(cISC4SimGrid<float> *&pGrid, float *fMin, float *fMax) = 0;
	virtual bool GetEQGrids(cISC4SimGrid<float> *&pGrid, cISC4SimGrid<float> *pUnknown1, cISC4SimGrid<float> *pUnknown2) = 0;
	virtual bool GetHQGrids(cISC4SimGrid<float> *&pGrid, cISC4SimGrid<float> *pUnknown1, cISC4SimGrid<float> *pUnknown2) = 0;
	virtual bool GetPopulationGrids(cISC4SimGrid<uint16_t> *&pGrid, cISC4SimGrid<uint16_t> *pUnknown1, cISC4SimGrid<uint16_t> *pUnknown2) = 0;
	virtual bool GetSchoolQueryData(cISC4Occupant *pOccupant, void *pQueryData) = 0;
	virtual bool GetHospitalQueryData(cISC4Occupant *pOccupant, void *pQueryData) = 0;
	virtual bool EstimateCurrentOccupantCapacity(cISC4Occupant *pOccupant, uint32_t &dwUnknown1, uint32_t &dwUnknown2) = 0;
	virtual uint8_t GetCellLifeExpectancy(uint32_t dwCellX, uint32_t dwCellZ) = 0;
	virtual SC4Percentage GetCellWorkforcePercent (uint32_t dwCellX, uint32_t dwCellZ) = 0;   // slot 30
	virtual SC4Percentage GetGlobalWorkforcePercent() = 0;
	virtual float GetGlobalEQ() = 0;
	virtual float GetGlobalHQ() = 0;
	virtual uint8_t GetGlobalLE() = 0;
	virtual float GetCellEQ(uint32_t dwCellX, uint32_t dwCellZ) = 0;
	virtual float GetCellHQ(uint32_t dwCellX, uint32_t dwCellZ) = 0;
	virtual float GetCellEQByWealth(uint32_t dwCellX, uint32_t dwCellZ, int32_t eWealthType) = 0;
	virtual float GetCellHQByWealth(uint32_t dwCellX, uint32_t dwCellZ, int32_t eWealthType) = 0;
	virtual int32_t GetSchoolAverageGradeMap() = 0;
	virtual int32_t GetHospitalAverageGradeMap() = 0;   // slot 40
	virtual int32_t GetAverageAgeMap() = 0;
	virtual uint8_t GetAverageNewAgeByWealth(int32_t eWealthType) = 0;
	virtual bool GetEQMinAndMaxCellCoords(uint32_t &dwMinCellX, uint32_t &dwMinCellZ, uint32_t &dwMaxCellX, uint32_t &dwMaxCellZ, float &fMin, float &fMax) = 0;
	virtual bool GetHQMinAndMaxCellCoords(uint32_t &dwMinCellX, uint32_t &dwMinCellZ, uint32_t &dwMaxCellX, uint32_t &dwMaxCellZ, float &fMin, float &fMax) = 0;
	virtual bool GetOccupantCoverage(cISC4Occupant *pOccupant, const SC4Percentage &sEffectiveness, float &fRangeX, float &fRangeZ) = 0;
	virtual int32_t GetSchoolBuildingCount() = 0;
	virtual bool GetSchoolBuildings(std::list<cISC4Occupant *> &sBuildings, std::vector<uint32_t> *requiredOccupantGroups = 0) = 0;
	virtual int32_t GetHospitalBuildingCount() = 0;
	virtual bool GetHospitalBuildings(std::list<cISC4Occupant *> &sBuildings, std::vector<uint32_t> *requiredOccupantGroups = 0) = 0;
	virtual int32_t GetMaxEQ() = 0;   // slot 50
	virtual int32_t GetMaxHQ() = 0;
	virtual bool GetGlobalAutoBudgetForSchools() = 0;
	virtual bool SetGlobalAutoBudgetForSchools(bool bEnable) = 0;
	virtual bool GetGlobalAutoBudgetForHospitals() = 0;
	virtual bool SetGlobalAutoBudgetForHospitals(bool bEnable) = 0;
	virtual bool GetAutoBudget(cISC4Occupant *pOccupant) const = 0;
	virtual bool SetAutoBudget(cISC4Occupant *pOccupant, bool bEnable) = 0;
	virtual bool EstimateIdealFunding(cISC4Occupant *pOccupant, SC4Percentage &sFunding) = 0;
	virtual void ToggleTractTracking(int32_t nUnknown1, int32_t nUnknown2) = 0;
};

#endif
