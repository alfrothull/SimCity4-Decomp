#include <list>
#include <vector>
#include "cRZRect.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4Lot.h"
#include "cISC4LotDeveloper.h"
#include "cISC4TrafficSimulator.h"
void *AllocateObject_0072E520(uint32_t size); // 0x6BF430

class cSC4Lot_0072E520 : public cISC4Lot
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cISCPropertyHolder *AsPropertyHolder();
	virtual cISC4TrafficSource *AsTrafficSource();
	virtual bool Init();
	virtual bool IsInitialized() const;
	virtual bool Shutdown();
	virtual bool PostCityInit();
	virtual cISC4LotConfiguration *GetLotConfiguration();
	virtual void SetLotConfiguration(cISC4LotConfiguration *pConfig);
	virtual cSC4LotConfigurationObject *GetLotConfigurationObject(cISC4Occupant *pOccupant);
	virtual uint32_t GetFlags() const;
	virtual bool SetFlags(uint32_t dwFlags);
	virtual void GetBoundingRect(SC4Rect<int32_t> &sRect) const;
	virtual void GetCenter(float *fCenter) const;
	virtual float GetAltitude() const;
	virtual bool SetAltitude(float fAltitude);
	virtual float GetSlope() const;
	virtual float GetSlopeAtTimeOfConstruction() const;
	virtual bool UpdateSlope();
	virtual void GetLocation(int32_t &nPosX, int32_t &nPosZ) const;
	virtual bool GetSize(uint8_t &nSizeX, uint8_t &nSizeZ) const;
	virtual int32_t GetFacing() const;
	virtual bool SetFacing(int32_t nFacing);
	virtual cISC4BusinessUnit *GetUnit();
	virtual void SetUnit(cISC4BusinessUnit *pUnit);
	virtual bool HasJobAccess() const;
	virtual bool HasRoadAccess() const;
	virtual bool HasOrganicRoadAccess(uint32_t dwPurposeType) const;
	virtual void UpdateRoadAccess();
	virtual int32_t GetZoneType() const;
	virtual bool UpdateZoneType();
	virtual int32_t GetState() const;
	virtual bool SetState(int32_t dwHabitationState, int32_t eWealthType, int32_t cVacateReason);
	virtual uint32_t GetCondition() const;
	virtual bool SetCondition(uint32_t dwBuildingCondition);
	virtual bool IsInLivableState() const;
	virtual bool HasCapacity() const;
	virtual bool IsInDemolishableState() const;
	virtual uint32_t GetDaysSinceLastStateChange() const;
	virtual uint32_t GetOccupantWealth() const;
	virtual uint32_t GetLandValue() const;
	virtual bool IsHistorical() const;
	virtual bool SetHistorical(bool bHistorical);
	virtual int32_t GetVacateReason() const;
	virtual uint32_t GetBuildingType(bool bForceCalculation) const;
	virtual void SetBuildingType(uint32_t dwBuildingType);
	virtual cISC4BuildingOccupant *GetBuilding() const;
	virtual void GetLotOccupants(std::list<cISC4Occupant *> &sOccupants) const;
	virtual uint16_t GetCapacity(int32_t eDeveloperType, bool bForceCalculation) const;
	virtual uint16_t GetCapacity(int32_t eWealthType) const;
	virtual uint16_t GetAvailableCapacity(int32_t eDeveloperType, bool bForceCalculation) const;
	virtual uint16_t GetPopulation(int32_t eDeveloperType) const;
	virtual void *GetPopulations() const;
	virtual bool SetPopulation(int32_t eDeveloperType, uint16_t wPopulation);
	virtual uint16_t GetTravelPopulation(int32_t eDeveloperType) const;
	virtual bool ResetTravelPopulation();
	virtual bool AddTravelPopulation(cISC4Lot *pLot);
	virtual cISC4Lot *GetTravelDesignate() const;
	virtual bool SetTravelDesignate(cISC4Lot *pDesignate);
	virtual SC4Percentage GetOccupancy() const;
	virtual void GetOccupancyByType(std::map<uint32_t, SC4Percentage> &sOccupancies) const;
	virtual float GetTravelJobs(int32_t eWealthType) const;
	virtual bool GetJobs(float fJobs[]) const;
	virtual bool GetNeedsPower() const;
	virtual bool GetHasPower() const;
	virtual bool SetHasPower(bool bHasPower);
	virtual bool GetVerticesAreLocked() const;
	virtual bool SetVerticesAreLocked(bool bLocked);
	cSC4Lot_0072E520(int cellX, int cellZ, int width, int depth, uint32_t zoneType); // 0x6C1E50
	void *operator new(uint32_t size) { return AllocateObject_0072E520(size); }
	char pad_0x04[0x88];
};
class cLotIterator_0072E520 { public: void InsertLot(cISC4Lot *const *lot); }; // 0x72C810
extern cISC4TrafficSimulator *DAT_00b43da8_0072E520;
extern cISC4BuildingDevelopmentSimulator *DAT_00b43d68_0072E520;

