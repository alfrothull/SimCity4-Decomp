#ifndef SC4_CISC4REGIONALCITY_H
#define SC4_CISC4REGIONALCITY_H
// cISC4RegionalCity: 73 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <list>
#include <vector>
#include "gzcom.h"

class cIGZString;
class cISC4City;
class cISC4NeighborConnection;
class cISC4NeighborDeal;
class SC4NewCityPreferences;

class cISC4RegionalCity : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual void GetPosition(int32_t &nX, int32_t &nZ) const = 0;
	virtual void SetPosition(int32_t nX, int32_t nZ, bool bDoRearrange) = 0;
	virtual void GetCitySize(int32_t &nX, int32_t &nZ) const = 0;
	virtual void SetCitySize(int32_t nX, int32_t nZ) = 0;
	virtual int32_t GetPopulation() const = 0;   // slot 10
	virtual int32_t GetCommercialJobs() const = 0;
	virtual int32_t GetIndustrialJobs() const = 0;
	virtual const float &GetWorkforcePercentage() const = 0;   // 0x00800640 returns the address of the member
	virtual int8_t GetMayorRating() const = 0;
	virtual int32_t GetDifficultyLevel() const = 0;
	virtual float GetTaxRate(uint32_t dwTaxType) const = 0;
	virtual int32_t GetPopulation(uint32_t dwPopulationType) const = 0;   // slot 9
	virtual int32_t GetExtrapolatedPopulation(uint32_t dwPopulationType) const = 0;
	virtual int32_t GetAllowableExtrapolation(uint32_t dwPopulationType) const = 0;
	virtual void ExtrapolateGrowth(uint32_t dwPopulationType, float fAddedPop) = 0;
	virtual cISC4RegionalCity *FindConnection(int32_t nUnknown1, int32_t nUnknown2, int32_t nUnknown3) const = 0;   // slot 20
	virtual void GetAllConnections(std::list<cISC4NeighborConnection *> &sList) const = 0;
	virtual void ChangeSymmetricConnection(cISC4NeighborConnection *pConnection, bool bUnknown) = 0;
	virtual void SetupPreferences(SC4NewCityPreferences *pPreferences) = 0;
	virtual void UpdateCityCache(SC4NewCityPreferences *pPreferences) = 0;   // slot 25
	virtual void SetupCity(cISC4City *pCity) = 0;
	virtual void UpdateCityCache(cISC4City *pCity) = 0;   // slot 24
	virtual uint32_t GetCitySerialNumber() const = 0;
	virtual void SetCitySerialNumber(uint32_t dwSerialNumber) = 0;
	virtual bool GetOriginalLanguageAndCountry(int32_t &nLanguage, int32_t &nCountry) const = 0;
	virtual bool GetLastLanguageAndCountry(int32_t &nLanguage, int32_t &nCountry) = 0;   // slot 30
	virtual void GetCitySaveFilePath(cIGZString &sPath) const = 0;
	virtual void SetCitySaveFilePath(const cIGZString &sPath) = 0;
	virtual void GetCityName(cIGZString &sName) const = 0;
	virtual void SetCityName(const cIGZString &sName) = 0;
	virtual void GetMayorName(cIGZString &sName) const = 0;
	virtual void SetMayorName(const cIGZString &sName) = 0;
	virtual void GetUtilityAdvisorName(cIGZString &sName) const = 0;
	virtual void SetUtilityAdvisorName(const cIGZString &sName) = 0;
	virtual void GetCityDescription(cIGZString &sDescription) const = 0;
	virtual void SetCityDescription(const cIGZString &sDescription) = 0;   // slot 40
	virtual uint32_t GetBirthDate() const = 0;
	virtual void SetBirthDate(uint32_t dwBirthDate) = 0;
	virtual bool GetEstablished() const = 0;
	virtual void SetEstablished(bool bEstablished) = 0;
	virtual void GetWorldPosition(float &fLongitude, float &fLatitude) const = 0;
	virtual void SetWorldPosition(float fLongitude, float fLatitude) = 0;
	virtual float GetWorldBaseElevation() const = 0;
	virtual void SetWorldBaseElevation(float fElevation) = 0;
	virtual int32_t GetWorldHemisphere() const = 0;
	virtual double GetBudget() const = 0;   // slot 50
	virtual void SetBudget(double fBudget) = 0;
	virtual double GetIncome() const = 0;
	virtual void SetIncome(double fIncome) = 0;
	virtual double GetExported(int32_t nCommodity) const = 0;
	virtual void SetExported(int32_t nCommodity, double fExports) = 0;
	virtual double GetImported(int32_t nCommodity) const = 0;
	virtual void SetImported(int32_t nCommodity, double fImports) = 0;
	virtual double GetProduced(int32_t nCommodity) const = 0;
	virtual void SetProduced(int32_t nCommodity, double fProduced) = 0;
	virtual double GetDemanded(int32_t nCommodity) const = 0;   // slot 60
	virtual void SetDemanded(int32_t nCommodity, double fDemanded) = 0;
	virtual double GetCostPerUnit(int32_t nCommodity) const = 0;
	virtual void SetCostPerUnit(int32_t nCommodity, double fCostPerUnit) = 0;
	virtual float GetCommodityBalance(int32_t nCommodity) const = 0;
	virtual uint32_t GetTutorialGUID() const = 0;
	virtual void SetTutorialGUID(uint32_t dwGUID) = 0;
	virtual bool IsTutorial() const = 0;
	virtual bool UpdateLocalDeals() = 0;
	virtual bool SetLocalDeals(std::list<cISC4NeighborDeal *> &sList) = 0;
	virtual bool GetLocalDeals(std::list<cISC4NeighborDeal *> &sList) = 0;   // slot 70
	virtual bool UpdateImportExport() = 0;
	virtual void GetPointsOfInterest(uint32_t dwPointOfInterestType, std::vector<uint32_t> &sList) = 0;
};

#endif
