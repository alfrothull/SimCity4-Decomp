#ifndef SC4_CISC4LOTDEVELOPER_H
#define SC4_CISC4LOTDEVELOPER_H
// cISC4LotDeveloper: 65 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slot 44 is not the one of gzcom-dll: the program returns something else, or nothing.
// Open: the function in slots 15, 29, 42 may return nothing; the result here is the one of gzcom-dll.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cISC4BuildingOccupant;
class cISC4BusinessUnit;
class cISC4Lot;
class cISC4LotBaseTextureOccupant;
class cISC4LotConfiguration;
class cISC4Occupant;
class cSC4LotConfigurationObject;
template <class T> struct SC4Rect;

class cISC4LotDeveloper : public cIGZUnknown
{
public:
	class BoundaryType;

	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual int32_t GetSimulatorType() = 0;
	virtual bool StartConstruction(cISC4Lot *pLot, cISC4LotConfiguration *pConfig, uint32_t, bool) = 0;
	virtual bool ConstructDefaultLot(cISC4Lot *pLot, cISC4LotConfiguration *pConfig, uint32_t, bool) = 0;
	virtual bool AbandonBuilding(cISC4Lot *pLot, int32_t nVacateReason) = 0;
	virtual bool ReoccupyBuilding(cISC4Lot *pLot, int32_t nDeveloperType) = 0;
	virtual bool ChangeBuilding(cISC4Lot *pLot, uint32_t) = 0;   // slot 10
	virtual bool RemoveBuildingZotProp(cISC4Lot *pLot) = 0;
	virtual bool StartDemolishLot(cISC4Lot *pLot) = 0;
	virtual bool EndDemolishLot(cISC4Lot *pLot) = 0;
	virtual bool ExplodeLot(cISC4Lot *pLot, bool bBurnt) = 0;
	virtual float GetTerrainAltitudeByVertex(int32_t nX, int32_t nZ, bool) = 0;
	virtual float GetLowestOrHighestAreaAltitude(const SC4Rect<int32_t> &, bool, bool) = 0;   // slot 17
	virtual float GetLowestOrHighestAreaAltitude(const SC4Rect<float> &, bool, bool) = 0;   // slot 16
	virtual float GetAverageAreaAltitude(const SC4Rect<float> &, bool) = 0;
	virtual bool LevelAreaInternalVertices(const SC4Rect<int32_t> &, float, bool, bool, cISC4Lot *) = 0;
	virtual bool LevelBorderingVertices(const SC4Rect<int32_t> &, float, bool, cISC4Lot *) = 0;   // slot 20
	virtual bool AttemptAreaLevelling(const SC4Rect<int32_t> &, float, bool, bool, float, cISC4Lot *) = 0;
	virtual bool GetOccupantCellCoverage(cISC4Occupant *pOccupant, SC4Rect<int32_t> &sCoverage) = 0;
	virtual bool IsAreaDeveloped(const SC4Rect<int32_t> &rect) = 0;   // 0x005DEB40 pops 4 bytes
	virtual bool IsLotDeveloped(cISC4Lot *pLot) = 0;
	virtual bool IsAreaFlat(const SC4Rect<int32_t> &sBounds, bool) = 0;
	virtual bool IsLotFlat(cISC4Lot *pLot, bool) = 0;
	virtual float GetAreaAltitudeRange(const SC4Rect<int32_t> &sBounds, bool) = 0;
	virtual float GetLotAltitudeRange(cISC4Lot *pLot, bool) = 0;
	virtual float GetAreaSlope(const SC4Rect<int32_t> &sBounds, bool) = 0;
	virtual float GetLotSlope(cISC4Lot *pLot, bool) = 0;   // slot 30
	virtual float GetOccupantSlope(cISC4Occupant *pOccupant, bool) = 0;
	virtual int64_t GetLotDevelopmentCost(const SC4Rect<int32_t> &sBounds) = 0;
	virtual bool RemoveLotFromItsBusinessUnit(cISC4Lot *pLot) = 0;
	virtual bool UpdateTravelDesignates(cISC4BusinessUnit *&pUnit) = 0;
	virtual bool UpdateTravelPopulations(cISC4BusinessUnit *pUnit) = 0;
	virtual bool NeedsAnchorBuilding(const SC4Rect<int32_t> &sBounds, int32_t nPurpose) = 0;
	virtual bool UpdateLotElements(cISC4Lot *pLot, uint32_t) = 0;
	virtual cISC4Occupant *GetFirstBuilding(cISC4Lot *pLot) = 0;
	virtual bool GetPositionForLotConfigurationObject(cISC4Lot *pLot, cISC4LotConfiguration *pConfig, cSC4LotConfigurationObject *pObject, float *, int32_t &) = 0;
	virtual bool GetPositionForBuilding(cISC4Lot *pLot, float *, int32_t &) = 0;   // slot 40
	virtual bool GetLotBaseTextureOccupant(cISC4Lot *pLot, cISC4LotBaseTextureOccupant *&pOccupant, bool) = 0;
	virtual bool GetBoundaryLotTexture(cISC4LotDeveloper::BoundaryType *pType, uint32_t &, uint8_t &, bool &) = 0;
	virtual void SetEmptyLotBaseTexture(cISC4Lot *pLot) = 0;
	virtual void SetNormalLotBaseTexture(cISC4Lot *pLot, cISC4LotConfiguration *pConfig, bool) = 0;
	virtual bool UpdateLotBaseTextureOccupant(cISC4Lot *pLot, bool) = 0;
	virtual bool GetForceEmptyLotBaseTextures() = 0;
	virtual void SetForceEmptyLotBaseTextures(bool bFlag) = 0;
	virtual void *GetFoundationByOccupant(cISC4Occupant *pOccupant) = 0;
	virtual void *GetFoundationByStandardCityCell(int32_t, int32_t nX, int32_t nZ) = 0;
	virtual void *GetFoundationByPosition(int32_t, float fX, float fZ) = 0;   // slot 50
	virtual void *GetLotFoundation(cISC4Lot *pLot) = 0;
	virtual bool RemoveFoundation(int32_t, float, float) = 0;
	virtual bool RemoveLotFoundation(int32_t cellX, int32_t cellZ) = 0;
	virtual bool AddLotFoundation(cISC4Lot *pLot, uint32_t, bool, bool, bool) = 0;   // slot 55
	virtual bool AddLotFoundation(cISC4Lot *pLot, cISC4LotConfiguration *pConfig, bool, bool, bool) = 0;   // slot 54
	virtual bool IsLotObjectFoundationRequired(float *, float *) = 0;   // slot 57
	virtual bool IsLotObjectFoundationRequired(cISC4Occupant *pOccupant) = 0;   // slot 56
	virtual bool AddBuildingFoundation(cISC4BuildingOccupant *pOccupant, uint32_t) = 0;   // slot 59
	virtual bool AddBuildingFoundation(cISC4BuildingOccupant *pOccupant, cISC4LotConfiguration *pConfig) = 0;   // slot 58
	virtual bool RemoveBuildingFoundation(cISC4Occupant *pOccupant) = 0;   // slot 60
	virtual bool UpdateLotFoundation(cISC4Lot *pLot) = 0;
	virtual bool UpdateLotRetainingWalls(cISC4Lot *pLot) = 0;
	virtual bool CreateLotProp(cISC4Lot *pLot, uint32_t, uint32_t) = 0;
	virtual bool GetLotConfigurationObjectOccupant(cISC4Lot *pLot, uint32_t, cISC4Occupant *&pOccupant) = 0;
};

#endif
