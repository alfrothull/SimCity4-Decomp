#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cGZPersistResourceKey.h"
#include "cIGZWin.h"
#include "cISC4City.h"
#include "cISC4CitySituationManager.h"
#define SLOT_(n) virtual void vfn_##n() = 0;
#define SLOT_007ECF60(n) SLOT_(n)
#define SLOT4_007ECF60(n) SLOT_007ECF60(n##0) SLOT_007ECF60(n##4) SLOT_007ECF60(n##8) SLOT_007ECF60(n##c)
extern cISC4City *g_b43cec_007ECF60;
class cSC4WinBase0x0_007ECF60
{
public:
	SLOT_007ECF60(0x00) SLOT_007ECF60(0x04) SLOT_007ECF60(0x08)
	virtual cIGZWin *AsIGZWin() = 0;                                             // +0x0c
	SLOT4_007ECF60(0x1) SLOT4_007ECF60(0x2) SLOT4_007ECF60(0x3) SLOT4_007ECF60(0x4) SLOT4_007ECF60(0x5) SLOT4_007ECF60(0x6) SLOT4_007ECF60(0x7) SLOT_007ECF60(0x80) SLOT_007ECF60(0x84) SLOT_007ECF60(0x88)
	virtual void vfn_0x8c_007ECF60() = 0;
	SLOT4_007ECF60(0x9) SLOT4_007ECF60(0xa) SLOT4_007ECF60(0xb) SLOT4_007ECF60(0xc) SLOT4_007ECF60(0xd) SLOT_007ECF60(0xe0) SLOT_007ECF60(0xe4)
	virtual void vfn_0xe8_007ECF60() = 0;
	int field_0x04;
};
class cIGZWinMessageFilter { public: SLOT_007ECF60(0x00) };
class cSC4WinBase0xc_007ECF60 { public: SLOT_007ECF60(0x00) };
class cSC4View3DWin_007ECF60 : public cSC4WinBase0x0_007ECF60, public cIGZWinMessageFilter, public cSC4WinBase0xc_007ECF60
{
public:
	void ShowMissionStatusPanel(uint32_t panelID);
	void UpdateCursor(int, int);                                                 // 0x007EBB20, the name is a guess

	char pad_0x10[0x40c - 0x10];
	cRZAutoRefCount<cIGZWin> missionStatusPanel;                                 // +0x40c
};
bool CreateWindowFromResource_007ECF60(const cGZPersistResourceKey &key, cSC4WinBase0xc_007ECF60 *parent, uint32_t clsid, uint32_t iid, void **window);   // 0x005F9480
bool SetWindowVisible_007ECF60(cIGZWin *window, uint32_t id, bool visible, bool);         // 0x009AFCFE
bool SetWindowNotificationTargetRecursive_007ECF60(cIGZWin *window, cIGZWin *target);     // 0x009AFE1C
#pragma code_seg(".text$007ECF60")
void cSC4View3DWin_007ECF60::ShowMissionStatusPanel(uint32_t panelID)
{
	if (!missionStatusPanel && panelID)
	{
		cGZPersistResourceKey key(0, 0x96a006b0, panelID);
		CreateWindowFromResource_007ECF60(key, this, 0x10000006, 0x22ba0121, missionStatusPanel.AsPPVoid());
		if (missionStatusPanel)
		{
			SetWindowVisible_007ECF60(missionStatusPanel, 0xcc1a6983, false, false);
			missionStatusPanel->GZWinMoveTo(AsIGZWin()->GetW() - missionStatusPanel->GetW() - 8, 8);
			SetWindowNotificationTargetRecursive_007ECF60(missionStatusPanel, missionStatusPanel);
			missionStatusPanel->AddMessageFilter(static_cast<cIGZWinMessageFilter *>(this));
			cRZAutoRefCount<cIGZWin> background_007ECF60(missionStatusPanel->GetChildWindowFromID(0x10000005));
			cRZAutoRefCount<cIGZWin> text(background_007ECF60->GetChildWindowFromID(0xc3cb614));
			background_007ECF60->SetH(text->GetT() + 8);
			text->HideWindow();
			vfn_0x8c_007ECF60();
			vfn_0xe8_007ECF60();
			cISC4CitySituationManager *simulator = g_b43cec_007ECF60->GetCitySituationManager();
			if (simulator && !simulator->GetActiveSituation())
				UpdateCursor(0, 1);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
