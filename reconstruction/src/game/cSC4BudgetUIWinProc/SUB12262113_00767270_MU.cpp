#include <string>
#include <vector>
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
#include "cISC4Ordinance.h"
#include "cISC4OrdinanceSimulator.h"

struct cSC4BudgetLineItem_00767270
{
	uint32_t id;           // 0x00
	cRZString name;        // 0x04
	__int64 income;        // 0x18
	__int64 expense;       // 0x20
};
class cISC4NeighborDealSimulator_00767270
{
public:
	virtual void vfn_0x00_00767270();
	virtual void vfn_0x04_00767270();
	virtual void vfn_0x08_00767270();
	virtual void vfn_0x0c_00767270();
	virtual void vfn_0x10_00767270();
	virtual void vfn_0x14_00767270();
	virtual void vfn_0x18();
	virtual void vfn_0x1c_00767270();
	virtual void vfn_0x20_00767270();
	virtual void vfn_0x24_00767270();
	virtual void vfn_0x28_00767270();
	virtual void vfn_0x2c();
	virtual void vfn_0x30_00767270();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c_00767270();
	virtual void vfn_0x40();
	virtual void vfn_0x44_00767270();
	virtual void vfn_0x48_00767270();
	virtual void vfn_0x4c_00767270();
	virtual void vfn_0x50_00767270();
	virtual void vfn_0x54_00767270();
	virtual void vfn_0x58_00767270();
	virtual void vfn_0x5c_00767270();
	virtual void vfn_0x60_00767270();
	virtual void vfn_0x64_00767270();
	virtual void vfn_0x68_00767270();
	virtual void vfn_0x6c_00767270();
	virtual void vfn_0x70_00767270();
	virtual void vfn_0x74_00767270();
	virtual void vfn_0x78_00767270();
	virtual void vfn_0x7c_00767270();
	virtual __int64 vfn_0x80();   // 0x80
	virtual __int64 vfn_0x84();   // 0x84
};
extern cISC4City *DAT_00b43cec_00767270;
extern cISC4NeighborDealSimulator_00767270 *DAT_00b43d8c_00767270;
extern cISC4OrdinanceSimulator *DAT_00b43d90_00767270;

// every monthly total is followed by its yearly value
class cSC4BudgetUIWinProc_00767270
{
public:
	char pad_0x00[0x14];
	cRZAutoRefCount<cISC4BudgetSimulator> budgetSim;   // 0x14
	char pad_0x18[0x10];
	__int64 total_0x28;   // 0x28
	__int64 total_0x30;   // 0x30
	__int64 total_0x38;   // 0x38
	__int64 total_0x40;   // 0x40
	__int64 total_0x48;   // 0x48
	__int64 sumLines0To2;   // 0x50
	__int64 sumLines0To2Yearly;   // 0x58
	__int64 sumLines3To7;   // 0x60
	__int64 sumLines3To7Yearly;   // 0x68
	__int64 sumLines8To11;   // 0x70
	__int64 sumLines8To11Yearly;   // 0x78
	__int64 ordinanceIncome;   // 0x80
	__int64 ordinanceIncomeYearly;   // 0x88
	__int64 ordinanceExpense;   // 0x90
	__int64 ordinanceExpenseYearly;   // 0x98
	__int64 deals_0x80;   // 0xa0
	__int64 deals_0x84;   // 0xa8
	__int64 deals_0x80Yearly;   // 0xb0
	__int64 deals_0x84Yearly;   // 0xb8
	__int64 total_0xc0;   // 0xc0
	__int64 total_0xc0Yearly;   // 0xc8
	__int64 total_0xd0;   // 0xd0
	__int64 total_0xd0Yearly;   // 0xd8
	__int64 total_0xe0;   // 0xe0
	__int64 total_0xe0Yearly;   // 0xe8
	__int64 total_0xf0;   // 0xf0
	__int64 total_0xf0Yearly;   // 0xf8
	__int64 total_0x100;   // 0x100
	__int64 total_0x100Yearly;   // 0x108
	__int64 total_0x110;   // 0x110
	__int64 total_0x110Yearly;   // 0x118
	__int64 total_0x120;   // 0x120
	__int64 total_0x120Yearly;   // 0x128
	__int64 total_0x130;   // 0x130
	__int64 total_0x130Yearly;   // 0x138
	__int64 total_0x140;   // 0x140
	__int64 total_0x140Yearly;   // 0x148

