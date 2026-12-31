#ifndef SC4_CISC4FIREPROTECTIONSIMULATOR_H
#define SC4_CISC4FIREPROTECTIONSIMULATOR_H
// cISC4FireProtectionSimulator: 26 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include <list>
#include "gzcom.h"

class cISC4DepartmentBudget;
class cISC4Occupant;
template <class T> class cISC4SimGrid;
class SC4Percentage;

class cISC4FireProtectionSimulator : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual cISC4SimGrid<int16_t> *GetFireProtectionGrid() const = 0;
	virtual cISC4DepartmentBudget *GetDepartmentBudget() const = 0;
	virtual bool IsFireStation(cISC4Occupant *pStation) const = 0;
	virtual bool GetStationFunding(cISC4Occupant *pStation, int32_t &nFunding, SC4Percentage &sFundingPercent) const = 0;
	virtual bool SetStationFunding(cISC4Occupant *pStation, const SC4Percentage &sFundingPercent) = 0;
	virtual SC4Percentage GetStationEfficiency(cISC4Occupant *pStation) = 0;   // slot 10
	virtual bool IsOnStrike() = 0;
	virtual SC4Percentage GetChanceOfStrike() = 0;
	virtual bool BeginStrike(cISC4Occupant *pStation) = 0;
	virtual bool EndStrike() = 0;
	virtual uint32_t GetStrikeStartDate() = 0;
	virtual uint32_t GetStrikeLength() = 0;
	virtual bool GetStrikingStations(std::list<cISC4Occupant *> &list) = 0;
	virtual bool IsStationOnStrike(cISC4Occupant *pStation) = 0;
	virtual float GetAverageCoverage() = 0;
	virtual const float &GetPercentCoverage() = 0;   // slot 20; a matched caller reads the result through a pointer
	virtual bool GetOccupantCoverage(cISC4Occupant *pStation, const SC4Percentage &sPercentage, float &fRadiusX, float &fRadiusZ) = 0;
	virtual int32_t GetFireStations(std::list<cISC4Occupant *> &list) = 0;
	virtual uint32_t GetFireStationCount() = 0;
	virtual float GetStationDispatchRadius(cISC4Occupant *pStation) = 0;
	virtual uint32_t GetTotalDispatchCount() = 0;
};

#endif
