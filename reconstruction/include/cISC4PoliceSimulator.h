#ifndef SC4_CISC4POLICESIMULATOR_H
#define SC4_CISC4POLICESIMULATOR_H
// cISC4PoliceSimulator: 45 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slot 40 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <list>
#include "gzcom.h"

class cISC4Occupant;
template <class T> class cISC4SimGrid;
class SC4Percentage;

class cISC4PoliceSimulator : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual cISC4SimGrid<short> *GetPolicePowerGrid() = 0;
	virtual void *GetDepartmentBudget() = 0;
	virtual bool GetStationFunding(cISC4Occupant *pStation, int32_t &nFunding, SC4Percentage &sFundingPercent) = 0;
	virtual bool SetStationFunding(cISC4Occupant *pStation, const SC4Percentage &sFundingPercentage) = 0;
	virtual uint32_t GetJailDepartmentBudget() = 0;
	virtual bool IsOnStrike() = 0;   // slot 10
	virtual SC4Percentage GetChanceOfStrike() = 0;
	virtual bool BeginStrike(cISC4Occupant *pStation) = 0;
	virtual bool EndStrike() = 0;
	virtual uint32_t GetStrikeStartDate() = 0;
	virtual uint32_t GetStrikeLength() = 0;
	virtual bool GetStrikingStations(std::list<cISC4Occupant *> &sList) = 0;
	virtual bool IsStationOnStrike(cISC4Occupant *pStation) = 0;
	virtual float GetAverageCoverage() = 0;
	virtual const float &GetPercentCoverage() = 0;   // a matched caller reads the result through a pointer
	virtual bool GetOccupantCoverage(cISC4Occupant *pStation, const SC4Percentage &sPercentage, float &fRadiusX, float &fRadiusZ) = 0;   // slot 20
	virtual bool GetPoliceStations(std::list<cISC4Occupant *> &sList) = 0;
	virtual bool IsPoliceStation(cISC4Occupant *pBuilding) = 0;
	virtual float GetStationDispatchRadius(cISC4Occupant *pStation) = 0;
	virtual uint32_t GetPoliceStationCount() = 0;
	virtual SC4Percentage GetStationEfficiency(cISC4Occupant *pStation) = 0;
	virtual uint32_t GetTotalDispatchCount() = 0;
	virtual bool ResetUnjailedCriminals() = 0;
	virtual uint32_t GetJailCapacity() = 0;   // slot 29
	virtual uint32_t GetJailPopulation() = 0;   // slot 30
	virtual uint32_t GetCriminalCount() = 0;
	virtual int32_t GetJails(std::list<cISC4Occupant *> &sList) = 0;
	virtual bool IsJail(cISC4Occupant *pBuilding) = 0;
	virtual uint32_t GetArrestCount() = 0;
	virtual uint32_t GetJailCount() = 0;
	virtual uint32_t GetJailCapacity(cISC4Occupant *pJail) = 0;   // slot 28
	virtual SC4Percentage GetJailedPercentage() = 0;
	virtual int64_t GetJailCurrentUpkeepCost(cISC4Occupant *pJail) = 0;
	virtual bool ProcessMonthlyCrimeStats() = 0;
	virtual bool IsInJailbreak(cISC4Occupant *pJail) = 0;
	virtual bool BeginJailbreak(cISC4Occupant *pJail) = 0;   // slot 40
	virtual bool EndJailbreak(cISC4Occupant *pJail) = 0;
	virtual bool GetJailbreakBuildings(std::list<cISC4Occupant *> &sList) = 0;
	virtual uint32_t GetPoliceStationArrestCount(cISC4Occupant *pStation) = 0;
	virtual uint32_t GetPoliceStationCrimeCount(cISC4Occupant *pStation) = 0;
};

#endif
