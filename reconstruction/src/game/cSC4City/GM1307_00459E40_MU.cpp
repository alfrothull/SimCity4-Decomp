//@@block 00459F30
// near misses for cSC4City_00459E40 (see w26_city1.cpp for the class)
#include <algorithm>
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZIStream.h"
#include "cIGZMessageTarget2.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"

class cIGZMessage2;

struct RetainedRecordData_00459E40 { uint32_t type, group, instance; std::vector<char> data; };
class cGZPersistResource_00459E40   // framework base (+0xC, vtable 0xA87590); 0x14 bytes
{
public:
	cGZPersistResource_00459E40();   // 0x005FF100
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void S3();
	virtual void S4();
	virtual void S5_00459E40();
	virtual void S6_00459E40();
	virtual void S7_00459E40();
	virtual void S8();
	virtual void S9_00459E40();
	virtual void S10_00459E40();
	virtual void S11_00459E40();
	virtual void S12();
	virtual void S13_00459E40();
	virtual void S14_00459E40();
	virtual void S15_00459E40();
	virtual void S16();
	virtual void S17_00459E40();
	virtual void S18();
	virtual void S19();
	virtual void S20();
	virtual void S21();
	virtual ~cGZPersistResource_00459E40();
	virtual bool Write(cIGZOStream &s);
	virtual bool Read(cIGZIStream &s);
	uint32_t pad[4];
};

