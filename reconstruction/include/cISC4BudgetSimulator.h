#ifndef SC4_CISC4BUDGETSIMULATOR_H
#define SC4_CISC4BUDGETSIMULATOR_H
// cISC4BudgetSimulator: 59 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 14, 16, 37 is not the one of gzcom-dll: the program returns something else, or nothing.
// Open: the function in slots 20, 21, 22, 23 may return nothing; the result here is the one of gzcom-dll.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <vector>
#include "gzcom.h"

class cIGZString;
class cISC4DepartmentBudget;
class cISC4LineItem;
class cISCPropertyHolder;
class SC4Percentage;

class cISC4BudgetSimulator : public cIGZUnknown
{
public:
	class BudgetGroupInfo;
	class BudgetItem;
	class LoanInfo;

	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool SetTotalFunds(int64_t llFunds) = 0;
	virtual int64_t GetTotalFunds() = 0;
	virtual bool DepositFunds(int64_t llFunds) = 0;
	virtual bool WithdrawFunds(int64_t llFunds) = 0;
	virtual int64_t GetMinAllowableFunds() = 0;
	virtual int64_t GetYTDIncome() = 0;   // slot 10
	virtual int64_t GetEstIncome() = 0;
	virtual int64_t GetYTDExpenses() = 0;
	virtual int64_t GetEstExpenses() = 0;
	virtual int64_t GetTotalMonthlyExpense() = 0;
	virtual int64_t GetTotalYearlyExpense() = 0;
	virtual int64_t GetTotalMonthlyIncome() = 0;
	virtual int64_t GetTotalYearlyIncome() = 0;
	virtual int64_t GetTaxIncome() = 0;   // slot 19
	virtual int64_t GetTaxIncome(int32_t nTaxType) = 0;   // slot 18
	virtual int64_t SetTotalMonthlyExpense(int64_t llExpense) = 0;   // slot 20
	virtual int64_t SetTotalYearlyExpense(int64_t llExpense) = 0;
	virtual int64_t SetTotalMonthlyIncome(int64_t llIncome) = 0;
	virtual int64_t SetTotalYearlyIncome(int64_t llIncome) = 0;
	virtual bool ShowBudgetWindow() = 0;
	virtual cISC4DepartmentBudget *CreateDepartmentBudget(uint32_t dwDepartmentID, uint32_t dwBudgetGroup) = 0;
	virtual bool RemoveDepartmentBudget(uint32_t dwDepartmentID) = 0;
	virtual cISC4DepartmentBudget *GetDepartmentBudget(uint32_t dwDepartmentID) = 0;   // slot 28
	virtual cISC4DepartmentBudget *GetDepartmentBudget(const cIGZString &szDepartmentName) = 0;   // slot 27
	virtual bool GetAllGroups(std::vector<BudgetGroupInfo> &sGroups) = 0;
	virtual bool SetGroupName(uint32_t dwGroupID, cIGZString &szName) = 0;   // slot 30
	virtual bool GetDepartmentBudgetsInGroup(uint32_t dwGroupID, std::vector<cISC4DepartmentBudget *> &sGroups) = 0;
	virtual void NeededFundingChanged(cISC4DepartmentBudget *pDepartmentBudget) = 0;
	virtual void FundingPercentageChanged(cISC4DepartmentBudget *pDepartmentBudget) = 0;
	virtual int64_t GetFunding(uint32_t dwUnknownID) = 0;   // slot 35
	virtual int64_t GetFunding(cISC4DepartmentBudget *pDepartmentBudget) = 0;   // slot 34
	virtual float GetTaxRate(uint32_t dwTaxGroup) = 0;
	virtual void SetTaxRate(uint32_t dwTaxGroup, float fRate) = 0;
	virtual int64_t GetWeightedAssessedTaxValue(uint32_t dwTaxGroup) = 0;
	virtual int64_t GetBondIncrement() = 0;
	virtual bool IssueBond(uint32_t dwBondAmount) = 0;   // slot 40
	virtual int64_t GetTotalBorrowed() = 0;
	virtual int64_t GetCurrentBorrowingLimit() = 0;
	virtual int64_t GetCurrentBondLimit() = 0;
	virtual int64_t GetCurrentMaxOutstandingBondsLimit() = 0;
	virtual int64_t GetTotalMonthlyBondPayments() = 0;
	virtual bool GetAllLoans(std::vector<LoanInfo> &sLoans) = 0;
	virtual int32_t GetLoanTimeInMonths() = 0;
	virtual int64_t GetMonthlyPaymentForLoan(int64_t llLoanAmount) = 0;
	virtual int64_t GetFullCostOfLoan(int64_t llLoanAmount) = 0;
	virtual bool GetBudgetItemInfo(cISCPropertyHolder *pProperty, std::vector<BudgetItem> &sBudgetInfo) = 0;   // slot 50
	virtual bool GetBudgetItemForPurpose(cISCPropertyHolder *pProperty, uint32_t dwPurpose, BudgetItem &sBudgetItem) = 0;
	virtual bool ChangeBudgetItemLine(cISCPropertyHolder *pProperty, uint32_t dwPurpose, uint32_t dwLine) = 0;
	virtual bool ChangeBudgetItemCost(cISCPropertyHolder *pProperty, uint32_t dwPurpose, int64_t llCost) = 0;
	virtual bool ChangeBudgetItemLocalFunding(cISCPropertyHolder *pProperty, uint32_t dwPurpose, const SC4Percentage &sFunding) = 0;
	virtual bool AddBudgetItemToBudget(cISCPropertyHolder *pProperty, uint32_t dwPurpose) = 0;
	virtual bool RemoveBudgetItemFromBudget(cISCPropertyHolder *pProperty, uint32_t dwPurpose) = 0;
	virtual cISC4LineItem *GetLineItemFromBudgetItem(BudgetItem &pBudgetItem) = 0;
	virtual bool CopyBudgetItemProperties(cISCPropertyHolder *pOriginal, cISCPropertyHolder *pCopy) = 0;
};

#endif
