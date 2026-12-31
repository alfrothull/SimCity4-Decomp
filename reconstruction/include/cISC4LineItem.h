#ifndef SC4_CISC4LINEITEM_H
#define SC4_CISC4LINEITEM_H
// cISC4LineItem: 20 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 5, 9, 18 is not the one of gzcom-dll: the program returns something else, or nothing.
#include "gzcom.h"

class cISC4LineItem : public cIGZUnknown
{
public:
	virtual uint32_t GetID() const = 0;   // slot 3
	virtual int32_t GetType() const = 0;
	virtual void SetType(int32_t value) = 0;
	virtual bool GetName(void *&name) = 0;
	virtual bool SetName(uint32_t groupID, uint32_t instanceID) = 0;
	virtual int64_t GetSecondaryInfoField() const = 0;
	virtual void SetSecondaryInfoField(int64_t value) = 0;
	virtual int64_t GetFullExpenses() const = 0;   // slot 10
	virtual int64_t GetCurrentExpenses() const = 0;
	virtual bool SetFullExpenses(int64_t value) = 0;
	virtual bool AddToFullExpenses(int64_t value) = 0;
	virtual int64_t GetIncome() const = 0;
	virtual bool SetIncome(int64_t value) = 0;
	virtual bool AddToIncome(int64_t value) = 0;
	virtual int32_t GetDisplayFlags() = 0;
	virtual void SetDisplayFlag(int32_t flag, bool value) = 0;
	virtual bool IsLocalFundingItem() const = 0;
};

#endif