	void CalculateValues();
};
#pragma code_seg(".text$00767270")
void cSC4BudgetUIWinProc_00767270::CalculateValues()
{
	if (!budgetSim)
		budgetSim = DAT_00b43cec_00767270->GetBudgetSimulator();
	if (budgetSim)
	{
		total_0x28 = budgetSim->GetTotalFunds();
		total_0x30 = budgetSim->GetTotalMonthlyIncome();
		total_0x38 = budgetSim->GetEstIncome();
		total_0x40 = budgetSim->GetTotalMonthlyExpense();
		total_0x48 = budgetSim->GetEstExpenses();
		// cl reorders the terms of each sum; the written orders are the ones whose evaluation order is the binary's
		// (2 1 0 / 5 4 3 7 6 / 8 10 11 9)
		sumLines0To2 = budgetSim->GetTaxIncome(1) + budgetSim->GetTaxIncome(2) + budgetSim->GetTaxIncome(0);
		sumLines0To2Yearly = sumLines0To2 * 12;
		sumLines3To7 = budgetSim->GetTaxIncome(5) + budgetSim->GetTaxIncome(6) + budgetSim->GetTaxIncome(3) + budgetSim->GetTaxIncome(7) + budgetSim->GetTaxIncome(4);
		sumLines3To7Yearly = sumLines3To7 * 12;
		sumLines8To11 = budgetSim->GetTaxIncome(11) + budgetSim->GetTaxIncome(10) + budgetSim->GetTaxIncome(9) + budgetSim->GetTaxIncome(8);
		sumLines8To11Yearly = sumLines8To11 * 12;

		ordinanceIncome = 0;
		ordinanceExpense = 0;
		cISC4OrdinanceSimulator *ordinances = DAT_00b43d90_00767270;
		uint32_t count = 0;
		count = ordinances->GetOrdinanceAvailableCount();
		uint32_t *ids = new uint32_t[count];
		ordinances->GetOrdinanceAvailableArray(ids, count);
		for (uint32_t i = 0; i < count; i++)
		{
			int value = ordinances->GetOrdinanceByID(ids[i])->GetCurrentMonthlyIncome();
			if (ordinances->IsOrdinanceOn(ids[i]))
			{
				if (value >= 0)
					ordinanceIncome += value;
				else
					ordinanceExpense += -value;
			}
		}
		if (ids)
			delete[] ids;
		ordinanceIncomeYearly = ordinanceIncome * 12;
		ordinanceExpenseYearly = ordinanceExpense * 12;

		deals_0x80 = DAT_00b43d8c_00767270->vfn_0x80();
		deals_0x80Yearly = deals_0x80 * 12;
		deals_0x84 = DAT_00b43d8c_00767270->vfn_0x84();
		deals_0x84Yearly = deals_0x84 * 12;

		std::vector<cSC4BudgetLineItem_00767270> items;
		budgetSim->GetAllGroups(reinterpret_cast<std::vector<cISC4BudgetSimulator::BudgetGroupInfo> &>(items));
		std::vector<cSC4BudgetLineItem_00767270>::iterator item = items.begin();
		for (uint32_t remaining = items.size(); remaining != 0; --remaining, ++item)
		{
			switch (item->id)
			{
			case 0x4a357b40:
				total_0xf0 = item->income;
				total_0xf0Yearly = total_0xf0 * 12;
				break;
			case 0x0a5a72d1:
				total_0xc0 = item->expense;
				total_0xc0Yearly = item->expense * 12;
				break;
			case 0x4a357eaf:
				total_0x110 = item->income;
				total_0x110Yearly = total_0x110 * 12;
				break;
			case 0x6a357b7f:
				total_0x100 = item->income;
				total_0x100Yearly = total_0x100 * 12;
				break;
			case 0x6a357b96:
				total_0x120 = item->income;
				total_0x120Yearly = total_0x120 * 12;
				break;
			case 0xea357ecb:
			case 0xea597195:
				total_0x130 = item->income;
				total_0x130Yearly = total_0x130 * 12;
				break;
			case 0xaa369059:
				total_0xd0 = item->expense;
				total_0xd0Yearly = total_0xd0 * 12;
				total_0xe0 = item->income;
				total_0xe0Yearly = total_0xe0 * 12;
				break;
			}
		}

		total_0x140 = budgetSim->GetTotalMonthlyBondPayments();
		total_0x140Yearly = total_0x140 * 12;
	}
	else
	{
		total_0x28 = 0;
		total_0x30 = 0;
		total_0x38 = 0;
		total_0x40 = 0;
		total_0x48 = 0;
		sumLines0To2 = 0;
		sumLines0To2Yearly = 0;
		sumLines3To7 = 0;
		sumLines3To7Yearly = 0;
		sumLines8To11 = 0;
		sumLines8To11Yearly = 0;
		ordinanceIncome = 0;
		ordinanceIncomeYearly = 0;
		ordinanceExpense = 0;
		ordinanceExpenseYearly = 0;
		deals_0x80 = 0;
		deals_0x84 = 0;
		deals_0x80Yearly = 0;
		deals_0x84Yearly = 0;
		total_0xc0 = 0;
		total_0xc0Yearly = 0;
		total_0xd0 = 0;
		total_0xd0Yearly = 0;
		total_0xe0 = 0;
		total_0xe0Yearly = 0;
		total_0xf0 = 0;
		total_0xf0Yearly = 0;
		total_0x100 = 0;
		total_0x100Yearly = 0;
		total_0x110 = 0;
		total_0x110Yearly = 0;
		total_0x120 = 0;
		total_0x120Yearly = 0;
		total_0x130 = 0;
		total_0x130Yearly = 0;
		total_0x140 = 0;
		total_0x140Yearly = 0;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
