// codegen-only: plain form tested (rel 0.598, extra vtable stores). The root interface has no vtable stores in this object.
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cISC4AdvisorSystem.h"
#include "cISC4City.h"

class cIGZWin
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);   // 0x00
	virtual uint32_t AddRef();   // 0x04
	virtual uint32_t Release();   // 0x08
	virtual cIGZWin *AsIGZWin();   // 0x0c
	virtual void vfn_0x10_0041F2D0();
	virtual void vfn_0x14_0041F2D0();
	virtual void vfn_0x18_0041F2D0();
	virtual void vfn_0x1c_0041F2D0();
	virtual void vfn_0x20_0041F2D0();
	virtual void vfn_0x24_0041F2D0();
	virtual void vfn_0x28_0041F2D0();
	virtual cIGZWin *GetParentWin();   // 0x2c
	virtual void vfn_0x30_0041F2D0();
	virtual void vfn_0x34_0041F2D0();
	virtual void vfn_0x38_0041F2D0();
	virtual void vfn_0x3c_0041F2D0();
	virtual void vfn_0x40_0041F2D0();
	virtual void vfn_0x44_0041F2D0();
	virtual void vfn_0x48_0041F2D0();
	virtual void vfn_0x4c_0041F2D0();
	virtual void vfn_0x50_0041F2D0();
	virtual void vfn_0x54_0041F2D0();
	virtual void vfn_0x58_0041F2D0();
	virtual void vfn_0x5c_0041F2D0();
	virtual void vfn_0x60_0041F2D0();
	virtual void vfn_0x64_0041F2D0();
	virtual void vfn_0x68_0041F2D0();
	virtual void vfn_0x6c_0041F2D0();
	virtual void vfn_0x70_0041F2D0();
	virtual void vfn_0x74_0041F2D0();
	virtual void vfn_0x78_0041F2D0();
	virtual void vfn_0x7c_0041F2D0();
	virtual void vfn_0x80_0041F2D0();
	virtual void vfn_0x84_0041F2D0();
	virtual void vfn_0x88_0041F2D0();
	virtual cIGZWin *GetChildWindowFromIDRecursive(uint32_t id);   // 0x8c
	virtual void vfn_0x90_0041F2D0();
	virtual bool GetChildAsRecursive(uint32_t id, uint32_t iid, void **ppv);   // 0x94
	virtual void vfn_0x98_0041F2D0();
	virtual void vfn_0x9c_0041F2D0();
	virtual void vfn_0xa0_0041F2D0();
	virtual void vfn_0xa4_0041F2D0();
	virtual void vfn_0xa8_0041F2D0();
	virtual void vfn_0xac_0041F2D0();
	virtual void vfn_0xb0_0041F2D0();
	virtual void vfn_0xb4_0041F2D0();
	virtual void vfn_0xb8_0041F2D0();
	virtual void vfn_0xbc_0041F2D0();
	virtual void vfn_0xc0_0041F2D0();
	virtual void vfn_0xc4_0041F2D0();
	virtual void vfn_0xc8_0041F2D0();
	virtual void vfn_0xcc_0041F2D0();
	virtual void vfn_0xd0_0041F2D0();
	virtual void vfn_0xd4_0041F2D0();
	virtual void vfn_0xd8_0041F2D0();
	virtual void vfn_0xdc_0041F2D0();
	virtual void vfn_0xe0_0041F2D0();
	virtual void vfn_0xe4_0041F2D0();
	virtual void vfn_0xe8_0041F2D0();
	virtual void vfn_0xec_0041F2D0();
	virtual void vfn_0xf0_0041F2D0();
	virtual void vfn_0xf4_0041F2D0();
	virtual void vfn_0xf8_0041F2D0();
	virtual void vfn_0xfc_0041F2D0();
	virtual void vfn_0x100_0041F2D0();
	virtual void vfn_0x104_0041F2D0();
	virtual void vfn_0x108_0041F2D0();
	virtual void vfn_0x10c_0041F2D0();
	virtual void SetFlag(uint32_t flag, bool on);   // 0x110
	virtual void vfn_0x114_0041F2D0();
	virtual void vfn_0x118_0041F2D0();
	virtual void vfn_0x11c_0041F2D0();
	virtual void vfn_0x120_0041F2D0();
	virtual void vfn_0x124_0041F2D0();
	virtual void SetCaption(const cRZString &text);   // 0x128
};
class cISC4Advisor
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);   // 0x00
	virtual uint32_t AddRef();   // 0x04
	virtual uint32_t Release();   // 0x08
	virtual void vfn_0x0c_0041F2D0();
	virtual void vfn_0x10_0041F2D0();
	virtual void vfn_0x14_0041F2D0();
	virtual const cIGZString *GetName();   // 0x18
	virtual void vfn_0x1c_0041F2D0();
	virtual const cIGZString *GetPersonalName();   // 0x20
};
extern cISC4City *DAT_00b43cec_0041F2D0;
extern const int DAT_00a83508_0041F2D0[7];   // the advisor ids in button order

