#include <string>
#include <vector>
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZMessageTarget.h"
#include "cIGZWinBtn.h"
#include "cIGZWinGen.h"
#include "cIGZWinProc.h"

#include <stdlib.h>
struct cGZMessage
{
	uint32_t type;
	uint32_t data1;
	uint32_t GetData2() const { return data2; }
	uint32_t data2;
	uint32_t data3;
};
class cIGZWin
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);   // 0x00
	virtual uint32_t AddRef();   // 0x04
	virtual uint32_t Release();   // 0x08
	virtual void vfn_0x0c_00768750();
	virtual void vfn_0x10_00768750();
	virtual void vfn_0x14_00768750();
	virtual cIGZWin *vfn_0x18();   // 0x18
	virtual void vfn_0x1c_00768750();
	virtual void vfn_0x20_00768750();
	virtual void vfn_0x24_00768750();
	virtual void vfn_0x28_00768750();
	virtual cIGZWin *GetParentWin();   // 0x2c
	virtual void vfn_0x30_00768750();
	virtual void vfn_0x34_00768750();
	virtual void vfn_0x38_00768750();
	virtual void vfn_0x3c_00768750();
	virtual void vfn_0x40_00768750();
	virtual void vfn_0x44_00768750();
	virtual void vfn_0x48_00768750();
	virtual void vfn_0x4c_00768750();
	virtual void vfn_0x50_00768750();
	virtual void vfn_0x54_00768750();
	virtual void vfn_0x58_00768750();
	virtual void vfn_0x5c_00768750();
	virtual void vfn_0x60_00768750();
	virtual void vfn_0x64_00768750();
	virtual void vfn_0x68_00768750();
	virtual void vfn_0x6c_00768750();
	virtual void vfn_0x70();
	virtual void vfn_0x74_00768750();
	virtual void vfn_0x78_00768750();
	virtual void vfn_0x7c_00768750();
	virtual void vfn_0x80_00768750();
	virtual void vfn_0x84_00768750();
	virtual void vfn_0x88_00768750();
	virtual cIGZWin *GetChildWindowFromIDRecursive(uint32_t id);   // 0x8c
	virtual void vfn_0x90_00768750();
	virtual bool GetChildAsRecursive(uint32_t id, uint32_t iid, void **ppv);   // 0x94
	virtual void vfn_0x98_00768750();
	virtual void vfn_0x9c_00768750();
	virtual void vfn_0xa0_00768750();
	virtual void vfn_0xa4_00768750();
	virtual bool vfn_0xa8();   // 0xa8
	virtual void vfn_0xac_00768750();
	virtual void vfn_0xb0_00768750();
	virtual void vfn_0xb4_00768750();
	virtual void vfn_0xb8_00768750();
	virtual void vfn_0xbc_00768750();
	virtual void vfn_0xc0_00768750();
	virtual void vfn_0xc4_00768750();
	virtual void vfn_0xc8_00768750();
	virtual void vfn_0xcc_00768750();
	virtual void vfn_0xd0_00768750();
	virtual void vfn_0xd4_00768750();
	virtual void vfn_0xd8_00768750();
	virtual void vfn_0xdc_00768750();
	virtual void vfn_0xe0_00768750();
	virtual void vfn_0xe4_00768750();
	virtual void vfn_0xe8_00768750();
	virtual void vfn_0xec_00768750();
	virtual void vfn_0xf0_00768750();
	virtual void vfn_0xf4_00768750();
	virtual void vfn_0xf8_00768750();
	virtual int GetID();   // 0xfc
};
class cIGZWinSlider
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);   // 0x00
	virtual uint32_t AddRef();   // 0x04
	virtual uint32_t Release();   // 0x08
	virtual void vfn_0x0c_00768750();
	virtual void vfn_0x10_00768750();
	virtual void vfn_0x14_00768750();
	virtual void vfn_0x18();
	virtual void vfn_0x1c_00768750();
	virtual int GetValue();   // 0x20
	virtual void SetValue(int value);   // 0x24
};
class cIGZWinTextEdit_00768750
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);   // 0x00
	virtual uint32_t AddRef();   // 0x04
	virtual uint32_t Release();   // 0x08
	virtual void vfn_0x0c_00768750();
	virtual void vfn_0x10_00768750();
	virtual cIGZWin *AsIGZWin();   // 0x14
	virtual void vfn_0x18();
	virtual void vfn_0x1c_00768750();
	virtual void vfn_0x20_00768750();
	virtual void vfn_0x24_00768750();
	virtual void vfn_0x28_00768750();
	virtual void vfn_0x2c_00768750();
	virtual void vfn_0x30_00768750();
	virtual void vfn_0x34_00768750();
	virtual void vfn_0x38_00768750();
	virtual void vfn_0x3c_00768750();
	virtual void vfn_0x40_00768750();
	virtual void vfn_0x44_00768750();
	virtual void vfn_0x48_00768750();
	virtual void vfn_0x4c_00768750();
	virtual void vfn_0x50_00768750();
	virtual void vfn_0x54_00768750();
	virtual void vfn_0x58_00768750();
	virtual void vfn_0x5c_00768750();
	virtual void vfn_0x60_00768750();
	virtual void vfn_0x64_00768750();
	virtual void vfn_0x68_00768750();
	virtual void vfn_0x6c_00768750();
	virtual void vfn_0x70();   // 0x70
	virtual void vfn_0x74_00768750();
	virtual void vfn_0x78_00768750();
	virtual void vfn_0x7c_00768750();
	virtual void vfn_0x80_00768750();
	virtual void vfn_0x84_00768750();
	virtual void vfn_0x88_00768750();
	virtual void vfn_0x8c_00768750();
	virtual void vfn_0x90_00768750();
	virtual void vfn_0x94_00768750();
	virtual void vfn_0x98_00768750();
	virtual void vfn_0x9c_00768750();
	virtual void vfn_0xa0_00768750();
	virtual void vfn_0xa4_00768750();
	virtual void vfn_0xa8();
	virtual void vfn_0xac_00768750();
	virtual void vfn_0xb0_00768750();
	virtual void GetText(cRZString &text);   // 0xb4
	virtual void vfn_0xb8_00768750();
	virtual int GetTextLength();   // 0xbc
	virtual void SetText(const cRZString &text, bool notify);   // 0xc0
	virtual void vfn_0xc4_00768750();
	virtual void vfn_0xc8_00768750();
	virtual void vfn_0xcc_00768750();
	virtual void vfn_0xd0_00768750();
	virtual void vfn_0xd4_00768750();
	virtual void vfn_0xd8_00768750();
	virtual void vfn_0xdc_00768750();
	virtual void vfn_0xe0_00768750();
	virtual void vfn_0xe4_00768750();
	virtual void vfn_0xe8_00768750();
	virtual void vfn_0xec_00768750();
	virtual void vfn_0xf0_00768750();
	virtual void vfn_0xf4_00768750();
	virtual void vfn_0xf8_00768750();
	virtual void vfn_0xfc_00768750();
	virtual void vfn_0x100_00768750();
	virtual void vfn_0x104_00768750();
	virtual void vfn_0x108_00768750();
	virtual void vfn_0x10c_00768750();
	virtual void vfn_0x110_00768750();
	virtual void vfn_0x114_00768750();
	virtual void vfn_0x118_00768750();
	virtual void vfn_0x11c_00768750();
	virtual void vfn_0x120_00768750();
	virtual void vfn_0x124_00768750();
	virtual void vfn_0x128_00768750();
	virtual void SetSelection(int start, int end);   // 0x12c
};
class cIGZWinMgr
{
public:
	virtual void vfn_0x00_00768750();
	virtual void vfn_0x04_00768750();
	virtual void vfn_0x08_00768750();
	virtual void vfn_0x0c_00768750();
	virtual void vfn_0x10_00768750();
	virtual void vfn_0x14_00768750();
	virtual void vfn_0x18();
	virtual void vfn_0x1c_00768750();
	virtual void vfn_0x20_00768750();
	virtual void vfn_0x24_00768750();
	virtual void vfn_0x28_00768750();
	virtual void vfn_0x2c_00768750();
	virtual void vfn_0x30_00768750();
	virtual void vfn_0x34_00768750();
	virtual void vfn_0x38_00768750();
	virtual void vfn_0x3c_00768750();
	virtual void vfn_0x40_00768750();
	virtual void vfn_0x44_00768750();
	virtual void vfn_0x48_00768750();
	virtual void vfn_0x4c_00768750();
	virtual void vfn_0x50_00768750();
	virtual void vfn_0x54_00768750();
	virtual void vfn_0x58_00768750();
	virtual void vfn_0x5c_00768750();
	virtual void vfn_0x60_00768750();
	virtual void vfn_0x64_00768750();
	virtual void vfn_0x68_00768750();
	virtual void vfn_0x6c_00768750();
	virtual void vfn_0x70();
	virtual void vfn_0x74_00768750();
	virtual void vfn_0x78_00768750();
	virtual void vfn_0x7c_00768750();
	virtual void vfn_0x80_00768750();
	virtual void vfn_0x84_00768750();
	virtual void vfn_0x88_00768750();
	virtual void vfn_0x8c_00768750();
	virtual void vfn_0x90_00768750();
	virtual void GZSetFocus(cIGZWin *window);   // 0x94
};
class cISC4BudgetSimulator_00768750
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);   // 0x00
	virtual uint32_t AddRef();   // 0x04
	virtual uint32_t Release();   // 0x08
	virtual void vfn_0x0c_00768750();
	virtual void vfn_0x10_00768750();
	virtual void vfn_0x14_00768750();
	virtual void vfn_0x18();
	virtual void vfn_0x1c_00768750();
	virtual void vfn_0x20_00768750();
	virtual void vfn_0x24_00768750();
	virtual void vfn_0x28_00768750();
	virtual void vfn_0x2c_00768750();
	virtual void vfn_0x30_00768750();
	virtual void vfn_0x34_00768750();
	virtual void vfn_0x38_00768750();
	virtual void vfn_0x3c_00768750();
	virtual void vfn_0x40_00768750();
	virtual void vfn_0x44_00768750();
	virtual void vfn_0x48_00768750();
	virtual void vfn_0x4c_00768750();
	virtual void vfn_0x50_00768750();
	virtual void vfn_0x54_00768750();
	virtual void vfn_0x58_00768750();
	virtual void vfn_0x5c_00768750();
	virtual void vfn_0x60_00768750();
	virtual void vfn_0x64_00768750();
	virtual void vfn_0x68_00768750();
	virtual void vfn_0x6c_00768750();
	virtual void vfn_0x70();
	virtual void vfn_0x74_00768750();
	virtual void vfn_0x78_00768750();
	virtual void vfn_0x7c_00768750();
	virtual void vfn_0x80_00768750();
	virtual void vfn_0x84_00768750();
	virtual void vfn_0x88_00768750();
	virtual void vfn_0x8c_00768750();
	virtual float GetTaxRate(uint32_t taxID);   // 0x90
	virtual void SetTaxRate(uint32_t index, float rate);   // 0x94
	virtual void vfn_0x98_00768750();
	virtual void vfn_0x9c_00768750();
	virtual void vfn_0xa0_00768750();
	virtual void vfn_0xa4_00768750();
	virtual void vfn_0xa8();
	virtual void vfn_0xac_00768750();
	virtual void vfn_0xb0_00768750();
	virtual void vfn_0xb4_00768750();
	virtual void vfn_0xb8_00768750();
	virtual uint32_t GetLoanTimeInMonths();   // 0xbc
	virtual __int64 GetMonthlyPaymentForLoan(__int64 amount);   // 0xc0
	virtual uint32_t GetFullCostOfLoan(__int64 amount);   // 0xc4
};
class cISC4City_00768750
{
public:
	virtual void vfn_0x00_00768750();
	virtual void vfn_0x04_00768750();
	virtual void vfn_0x08_00768750();
	virtual void vfn_0x0c_00768750();
	virtual void vfn_0x10_00768750();
	virtual void vfn_0x14_00768750();
	virtual void vfn_0x18();
	virtual void vfn_0x1c_00768750();
	virtual void vfn_0x20_00768750();
	virtual void vfn_0x24_00768750();
	virtual void vfn_0x28_00768750();
	virtual void vfn_0x2c_00768750();
	virtual void vfn_0x30_00768750();
	virtual void vfn_0x34_00768750();
	virtual void vfn_0x38_00768750();
	virtual void vfn_0x3c_00768750();
	virtual void vfn_0x40_00768750();
	virtual void vfn_0x44_00768750();
	virtual void vfn_0x48_00768750();
	virtual void vfn_0x4c_00768750();
	virtual void vfn_0x50_00768750();
	virtual void vfn_0x54_00768750();
	virtual void vfn_0x58_00768750();
	virtual void vfn_0x5c_00768750();
	virtual void vfn_0x60_00768750();
	virtual void vfn_0x64_00768750();
	virtual void vfn_0x68_00768750();
	virtual void vfn_0x6c_00768750();
	virtual void vfn_0x70();
	virtual void vfn_0x74_00768750();
	virtual void vfn_0x78_00768750();
	virtual void vfn_0x7c_00768750();
	virtual void vfn_0x80_00768750();
	virtual void vfn_0x84_00768750();
	virtual void vfn_0x88_00768750();
	virtual void vfn_0x8c_00768750();
	virtual void vfn_0x90_00768750();
	virtual void vfn_0x94_00768750();
	virtual void vfn_0x98_00768750();
	virtual void vfn_0x9c_00768750();
	virtual void vfn_0xa0_00768750();
	virtual void vfn_0xa4_00768750();
	virtual void vfn_0xa8();
	virtual void vfn_0xac_00768750();
	virtual void vfn_0xb0_00768750();
	virtual void vfn_0xb4_00768750();
	virtual void vfn_0xb8_00768750();
	virtual void vfn_0xbc_00768750();
	virtual void vfn_0xc0_00768750();
	virtual void vfn_0xc4_00768750();
	virtual void vfn_0xc8_00768750();
	virtual void vfn_0xcc_00768750();
	virtual cISC4BudgetSimulator_00768750 *GetBudgetSimulator();   // 0xd0
};
struct cSC4BudgetLoan_00768750
{
	uint32_t months;      // 0x00
	uint32_t years;       // 0x04
	__int64 amount;       // 0x08
	__int64 remaining;    // 0x10
	__int64 payment;      // 0x18
};
extern cISC4City_00768750 *DAT_00b43cec_00768750;
extern uint32_t DAT_00b0d9e4_00768750[9];   // tax IDs by slider index
cIGZWinMgr *FUN_00913c46_00768750();         // window manager service
bool FUN_0043f530_00768750(const cGZMessage &message);   // tutorial filter

