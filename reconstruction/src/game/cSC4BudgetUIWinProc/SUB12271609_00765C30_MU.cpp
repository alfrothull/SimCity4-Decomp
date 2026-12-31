// codegen-only: the root interface has no vtable stores in this object; plain form tested alone (24 bytes more, one more vtable store per string).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include <vector>
#include "gzcom.h"

#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZWin.h"
#include "cIGZWinGen.h"
#include "cIGZWinMgr.h"
#include "cIGZWinSpinner.h"
#include "cISC4City.h"
#include "cISC4Simulator.h"

// a localized string: a cRZString with its resource key
class cSLString_00765C30 : public cRZString
{
public:
	cSLString_00765C30(uint32_t group, uint32_t instance, bool load);   // 0x00603580
private:
	uint32_t mKey[3];
};

struct cLoanInfo_00765C30   // 0x20 bytes
{
	uint32_t months;
	uint32_t years;
	int64_t amount;    // +0x08
	int64_t balance;   // +0x10
	int64_t payment;   // +0x18, per month
};

class cISC4BudgetSimulator
{
public:
	virtual void vfn_0x00_00765C30();
	virtual uint32_t AddRef();   // +0x04
	virtual uint32_t Release();   // +0x08
	virtual void vfn_0x0C_00765C30(); virtual void vfn_0x10_00765C30(); virtual void vfn_0x14_00765C30(); virtual void vfn_0x18_00765C30();
	virtual void vfn_0x1C_00765C30(); virtual void vfn_0x20_00765C30(); virtual void vfn_0x24_00765C30(); virtual void vfn_0x28();
	virtual void vfn_0x2C_00765C30(); virtual void vfn_0x30_00765C30(); virtual void vfn_0x34_00765C30(); virtual void vfn_0x38_00765C30();
	virtual void vfn_0x3C_00765C30(); virtual void vfn_0x40_00765C30(); virtual void vfn_0x44_00765C30(); virtual void vfn_0x48_00765C30();
	virtual void vfn_0x4C_00765C30(); virtual void vfn_0x50_00765C30(); virtual void vfn_0x54_00765C30(); virtual void vfn_0x58_00765C30();
	virtual void vfn_0x5C(); virtual void vfn_0x60_00765C30(); virtual void vfn_0x64_00765C30(); virtual void vfn_0x68_00765C30();
	virtual void vfn_0x6C_00765C30(); virtual void vfn_0x70_00765C30(); virtual void vfn_0x74_00765C30(); virtual void vfn_0x78_00765C30();
	virtual void vfn_0x7C_00765C30(); virtual void vfn_0x80_00765C30(); virtual void vfn_0x84_00765C30(); virtual void vfn_0x88_00765C30();
	virtual void vfn_0x8C_00765C30(); virtual void vfn_0x90_00765C30(); virtual void vfn_0x94_00765C30(); virtual void vfn_0x98_00765C30();
	virtual uint32_t GetBondIncrement();   // +0x9C
	virtual void vfn_0xA0_00765C30();
	virtual int64_t GetTotalBorrowed();   // +0xA4
	virtual int64_t GetCurrentBorrowingLimit();   // +0xA8
	virtual int64_t GetCurrentBondLimit();   // +0xAC
	virtual int64_t GetCurrentMaxOutstandingBondsLimit();   // +0xB0
	virtual void vfn_0xB4_00765C30();
	virtual void GetAllLoans(std::vector<cLoanInfo_00765C30> *loans);   // +0xB8
	virtual uint32_t GetLoanTimeInMonths();   // +0xBC
	virtual int64_t GetMonthlyPaymentForLoan(int64_t amount);   // +0xC0
};
extern cISC4City *gpCity_00765C30;             // 0x00B43CEC

class cModalWindowHost_00765C30
{
public:
	virtual void vfn_0x00_00765C30(); virtual void vfn_0x04_00765C30(); virtual void vfn_0x08_00765C30(); virtual void vfn_0x0C_00765C30();
	virtual void vfn_0x10_00765C30(); virtual void vfn_0x14_00765C30();
	virtual void EndModal(cIGZWin *window);   // +0x18
	virtual void vfn_0x1C_00765C30(); virtual void vfn_0x20_00765C30(); virtual void vfn_0x24_00765C30();
	virtual void BeginModal(cIGZWin *window, bool pause);   // +0x28
};
class cISC4View3DWin_00765C30
{
public:
	virtual void vfn_0x00_00765C30(); virtual uint32_t AddRef(); virtual uint32_t Release();
	virtual cIGZWin *AsIGZWin();   // +0x0C
};
extern cISC4Simulator *gpSimulator_00765C30;   // 0x00B43D5C
extern cModalWindowHost_00765C30 *gpModalControl_00765C30;             // 0x00B43CE0
extern cISC4View3DWin_00765C30 *gpView3DWin_00765C30;           // 0x00B43DC4
cIGZWinMgr *RZGetWindowManager_00765C30();              // 0x00913C46

