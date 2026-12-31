#ifndef SC4_CISC4DEPARTMENTBUDGET_H
#define SC4_CISC4DEPARTMENTBUDGET_H
// cISC4DepartmentBudget: 34 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 7, 13, 26, 31, 32 is not the one of gzcom-dll: the program returns something else, or nothing.
// Open: the function in slot 9 may return nothing; the result here is the one of gzcom-dll.
#include <list>
#include <vector>
#include "gzcom.h"

class cIGZString;
class cISC4LineItem;
class cISCPropertyHolder;
class SC4Percentage;

class cISC4DepartmentBudget : public cIGZUnknown
{
public:
	virtual uint32_t GetDepartmentID() const = 0;   // slot 3
	virtual bool GetDepartmentName(cIGZString &name) = 0;
	virtual bool SetDepartmentName(uint32_t ltextGroupID, uint32_t ltextInstanceID) = 0;
	virtual uint32_t GetBudgetGroup() const = 0;
	virtual void SetBudgetGroup(uint32_t budgetGroup) = 0;
	virtual bool GetIsFixedFunding() const = 0;
	virtual bool SetFixedFunding(bool value) = 0;
	virtual SC4Percentage *GetFundingPercentage() const = 0;   // slot 10
	virtual bool SetFundingPercentage(const SC4Percentage &percentange, uint32_t lineItem) = 0;
	virtual SC4Percentage *GetMaxAllowedFundingPercentage() const = 0;
	virtual void SetMaxAllowedFundingPercentage(const SC4Percentage &percentange) = 0;
	virtual int64_t GetIdealMonthlyFunding() const = 0;
	virtual int64_t GetTotalExpenses() const = 0;
	virtual int64_t GetTotalIncome() const = 0;
	virtual cISC4LineItem *CreateLineItem(uint32_t lineNumber, bool isLocallyFunded) = 0;
	virtual cISC4LineItem *CreateLineItemForBuildingType(uint32_t buildingIID, bool isLocallyFunded) = 0;
	virtual bool RemoveLineItem(uint32_t lineNumber) = 0;
	virtual cISC4LineItem *GetLineItem(uint32_t lineNumber) = 0;   // slot 20
	virtual bool GetAllLineItems(std::vector<cISC4LineItem *> &destination) = 0;
	virtual bool AddLocallyFundedObject(cISCPropertyHolder *pPropertyHolder, uint32_t purposeID) = 0;
	virtual bool RemoveLocallyFundedObject(cISCPropertyHolder *pPropertyHolder, uint32_t purposeID) = 0;
	virtual bool SetLocalFundingPercent(cISCPropertyHolder *pPropertyHolder, SC4Percentage *unknown2, uint32_t unknown3) = 0;
	virtual bool SetLocalFullFunding(cISCPropertyHolder *pPropertyHolder, int64_t unknown2, uint32_t unknown3) = 0;
	virtual const float &GetLocalFundingPercent(cISCPropertyHolder *pPropertyHolder, uint32_t unknown2) = 0;
	virtual int64_t GetLocalFullFunding(cISCPropertyHolder *pPropertyHolder, uint32_t unknown2) = 0;
	virtual bool IsLocallyFundedObjectInDepartment(cISCPropertyHolder *pPropertyHolder, uint32_t unknown2) = 0;
	virtual bool RecalculateAllLineItemCurrentExpenses() = 0;
	virtual int64_t GetTotalSpending() const = 0;   // slot 30
	virtual void SetTotalSpending(int64_t value) = 0;
	virtual void GetLocallyFundedItemsByPurpose(uint32_t purpose, std::list<cISCPropertyHolder *> &list) = 0;
	virtual bool HasLocallyFundedItemsByPurpose(uint32_t purpose) = 0;
};

#endif
