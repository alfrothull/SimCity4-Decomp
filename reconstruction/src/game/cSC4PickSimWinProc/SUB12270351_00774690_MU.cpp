#include <string>
#include "cRZString.h"
#include "cRZAutoRefCount.h"
typedef unsigned int uint32_t;


class cIGZWin
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);   // 0x00
	virtual uint32_t AddRef();   // 0x04
	virtual uint32_t Release();   // 0x08
	virtual void vfn_0x0c_00774690();
	virtual void vfn_0x10_00774690();
	virtual void vfn_0x14_00774690();
	virtual void vfn_0x18_00774690();
	virtual void vfn_0x1c_00774690();
	virtual void vfn_0x20_00774690();
	virtual void vfn_0x24_00774690();
	virtual void vfn_0x28_00774690();
	virtual void vfn_0x2c_00774690();
	virtual void vfn_0x30_00774690();
	virtual void vfn_0x34_00774690();
	virtual void vfn_0x38_00774690();
	virtual void vfn_0x3c_00774690();
	virtual void vfn_0x40_00774690();
	virtual void vfn_0x44_00774690();
	virtual void vfn_0x48_00774690();
	virtual void vfn_0x4c_00774690();
	virtual void vfn_0x50_00774690();
	virtual void vfn_0x54_00774690();
	virtual void vfn_0x58_00774690();
	virtual void vfn_0x5c_00774690();
	virtual void vfn_0x60_00774690();
	virtual void vfn_0x64_00774690();
	virtual void vfn_0x68_00774690();
	virtual void vfn_0x6c_00774690();
	virtual void vfn_0x70_00774690();
	virtual void vfn_0x74_00774690();
	virtual void vfn_0x78_00774690();
	virtual void vfn_0x7c_00774690();
	virtual void vfn_0x80_00774690();
	virtual void vfn_0x84_00774690();
	virtual void vfn_0x88_00774690();
	virtual cIGZWin *GetChildWindowFromIDRecursive(uint32_t id);   // 0x8c
	virtual void vfn_0x90_00774690();
	virtual void vfn_0x94_00774690();
	virtual void vfn_0x98_00774690();
	virtual void vfn_0x9c_00774690();
	virtual void vfn_0xa0_00774690();
	virtual void vfn_0xa4_00774690();
	virtual void vfn_0xa8_00774690();
	virtual void vfn_0xac_00774690();
	virtual void vfn_0xb0_00774690();
	virtual void vfn_0xb4_00774690();
	virtual void vfn_0xb8_00774690();
	virtual void vfn_0xbc_00774690();
	virtual void vfn_0xc0_00774690();
	virtual void vfn_0xc4_00774690();
	virtual void vfn_0xc8_00774690();
	virtual void vfn_0xcc_00774690();
	virtual void vfn_0xd0_00774690();
	virtual void vfn_0xd4_00774690();
	virtual void vfn_0xd8_00774690();
	virtual void vfn_0xdc_00774690();
	virtual void vfn_0xe0_00774690();
	virtual void vfn_0xe4_00774690();
	virtual void vfn_0xe8_00774690();
	virtual void vfn_0xec_00774690();
	virtual void vfn_0xf0_00774690();
	virtual void vfn_0xf4_00774690();
	virtual void vfn_0xf8_00774690();
	virtual void vfn_0xfc_00774690();
	virtual void vfn_0x100_00774690();
	virtual void vfn_0x104_00774690();
	virtual void vfn_0x108_00774690();
	virtual void vfn_0x10c_00774690();
	virtual void SetFlag(uint32_t flag, bool on);   // 0x110
	virtual void vfn_0x114_00774690();
	virtual void vfn_0x118_00774690();
	virtual void vfn_0x11c_00774690();
	virtual void vfn_0x120_00774690();
	virtual void vfn_0x124_00774690();
	virtual void SetCaption(const cRZString &caption);   // 0x128
};
class cSC4PickSimOwner_00774690
{
public:
	virtual void vfn_0x00_00774690();
	virtual void vfn_0x04_00774690();
	virtual void vfn_0x08_00774690();
	virtual void vfn_0x0c_00774690();
	virtual void vfn_0x10_00774690();
	virtual void vfn_0x14_00774690();
	virtual void vfn_0x18_00774690();
	virtual void vfn_0x1c_00774690();
	virtual void vfn_0x20_00774690();
	virtual void vfn_0x24_00774690();
	virtual void vfn_0x28_00774690();
	virtual cIGZWin *GetMainWindow();   // 0x2c
};
class cSC4PickSimDialog_00774690
{
public:
	virtual void vfn_0x00_00774690();
	virtual void vfn_0x04_00774690();
	virtual void vfn_0x08_00774690();
	virtual cSC4PickSimOwner_00774690 *GetOwner();   // 0x0c
};
extern "C" char *__cdecl _itoa_00774690(int value, char *text, int radix);   // 0x009F0F7A