class cGZWinProcBase_00768750
{
public:
	virtual void vfn_0x00_00768750();
	virtual void vfn_0x04_00768750();
	virtual void vfn_0x08_00768750();
	virtual void vfn_0x0c_00768750();
	virtual void vfn_0x10_00768750();
	virtual void vfn_0x14_00768750();
	virtual void vfn_0x18();
	virtual void vfn_0x1c_00768750();
	uint32_t refCount;   // 0x04
};

class cSC4BudgetUIWinProc_00768750 : public cGZWinProcBase_00768750, public cIGZWinProc, public cIGZMessageTarget
{
public:
	cRZAutoRefCount<cIGZWinGen> window;                // 0x10
	cRZAutoRefCount<cISC4BudgetSimulator_00768750> budgetSim;   // 0x14
	uint32_t pad_0x18;
	std::vector<cSC4BudgetLoan_00768750> loans;                 // 0x1c
	char pad_0x28[0x158];
	uint32_t loanScroll;     // 0x180
	uint32_t loanCount;      // 0x184
	uint32_t pad_0x188;
	uint32_t loanTotal;      // 0x18c
	uint32_t loanAmount;     // 0x190
	bool flag_0x194;         // 0x194
	uint32_t showYearly;     // 0x198
	bool flag_0x19c;         // 0x19c

