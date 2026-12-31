#ifndef SC4_CISC4NEIGHBORSSIMULATOR_H
#define SC4_CISC4NEIGHBORSSIMULATOR_H
// cISC4NeighborsSimulator: 38 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <list>
#include "gzcom.h"

class cISC4City;
class cISC4NeighborConnection;
class cISC4NeighborDeal;
class cISC4Occupant;
class cISC4RegionalCity;
class cISCResExemplar;
template <class T> class cRZAutoRefCount;

class cISC4NeighborsSimulator : public cIGZUnknown
{
public:
	class ConnectionType;
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool RequestCreateConnection(int32_t type, int32_t x, int32_t z, bool unknown4) = 0;
	virtual cISC4NeighborConnection *CreateConnection(int32_t type, int32_t x, int32_t z, bool unknown4) = 0;
	virtual void DeleteConnection(int32_t type, int32_t x, int32_t z) = 0;
	virtual void DeleteOccupantConnection(cISC4Occupant *pOccupant) = 0;
	virtual void DeleteAllConnectionsOfType(int32_t type) = 0;
	virtual bool HasConnection(int32_t type, int32_t x, int32_t z) const = 0;   // slot 10
	virtual cISC4NeighborConnection *FindConnection(int32_t type, int32_t x, int32_t z) = 0;
	virtual cISC4RegionalCity *FindCityOnOtherSideOfConnection(int32_t x, int32_t z) = 0;
	virtual cISC4NeighborConnection *FindConnectionOnOtherSide(int32_t connectionType, int32_t x, int32_t z) = 0;   // slot 14
	virtual cISC4NeighborConnection *FindConnectionOnOtherSide(cISC4NeighborConnection *pConnection) = 0;   // slot 13
	virtual cISC4NeighborConnection *FindUnvisitedConnection(int32_t type, const cISC4RegionalCity *pRegionalCity) = 0;
	virtual void GetAllConnections(std::list<cRZAutoRefCount<cISC4NeighborConnection> > &list) const = 0;
	virtual void GetConnectionsOfType(int32_t type, std::list<cRZAutoRefCount<cISC4NeighborConnection> > &list) const = 0;
	virtual void GetConnectionsOfTypeToCity(int32_t type, const cISC4RegionalCity *pRegionalCity, std::list<cRZAutoRefCount<cISC4NeighborConnection> > &list) const = 0;
	virtual void GetConnectionsToCity(const cISC4RegionalCity *pRegionalCity, std::list<cRZAutoRefCount<cISC4NeighborConnection> > &list) = 0;
	virtual void GetAdjacentCities(std::list<cRZAutoRefCount<cISC4RegionalCity> > &list, bool includeUnestablished) = 0;   // slot 20
	virtual void GetConnectedCities(std::list<cRZAutoRefCount<cISC4RegionalCity> > &list, bool includeUnestablished) = 0;
	virtual void GetAllConnectedCities(std::list<cRZAutoRefCount<cISC4RegionalCity> > &list, bool includeUnestablished) = 0;
	virtual cISC4NeighborConnection *FindConnectionSuitableForDeal(int32_t dealType, const cISC4RegionalCity *pRegionalCity) = 0;
	virtual bool ProposeDeal(int32_t dealType, cISC4RegionalCity *otherCity, cISC4NeighborDeal **outDeal) = 0;
	virtual bool ProposeDeals(std::list<cRZAutoRefCount<cISC4NeighborDeal> > &deals, bool addToSim) = 0;
	virtual bool AddDeal(cISC4NeighborDeal *pDeal) = 0;
	virtual void SetUIDisableFlag(bool flag) = 0;
	virtual void FindDealsAll(std::list<cRZAutoRefCount<cISC4NeighborDeal> > &deals) = 0;
	virtual void FindDeals(int32_t dealType, std::list<cRZAutoRefCount<cISC4NeighborDeal> > &deals) = 0;   // slot 30
	virtual void FindDeals(int32_t dealType, cISC4RegionalCity *pRegionalCity, std::list<cRZAutoRefCount<cISC4NeighborDeal> > &deals) = 0;   // slot 29
	virtual void MarkDealsDirty() = 0;
	virtual int64_t GetTotalMonthlyNeighborDealIncome() = 0;
	virtual int64_t GetTotalMonthlyNeighborDealExpense() = 0;
	virtual void UpdateCommodityStats(cISC4City *pCity) = 0;
	virtual double GetDealCost(int32_t dealType, double amount, const cISC4RegionalCity *pRegionalCity) = 0;
	virtual double GetDealMaxAmount(int32_t dealType, const cISC4RegionalCity *pRegionalCity) = 0;
	virtual cISCResExemplar *GetTuningExemplar() = 0;
};

#endif
