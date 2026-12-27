// cSC4BudgetSimulator_006916F0::IssueBond (0x006916F0): takes out a loan, rounded down to whole bond increments.
#include <list>

typedef int int32_t;
typedef unsigned int uint32_t;
typedef __int64 int64_t;

class cISC4Simulator_006916F0
{
public:
	virtual void vfn_0x00_006916F0(); virtual void vfn_0x04_006916F0(); virtual void vfn_0x08_006916F0(); virtual void vfn_0x0c_006916F0(); virtual void vfn_0x10_006916F0();
	virtual void vfn_0x14_006916F0();
	virtual void GetSimDate(int32_t *year, int32_t *month, int32_t *day, int32_t *hour, int32_t *minute);   // +0x18
};
extern cISC4Simulator_006916F0 *DAT_00b43d5c_006916F0;

struct cBond_006916F0
{
	int32_t month;             // month and year of the last payment
	int32_t year;
	int64_t amount;
	int64_t fullCost;
	int64_t remaining;
	int64_t paid;
	int64_t monthlyPayment;
	int64_t principal;
};

class cIGZSerializable_006916F0
{
public:
	virtual void vfn_0x00_006916F0(); virtual void vfn_0x04_006916F0(); virtual void vfn_0x08_006916F0(); virtual void vfn_0x0c_006916F0(); virtual void vfn_0x10_006916F0();
	virtual void vfn_0x14_006916F0();
};
class cISC4BudgetSimulator_006916F0
{
public:
	virtual void vfn_0x00_006916F0(); virtual void vfn_0x04_006916F0(); virtual void vfn_0x08_006916F0(); virtual void vfn_0x0c_006916F0(); virtual void vfn_0x10_006916F0();
	virtual void vfn_0x14_006916F0(); virtual void vfn_0x18_006916F0();
	virtual bool DepositFunds_006916F0(int64_t amount);                      // +0x1C
	virtual void vfn_0x20_006916F0(); virtual void vfn_0x24_006916F0(); virtual void vfn_0x28_006916F0(); virtual void vfn_0x2c_006916F0(); virtual void vfn_0x30_006916F0();
	virtual void vfn_0x34_006916F0(); virtual void vfn_0x38_006916F0(); virtual void vfn_0x3c_006916F0(); virtual void vfn_0x40_006916F0(); virtual void vfn_0x44_006916F0();
	virtual void vfn_0x48_006916F0(); virtual void vfn_0x4c_006916F0(); virtual void vfn_0x50_006916F0(); virtual void vfn_0x54_006916F0(); virtual void vfn_0x58_006916F0();
	virtual void vfn_0x5c_006916F0(); virtual void vfn_0x60_006916F0(); virtual void vfn_0x64_006916F0(); virtual void vfn_0x68_006916F0(); virtual void vfn_0x6c_006916F0();
	virtual void vfn_0x70_006916F0(); virtual void vfn_0x74_006916F0(); virtual void vfn_0x78_006916F0(); virtual void vfn_0x7c_006916F0(); virtual void vfn_0x80_006916F0();
	virtual void vfn_0x84_006916F0(); virtual void vfn_0x88_006916F0(); virtual void vfn_0x8c_006916F0(); virtual void vfn_0x90_006916F0(); virtual void vfn_0x94_006916F0();
	virtual void vfn_0x98_006916F0(); virtual void vfn_0x9c_006916F0(); virtual void vfn_0xa0_006916F0(); virtual void vfn_0xa4_006916F0();
	virtual int64_t GetCurrentBorrowingLimit_006916F0();                     // +0xA8
	virtual void vfn_0xac_006916F0(); virtual void vfn_0xb0_006916F0(); virtual void vfn_0xb4_006916F0(); virtual void vfn_0xb8_006916F0(); virtual void vfn_0xbc_006916F0();
	virtual int64_t GetMonthlyPaymentForLoan_006916F0(int64_t amount);       // +0xC0
	virtual int32_t GetFullCostOfLoan_006916F0(int64_t amount);              // +0xC4
};
class cSC4BudgetSimulator_006916F0 : public cISC4BudgetSimulator_006916F0, public cIGZSerializable_006916F0
{
public:
	bool IssueBond(uint32_t amount);
	void SendBudgetMessage_006916F0(uint32_t message);                       // 0x0068FE80

	int32_t pad_0x08[12];
	int64_t mTotalBorrowed;    // +0x38
	int32_t pad_0x40[464];
	std::list<cBond_006916F0> mBonds;   // +0x780
	int32_t mBondCount;        // +0x784
	int32_t pad_0x788[8];
	int64_t mBondIncrement;    // +0x7A8
	int32_t mMaxBonds;         // +0x7B0
	int32_t pad_0x7b4;
	int64_t mMaxBondAmount;    // +0x7B8
	int32_t pad_0x7c0;
	uint32_t mLoanTimeInMonths;   // +0x7C4
};

#pragma code_seg(".text$006916F0")
bool cSC4BudgetSimulator_006916F0::IssueBond(uint32_t amount)
{
	if (amount > 0 && mBondCount < mMaxBonds)
	{
		amount = (uint32_t)(amount / mBondIncrement) * (uint32_t)mBondIncrement;
		if (amount == 0)
			amount = (uint32_t)mBondIncrement;
		if ((int64_t)amount <= mMaxBondAmount)
		{
			if (mTotalBorrowed + amount <= GetCurrentBorrowingLimit_006916F0())
			{
				cBond_006916F0 bond;
				int64_t fullCost = GetFullCostOfLoan_006916F0(amount);
				bond.remaining = fullCost;
				bond.paid = 0;
				bond.monthlyPayment = GetMonthlyPaymentForLoan_006916F0(amount);
				bond.principal = amount;
				bond.amount = amount;
				bond.fullCost = fullCost;
				int32_t year, month;
				DAT_00b43d5c_006916F0->GetSimDate(&year, &month, 0, 0, 0);
				bond.year = mLoanTimeInMonths / 12 + year;
				bond.month = month + mLoanTimeInMonths % 12;
				if (bond.month > 12)
				{
					bond.month -= 12;
					bond.year++;
				}
				++mBondCount;
				mBonds.push_back(bond);
				SendBudgetMessage_006916F0(0xc772fada);
				mTotalBorrowed += amount;
				DepositFunds_006916F0(amount);
				return true;
			}
		}
	}
	return false;
}
// submitted: noratheexplora; model Claude Opus 5.6
