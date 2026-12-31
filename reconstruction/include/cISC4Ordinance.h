#ifndef SC4_CISC4ORDINANCE_H
#define SC4_CISC4ORDINANCE_H
// cISC4Ordinance (IID 0xAA5E2247): 30 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZString;
class cISCPropertyHolder;
class SC4Percentage;

class cISC4Ordinance : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual int64_t GetCurrentMonthlyIncome() = 0;
	virtual uint32_t GetID() const = 0;
	virtual cIGZString *GetName() = 0;
	virtual cIGZString *GetDescription() = 0;
	virtual uint32_t GetYearFirstAvailable() = 0;
	virtual const SC4Percentage &GetChanceAvailability() = 0;   // slot 10
	virtual int64_t GetEnactmentIncome() = 0;
	virtual int64_t GetRetracmentIncome() = 0;
	virtual int64_t GetMonthlyConstantIncome() = 0;
	virtual float GetMonthlyIncomeFactor() = 0;
	virtual uint32_t GetAdvisorID() = 0;
	virtual cISCPropertyHolder *GetMiscProperties() = 0;
	virtual bool IsAvailable() = 0;
	virtual bool IsOn() = 0;
	virtual bool IsEnabled() = 0;
	virtual int64_t GetMonthlyAdjustedIncome() = 0;   // slot 20
	virtual bool CheckConditions() = 0;
	virtual bool IsIncomeOrdinance() = 0;
	virtual bool Simulate() = 0;
	virtual bool SetAvailable(bool isAvailable) = 0;
	virtual bool SetOn(bool isOn) = 0;
	virtual bool SetEnabled(bool isEnabled) = 0;
	virtual bool ForceAvailable(bool isAvailable) = 0;
	virtual bool ForceOn(bool isAvailable) = 0;
	virtual bool ForceMonthlyAdjustedIncome(int64_t monthlyAdjustedIncome) = 0;
};

#endif
