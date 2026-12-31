// cSC4View3DWin_007F58E0::DoMessage, slot 3 of the window filter base at +8. The game's command handler
// 0x007EC2D0 contains the same button code, menu switch and main menu test.
#include <stddef.h>
#include "cRZAutoRefCount.h"
#include "cIGZWin.h"
#include "cIGZWinMessageFilter.h"
#include "cIGZMessageTarget2.h"
#include "cIGZWinBtn.h"
#include "cISC4City.h"
#include "cISC4View3DWin.h"

bool FilterTutorialMessage_007F58E0(const cGZMessage &message);   // 0x0043F530, name inferred

bool SetButtonState_007F58E0(cIGZWin *window, uint32_t id, bool pressed);   // 0x009AFE69, name inferred

extern cISC4City *DAT_00b43cec_007F58E0;

class cMainMenuWinProc_007F58E0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_007F58E0(); virtual void vfn_0x10_007F58E0();
	virtual void vfn_0x14();
};

class cSC4View3DWin_007F58E0 : public cISC4View3DWin, public cIGZMessageTarget2, public cIGZWinMessageFilter   // TODO(layout): the base at +0x0c is missing
{
public:
	virtual bool DoMessage(cIGZWin *window, cGZMessage &message);

	void HandleButtonActivated_007F58E0(cIGZWin *window, cGZMessage &message);   // 0x007F4690
	void HidePanel_007F58E0(int menu);            // 0x007E8CA0, name inferred
	void ShowPanel_007F58E0(int menu);             // 0x007E8B90, name inferred
	void DoPanelCommandGUI_007F58E0(uint32_t command);    // 0x007EC2D0, name inferred
	bool DoEstablishCityDialog();        // 0x007EB320

	// `shown`: the button of `menu` is down now. The main menu test at the end runs
	// in each of the three cases; the binary holds one copy (0x007F5C6F). 0x007EC2D0 has one test behind its shared code.
	// codegen-only: forceinline. The binary has this code expanded in all three cases; as a
	// plain member it stays a call (rel 0.505).
	__forceinline void SwitchMenu(bool shown, int menu)
	{
		if (shown)
		{
			if (openMenu != -1)
			{
				uint32_t button = (uint32_t)-1;
				HidePanel_007F58E0(openMenu);
				switch (openMenu)
				{
				case 0:
				case 4: button = 0x2988bc85; break;
				case 1: button = 0xc988bc79; break;
				case 2: button = 0x4988bc6a; break;
				case 3: button = 0x8988bc94; break;
				}
				SetButtonState_007F58E0(mainWindow, button, false);
			}
			openMenu = menu;
			ShowPanel_007F58E0(menu);
		}
		else if (openMenu == menu)
		{
			openMenu = -1;
			HidePanel_007F58E0(menu);
		}
		if (field_0x2d5 || field_0x2d4 || field_0x2d6)
			mainMenuWinProc->vfn_0x14();
	}

	char pad_0x00c[0x18c - 0xc];
	cIGZWin *mainWindow;                 // +0x18c
	char pad_0x190[0x1f4 - 0x190];
	int openMenu;                        // +0x1f4, -1: none
	char pad_0x1f8[0x2d4 - 0x1f8];
	bool field_0x2d4;
	bool field_0x2d5;
	bool field_0x2d6;
	char pad_0x2d7[5];
	cMainMenuWinProc_007F58E0 *mainMenuWinProc;   // +0x2dc
};
typedef char AssertMainWindow[offsetof(cSC4View3DWin_007F58E0, mainWindow) == 0x18c ? 1 : -1];
typedef char AssertMainMenu[offsetof(cSC4View3DWin_007F58E0, mainMenuWinProc) == 0x2dc ? 1 : -1];

#pragma code_seg(".text$007F58E0")
bool cSC4View3DWin_007F58E0::DoMessage(cIGZWin *window, cGZMessage &message)
{
	if (!FilterTutorialMessage_007F58E0(message))
		return true;
	if (!window->GetFlag(0x1000))
	{
		if (message.type == 0x12)
			return true;
		if (message.type == 3)
		{
			if (message.data1 == 0x287259f6)
			{
				HandleButtonActivated_007F58E0(window, message);
				return true;
			}
			if (message.data1 == 0x287259f7)
			{
				// `view`: the binary converts `this` to the start of the class at the top of each
				// case; members called through `this` convert it only at the first virtual call.
				switch (message.data2)
				{
				case 0x4988bc6a:
				{
					cSC4View3DWin_007F58E0 *view = this;
					bool shown = false;
					{
						cRZAutoRefCount<cIGZWinBtn> button;
						if (view->mainWindow->GetChildAsRecursive(0x4988bc6a, 0x8810, reinterpret_cast<void **>(&button.p)))
							shown = button->GetBtnFlag(1);
					}
					view->CloseSecondaryMenu();
					view->SwitchMenu(shown, 2);
					break;
				}
				case 0x2988bc85:
					DoPanelCommandGUI_007F58E0(0x6a935c34);
					break;
				case 0x8988bc94:
				{
					cSC4View3DWin_007F58E0 *view = this;
					bool shown = false;
					{
						cRZAutoRefCount<cIGZWinBtn> button;
						if (view->mainWindow->GetChildAsRecursive(0x8988bc94, 0x8810, button.AsPPVoid()))
							shown = button->GetBtnFlag(1);
					}
					view->CloseSecondaryMenu();
					view->SwitchMenu(shown, 3);
					break;
				}
				case 0xc988bc79:
				{
					cSC4View3DWin_007F58E0 *view = this;
					bool shown = false;
					{
						cRZAutoRefCount<cIGZWinBtn> button;
						if (view->mainWindow->GetChildAsRecursive(0xc988bc79, 0x8810, reinterpret_cast<void **>(&button.p)))
						{
							shown = button->GetBtnFlag(1);
							if (shown && !DAT_00b43cec_007F58E0->GetEstablished() && !view->DoEstablishCityDialog())
							{
								button->SetBtnFlag(1, false);
								break;
							}
						}
					}
					view->CloseSecondaryMenu();
					view->SwitchMenu(shown, 1);
					break;
				}
				}
				return true;
			}
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
