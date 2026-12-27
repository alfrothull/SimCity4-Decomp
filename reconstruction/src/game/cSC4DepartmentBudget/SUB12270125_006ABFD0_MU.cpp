//@@block 006ABFD0
// cSC4DepartmentBudget_006ABFD0: changes the full (100 percent) cost of one locally funded budget item.
// Class from the vtable slots and member offsets (submissions/improved/006AB340.cpp, integrated 006ABB50 and 006AB0C0).
#include <math.h>
#include <map>
#include <set>

class cISCPropertyHolder_006ABFD0;

class SC4Percentage_006ABFD0
{
public:
	SC4Percentage_006ABFD0() : value(0) {}
	SC4Percentage_006ABFD0(float v) : value(v) {}
	operator float() const { return value; }
private:
	float value;
};

// one budget item of an object, filled by the budget simulator
struct BudgetItem_006ABFD0
{
	unsigned long budgetGroup;
	unsigned long lineItemId;                           // +0x04
	unsigned long purpose;                              // +0x08
	int field_0x0c;
	__int64 cost;                                       // +0x10
	int index;                                          // +0x18
	SC4Percentage_006ABFD0 funding;                              // +0x1c
};

#define V_006ABFD0(n) virtual void vfn_##n();
#define V4_006ABFD0(n) V_006ABFD0(n##0) V_006ABFD0(n##4) V_006ABFD0(n##8) V_006ABFD0(n##c)
class cSC4LineItem_006ABFD0
{
public:
	V4_006ABFD0(0x0) V4_006ABFD0(0x1) V_006ABFD0(0x20) V_006ABFD0(0x24) V_006ABFD0(0x28)
	virtual __int64 GetCurrentExpenses();               // +0x2c
	V_006ABFD0(0x30)
	virtual void AddToFullExpenses(__int64 change);       // +0x34
	void SetCurrentExpenses(__int64 expenses) { currentExpenses = expenses < 0 ? 0 : expenses; }
	char pad_0x08[0x38];                                // the vptr is padded to 8 bytes before this
	__int64 currentExpenses;                            // +0x40
};
class cISC4BudgetSimulator_006ABFD0
{
public:
	V4_006ABFD0(0x0) V4_006ABFD0(0x1) V4_006ABFD0(0x2) V4_006ABFD0(0x3) V4_006ABFD0(0x4) V4_006ABFD0(0x5) V4_006ABFD0(0x6) V4_006ABFD0(0x7) V4_006ABFD0(0x8) V4_006ABFD0(0x9) V4_006ABFD0(0xa) V4_006ABFD0(0xb)
	V_006ABFD0(0xc0) V_006ABFD0(0xc4) V_006ABFD0(0xc8)
	virtual bool GetBudgetItemForPurpose(cISCPropertyHolder_006ABFD0 *object, unsigned long purpose, BudgetItem_006ABFD0 &item); // +0xcc
	V_006ABFD0(0xd0)
	virtual void ChangeBudgetItemCost(cISCPropertyHolder_006ABFD0 *object, int index, __int64 cost); // +0xd4
};
extern cISC4BudgetSimulator_006ABFD0 *DAT_00b43d64_006ABFD0;
extern const SC4Percentage_006ABFD0 DAT_00b0d284_006ABFD0;

typedef std::map<unsigned long, cSC4LineItem_006ABFD0 *> LineItemMap_006ABFD0;
typedef std::set<std::pair<cISCPropertyHolder_006ABFD0 *, unsigned long> > FundedObjectSet_006ABFD0;

// the funded part of a cost, in hundredths
inline int GetFundedCents_006ABFD0(__int64 cost, const SC4Percentage_006ABFD0 &funding)
{
	return (int)floor((float)cost * funding * 100.0f + 0.5f);
}

class cSC4DepartmentBudget_006ABFD0
{
public:
	V4_006ABFD0(0x0) V4_006ABFD0(0x1) V_006ABFD0(0x20) V_006ABFD0(0x24)
	virtual const SC4Percentage_006ABFD0 &GetFundingPercentage_006ABFD0(); // +0x28
	V_006ABFD0(0x2c)
	virtual const SC4Percentage_006ABFD0 &GetMaxAllowedFundingPercentage_006ABFD0(); // +0x30
	V_006ABFD0(0x34)
	virtual __int64 GetIdealMonthlyFunding_006ABFD0();                  // +0x38
	char pad_0x04[0x4c - 0x04];
	LineItemMap_006ABFD0 lineItems;                              // +0x4c
	FundedObjectSet_006ABFD0 fundedObjects;                      // +0x58
	void SendExpensesChanged_006ABFD0();                         // 0x006A9980
	void SetFundingPercentage_006ABFD0(const SC4Percentage_006ABFD0 &funding, int arg, bool notify);   // 0x006AB810
	void SetLocalFullFunding(cISCPropertyHolder_006ABFD0 *object, __int64 cost, unsigned long purpose);
};
#pragma code_seg(".text$006ABFD0")
void cSC4DepartmentBudget_006ABFD0::SetLocalFullFunding(cISCPropertyHolder_006ABFD0 *object, __int64 cost, unsigned long purpose)
{
	if (fundedObjects.count(std::pair<cISCPropertyHolder_006ABFD0 *, unsigned long>(object, purpose)) > 0)
	{
		BudgetItem_006ABFD0 item;
		if (DAT_00b43d64_006ABFD0->GetBudgetItemForPurpose(object, purpose, item))
		{
			__int64 oldCost = item.cost;
			DAT_00b43d64_006ABFD0->ChangeBudgetItemCost(object, item.index, cost);
			__int64 change = cost - oldCost;
			SC4Percentage_006ABFD0 funding = item.funding;
			__int64 fundedChange = GetFundedCents_006ABFD0(change, funding);
			__int64 fullExpenses = GetIdealMonthlyFunding_006ABFD0();
			funding = GetFundingPercentage_006ABFD0();
			__int64 funded = GetFundedCents_006ABFD0(fullExpenses, funding);
			__int64 newFunded = funded + fundedChange;
			__int64 newExpenses = fullExpenses + change;
			funding = newExpenses != 0 ? SC4Percentage_006ABFD0((float)newFunded / (float)newExpenses * 0.01f) : DAT_00b0d284_006ABFD0;
			cSC4LineItem_006ABFD0 *lineItem = lineItems[item.lineItemId];
			lineItem->AddToFullExpenses(cost - oldCost);
			lineItem->SetCurrentExpenses(lineItem->GetCurrentExpenses() + fundedChange / 100);
			SendExpensesChanged_006ABFD0();
			SetFundingPercentage_006ABFD0(funding, 0, false);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
