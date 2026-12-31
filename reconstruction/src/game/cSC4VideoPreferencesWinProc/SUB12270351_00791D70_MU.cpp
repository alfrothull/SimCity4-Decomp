// cSC4VideoPreferencesWinProc_00791D70::DoWinProcMessage_00791D70: the buttons of the video preferences dialog. A radio group
// button switches itself on and the others of its group off; the rest closes, resets or applies.
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cIGZWin.h"
#include "cIGZWinBtn.h"

class cISC4Dialog_00791D70 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();   // 0x0c
};
class cISC4App_00791D70 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00791D70();
	virtual void vfn_0x10_00791D70();
	virtual void vfn_0x14_00791D70();
	virtual void vfn_0x18_00791D70();
	virtual void vfn_0x1c_00791D70();
	virtual void vfn_0x20_00791D70();
	virtual void vfn_0x24_00791D70();
	virtual void vfn_0x28_00791D70();
	virtual void vfn_0x2c_00791D70();
	virtual void vfn_0x30_00791D70();
	virtual void vfn_0x34_00791D70();
	virtual void vfn_0x38_00791D70();
	virtual void vfn_0x3c_00791D70();
	virtual void vfn_0x40_00791D70();
	virtual void vfn_0x44();   // 0x44
	virtual void vfn_0x48_00791D70();
	virtual void ApplyVideoPreferences(uint32_t preset);   // 0x4c
	virtual void vfn_0x50(uint32_t preset);   // 0x50
};
class cIGZMessage2Standard_00791D70 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00791D70();
	virtual void vfn_0x10_00791D70();
	virtual void SetType(uint32_t type);   // 0x14
};
class cIGZMessageServer2_00791D70 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00791D70();
	virtual bool MessagePost(cIGZMessage2Standard_00791D70 *message, uint32_t flags);   // 0x10
};
class cRZMessage2Standard_00791D70 : public cIGZMessage2Standard_00791D70
{
public:
	cRZMessage2Standard_00791D70();                       // 0x009134D6
	static void *operator new(size_t size);      // 0x009133DA
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	uint8_t pad_0x04[0x2c - 0x04];
};
extern cISC4App_00791D70 *gSC4App_00791D70;                     // 0x00B43C94
extern cIGZMessageServer2_00791D70 *gMessageServer_00791D70;    // 0x00B43CCC

class cSC4VideoPreferencesWinProc_00791D70
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoWinProcMessage_00791D70(cIGZWin *window, void *message);
	virtual void vfn_0x10_00791D70();
	virtual void vfn_0x14_00791D70();
	virtual void vfn_0x18_00791D70();
	virtual void SetPreferenceOptions_00791D70();   // 0x1c

	bool DoCommand(uint32_t id, uint32_t data);
	void UpdateControls_00791D70();     // 0x0078FF40
	void Apply();              // 0x0078FFC0

	cISC4Dialog_00791D70 *mDialog;      // +0x04
	uint32_t mPreset;          // +0x08
	uint8_t pad_0x0c[0x1a - 0x0c];
	bool mInGame;              // +0x1a
};

