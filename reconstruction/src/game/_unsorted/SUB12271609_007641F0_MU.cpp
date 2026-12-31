// flags: game
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cISC4BudgetSimulator.h"
class cSC4BudgetUIIncomeWinProc_007641F0
{
public:
	void SetMoneyText_007641F0(int id, __int64 value);              // 0x00764150
	void UpdateTotals();
private:
	char pad_0x00[0x18];
	cRZAutoRefCount<cISC4BudgetSimulator> mpBudget;        // +0x18
	char pad_0x1c[4];
	// four sources of income, each per month and per year
	__int64 mMonthly0x20, mYearly0x28;
	__int64 mMonthly0x30, mYearly0x38;
	__int64 mMonthly0x40, mYearly0x48;
	__int64 mMonthly0x50, mYearly0x58;
};
#pragma code_seg(".text$007641F0")
// Adds up the monthly income and shows the totals and the balances. The income is a running total that starts from 0, as in the
// integrated counterpart for the expenses (0x00763A70); written as one sum, both balances call their operands in the other order (31 rows).
void cSC4BudgetUIIncomeWinProc_007641F0::UpdateTotals()
{
	__int64 total = 0;
	total += mMonthly0x20;
	total += mMonthly0x30;
	total += mMonthly0x40;
	total += mMonthly0x50;
	if (mpBudget) mpBudget->SetTotalMonthlyIncome(total);
	SetMoneyText_007641F0(0x32, total);
	total *= 12;
	if (mpBudget) mpBudget->SetTotalYearlyIncome(total);
	SetMoneyText_007641F0(0x33, total);
	__int64 monthly = 0;
	if (mpBudget) monthly = mpBudget->GetTotalMonthlyIncome() - mpBudget->GetTotalMonthlyExpense();
	SetMoneyText_007641F0(0x36, monthly);
	__int64 yearly = 0;
	if (mpBudget) yearly = mpBudget->GetTotalYearlyIncome() - mpBudget->GetTotalYearlyExpense();
	SetMoneyText_007641F0(0x37, yearly);
	__int64 funds = 0;
	if (mpBudget) funds = mpBudget->GetTotalFunds() + yearly;
	SetMoneyText_007641F0(0x39, funds);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