// walks the cells of a rectangle; same layout as the iterators of the integrated 0x700510 and 0x72E2B0
struct cCellIterator_0072E520
{
	char state; // 0 before the first cell, 1 running, 2 finished
	int x, z;
	int step;
	cRZRect bounds;
	// codegen-only: __forceinline because the plain constructor stays a call (0.537), the original expands it here
	__forceinline cCellIterator_0072E520(const cRZRect &area, int startX, int startZ) : step(1), bounds(area)
	{
		if (bounds.right < bounds.left)
			bounds.right = bounds.left;
		if (bounds.bottom < bounds.top)
			bounds.bottom = bounds.top;
		x = startX;
		z = startZ;
		state = 0;
		if (!bounds.ContainsInclusive(x, z))
			state = 2;
	}
	bool GetNext()
	{
		if (state == 2)
			return false;
		if (state == 0)
		{
			state = 1;
			return true;
		}
		if (++x > bounds.right)
		{
			x = bounds.left;
			if (++z > bounds.bottom)
			{
				state = 2;
				return false;
			}
		}
		return true;
	}
};
// list of lots with its own element count
struct cLotList_0072E520
{
	std::list<cISC4Lot *> lots;
	int field_0x04;
	int count;
	void push_back(cISC4Lot *const &lot) { lots.push_back(lot); ++count; }
};
class cSC4LotManager_0072E520
{
public:
	bool CreateLot(int cellX, int cellZ, int width, int depth, uint32_t zoneType, cISC4Lot **lot);

	char pad_0x00[0x50];
	std::vector<std::vector<cISC4Lot *> > lotGrid; // +0x50
	cLotList_0072E520 lotList;                              // +0x5c
};

#pragma code_seg(".text$0072E520")
bool cSC4LotManager_0072E520::CreateLot(int cellX, int cellZ, int width, int depth, uint32_t zoneType, cISC4Lot **lot)
{
	*lot = new cSC4Lot_0072E520(cellX, cellZ, width, depth, zoneType);
	(*lot)->AddRef();
	(*lot)->Init();
	(*lot)->SetState(1, 0, 0);
	cCellIterator_0072E520 cell(cRZRect(cellX, cellZ, cellX + width - 1, cellZ + depth - 1), cellX, cellZ);
	(*lot)->AddRef();
	while (cell.GetNext())
		lotGrid[cell.x][cell.z] = *lot;
	cLotIterator_0072E520 *iterator = reinterpret_cast<cLotIterator_0072E520 *>(DAT_00b43da8_0072E520->GetDesiredLotInsertionPoint());
	if (iterator)
		iterator->InsertLot(lot);
	else
		lotList.push_back(*lot);
	DAT_00b43d68_0072E520->GetLotDeveloper()->SetEmptyLotBaseTexture(*lot);
	return *lot != 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
