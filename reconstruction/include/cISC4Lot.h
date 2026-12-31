#ifndef SC4_CISC4LOT_H
#define SC4_CISC4LOT_H
// cISC4Lot (IID 0xE818FCED): 70 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 10, 14, 15, 21, 26, 30, 47 is not the one of gzcom-dll: the program returns something else, or nothing.
// Open: the function in slots 22, 24, 44, 67, 69 may return nothing; the result here is the one of gzcom-dll.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <list>
#include <map>
#include "gzcom.h"

class cISC4BuildingOccupant;
class cISC4BusinessUnit;
class cISC4LotConfiguration;
class cISC4Occupant;
class cISC4TrafficSource;
class cISCPropertyHolder;
class cSC4LotConfigurationObject;
class SC4Percentage;
template <class T> struct SC4Rect;

class cISC4Lot : public cIGZUnknown
{
public:
	virtual cISCPropertyHolder *AsPropertyHolder() = 0;   // slot 3
	virtual cISC4TrafficSource *AsTrafficSource() = 0;
	virtual bool Init() = 0;
	virtual bool IsInitialized() const = 0;
	virtual bool Shutdown() = 0;
	virtual bool PostCityInit() = 0;
	virtual cISC4LotConfiguration *GetLotConfiguration() = 0;
	virtual void SetLotConfiguration(cISC4LotConfiguration *pConfig) = 0;   // slot 10
	virtual cSC4LotConfigurationObject *GetLotConfigurationObject(cISC4Occupant *pOccupant) = 0;
	virtual uint32_t GetFlags() const = 0;
	virtual bool SetFlags(uint32_t dwFlags) = 0;
	virtual void GetBoundingRect(SC4Rect<int32_t> &sRect) const = 0;
	virtual void GetCenter(float *fCenter) const = 0;
	virtual float GetAltitude() const = 0;
	virtual bool SetAltitude(float fAltitude) = 0;
	virtual float GetSlope() const = 0;
	virtual float GetSlopeAtTimeOfConstruction() const = 0;
	virtual bool UpdateSlope() = 0;   // slot 20
	virtual void GetLocation(int32_t &nPosX, int32_t &nPosZ) const = 0;
	virtual bool GetSize(uint8_t &nSizeX, uint8_t &nSizeZ) const = 0;
	virtual int32_t GetFacing() const = 0;
	virtual bool SetFacing(int32_t nFacing) = 0;
	virtual cISC4BusinessUnit *GetUnit() = 0;
	virtual void SetUnit(cISC4BusinessUnit *pUnit) = 0;
	virtual bool HasJobAccess() const = 0;
	virtual bool HasRoadAccess() const = 0;
	virtual bool HasOrganicRoadAccess(uint32_t dwPurposeType) const = 0;
	virtual void UpdateRoadAccess() = 0;   // slot 30
	virtual int32_t GetZoneType() const = 0;
	virtual bool UpdateZoneType() = 0;
	virtual int32_t GetState() const = 0;
	virtual bool SetState(int32_t dwHabitationState, int32_t eWealthType, int32_t cVacateReason) = 0;
	virtual uint32_t GetCondition() const = 0;
	virtual bool SetCondition(uint32_t dwBuildingCondition) = 0;
	virtual bool IsInLivableState() const = 0;
	virtual bool HasCapacity() const = 0;
	virtual bool IsInDemolishableState() const = 0;
	virtual uint32_t GetDaysSinceLastStateChange() const = 0;   // slot 40
	virtual uint32_t GetOccupantWealth() const = 0;
	virtual uint32_t GetLandValue() const = 0;
	virtual bool IsHistorical() const = 0;
	virtual bool SetHistorical(bool bHistorical) = 0;
	virtual int32_t GetVacateReason() const = 0;
	virtual uint32_t GetBuildingType(bool bForceCalculation) const = 0;
	virtual void SetBuildingType(uint32_t dwBuildingType) = 0;
	virtual cISC4BuildingOccupant *GetBuilding() const = 0;
	virtual void GetLotOccupants(std::list<cISC4Occupant *> &sOccupants) const = 0;
	virtual uint16_t GetCapacity(int32_t eWealthType) const = 0;   // slot 51
	virtual uint16_t GetCapacity(int32_t eDeveloperType, bool bForceCalculation) const = 0;   // slot 50
	virtual uint16_t GetAvailableCapacity(int32_t eDeveloperType, bool bForceCalculation) const = 0;
	virtual uint16_t GetPopulation(int32_t eDeveloperType) const = 0;
	virtual void *GetPopulations() const = 0;
	virtual bool SetPopulation(int32_t eDeveloperType, uint16_t wPopulation) = 0;
	virtual uint16_t GetTravelPopulation(int32_t eDeveloperType) const = 0;
	virtual bool ResetTravelPopulation() = 0;
	virtual bool AddTravelPopulation(cISC4Lot *pLot) = 0;
	virtual cISC4Lot *GetTravelDesignate() const = 0;
	virtual bool SetTravelDesignate(cISC4Lot *pDesignate) = 0;   // slot 60
	virtual SC4Percentage GetOccupancy() const = 0;
	virtual void GetOccupancyByType(std::map<uint32_t, SC4Percentage> &sOccupancies) const = 0;
	virtual float GetTravelJobs(int32_t eWealthType) const = 0;
	virtual bool GetJobs(float fJobs[]) const = 0;
	virtual bool GetNeedsPower() const = 0;
	virtual bool GetHasPower() const = 0;
	virtual bool SetHasPower(bool bHasPower) = 0;
	virtual bool GetVerticesAreLocked() const = 0;
	virtual bool SetVerticesAreLocked(bool bLocked) = 0;
};

#endif
