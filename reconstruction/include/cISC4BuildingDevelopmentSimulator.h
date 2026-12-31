#ifndef SC4_CISC4BUILDINGDEVELOPMENTSIMULATOR_H
#define SC4_CISC4BUILDINGDEVELOPMENTSIMULATOR_H
// cISC4BuildingDevelopmentSimulator: 59 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 43, 42, 45 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <hash_set>
#include <vector>
#include "gzcom.h"
#include "cISC4BuildingOccupant.h"

struct cGZPersistResourceKey;
class cIGZString;
class cISC4BuildingTypeFilter;
class cISC4FoundationOccupant;
class cISC4GrowthDeveloper;
class cISC4LotDeveloper;
class cISC4LotRetainingWallOccupant;
class cISC4TractDeveloper;

class cISC4BuildingDevelopmentSimulator : public cIGZUnknown
{
public:
	class ConstructionProfile;
	class DeveloperType;
	class GrowthProfile;

	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool LocationIsOKForNewBuilding(uint32_t dwBuilding, float fPosX, float fPosZ) = 0;
	virtual bool AddNewBuildingOccupant(cISC4BuildingOccupant *pOccupant) = 0;   // slot 8
	virtual bool AddNewBuildingOccupant(uint32_t dwUnknown, float *pfUnknown, int32_t nUnknown) = 0;   // slot 7
	virtual bool AddNewBuildingOccupant(uint32_t dwUnknown, int32_t nUnknown1, int32_t nUnknown2, int32_t nUnknown3) = 0;   // slot 6
	virtual int64_t GetCostOfOccupantDemolition(cISC4BuildingOccupant *pOccupant, uint32_t dwUnknown) = 0;   // slot 10
	virtual size_t GetAllBuildingTypes(uint32_t *pArray, uint32_t &nCount) = 0;   // slot 12
	virtual size_t GetAllBuildingTypes(std::vector<uint32_t> &sList) = 0;   // slot 11
	virtual size_t GetAllBuildingFamilyTypes(std::vector<uint32_t> &sList) = 0;
	virtual bool GetBuildingKeyFromType(uint32_t dwType, cGZPersistResourceKey &sKey) = 0;
	virtual bool IsBuildingTypeValid(uint32_t dwType) = 0;
	virtual bool IsBuildingFamilyTypeValid(uint32_t dwFamilyType) = 0;
	virtual bool GetBuildingTypesByFilter(std::hash_set<uint32_t> &sList, cISC4BuildingTypeFilter *pFilter) = 0;
	virtual bool GetBuildingTypesByFamily(std::hash_set<uint32_t> &sList, uint32_t dwFamily) = 0;   // slot 19
	virtual bool GetBuildingTypesByFamily(std::vector<uint32_t> &sList, uint32_t dwFamily) = 0;   // slot 18
	virtual bool IsBuildingInFamily(uint32_t dwBuilding, uint32_t dwFamily) = 0;   // slot 20
	virtual bool GetAllFoundationTypes(std::vector<uint32_t> &sList) = 0;
	virtual bool GetFoundationKeyFromType(uint32_t dwType, cGZPersistResourceKey &sKey) = 0;
	virtual bool AddNewFoundationOccupant(cISC4FoundationOccupant *pOccupant) = 0;   // slot 24
	virtual bool AddNewFoundationOccupant(uint32_t, int32_t, float *, float, float, int32_t, float) = 0;   // slot 23
	virtual bool DemolishFoundationOccupant(cISC4FoundationOccupant *pOccupant, uint32_t) = 0;
	virtual int64_t GetCostOfOccupantDemolition(cISC4FoundationOccupant *pOccupant, uint32_t dwUnknown) = 0;   // slot 9
	virtual bool LoadFoundationProperties(cISC4FoundationOccupant *pOccupant, uint32_t) = 0;
	virtual bool GetAllLotRetainingWallTypes(std::vector<uint32_t> &sList) = 0;
	virtual bool GetLotRetainingWallKeyFromType(uint32_t dwType, cGZPersistResourceKey &sKey) = 0;
	virtual bool LoadLotRetainingWallProperties(cISC4LotRetainingWallOccupant *pOccupant, uint32_t) = 0;
	virtual int32_t GetDeveloperType(int32_t purpose, int32_t wealth) = 0;   // slot 30
	virtual int32_t GetWealth(int32_t developerType) = 0;
	virtual cISC4GrowthDeveloper *GetDeveloper(int32_t purpose, int32_t wealth) const = 0;   // slot 33
	virtual cISC4GrowthDeveloper *GetDeveloper(int32_t developerType) const = 0;   // slot 32
	virtual void *GetDevelopers() = 0;
	virtual cISC4TractDeveloper *GetTractDeveloper() = 0;
	virtual cISC4LotDeveloper *GetLotDeveloper() = 0;
	virtual cIGZString *GetExemplarName(uint32_t dwExemplar) = 0;
	virtual cIGZString *GetBuildingName(uint32_t dwBuilding) = 0;
	virtual cISC4BuildingOccupant::BuildingProfile &GetBuildingProfile(uint32_t dwBuilding) const = 0;
	virtual cISC4BuildingOccupant::BuildingProfile *GetBuildingProfilePtr(uint32_t dwBuilding) const = 0;   // slot 40
	virtual void *GetBuildingMap() = 0;
	virtual uint8_t GetBuildingMapKey(uint32_t dwBuilding) = 0;   // slot 43
	virtual uint8_t GetBuildingMapKey(int32_t purpose, int32_t wealth) = 0;   // slot 42
	virtual void *GetSpecialBuildings() = 0;
	virtual float GetMaxCapacity(int32_t zone, int32_t purpose, int32_t wealth) = 0;
	virtual bool IsSuitableForConstruction(void *const &sConstructionProfile, int32_t &nReasonForFail) = 0;
	virtual bool PlopBuilding(const ConstructionProfile &sConstructionProfile) = 0;
	virtual int16_t GetFreeConstructionResources() = 0;
	virtual int16_t GetTotalConstructionResources() = 0;
	virtual bool ClaimConstructionResources(uint16_t wResources) = 0;   // slot 50
	virtual bool ReleaseConstructionResources(uint16_t wResources) = 0;
	virtual int32_t GetDayOfLastSuccessfulBuild(int32_t developerType) = 0;
	virtual float GetStagePopulationMultiplier() = 0;
	virtual bool CheatIgnorePlumbing() = 0;
	virtual bool CheatIgnorePower() = 0;
	virtual bool CheatIgnoreCaps() = 0;
	virtual bool CheatDebugGrowth() = 0;
	virtual bool CheatCoffeeBar() = 0;
};

#endif
