#ifndef SC4_CISC4CITY_H
#define SC4_CISC4CITY_H
// cISC4City: 110 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 93, 94 is not the one of gzcom-dll: the program returns something else, or nothing.
#include "gzcom.h"

class cIGZPersistDBSegment;
class cIGZString;
class cISC424HourClock;
class cISC4AdvisorSystem;
class cISC4AirportDeveloper;
class cISC4AuraSimulator;
class cISC4AutomataControllerManager;
class cISC4AutomataManager;
class cISC4AutomataScriptSystem;
class cISC4BudgetSimulator;
class cISC4BuildingDevelopmentSimulator;
class cISC4CitySituationManager;
class cISC4CivicBuildingSimulator;
class cISC4CommercialSimulator;
class cISC4CrimeSimulator;
class cISC4DemandSimulator;
class cISC4Demolition;
class cISC4DisasterLayer;
class cISC4DispatchManager;
class cISC4EffectsManager;
class cISC4FireProtectionSimulator;
class cISC4FlammabilitySimulator;
class cISC4FloraSimulator;
class cISC4HistoryWarehouse;
class cISC4IndustrialSimulator;
class cISC4LandfillDeveloper;
class cISC4LandValueSimulator;
class cISC4LotConfigurationManager;
class cISC4LotDeveloper;
class cISC4LotManager;
class cISC4MySimAgentSimulator;
class cISC4NeighborsSimulator;
class cISC4NetworkLotManager;
class cISC4NetworkManager;
class cISC4OccupantManager;
class cISC4OrdinanceSimulator;
class cISC4ParkManager;
class cISC4PlumbingSimulator;
class cISC4PoliceSimulator;
class cISC4PollutionSimulator;
class cISC4PowerSimulator;
class cISC4PropDeveloper;
class cISC4PropManager;
class cISC4ResidentialSimulator;
class cISC4SeaportDeveloper;
class cISC4Simulator;
class cISC4TractDeveloper;
class cISC4TrafficNetwork;
class cISC4TrafficSimulator;
class cISC4TutorialSystem;
class cISC4WeatherSimulator;
class cISC4ZoneDeveloper;
class cISC4ZoneManager;
class cISTESurfaceWater;
class cISTETerrain;

