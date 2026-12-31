#ifndef SC4_CISC4DEMAND_H
#define SC4_CISC4DEMAND_H
// cISC4Demand: 34 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 23, 25, 27, 29, 30 is not the one of gzcom-dll: the program returns something else, or nothing.
// Open: the function in slots 20, 21 may return nothing; the result here is the one of gzcom-dll.
#include "gzcom.h"

class SC4Percentage;

class cISC4Demand : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool SimulationBegin() = 0;
	virtual uint32_t GetId() const = 0;
	virtual bool SetId(uint32_t id) = 0;
	virtual float QuerySupplyValue() const = 0;
	virtual float QueryDemandValue() const = 0;
	virtual float QueryNewSupply() const = 0;   // slot 10
	virtual float QueryNewDemand() const = 0;
	virtual float QueryActiveDemandValue() const = 0;
	virtual float QueryEconomyModifier() const = 0;
	virtual float QueryActiveDemandMax() const = 0;
	virtual float QueryActiveDemandMin() const = 0;
	virtual bool AddToSupplyValue(float value) = 0;
	virtual bool AddToDemandValue(float value) = 0;
	virtual bool SetSupplyValue(float value) = 0;
	virtual bool SetDemandValue(float value) = 0;
	virtual bool SetActiveDemandMax(float value) = 0;   // slot 20
	virtual bool SetActiveDemandMin(float value) = 0;
	virtual float GetEconomyModifier() const = 0;
	virtual void SetEconomyModifier(float value) = 0;
	virtual float GetTaxModifier() const = 0;
	virtual void SetTaxModifier(float value) = 0;
	virtual SC4Percentage *GetDemandCap() const = 0;
	virtual void SetDemandCap(const SC4Percentage &demandCap) = 0;
	virtual uint32_t GetRegionUse() = 0;
	virtual void SetRegionUse(uint32_t param_1) = 0;
	virtual bool EndOfCycle() = 0;   // slot 30
	virtual void DebugLockValue(float value) = 0;
	virtual void DebugUnlockValue() = 0;
	virtual bool DebugIsValueLocked() = 0;
};

#endif