class cISC4City_00459E40 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual uint32_t GetCitySerialNumber_00459E40() const = 0;
	virtual void SetCitySerialNumber_00459E40(uint32_t dwSerial) = 0;
	virtual uint32_t GetNewOccupantSerialNumber_00459E40() = 0;
	virtual bool GetOriginalLanguageAndCountry_00459E40(uint32_t& dwLanguage, uint32_t& dwCountry) const = 0;
	virtual bool GetLastLanguageAndCountry_00459E40(uint32_t& dwLanguage, uint32_t& dwCountry) = 0;
	virtual void GetCitySaveFilePath_00459E40(cIGZString& szPath) const = 0;
	virtual void SetCitySaveFilePath_00459E40(const cIGZString & szPath) = 0;
	virtual void GetCityName_00459E40(cIGZString& szName) const = 0;
	virtual void SetCityName_00459E40(const cIGZString & szName) = 0;
	virtual bool GetCityNameChanged_00459E40() const = 0;
	virtual void SetCityNameChanged_00459E40(bool bToggle) = 0;
	virtual void GetMayorName_00459E40(cIGZString& szName) const = 0;
	virtual void SetMayorName_00459E40(const cIGZString & szName) = 0;
	virtual void GetCityDescription_00459E40(cIGZString& szDescription) const = 0;
	virtual void SetCityDescription_00459E40(const cIGZString & szDescription) = 0;
	virtual uint32_t GetBirthDate_00459E40() const = 0;
	virtual void SetBirthDate_00459E40(uint32_t dwDate) = 0;
	virtual bool GetEstablished_00459E40() const = 0;
	virtual void SetEstablished_00459E40(bool bEstablished) = 0;
	virtual int GetDifficultyLevel_00459E40() const = 0;
	virtual void SetDifficultyLevel_00459E40(int dwLevel) = 0;
	virtual void GetWorldPosition_00459E40(float& fLongitude, float& fLatitude) = 0;
	virtual void SetWorldPosition_00459E40(float fLongitude, float fLatitude) = 0;
	virtual float GetWorldBaseElevation_00459E40() = 0;
	virtual void SetWorldBaseElevation_00459E40(float fElevation) = 0;
	virtual int GetWorldHemisphere_00459E40() = 0;
	virtual void * GetDemolitionUtility_00459E40() const = 0;
	virtual void * GetHistoryWarehouse_00459E40() const = 0;
	virtual void * GetLotManager_00459E40() const = 0;
	virtual void * GetOccupantManager_00459E40() const = 0;
	virtual void * GetPropManager_00459E40() const = 0;
	virtual void * GetZoneManager_00459E40() const = 0;
	virtual void * GetLotConfigurationManager_00459E40() const = 0;
	virtual void * GetNetworkManager_00459E40() const = 0;
	virtual void * GetDispatchManager_00459E40() const = 0;
	virtual void * GetTrafficNetwork_00459E40() const = 0;
	virtual void * GetPropDeveloper_00459E40() const = 0;
	virtual void * GetNetworkLotManager_00459E40() const = 0;
	virtual void * GetVehicleManager_00459E40() const = 0;
	virtual void * GetPedestrianManager_00459E40() const = 0;
	virtual void * GetAircraftManager_00459E40() const = 0;
	virtual void * GetWatercraftManager_00459E40() const = 0;
	virtual void * GetAutomataControllerManager_00459E40() const = 0;
	virtual void * GetAutomataScriptSystem_00459E40() const = 0;
	virtual void * GetCitySituationManager_00459E40() const = 0;
	virtual void * GetSimulator_00459E40() const = 0;
	virtual void * GetAuraSimulator_00459E40() const = 0;
	virtual void * GetBudgetSimulator_00459E40() const = 0;
	virtual void * GetBuildingDevelopmentSimulator_00459E40() const = 0;
	virtual void * GetCommercialSimulator_00459E40() const = 0;
	virtual void * GetCrimeSimulator_00459E40() const = 0;
	virtual void * GetDemandSimulator_00459E40() const = 0;
	virtual void * GetFireProtectionSimulator_00459E40() const = 0;
	virtual void * GetFlammabilitySimulator_00459E40() const = 0;
	virtual void * GetFloraSimulator_00459E40() const = 0;
	virtual void * GetIndustrialSimulator_00459E40() const = 0;
	virtual void * GetLandValueSimulator_00459E40() const = 0;
	virtual void * GetNeighborsSimulator_00459E40() const = 0;
	virtual void * GetOrdinanceSimulator_00459E40() const = 0;
	virtual void * GetPlumbingSimulator_00459E40() const = 0;
	virtual void * GetPoliceSimulator_00459E40() const = 0;
	virtual void * GetPollutionSimulator_00459E40() const = 0;
	virtual void * GetPowerSimulator_00459E40() const = 0;
	virtual void * GetResidentialSimulator_00459E40() const = 0;
	virtual void * GetTrafficSimulator_00459E40() const = 0;
	virtual void * GetWeatherSimulator_00459E40() const = 0;
	virtual void * GetMySimAgentSimulator_00459E40() const = 0;
	virtual void * GetDisasterLayer_00459E40() const = 0;
	virtual void * GetCivicBuildingSimulator_00459E40() const = 0;
	virtual void * GetParkManager_00459E40() const = 0;
	virtual void * GetZoneDeveloper_00459E40() const = 0;
	virtual void * GetSeaportDeveloper_00459E40() const = 0;
	virtual void * GetAirportDeveloper_00459E40() const = 0;
	virtual void * GetLandfillDeveloper_00459E40() const = 0;
	virtual void * GetLotDeveloper_00459E40() const = 0;
	virtual void * GetTractDeveloper_00459E40() const = 0;
	virtual void * GetAdvisorSystem_00459E40() const = 0;
	virtual void * GetTutorialSystem_00459E40() const = 0;
	virtual void * GetSurfaceWater_00459E40() const = 0;
	virtual void * GetTerrain_00459E40() const = 0;
	virtual void * GetEffectsManager_00459E40() const = 0;
	virtual void * Get24HourClock_00459E40() const = 0;
	virtual int GetCitySizeType_00459E40() const = 0;
	virtual bool SetSize(float fX, float fZ) = 0;
	virtual float SizeX_00459E40() const = 0;
	virtual float SizeZ_00459E40() const = 0;
	virtual float CellWidthX_00459E40() const = 0;
	virtual float CellWidthZ_00459E40() const = 0;
	virtual uint32_t CellCountX_00459E40() const = 0;
	virtual uint32_t CellCountZ_00459E40() const = 0;
	virtual void PositionToCell_00459E40(float fX, float fZ, int& cX, int& cZ) const = 0;
	virtual void CellCornerToPosition_00459E40(int cX, int cZ, float& fX, float& fZ) const = 0;
	virtual void CellCenterToPosition_00459E40(int cX, int cZ, float& fX, float& fZ) const = 0;
	virtual int LocationIsInBounds_00459E40(float fX, float fZ) const = 0;
	virtual int CellIsInBounds_00459E40(int cX, int cZ) const = 0;
	virtual int CellCornerIsInBounds_00459E40(int cX, int cZ) const = 0;
	virtual void ToggleSimulationMode_00459E40() = 0;
	virtual bool IsInCityTimeSimulationMode_00459E40() = 0;
	virtual void EnableSave_00459E40() = 0;
	virtual void DisableSave_00459E40() = 0;
	virtual bool IsSaveDisabled_00459E40() = 0;
	virtual void UIIncreaseLockCount_00459E40() = 0;
	virtual void UIDecreaseLockCount_00459E40() = 0;
	virtual int32_t UIGetLockCount_00459E40() = 0;
	virtual bool SaveObliterated_00459E40(void * pSegment) = 0;
};