	virtual bool DoWinProcMessage(cIGZWin *window, cGZMessage &message);
	virtual bool DoMessage(cGZMessage &message);

	void FUN_007648d0_00768750(bool notify);
	void FUN_00764850_00768750();
	void FUN_00764be0_00768750();
	void FUN_00764cf0_00768750();
	void FormatPercent_00768750(int whole, int tenths, cRZString &text);   // 0x00764d50
	void SetAmount_00768750(uint32_t id, __int64 value);                   // 0x00765800
	void FUN_00765c30_00768750();
	void UpdateLoanList_00768750();                                        // 0x00766680
	void FUN_00766d00_00768750();
	void CalculateTotals_00768750();                                       // 0x00767990
	void FUN_007680d0_00768750();
	void FUN_00768130_00768750();
	void OpenDepartmentWindow_00768750(uint32_t id);                       // 0x00768460
};

// adds 1.5 * 2^23, so that the low mantissa bits hold the rounded integer
inline int RoundToInt_00768750(float value)
{
	float biased = value + 12582912.0f;
	return *reinterpret_cast<int *>(&biased) - 0x4b400000;
}

#pragma code_seg(".text$00768750")
bool cSC4BudgetUIWinProc_00768750::DoWinProcMessage(cIGZWin *sender, cGZMessage &message)
{
	if (sender == window->AsIGZWin())
	{
		switch (message.type)
		{
		case 0x9b1552d5:
			if (message.GetData2() == 0xd)
			{
				cIGZWin *panel = window->AsIGZWin()->GetParentWin()->GetChildWindowFromIDRecursive(0xaa3ac002);
				cRZAutoRefCount<cIGZWinTextEdit_00768750> edit;
				edit = reinterpret_cast<cIGZWinTextEdit_00768750 *>(message.data1);
				int index = (edit->AsIGZWin()->GetID() - 0xff) % 12;
				if (panel->GetChildAsRecursive(index + 0x100, 0x231a1c57, edit.AsPPVoid()))
				{
					edit->SetSelection(0, edit->GetTextLength());
					edit->vfn_0x70();
					FUN_00913c46_00768750()->GZSetFocus(edit->AsIGZWin());
				}
			}
			break;
		case 0x9b1552d9:
		{
			cIGZWinTextEdit_00768750 *edit = reinterpret_cast<cIGZWinTextEdit_00768750 *>(message.data1);
			int index = edit->AsIGZWin()->GetID() - 0x100;
			// the binary has this test too (either comparison enters the block), so it is always true
			if (index >= 0 || index < 12)
			{
				cIGZWin *panel = window->AsIGZWin()->GetParentWin()->GetChildWindowFromIDRecursive(0xaa3ac002);
				cRZString text;
				edit->GetText(text);
				text.Trim();
				cRZAutoRefCount<cIGZWinSlider> slider;
				if (panel->GetChildAsRecursive(index + 0x200, 0x612ce0c3, slider.AsPPVoid()))
				{
					const char *start = text.ToChar();
					char *end;
					float rate = (float)strtod(start, &end);
					int value;
					if (text.Strlen() + start != end)
						value = RoundToInt_00768750(budgetSim->GetTaxRate(DAT_00b0d9e4_00768750[index]) * 10.0f);
					else
						value = RoundToInt_00768750(rate * 10.0);
					slider->SetValue(value);
					int tenths = slider->GetValue();
					FormatPercent_00768750(tenths / 10, tenths - tenths / 10 * 10, text);
					edit->SetText(text, false);
					edit->vfn_0x70();
				}
			}
			break;
		}
		case 5:
			if (sender->vfn_0x18()->vfn_0xa8())
				return true;
			break;
		case 0x682876c9:
		{
			cRZString text;
			if (!budgetSim)
				budgetSim = DAT_00b43cec_00768750->GetBudgetSimulator();
			if (message.data1 == 0x8a4c34d4)
			{
				SetAmount_00768750(0x0a4c3409, message.GetData2());
				if (!showYearly)
					SetAmount_00768750(0xca4c34e2, DAT_00b43cec_00768750->GetBudgetSimulator()->GetMonthlyPaymentForLoan(message.GetData2()));
				else
					SetAmount_00768750(0xca4c34e2, DAT_00b43cec_00768750->GetBudgetSimulator()->GetMonthlyPaymentForLoan(message.GetData2()) * 12);
				loanAmount = message.GetData2();
			}
			if (message.data1 >= 0x200 && message.data1 <= 0x20c)
			{
				uint32_t index = message.data1 - 0x200;
				uint32_t tenths = message.GetData2();
				FormatPercent_00768750(tenths / 10, tenths - tenths / 10 * 10, text);
				cRZAutoRefCount<cIGZWinTextEdit_00768750> edit;
				if (window->AsIGZWin()->GetParentWin()->GetChildAsRecursive(index + 0x100, 0x231a1c57, edit.AsPPVoid()))
				{
					edit->SetText(text, false);
					edit->vfn_0x70();
				}
				budgetSim->SetTaxRate(index, message.GetData2() * 0.1f);
				FUN_00766d00_00768750();
			}
			break;
		}
		case 3:
			if (!FUN_0043f530_00768750(message))
				return true;
			if (message.data1 != 0x287259f6)
				break;
			switch (message.GetData2())
			{
			case 0x2a4c33a6:
				if (loanScroll > 0)
					loanScroll -= 2;
				UpdateLoanList_00768750();
				break;
			case 0x0a4c3354:
				FUN_00764cf0_00768750();
				break;
			case 0x4a8879cc:
			case 0x4a8879dc:
			{
				cRZAutoRefCount<cIGZWinBtn> button;
				window->AsIGZWin()->GetParentWin()->GetChildAsRecursive(0x4a8879cc, 0x8810, button.AsPPVoid());
				button->ToggleOn();
				window->AsIGZWin()->GetParentWin()->GetChildAsRecursive(0x4a8879cd, 0x8810, button.AsPPVoid());
				button->ToggleOff();
				window->AsIGZWin()->GetParentWin()->GetChildAsRecursive(0x4a8879dc, 0x8810, button.AsPPVoid());
				button->ToggleOn();
				window->AsIGZWin()->GetParentWin()->GetChildAsRecursive(0x4a8879dd, 0x8810, button.AsPPVoid());
				button->ToggleOff();
				showYearly = 0;
				CalculateTotals_00768750();
				break;
			}
			case 0x4a8879cd:
			case 0x4a8879dd:
			{
				cRZAutoRefCount<cIGZWinBtn> button;
				window->AsIGZWin()->GetParentWin()->GetChildAsRecursive(0x4a8879cc, 0x8810, button.AsPPVoid());
				button->ToggleOff();
				window->AsIGZWin()->GetParentWin()->GetChildAsRecursive(0x4a8879cd, 0x8810, button.AsPPVoid());
				button->ToggleOn();
				window->AsIGZWin()->GetParentWin()->GetChildAsRecursive(0x4a8879dc, 0x8810, button.AsPPVoid());
				button->ToggleOff();
				window->AsIGZWin()->GetParentWin()->GetChildAsRecursive(0x4a8879dd, 0x8810, button.AsPPVoid());
				button->ToggleOn();
				showYearly = 1;
				CalculateTotals_00768750();
				break;
			}
			case 0xaa3ac400:
			case 0xaa3ac500:
				FUN_00768130_00768750();
				break;
			case 0x4a5bb1b5:
			case 0x6a5bb0fb:
				vfn_0x1c_00768750();
				break;
			case 0xaa3ac401:
			case 0xaa3ac501:
				OpenDepartmentWindow_00768750(1);
				break;
			case 0xaa3ac402:
			case 0xaa3ac502:
				OpenDepartmentWindow_00768750(2);
				break;
			case 0xaa3ac403:
			case 0xaa3ac503:
				OpenDepartmentWindow_00768750(0x0a5a72d1);
				break;
			case 0xaa3ac404:
			case 0xaa3ac405:
			case 0xaa3ac504:
			case 0xaa3ac505:
				OpenDepartmentWindow_00768750(0xaa369059);
				break;
			case 0xaa3ac406:
			case 0xaa3ac506:
				OpenDepartmentWindow_00768750(0x4a357b40);
				break;
			case 0xaa3ac407:
			case 0xaa3ac507:
				OpenDepartmentWindow_00768750(0x6a357b7f);
				break;
			case 0xaa3ac408:
			case 0xaa3ac508:
				OpenDepartmentWindow_00768750(0x4a357eaf);
				break;
			case 0x4a8879db:
			case 0xaa3ac40f:
			case 0xaa3ac50f:
				flag_0x194 = false;
				vfn_0x18();
				break;
			case 0x4a8879cb:
			case 0xaa3ac40e:
			case 0xaa3ac50e:
				flag_0x194 = true;
				vfn_0x18();
				break;
			case 0xaa3ac409:
			case 0xaa3ac509:
				OpenDepartmentWindow_00768750(1);
				break;
			case 0xaa3ac40a:
			case 0xaa3ac50a:
				OpenDepartmentWindow_00768750(2);
				break;
			case 0xaa3ac40b:
			case 0xaa3ac50b:
				OpenDepartmentWindow_00768750(0x6a357b96);
				break;
			case 0xaa3ac40c:
			case 0xaa3ac50c:
				OpenDepartmentWindow_00768750(0xea597195);
				break;
			case 0xaa3ac40d:
			case 0xaa3ac50d:
				FUN_00765c30_00768750();
				break;
			case 0xaa4c339c:
				if (loanScroll < loanCount - 4)
					loanScroll += 2;
				UpdateLoanList_00768750();
				break;
			case 0xca4c352f:
				FUN_00764850_00768750();
				FUN_007680d0_00768750();
				break;
			case 0xaa4c353b:
				FUN_007680d0_00768750();
				break;
			case 0xaa4c33e6:
			{
				cSC4BudgetLoan_00768750 loan;
				uint32_t total = DAT_00b43cec_00768750->GetBudgetSimulator()->GetFullCostOfLoan(loanAmount);
				loan.amount = loanAmount;
				loan.payment = total / DAT_00b43cec_00768750->GetBudgetSimulator()->GetLoanTimeInMonths();
				loan.months = DAT_00b43cec_00768750->GetBudgetSimulator()->GetLoanTimeInMonths() % 12;
				loan.years = DAT_00b43cec_00768750->GetBudgetSimulator()->GetLoanTimeInMonths() / 12;
				loan.remaining = loanAmount;
				loans.push_back(loan);
				loanTotal += loanAmount;
				loanCount++;
				UpdateLoanList_00768750();
				FUN_00764be0_00768750();
				FUN_00764cf0_00768750();
				break;
			}
			}
			break;
		case 0xa2bf8ad6:
			if (flag_0x19c)
				FUN_007648d0_00768750(false);
			break;
		case 0xa2bf8ad5:
			FUN_007648d0_00768750(true);
			break;
		}
	}
	return false;
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
