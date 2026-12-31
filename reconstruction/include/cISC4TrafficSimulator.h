#ifndef SC4_CISC4TRAFFICSIMULATOR_H
#define SC4_CISC4TRAFFICSIMULATOR_H
// cISC4TrafficSimulator: 43 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 11, 23, 26, 30 is not the one of gzcom-dll: the program returns something else, or nothing.
#include <list>
#include <vector>
#include "gzcom.h"

class cISC4Lot;
class cISC4Occupant;
class cISC4PathFinder;
template <class T> class cISC4SimGrid;
class cISCPropertyHolder;
struct FerryRouteInfo;
template <class T> class SC4CellRegion;
class SC4Percentage;
template <class T> struct SC4Rect;
struct TransitSwitchQueryData;

class cISC4TrafficSimulator : public cIGZUnknown
{
public:
	class TrafficEdgeDensity;

	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual uint32_t GetSimulatorType() = 0;
	virtual bool CreatePathFinder(cISC4PathFinder **pathFinder) = 0;
	virtual bool SetupPathFinderForLot(cISC4PathFinder *pathFinder, cISC4Lot *lot) = 0;
	virtual cISC4SimGrid<uint8_t> *GetAirPollutingTrafficMap() const = 0;
	virtual cISC4SimGrid<uint8_t> *GetCommercialTrafficMap() const = 0;
	virtual cISC4SimGrid<uint8_t> *GetCongestionMap() const = 0;   // slot 10
	virtual float GetBackgroundTraffic(int32_t unknown1, int32_t unknown2) = 0;
	virtual TrafficEdgeDensity *GetTrafficEdgeDensity(uint8_t x, uint8_t z, int32_t travelType, bool eveningCommute) = 0;
	virtual cISC4SimGrid<uint8_t> *GetTripLengthMap() const = 0;
	virtual float GetTripScale() const = 0;
	virtual float GetTripScaleForDisplay() const = 0;
	virtual bool IsRoadDamaged(int32_t unknown1, int32_t unknown2) = 0;
	virtual bool CheckRailAccident(int32_t unknown1, int32_t unknown2) = 0;
	virtual float GetLastMonthlyIncome() = 0;
	virtual bool SetMaxTripCapacity(cISCPropertyHolder *unknown1, uint32_t unknown2, uint32_t unknown3) = 0;
	virtual uint32_t GetMaxTripCapacity(cISCPropertyHolder *unknown1, uint32_t unknown2) = 0;   // slot 20
	virtual uint32_t GetTrafficArrived(cISCPropertyHolder *unknown1, uint32_t unknown2) = 0;
	virtual uint32_t GetDesiredLotInsertionPoint() = 0;
	virtual float GetCapacity(uint32_t networkType, int32_t unknown2, int32_t unknown3) = 0;
	virtual float GetTravelTimeRatio(int32_t unknown1, int32_t unknown2, int32_t travelType) = 0;
	virtual uint32_t GetConnectionCount(uint32_t networkType, int32_t unknown2, int32_t unknown3) = 0;
	virtual void GetTravelStrategyPercentages(uint32_t wealthType, std::vector<SC4Percentage> unknown2) = 0;
	virtual float GetFreightScalingFactor() = 0;
	virtual void GetTransitSwitches(std::list<cISC4Occupant *> &list) = 0;
	virtual int32_t GetFerryRouteBetweenTiles(int32_t unknown1, int32_t unknown2, int32_t unknown3, int32_t unknown4) = 0;
	virtual void GetAllFerryRoutes(std::list<std::vector<uint8_t> > &unknown1) = 0;   // slot 30
	virtual bool GetFerryRoutesInUse(std::list<FerryRouteInfo> &unknown1) = 0;
	virtual uint32_t GetFerryTerminalCount(uint32_t ferryType) = 0;
	virtual bool GetWaterRoute(int32_t unknown1, int32_t unknown2, int32_t unknown3, int32_t unknown4, std::vector<uint8_t> &unknown5) = 0;
	virtual void *GetTrafficStats() = 0;
	virtual bool GetTransitSwitchQueryData(uint32_t unknown1, uint32_t unknown2, TransitSwitchQueryData &data) = 0;
	virtual bool AreLotsConnected(cISC4Lot *unknown1, cISC4Lot *unknown2) const = 0;
	virtual uint32_t GetConnectedOccupantCount(cISC4Lot *unknown1, uint32_t unknown2) const = 0;
	virtual uint32_t GetConnectedDestinationCount(cISC4Lot *unknown1, int32_t unknown2) const = 0;
	virtual bool GetSubnetworksForLot(cISC4Lot *unknown1, std::vector<uint32_t> &unknown2) = 0;
	virtual bool GetSubnetworksInRectangle(const SC4Rect<int32_t> &rect, std::vector<uint32_t> &unknown2) = 0;   // slot 40
	virtual bool GetSubnetworksInRegion(const SC4CellRegion<int32_t> &cellRegion, std::vector<uint32_t> &unknown2) = 0;
	virtual bool GetOccupantCountForAllSubnetworks(uint32_t unknown1, std::vector<uint32_t> &unknown2) = 0;
};

#endif