#define AT(T, off) (*(T *)((char *)this + (off)))

class cSC4City_00459E40 : public cISC4City_00459E40, public cIGZMessageTarget2, public cIGZSerializable, public cGZPersistResource_00459E40
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t GetGZCLSID();
	virtual bool Write(cIGZOStream &s);
	virtual bool Read(cIGZIStream &s);
	virtual bool DoMessage(cIGZMessage2 *msg);
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual uint32_t GetCitySerialNumber_00459E40() const;
	virtual void SetCitySerialNumber_00459E40(uint32_t dwSerial);
	virtual uint32_t GetNewOccupantSerialNumber_00459E40();
	virtual bool GetOriginalLanguageAndCountry_00459E40(uint32_t& dwLanguage, uint32_t& dwCountry) const;
	virtual bool GetLastLanguageAndCountry_00459E40(uint32_t& dwLanguage, uint32_t& dwCountry);
	virtual void GetCitySaveFilePath_00459E40(cIGZString& szPath) const;
	virtual void SetCitySaveFilePath_00459E40(const cIGZString & szPath);
	virtual void GetCityName_00459E40(cIGZString& szName) const;
	virtual void SetCityName_00459E40(const cIGZString & szName);
	virtual bool GetCityNameChanged_00459E40() const;
	virtual void SetCityNameChanged_00459E40(bool bToggle);
	virtual void GetMayorName_00459E40(cIGZString& szName) const;
	virtual void SetMayorName_00459E40(const cIGZString & szName);
	virtual void GetCityDescription_00459E40(cIGZString& szDescription) const;
	virtual void SetCityDescription_00459E40(const cIGZString & szDescription);
	virtual uint32_t GetBirthDate_00459E40() const;
	virtual void SetBirthDate_00459E40(uint32_t dwDate);
	virtual bool GetEstablished_00459E40() const;
	virtual void SetEstablished_00459E40(bool bEstablished);
	virtual int GetDifficultyLevel_00459E40() const;
	virtual void SetDifficultyLevel_00459E40(int dwLevel);
	virtual void GetWorldPosition_00459E40(float& fLongitude, float& fLatitude);
	virtual void SetWorldPosition_00459E40(float fLongitude, float fLatitude);
	virtual float GetWorldBaseElevation_00459E40();
	virtual void SetWorldBaseElevation_00459E40(float fElevation);
	virtual int GetWorldHemisphere_00459E40();
	virtual void * GetDemolitionUtility_00459E40() const;
	virtual void * GetHistoryWarehouse_00459E40() const;
	virtual void * GetLotManager_00459E40() const;
	virtual void * GetOccupantManager_00459E40() const;
	virtual void * GetPropManager_00459E40() const;
	virtual void * GetZoneManager_00459E40() const;
	virtual void * GetLotConfigurationManager_00459E40() const;
	virtual void * GetNetworkManager_00459E40() const;
	virtual void * GetDispatchManager_00459E40() const;
	virtual void * GetTrafficNetwork_00459E40() const;
	virtual void * GetPropDeveloper_00459E40() const;
	virtual void * GetNetworkLotManager_00459E40() const;
	virtual void * GetVehicleManager_00459E40() const;
	virtual void * GetPedestrianManager_00459E40() const;
	virtual void * GetAircraftManager_00459E40() const;
	virtual void * GetWatercraftManager_00459E40() const;
	virtual void * GetAutomataControllerManager_00459E40() const;
	virtual void * GetAutomataScriptSystem_00459E40() const;
	virtual void * GetCitySituationManager_00459E40() const;
	virtual void * GetSimulator_00459E40() const;
	virtual void * GetAuraSimulator_00459E40() const;
	virtual void * GetBudgetSimulator_00459E40() const;
	virtual void * GetBuildingDevelopmentSimulator_00459E40() const;
	virtual void * GetCommercialSimulator_00459E40() const;
	virtual void * GetCrimeSimulator_00459E40() const;
	virtual void * GetDemandSimulator_00459E40() const;
	virtual void * GetFireProtectionSimulator_00459E40() const;
	virtual void * GetFlammabilitySimulator_00459E40() const;
	virtual void * GetFloraSimulator_00459E40() const;
	virtual void * GetIndustrialSimulator_00459E40() const;
	virtual void * GetLandValueSimulator_00459E40() const;
	virtual void * GetNeighborsSimulator_00459E40() const;
	virtual void * GetOrdinanceSimulator_00459E40() const;
	virtual void * GetPlumbingSimulator_00459E40() const;
	virtual void * GetPoliceSimulator_00459E40() const;
	virtual void * GetPollutionSimulator_00459E40() const;
	virtual void * GetPowerSimulator_00459E40() const;
	virtual void * GetResidentialSimulator_00459E40() const;
	virtual void * GetTrafficSimulator_00459E40() const;
	virtual void * GetWeatherSimulator_00459E40() const;
	virtual void * GetMySimAgentSimulator_00459E40() const;
	virtual void * GetDisasterLayer_00459E40() const;
	virtual void * GetCivicBuildingSimulator_00459E40() const;
	virtual void * GetParkManager_00459E40() const;
	virtual void * GetZoneDeveloper_00459E40() const;
	virtual void * GetSeaportDeveloper_00459E40() const;
	virtual void * GetAirportDeveloper_00459E40() const;
	virtual void * GetLandfillDeveloper_00459E40() const;
	virtual void * GetLotDeveloper_00459E40() const;
	virtual void * GetTractDeveloper_00459E40() const;
	virtual void * GetAdvisorSystem_00459E40() const;
	virtual void * GetTutorialSystem_00459E40() const;
	virtual void * GetSurfaceWater_00459E40() const;
	virtual void * GetTerrain_00459E40() const;
	virtual void * GetEffectsManager_00459E40() const;
	virtual void * Get24HourClock_00459E40() const;
	virtual int GetCitySizeType_00459E40() const;
	virtual bool SetSize(float fX, float fZ);
	virtual float SizeX_00459E40() const;
	virtual float SizeZ_00459E40() const;
	virtual float CellWidthX_00459E40() const;
	virtual float CellWidthZ_00459E40() const;
	virtual uint32_t CellCountX_00459E40() const;
	virtual uint32_t CellCountZ_00459E40() const;
	virtual void PositionToCell_00459E40(float fX, float fZ, int& cX, int& cZ) const;
	virtual void CellCornerToPosition_00459E40(int cX, int cZ, float& fX, float& fZ) const;
	virtual void CellCenterToPosition_00459E40(int cX, int cZ, float& fX, float& fZ) const;
	virtual int LocationIsInBounds_00459E40(float fX, float fZ) const;
	virtual int CellIsInBounds_00459E40(int cX, int cZ) const;
	virtual int CellCornerIsInBounds_00459E40(int cX, int cZ) const;
	virtual void ToggleSimulationMode_00459E40();
	virtual bool IsInCityTimeSimulationMode_00459E40();
	virtual void EnableSave_00459E40();
	virtual void DisableSave_00459E40();
	virtual bool IsSaveDisabled_00459E40();
	virtual void UIIncreaseLockCount_00459E40();
	virtual void UIDecreaseLockCount_00459E40();
	virtual int32_t UIGetLockCount_00459E40();
	virtual bool SaveObliterated_00459E40(void * pSegment);
	// members (offsets from the object start)
	uint32_t mRefCount;          // +0x20
	bool m24;                    // +0x24
	bool mEstablished;           // +0x25
	int32_t m28;                 // +0x28
	bool m2C;                    // +0x2C
	bool mCityNameChanged;       // +0x2D
	uint32_t m30, m34, m38, m3C, m40, m44, m48;
	cRZString mSaveFilePath;     // +0x4C
	cRZString mStr60;            // +0x60
	cRZString mCityName;         // +0x74
	cRZString mStr88;            // +0x88
	cRZString mMayorName;        // +0x9C
	cRZString mStrB0;            // +0xB0
	cRZString mDescription;      // +0xC4
	cRZString mStrD8;            // +0xD8
	float mLongitude, mLatitude, mElevation;   // +0xEC
	uint32_t mSaveDisabled, mUILock;           // +0xF8
	float mSizeX, mSizeZ, mCellWidthX, mCellWidthZ, m110, m114;   // +0x100
	int32_t mCellCountX, mCellCountZ;          // +0x118
	uint32_t p120, p124, p128, p12C, p130, p134, p138, p13C, p140, p144, p148, p14C, p150, p154, p158, p15C, p160, p164, p168, p16C, p170, p174, p178, p17C, p180, p184, p188, p18C, p190, p194, p198, p19C, p1A0, p1A4, p1A8, p1AC, p1B0, p1B4, p1B8, p1BC, p1C0, p1C4, p1C8, p1CC, p1D0, p1D4, p1D8, p1DC, p1E0, p1E4, p1E8, p1EC, p1F0, p1F4, p1F8, p1FC, p200;   // +0x120..+0x200
	bool m204;
	std::list<RetainedRecordData_00459E40> mRecords;   // +0x208
	cSC4City_00459E40();
	virtual ~cSC4City_00459E40();
	bool WriteRetainedRecords(class cISegWrite_00459E40 *seg);
};