class cSC4BudgetUIWinProc_00765C30
{
public:
	void DisplayLoanWindow();

private:
	void SetFormattedAmountInTextControl_00765C30(uint32_t id, int64_t value);   // 0x00765800
	void RemoveLoanWindow_00765C30();                         // 0x00764CF0

	char pad_0x00[0x10];
	cRZAutoRefCount<cIGZWinGen> mWindow; // +0x10
	cRZAutoRefCount<cISC4BudgetSimulator> mBudget;   // +0x14
	int pad_0x18;
	std::vector<cLoanInfo_00765C30> mLoans;                   // +0x1C
	char pad_0x28[0x180 - 0x28];
	uint32_t mFirstLoan;                             // +0x180
	uint32_t mLoanCount;                             // +0x184
	uint32_t field_0x188;
	uint32_t field_0x18C;
	uint32_t mNewLoanAmount;                              // +0x190
	bool flag_0x194;                                // +0x194
	int mShowPerYear;                                // +0x198
};

#pragma code_seg(".text$00765C30")
void cSC4BudgetUIWinProc_00765C30::DisplayLoanWindow()
{
	uint32_t multiplier = 1;
	cRZString emptyText;
	cIGZWin *window = mWindow->AsIGZWin()->GetParentWin();
	mFirstLoan = 0;
	field_0x18C = 0;
	mNewLoanAmount = 0;
	if (!mBudget)
		mBudget = gpCity_00765C30->GetBudgetSimulator();
	if (!mShowPerYear)
		window->GetChildWindowFromIDRecursive(0x0a4c34be)->SetCaption(cSLString_00765C30(0x6a3ff01c, 0x8a569bd2, true));
	else
	{
		window->GetChildWindowFromIDRecursive(0x0a4c34be)->SetCaption(cSLString_00765C30(0x6a3ff01c, 0x4a569ce4, true));
		multiplier = 12;
	}

	// four rows of term, amount, balance and payment
	window->GetChildWindowFromIDRecursive(0x4a4c33ad)->SetCaption(emptyText);
	window->GetChildWindowFromIDRecursive(0x8a4c33d0)->SetCaption(emptyText);
	window->GetChildWindowFromIDRecursive(0x0a4c3405)->SetCaption(emptyText);
	window->GetChildWindowFromIDRecursive(0xca4c3426)->SetCaption(emptyText);
	window->GetChildWindowFromIDRecursive(0x4a4c33ae)->SetCaption(emptyText);
	window->GetChildWindowFromIDRecursive(0x8a4c33d1)->SetCaption(emptyText);
	window->GetChildWindowFromIDRecursive(0x0a4c3406)->SetCaption(emptyText);
	window->GetChildWindowFromIDRecursive(0xca4c3427)->SetCaption(emptyText);
	window->GetChildWindowFromIDRecursive(0x4a4c33af)->SetCaption(emptyText);
	window->GetChildWindowFromIDRecursive(0x8a4c33d2)->SetCaption(emptyText);
	window->GetChildWindowFromIDRecursive(0x0a4c3407)->SetCaption(emptyText);
	window->GetChildWindowFromIDRecursive(0xca4c3428)->SetCaption(emptyText);
	window->GetChildWindowFromIDRecursive(0x4a4c33b0)->SetCaption(emptyText);
	window->GetChildWindowFromIDRecursive(0x8a4c33d3)->SetCaption(emptyText);
	window->GetChildWindowFromIDRecursive(0x0a4c3408)->SetCaption(emptyText);
	window->GetChildWindowFromIDRecursive(0xca4c3429)->SetCaption(emptyText);

	cRZAutoRefCount<cIGZWinSpinner> amountSpinner;
	if (window->GetChildAsRecursive(0x8a4c34d4, 0x612ce0c3, amountSpinner.AsPPVoid()))
	{
		int64_t available = mBudget->GetCurrentBorrowingLimit() - mBudget->GetTotalBorrowed();
		if (available != 0)
		{
			if (mBudget->GetCurrentBorrowingLimit() - mBudget->GetTotalBorrowed() < mBudget->GetCurrentBondLimit())
				amountSpinner->SetMinMax(mBudget->GetBondIncrement(), (int)(mBudget->GetCurrentBorrowingLimit() - mBudget->GetTotalBorrowed()));
			else
				amountSpinner->SetMinMax(mBudget->GetBondIncrement(), (int)mBudget->GetCurrentBondLimit());
			amountSpinner->SetValue(mBudget->GetBondIncrement());
			window->GetChildWindowFromIDRecursive(0xaa4c33e6)->SetFlag(2, true);
		}
		else
		{
			amountSpinner->SetMinMax(0, 0);
			amountSpinner->SetValue(0);
			window->GetChildWindowFromIDRecursive(0xaa4c33e6)->SetFlag(2, false);
		}
	}
	SetFormattedAmountInTextControl_00765C30(0xea4c34a6, mBudget->GetCurrentBorrowingLimit());
	SetFormattedAmountInTextControl_00765C30(0xca4c349d, mBudget->GetTotalBorrowed());
	// one full call in each arm, as in the matched message handler 0x00768750 for the same text
	uint32_t amount = mBudget->GetBondIncrement();
	mNewLoanAmount = amount;
	if (!mShowPerYear)
		SetFormattedAmountInTextControl_00765C30(0xca4c34e2, mBudget->GetMonthlyPaymentForLoan(amount));
	else
		SetFormattedAmountInTextControl_00765C30(0xca4c34e2, mBudget->GetMonthlyPaymentForLoan(amount * 12));

	cRZString termText;
	uint32_t years = mBudget->GetLoanTimeInMonths() / 12;
	uint32_t months = mBudget->GetLoanTimeInMonths() - years * 12;
	termText.Sprintf(cSLString_00765C30(0x6a3ff01c, 0xea569d4b, true).ToChar(), years, months);
	window->GetChildWindowFromIDRecursive(0x0a4c34db)->SetCaption(termText);

	int totalPayment = 0;
	mLoans.clear();
	mBudget->GetAllLoans(&mLoans);
	mLoanCount = mLoans.size();
	field_0x188 = mLoanCount;
	uint32_t row = 0;
	for (uint32_t i = 0; i < mLoanCount; i++)
	{
		if (i >= mFirstLoan && row < 4)
		{
			cRZString text;
			text.Sprintf(cSLString_00765C30(0x6a3ff01c, 0xea569d4b, true).ToChar(), mLoans[i].years, mLoans[i].months);
			window->GetChildWindowFromIDRecursive(0x4a4c33ad + row)->SetCaption(text);
			SetFormattedAmountInTextControl_00765C30(0x8a4c33d0 + row, mLoans[i].amount);
			SetFormattedAmountInTextControl_00765C30(0x0a4c3405 + row, mLoans[i].balance);
			SetFormattedAmountInTextControl_00765C30(0xca4c3426 + row, mLoans[i].payment * multiplier);
			row++;
		}
		totalPayment += (int)mLoans[i].payment * multiplier;
	}
	SetFormattedAmountInTextControl_00765C30(0x6a4c3494, totalPayment);
	window->GetChildWindowFromIDRecursive(0x2a4c33a6)->SetFlag(1, false);
	if (mFirstLoan < mLoanCount - 4 && mLoanCount > 4)
		window->GetChildWindowFromIDRecursive(0xaa4c339c)->SetFlag(1, true);
	else
		window->GetChildWindowFromIDRecursive(0xaa4c339c)->SetFlag(1, false);

	cRZAutoRefCount<cIGZWin> dialog_00765C30(window->GetChildWindowFromIDRecursive(0xca4c332d));
	dialog_00765C30->SetFlag(1, true);
	dialog_00765C30->SetFlag(0x800, true);
	dialog_00765C30->PullToFront();
	dialog_00765C30->SetFlag(0x800, false);
	dialog_00765C30->GetParentWin()->GetW();
	dialog_00765C30->GZWinMoveTo((dialog_00765C30->GetParentWin()->GetW() - dialog_00765C30->GetW()) / 2, (dialog_00765C30->GetParentWin()->GetH() - dialog_00765C30->GetH()) / 2);

	gpCity_00765C30->GetBudgetSimulator()->GetCurrentMaxOutstandingBondsLimit();
	if (mLoans.size() == gpCity_00765C30->GetBudgetSimulator()->GetCurrentMaxOutstandingBondsLimit())
	{
		cRZAutoRefCount<cIGZWinSpinner> spinner;
		if (window->GetChildAsRecursive(0x8a4c34d4, 0x612ce0c3, spinner.AsPPVoid()))
		{
			spinner->SetMinMax(0, 0);
			spinner->SetValue(0);
			window->GetChildWindowFromIDRecursive(0xaa4c33e6)->SetFlag(2, false);
		}
	}
	gpSimulator_00765C30->HiddenPause();
	gpModalControl_00765C30->BeginModal(dialog_00765C30, true);
	RZGetWindowManager_00765C30()->DoModalWin(dialog_00765C30);
	if (dialog_00765C30->GetFlag(1))
		RemoveLoanWindow_00765C30();
	cISC4View3DWin_00765C30 *view = gpView3DWin_00765C30;
	RZGetWindowManager_00765C30()->GZSetFocus(view->AsIGZWin());
	gpModalControl_00765C30->EndModal(dialog_00765C30);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