class cISC4City : public cIGZUnknown
{
public:
	class DifficultyLevel;
	class WorldHemisphere;
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual uint32_t GetCitySerialNumber() const = 0;
	virtual void SetCitySerialNumber(uint32_t dwSerial) = 0;
	virtual uint32_t GetNewOccupantSerialNumber() = 0;
	virtual bool GetOriginalLanguageAndCountry(uint32_t &dwLanguage, uint32_t &dwCountry) const = 0;
	virtual bool GetLastLanguageAndCountry(uint32_t &dwLanguage, uint32_t &dwCountry) = 0;
	virtual void GetCitySaveFilePath(cIGZString &szPath) const = 0;   // slot 10
	virtual void SetCitySaveFilePath(const cIGZString &szPath) = 0;
	virtual void GetCityName(cIGZString &szName) const = 0;
	virtual void SetCityName(const cIGZString &szName) = 0;
	virtual bool GetCityNameChanged() const = 0;
	virtual void SetCityNameChanged(bool bToggle) = 0;
	virtual void GetMayorName(cIGZString &szName) const = 0;
	virtual void SetMayorName(const cIGZString &szName) = 0;
	virtual void GetCityDescription(cIGZString &szDescription) const = 0;
	virtual void SetCityDescription(const cIGZString &szDescription) = 0;
	virtual uint32_t GetBirthDate() const = 0;   // slot 20
	virtual void SetBirthDate(uint32_t dwDate) = 0;
	virtual bool GetEstablished() const = 0;
	virtual void SetEstablished(bool bEstablished) = 0;
	virtual int32_t GetDifficultyLevel() const = 0;
	virtual void SetDifficultyLevel(int32_t dwLevel) = 0;
	virtual void GetWorldPosition(float &fLongitude, float &fLatitude) = 0;
	virtual void SetWorldPosition(float fLongitude, float fLatitude) = 0;
	virtual float GetWorldBaseElevation() = 0;
	virtual void SetWorldBaseElevation(float fElevation) = 0;
	virtual int32_t GetWorldHemisphere() = 0;   // slot 30
	virtual cISC4Demolition *GetDemolitionUtility() const = 0;
	virtual cISC4HistoryWarehouse *GetHistoryWarehouse() const = 0;
	virtual cISC4LotManager *GetLotManager() const = 0;
	virtual cISC4OccupantManager *GetOccupantManager() const = 0;
	virtual cISC4PropManager *GetPropManager() const = 0;
	virtual cISC4ZoneManager *GetZoneManager() const = 0;
	virtual cISC4LotConfigurationManager *GetLotConfigurationManager() const = 0;
	virtual cISC4NetworkManager *GetNetworkManager() const = 0;
	virtual cISC4DispatchManager *GetDispatchManager() const = 0;
	virtual cISC4TrafficNetwork *GetTrafficNetwork() const = 0;   // slot 40
	virtual cISC4PropDeveloper *GetPropDeveloper() const = 0;
	virtual cISC4NetworkLotManager *GetNetworkLotManager() const = 0;
	virtual cISC4AutomataManager *GetVehicleManager() const = 0;
	virtual cISC4AutomataManager *GetPedestrianManager() const = 0;
	virtual cISC4AutomataManager *GetAircraftManager() const = 0;
	virtual cISC4AutomataManager *GetWatercraftManager() const = 0;
	virtual cISC4AutomataControllerManager *GetAutomataControllerManager() const = 0;
	virtual cISC4AutomataScriptSystem *GetAutomataScriptSystem() const = 0;
	virtual cISC4CitySituationManager *GetCitySituationManager() const = 0;
	virtual cISC4Simulator *GetSimulator() const = 0;   // slot 50
	virtual cISC4AuraSimulator *GetAuraSimulator() const = 0;
	virtual cISC4BudgetSimulator *GetBudgetSimulator() const = 0;
	virtual cISC4BuildingDevelopmentSimulator *GetBuildingDevelopmentSimulator() const = 0;
	virtual cISC4CommercialSimulator *GetCommercialSimulator() const = 0;
	virtual cISC4CrimeSimulator *GetCrimeSimulator() const = 0;
	virtual cISC4DemandSimulator *GetDemandSimulator() const = 0;
	virtual cISC4FireProtectionSimulator *GetFireProtectionSimulator() const = 0;
	virtual cISC4FlammabilitySimulator *GetFlammabilitySimulator() const = 0;
	virtual cISC4FloraSimulator *GetFloraSimulator() const = 0;
	virtual cISC4IndustrialSimulator *GetIndustrialSimulator() const = 0;   // slot 60
	virtual cISC4LandValueSimulator *GetLandValueSimulator() const = 0;
	virtual cISC4NeighborsSimulator *GetNeighborsSimulator() const = 0;
	virtual cISC4OrdinanceSimulator *GetOrdinanceSimulator() const = 0;
	virtual cISC4PlumbingSimulator *GetPlumbingSimulator() const = 0;
	virtual cISC4PoliceSimulator *GetPoliceSimulator() const = 0;
	virtual cISC4PollutionSimulator *GetPollutionSimulator() const = 0;
	virtual cISC4PowerSimulator *GetPowerSimulator() const = 0;
	virtual cISC4ResidentialSimulator *GetResidentialSimulator() const = 0;
	virtual cISC4TrafficSimulator *GetTrafficSimulator() const = 0;
	virtual cISC4WeatherSimulator *GetWeatherSimulator() const = 0;   // slot 70
	virtual cISC4MySimAgentSimulator *GetMySimAgentSimulator() const = 0;
	virtual cISC4DisasterLayer *GetDisasterLayer() const = 0;
	virtual cISC4CivicBuildingSimulator *GetCivicBuildingSimulator() const = 0;
	virtual cISC4ParkManager *GetParkManager() const = 0;
	virtual cISC4ZoneDeveloper *GetZoneDeveloper() const = 0;
	virtual cISC4SeaportDeveloper *GetSeaportDeveloper() const = 0;
	virtual cISC4AirportDeveloper *GetAirportDeveloper() const = 0;
	virtual cISC4LandfillDeveloper *GetLandfillDeveloper() const = 0;
	virtual cISC4LotDeveloper *GetLotDeveloper() const = 0;
	virtual cISC4TractDeveloper *GetTractDeveloper() const = 0;   // slot 80
	virtual cISC4AdvisorSystem *GetAdvisorSystem() const = 0;
	virtual cISC4TutorialSystem *GetTutorialSystem() const = 0;
	virtual cISTESurfaceWater *GetSurfaceWater() const = 0;
	virtual cISTETerrain *GetTerrain() const = 0;
	virtual cISC4EffectsManager *GetEffectsManager() const = 0;
	virtual cISC424HourClock *Get24HourClock() const = 0;
	virtual int32_t GetCitySizeType() const = 0;
	virtual bool SetSize(float fX, float fZ) = 0;
	virtual float SizeX() const = 0;
	virtual float SizeZ() const = 0;   // slot 90
	virtual float CellWidthX() const = 0;
	virtual float CellWidthZ() const = 0;
	virtual int32_t CellCountX() const = 0;
	virtual int32_t CellCountZ() const = 0;
	virtual void PositionToCell(float fX, float fZ, int32_t &cX, int32_t &cZ) const = 0;
	virtual void CellCornerToPosition(int32_t cX, int32_t cZ, float &fX, float &fZ) const = 0;
	virtual void CellCenterToPosition(int32_t cX, int32_t cZ, float &fX, float &fZ) const = 0;
	virtual bool LocationIsInBounds(float fX, float fZ) const = 0;
	virtual bool CellIsInBounds(int32_t cX, int32_t cZ) const = 0;
	virtual bool CellCornerIsInBounds(int32_t cX, int32_t cZ) const = 0;   // slot 100
	virtual void ToggleSimulationMode() = 0;
	virtual bool IsInCityTimeSimulationMode() = 0;
	virtual void EnableSave() = 0;
	virtual void DisableSave() = 0;
	virtual bool IsSaveDisabled() = 0;
	virtual void UIIncreaseLockCount() = 0;
	virtual void UIDecreaseLockCount() = 0;
	virtual int32_t UIGetLockCount() = 0;
	virtual bool SaveObliterated(cIGZPersistDBSegment *pSegment) = 0;
};

#endif