class cSC4PickSimWinProc_00774690
{
public:
	char pad_0x00[0x10];
	cSC4PickSimDialog_00774690 *dialog;   // 0x10
	char pad_0x14[0x2c];
	uint32_t simCount;       // 0x40
	uint32_t firstPage;      // 0x44
	uint32_t selectedPage;   // 0x48

	void SetScrollButtons();
};

#pragma code_seg(".text$00774690")
void cSC4PickSimWinProc_00774690::SetScrollButtons()
{
	cIGZWin *window = dialog->GetOwner()->GetMainWindow();
	cRZAutoRefCount<cIGZWin> button;
	button = window->GetChildWindowFromIDRecursive(0x12345100);
	button->SetFlag(1, false);
	button = window->GetChildWindowFromIDRecursive(0x12345101);
	button->SetFlag(1, false);
	button = window->GetChildWindowFromIDRecursive(0x12345102);
	button->SetFlag(1, false);
	button = window->GetChildWindowFromIDRecursive(0x12345103);
	button->SetFlag(1, false);
	button = window->GetChildWindowFromIDRecursive(0x12345104);
	button->SetFlag(1, false);
	button = window->GetChildWindowFromIDRecursive(0x12345105);
	button->SetFlag(1, false);
	button = window->GetChildWindowFromIDRecursive(0x12345000);
	button->SetFlag(1, true);
	button = window->GetChildWindowFromIDRecursive(0x12345001);
	button->SetFlag(1, true);
	button = window->GetChildWindowFromIDRecursive(0x12345002);
	button->SetFlag(1, true);
	button = window->GetChildWindowFromIDRecursive(0x12345003);
	button->SetFlag(1, true);
	button = window->GetChildWindowFromIDRecursive(0x12345004);
	button->SetFlag(1, true);
	button = window->GetChildWindowFromIDRecursive(0x12345005);
	button->SetFlag(1, true);

	for (uint32_t i = 0; i < 6; i++)
	{
		button = window->GetChildWindowFromIDRecursive(0x12345000 + i);
		if (button)
		{
			char number[3];
			_itoa_00774690(firstPage + i + 1, number, 10);
			button->SetCaption(cRZString(number));
		}
		if (selectedPage == firstPage + i)
		{
			button = window->GetChildWindowFromIDRecursive(0x12345100 + i);
			button->SetFlag(1, true);
			button = window->GetChildWindowFromIDRecursive(0x12345000 + i);
			button->SetFlag(1, false);
			button = window->GetChildWindowFromIDRecursive(0x12345100 + i);
			if (button)
			{
				char number[3];
				_itoa_00774690(firstPage + i + 1, number, 10);
				button->SetCaption(cRZString(number));
			}
		}
	}

	if (firstPage)
	{
		button = window->GetChildWindowFromIDRecursive(0x2a243dfa);
		button->SetFlag(1, true);
	}
	else
	{
		button = window->GetChildWindowFromIDRecursive(0x2a243dfa);
		button->SetFlag(1, false);
	}
	if ((firstPage + 5) * 21 < simCount)
	{
		button = window->GetChildWindowFromIDRecursive(0xca243e04);
		button->SetFlag(1, true);
	}
	else
	{
		button = window->GetChildWindowFromIDRecursive(0xca243e04);
		button->SetFlag(1, false);
	}
	if (simCount <= 105)
	{
		button = window->GetChildWindowFromIDRecursive(0x12345005);
		button->SetFlag(1, false);
		button = window->GetChildWindowFromIDRecursive(0x12345105);
		button->SetFlag(1, false);
	}
	if (simCount <= 84)
	{
		button = window->GetChildWindowFromIDRecursive(0x12345004);
		button->SetFlag(1, false);
		button = window->GetChildWindowFromIDRecursive(0x12345104);
		button->SetFlag(1, false);
	}
	if (simCount <= 63)
	{
		button = window->GetChildWindowFromIDRecursive(0x12345003);
		button->SetFlag(1, false);
		button = window->GetChildWindowFromIDRecursive(0x12345103);
		button->SetFlag(1, false);
	}
	if (simCount <= 42)
	{
		button = window->GetChildWindowFromIDRecursive(0x12345002);
		button->SetFlag(1, false);
		button = window->GetChildWindowFromIDRecursive(0x12345102);
		button->SetFlag(1, false);
	}
	if (simCount <= 21)
	{
		button = window->GetChildWindowFromIDRecursive(0x12345001);
		button->SetFlag(1, false);
		button = window->GetChildWindowFromIDRecursive(0x12345101);
		button->SetFlag(1, false);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