#pragma code_seg(".text$00791D70")
bool cSC4VideoPreferencesWinProc_00791D70::DoCommand(uint32_t id, uint32_t data)
{
	switch (id)
	{
	case 0x6a57da48:
		UpdateControls_00791D70();
		break;
	case 0x6a57da49:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da49, 0x8810, button.AsPPVoid()))
				button->ToggleOn();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da4a, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da4b, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			break;
		}
	case 0x6a57da4a:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da49, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da4a, 0x8810, button.AsPPVoid()))
				button->ToggleOn();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da4b, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			break;
		}
	case 0x6a57da4b:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da49, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da4a, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da4b, 0x8810, button.AsPPVoid()))
				button->ToggleOn();
			break;
		}
	case 0x6a57da4c:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da4c, 0x8810, button.AsPPVoid()))
				button->ToggleOn();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da4d, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da4e, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			break;
		}
	case 0x6a57da4d:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da4c, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da4d, 0x8810, button.AsPPVoid()))
				button->ToggleOn();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da4e, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			break;
		}
	case 0x6a57da4e:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da4c, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da4d, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da4e, 0x8810, button.AsPPVoid()))
				button->ToggleOn();
			break;
		}
	case 0x6a57da4f:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da4f, 0x8810, button.AsPPVoid()))
				button->ToggleOn();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da50, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da51, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			break;
		}
	case 0x6a57da50:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da4f, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da50, 0x8810, button.AsPPVoid()))
				button->ToggleOn();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da51, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			break;
		}
	case 0x6a57da51:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da4f, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da50, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da51, 0x8810, button.AsPPVoid()))
				button->ToggleOn();
			break;
		}
	case 0x6a57da57:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da57, 0x8810, button.AsPPVoid()))
				button->ToggleOn();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da58, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			break;
		}
	case 0x6a57da58:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da57, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da58, 0x8810, button.AsPPVoid()))
				button->ToggleOn();
			break;
		}
	case 0x6a57da5a:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da5a, 0x8810, button.AsPPVoid()))
				button->ToggleOn();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da5b, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da5c, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da5d, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			break;
		}
	case 0x6a57da5b:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da5a, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da5b, 0x8810, button.AsPPVoid()))
				button->ToggleOn();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da5c, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da5d, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			break;
		}
	case 0x6a57da5c:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da5a, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da5b, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da5c, 0x8810, button.AsPPVoid()))
				button->ToggleOn();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da5d, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			break;
		}
	case 0x6a57da5d:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da5a, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da5b, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da5c, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x6a57da5d, 0x8810, button.AsPPVoid()))
				button->ToggleOn();
			break;
		}
	case 0xea57da59:
		SetPreferenceOptions_00791D70();
		if (mInGame)
		{
			mDialog->AsIGZWin()->GetParentWin()->GetChildWindowFromIDRecursive(0x2a57cb83)->SetFlag(1, true);
			mDialog->AsIGZWin()->GetParentWin()->GetChildWindowFromIDRecursive(0x2a57cb84)->SetFlag(1, false);
		}
		else
		{
			cRZAutoRefCount<cISC4App_00791D70> app(gSC4App_00791D70);
			app->vfn_0x44();
			app->ApplyVideoPreferences(mPreset + 0xf0c);
			app = 0;
			cIGZMessageServer2_00791D70 *server = gMessageServer_00791D70;
			cRZAutoRefCount<cIGZMessage2Standard_00791D70> message(new cRZMessage2Standard_00791D70());
			message->SetType(0x231bbf91);
			server->MessagePost(message, 0);
			UpdateControls_00791D70();
		}
		break;
	case 0xea57da6f:
		SetPreferenceOptions_00791D70();
		{
			cRZAutoRefCount<cISC4App_00791D70> app(gSC4App_00791D70);
			app->vfn_0x44();
			app->ApplyVideoPreferences(mPreset + 0xf0c);
			app = 0;
			cIGZMessageServer2_00791D70 *server = gMessageServer_00791D70;
			cRZAutoRefCount<cIGZMessage2Standard_00791D70> message(new cRZMessage2Standard_00791D70());
			message->SetType(0x231bbf91);
			server->MessagePost(message, 0);
			UpdateControls_00791D70();
		}
		break;
	case 0xea5e99d9:
		{
			cRZAutoRefCount<cISC4App_00791D70> app(gSC4App_00791D70);
			if (app && mPreset)
			{
				app->vfn_0x50(mPreset + 0xf0c);
				Apply();
			}
			break;
		}
	case 0x2ab6c373:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x2ab6c373, 0x8810, button.AsPPVoid()))
				button->ToggleOn();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x2ab6c374, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x2ab6c375, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			break;
		}
	case 0x2ab6c374:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x2ab6c373, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x2ab6c374, 0x8810, button.AsPPVoid()))
				button->ToggleOn();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x2ab6c375, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			break;
		}
	case 0x2ab6c375:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x2ab6c373, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x2ab6c374, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x2ab6c375, 0x8810, button.AsPPVoid()))
				button->ToggleOn();
			break;
		}
	case 0x2ab6c376:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x2ab6c376, 0x8810, button.AsPPVoid()))
				button->ToggleOn();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x2ab6c377, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			break;
		}
	case 0x2ab6c377:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x2ab6c376, 0x8810, button.AsPPVoid()))
				button->ToggleOff();
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x2ab6c377, 0x8810, button.AsPPVoid()))
				button->ToggleOn();
			break;
		}
	case 0x0b85cf92:
	case 0x2b85cf9f:
	case 0x2b85cfaa:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x0b85cf92, 0x8810, button.AsPPVoid()))
			{
				if (id == 0x0b85cf92)
					button->ToggleOn();
				else
					button->ToggleOff();
			}
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x2b85cf9f, 0x8810, button.AsPPVoid()))
			{
				if (id == 0x2b85cf9f)
					button->ToggleOn();
				else
					button->ToggleOff();
			}
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x2b85cfaa, 0x8810, button.AsPPVoid()))
			{
				if (id == 0x2b85cfaa)
					button->ToggleOn();
				else
					button->ToggleOff();
			}
			break;
		}
	case 0xab81ded5:
	case 0xab81ded6:
	case 0xab81ded7:
		{
			cRZAutoRefCount<cIGZWinBtn> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0xab81ded5, 0x8810, button.AsPPVoid()))
			{
				if (id == 0xab81ded5)
					button->ToggleOn();
				else
					button->ToggleOff();
			}
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0xab81ded6, 0x8810, button.AsPPVoid()))
			{
				if (id == 0xab81ded6)
					button->ToggleOn();
				else
					button->ToggleOff();
			}
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0xab81ded7, 0x8810, button.AsPPVoid()))
			{
				if (id == 0xab81ded7)
					button->ToggleOn();
				else
					button->ToggleOff();
			}
			break;
		}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
