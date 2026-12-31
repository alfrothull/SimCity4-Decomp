#ifndef SC4_CISC4NEIGHBORDEAL_H
#define SC4_CISC4NEIGHBORDEAL_H
// cISC4NeighborDeal: 41 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slot 37 is not the one of gzcom-dll: the program returns something else, or nothing.
#include "gzcom.h"

class cIGZDate;
class cISC4RegionalCity;

class cISC4NeighborDeal : public cIGZUnknown
{
public:
	virtual void SetRegionCellOnCitySideOfConnection(int32_t x, int32_t z) = 0;   // slot 3
	virtual void GetRegionCellOnCitySideOfConnection(int32_t &x, int32_t &z) const = 0;
	virtual void SetRegionCellOnOtherSideOfConnection(int32_t x, int32_t z) = 0;
	virtual void GetRegionCellOnOtherSideOfConnection(int32_t &x, int32_t &z) const = 0;
	virtual cISC4RegionalCity *GetCityOnOtherSideOfConnection() const = 0;
	virtual int32_t GetType() const = 0;
	virtual void SetType(int32_t type) = 0;
	virtual int32_t GetAmount() const = 0;   // slot 10
	virtual void SetAmount(int32_t param_1) = 0;
	virtual int32_t GetLastAmount() const = 0;
	virtual void SetLastAmount(int32_t param_1) = 0;
	virtual int32_t GetLastIncAmount() const = 0;
	virtual void SetLastIncAmount(int32_t param_1) = 0;
	virtual int32_t GetIncAmount() const = 0;
	virtual void SetIncAmount(int32_t param_1) = 0;
	virtual int32_t GetIncAmount2() const = 0;
	virtual void SetIncAmount2(int32_t param_1) = 0;
	virtual int32_t GetAmountUsed() const = 0;   // slot 20
	virtual void SetAmountUsed(int32_t param_1) = 0;
	virtual int64_t GetCost() const = 0;
	virtual void UpdateCost() = 0;
	virtual void GetStartDate(cIGZDate &date) const = 0;
	virtual void SetStartDate(const cIGZDate &date) = 0;
	virtual void GetExpirationDate(cIGZDate &date) const = 0;
	virtual void SetExpirationDate(const cIGZDate &date) = 0;
	virtual void GetCurrentDate(cIGZDate &date) = 0;
	virtual void SetCurrentDate(const cIGZDate &date) = 0;
	virtual void GetSuspensionDate(cIGZDate &date) = 0;   // slot 30
	virtual void SetSuspensionDate(const cIGZDate &date) = 0;
	virtual void Copy(const cISC4NeighborDeal &copyFrom) = 0;
	virtual void UpdateState() = 0;
	virtual void Cancel() = 0;
	virtual bool Activate() = 0;
	virtual int32_t GetFlags() const = 0;
	virtual bool SetFlags(int32_t flags, bool value) = 0;
	virtual bool CheckFlagsAnd(int32_t flags) const = 0;
	virtual bool CheckFlagsOr(int32_t flags) const = 0;
	virtual bool Clone(cISC4NeighborDeal **outCopy, bool skipDealStatusBroadcasts) const = 0;   // slot 40
};

#endif
