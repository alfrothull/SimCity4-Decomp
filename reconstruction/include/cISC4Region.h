#ifndef SC4_CISC4REGION_H
#define SC4_CISC4REGION_H
// cISC4Region: 25 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slot 19 is not the one of gzcom-dll: the program returns something else, or nothing.
// Open: the function in slots 21, 24 may return nothing; the result here is the one of gzcom-dll.
#include <list>
#include <vector>
#include "gzcom.h"

class cIGZString;
class cISC4RegionalCity;
template <class T> class cRZAutoRefCount;
class cRZString;

class cISC4Region : public cIGZUnknown
{
public:
	class cLocation;

	virtual cRZString *GetName() = 0;   // slot 3
	virtual bool SetName(const cIGZString &szName) = 0;
	virtual cRZString *GetDirectoryName() = 0;
	virtual bool SetDirectoryName(const cIGZString &szName) = 0;
	virtual bool LoadConfig() = 0;
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool Delete() = 0;   // slot 10
	virtual cRZAutoRefCount<cISC4RegionalCity> *GetCity(uint32_t x, uint32_t y) = 0;
	virtual void InsertCity(cISC4RegionalCity *pCity) = 0;
	virtual bool RemoveCity(cRZAutoRefCount<cISC4RegionalCity> *&pCity) = 0;
	virtual bool DeleteCity(cRZAutoRefCount<cISC4RegionalCity> *&pCity) = 0;
	virtual bool ReloadCity(cRZAutoRefCount<cISC4RegionalCity> *&pCity) = 0;
	virtual bool MoveCity(cISC4Region *pRegion, cISC4RegionalCity *pCity, int32_t x, int32_t y) = 0;
	virtual bool GetAllCities(std::list<cRZAutoRefCount<cISC4RegionalCity> > &list) = 0;
	virtual int32_t GetBaseTerrainType() = 0;
	virtual void SetBaseTerrainType(int32_t nType) = 0;
	virtual int32_t GetBaseTerrainHeight() = 0;   // slot 20
	virtual int32_t GetWaterPrefs(uint8_t &cUnknown1, uint8_t &cUnknown2) = 0;
	virtual bool ResetTutorialCity(uint32_t dwTutorialCityID) = 0;
	virtual bool GetCityLocations(std::vector<cLocation> &cityLocations) = 0;
	virtual int32_t GetBoundingRect(void *pRectLongs) = 0;
};

#endif