inline int CellFloor_00459E40(float v)
{
	float t = (v - 0.5f) + 12582912.0f;
	int i = (int)(*(uint32_t *)&t) + (int)0xB4C00000;
	int j = i + 1;
	if (v == (float)j)
		i = j;
	return i;
}

class cISegWrite_00459E40 : public cIGZUnknown { public: virtual void S3(); virtual void S4(); virtual void S5_00459E40(); virtual void S6_00459E40(); virtual void S7_00459E40(); virtual void S8(); virtual void S9_00459E40(); virtual void S10_00459E40(); virtual void S11_00459E40(); virtual void S12(); virtual void S13_00459E40(); virtual void S14_00459E40(); virtual void S15_00459E40(); virtual void S16(); virtual void S17_00459E40(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28();  virtual void Slot29(const void *key, const void *data, uint32_t size); };

#pragma code_seg(".text$00459E40")
bool cSC4City_00459E40::WriteRetainedRecords(cISegWrite_00459E40 *seg)
{
	std::list<RetainedRecordData_00459E40>::iterator end = mRecords.end();
	for (std::list<RetainedRecordData_00459E40>::iterator it = mRecords.begin(); it != end; ++it)
	{
		RetainedRecordData_00459E40 &r = *it;
		seg->Slot29(&r, r.data.begin(), r.data.size());
	}
	return false;
}
#pragma code_seg()











