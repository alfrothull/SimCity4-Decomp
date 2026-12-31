#ifndef SC4_CISC4NATION_H
#define SC4_CISC4NATION_H
// cISC4Nation: 17 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZString;
class cISC4Region;
class cRZString;

class cISC4Nation : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual cRZString *GetRegionDirectory() = 0;
	virtual int32_t GetRegionCount() const = 0;
	virtual int32_t GetActiveRegionIndex() const = 0;
	virtual cISC4Region *GetActiveRegion() const = 0;
	virtual void SetActiveRegion(int32_t nIndex) = 0;
	virtual bool GetIndexOfCurrentRegionSettingInPreferences(int32_t &nIndexOut) = 0;   // slot 10
	virtual cISC4Region *GetRegion(uint32_t dwIndex) = 0;
	virtual void DeleteRegion(uint32_t dwIndex) = 0;
	virtual int32_t AddNewRegion(const cIGZString &szName) = 0;
	virtual bool ResetTutorialCities() = 0;
	virtual cRZString *GetRegionDownloadDirectory() = 0;
	virtual float GetEconomyModifier(uint32_t dwDemandType) = 0;
};

#endif