class cSC4AdvisorUIAdvisorWinProc_0041F2D0
{
public:
	void SetIndividualAdvisorWindow(int id);
	void ClearMessages_0041F2D0();                             // 0x0041D530
	void SetAdvisorButton_0041F2D0(int id, uint32_t window);   // 0x0041DCE0
	void CollectMessages_0041F2D0(cISC4Advisor *source);       // 0x0041E000
	void updateBodyTextCtrl_0041F2D0();                        // 0x0041E4B0

	char pad_0x00[0xc];
	cRZAutoRefCount<cISC4Advisor> advisor;            // 0x0c
	int advisorID;                                    // 0x10
	uint32_t advisorIndex;                            // 0x14
	cIGZWin *mainWindow;                              // 0x18
	char pad_0x1c[0x55 - 0x1c];
	bool largeWindow;                                 // 0x55
	int windowMode;                                   // 0x58
	cRZAutoRefCount<cIGZWin> textCtrl;                // 0x5c
};
#pragma code_seg(".text$0041F2D0")
// shows the window of one advisor with its title, name and messages
void cSC4AdvisorUIAdvisorWinProc_0041F2D0::SetIndividualAdvisorWindow(int id)
{
	uint32_t index = 0;
	while (index < 7 && DAT_00a83508_0041F2D0[index] != id)
		index++;
	if (index < 7)
	{
		cISC4AdvisorSystem *system = DAT_00b43cec_0041F2D0->GetAdvisorSystem();
		cIGZWin *main = mainWindow->AsIGZWin()->GetParentWin();
		cIGZWin *window = main->GetChildWindowFromIDRecursive(0x6a15c767);
		ClearMessages_0041F2D0();
		advisor = system->GetAdvisor(id);
		advisorID = id;
		advisorIndex = index;
		if (window)
			window->SetFlag(1, false);
		if (largeWindow)
		{
			window = main->GetChildWindowFromIDRecursive(0x2a1d96b1);
			windowMode = 2;
			if (!textCtrl)
				window->GetChildAsRecursive(0x100101, 0xca1492a2, textCtrl.AsPPVoid());
			SetAdvisorButton_0041F2D0(advisorID, 0xaa1d97df);
		}
		else
		{
			window = main->GetChildWindowFromIDRecursive(0xaa15ef06);
			windowMode = 1;
			if (!textCtrl)
				window->GetChildAsRecursive(0x100100, 0xca1492a2, textCtrl.AsPPVoid());
			SetAdvisorButton_0041F2D0(id, 0xea15efc7);
		}
		if (window)
			window->SetFlag(1, true);
		cRZString caption(cRZString(*advisor->GetName()) + " - " + cRZString(*advisor->GetPersonalName()));
		main->GetChildWindowFromIDRecursive(0x2a15f5e8)->SetCaption(caption);
		main->GetChildWindowFromIDRecursive(0xea1d980d)->SetCaption(caption);
		window->SetCaption(caption);
		CollectMessages_0041F2D0(advisor);
		updateBodyTextCtrl_0041F2D0();
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
