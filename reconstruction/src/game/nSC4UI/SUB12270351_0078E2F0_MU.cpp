// nSC4UI::GenericNotificationDialog_0078E2F0, version that returns the pressed button (0x0078E2F0)
#include "gzcom.h"
#include "cIGZString.h"
#include "cGZPersistResourceKey.h"
#include "cRZAutoRefCount.h"
#include "cIGZFramework.h"
#include "cIGZWin.h"
#include "cIGZWinMgr.h"

// As cRZAutoRefCount.h, with the old pointer read inside the test: the inlined winProc = 0 at 0078E4C2 tests the pointer,
// copies it and tests the copy again. The matched body at 0x005447B0 fits both forms.
class cGZWinMessage_0078E2F0;
// Interface names and slot names follow submissions/match/00775CC0.cpp; Show, SetCaption and GetWindowProc-like names are guesses.
class cIGZWinProc_0078E2F0 : public cIGZUnknown
{
public:
	virtual bool DoWinProcMessage_0078E2F0(cIGZWin *window, const cGZWinMessage_0078E2F0 &message);   // 0x0c
	virtual bool DoWinMsg_0078E2F0(cIGZWin *window, uint32_t message, uint32_t data1, uint32_t data2, uint32_t data3);   // 0x10
};
class cIGZWinGen_0078E2F0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0078E2F0();
	virtual void vfn_0x10_0078E2F0();
	virtual void vfn_0x14_0078E2F0();
	virtual void vfn_0x18_0078E2F0();
	virtual void SetWinProc(cIGZWinProc_0078E2F0 *winProc);   // 0x1c
};
class cIGZWinMgrOwner_0078E2F0 : public cIGZUnknown
{
public:
	virtual cIGZWin *GetMainWindow();   // 0x0c
};
class cModalWindowHost_0078E2F0
{
public:
	virtual void vfn_0x00_0078E2F0();
	virtual void vfn_0x04_0078E2F0();
	virtual void vfn_0x08_0078E2F0();
	virtual void vfn_0x0c_0078E2F0();
	virtual void vfn_0x10_0078E2F0();
	virtual void vfn_0x14_0078E2F0();
	virtual void Pop(cIGZWin *window);   // 0x18
	virtual void vfn_0x1c_0078E2F0();
	virtual void vfn_0x20_0078E2F0();
	virtual void vfn_0x24_0078E2F0();
	virtual void Push(cIGZWin *window, int flag);   // 0x28
};
extern cModalWindowHost_0078E2F0 *DAT_00b43ce0_0078E2F0;
cIGZWinMgr *RZGetWindowManager_0078E2F0();   // 0x00913C46
cIGZFramework *RZGetFramework();    // 0x008793EC
bool SC4IsAppReady_0078E2F0();               // 0x005F9090, the name is a guess
bool SC4CreateDialog_0078E2F0(const cGZPersistResourceKey &key, cIGZWin *parent, uint32_t id, uint32_t iid, void **ppv);   // 0x005F9480

class cIGZWinMgrPtr_0078E2F0
{
public:
	cIGZWinMgrPtr_0078E2F0() : p(0)
	{
		if (cIGZFramework *framework = RZGetFramework())
			framework->GetSystemService(0xa417445e, 0x5a4, (void **)&p);
	}
	~cIGZWinMgrPtr_0078E2F0();   // 0x004177F0
	cIGZWinMgrOwner_0078E2F0 *operator->() const { return p; }

private:
	cIGZWinMgrOwner_0078E2F0 *p;
};

class cSC4AutoGamePause_0078E2F0
{
public:
	cSC4AutoGamePause_0078E2F0(bool pause_0078E2F0, bool hideUI, bool lockInput, bool restore);   // 0x005F9320
	~cSC4AutoGamePause_0078E2F0();                                                       // 0x005F9360

	bool state[4];
};

// Ends the modal state when a button of the dialog is pressed (0x0078DCE0); vtable 0x00AB55C0.
class cNotificationWinProc_0078E2F0 : public cIGZWinProc_0078E2F0
{
public:
	cNotificationWinProc_0078E2F0() : refCount(0) {}
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoWinProcMessage_0078E2F0(cIGZWin *window, const cGZWinMessage_0078E2F0 &message);
	virtual bool DoWinMsg_0078E2F0(cIGZWin *window, uint32_t message, uint32_t data1, uint32_t data2, uint32_t data3);
	virtual ~cNotificationWinProc_0078E2F0() {}

private:
	uint32_t refCount;
};

#pragma code_seg(".text$0078E2F0")
int GenericNotificationDialog_0078E2F0(uint32_t dialogKey, uint32_t dialogId)
{
	if (SC4IsAppReady_0078E2F0())
	{
		cIGZWinMgr *windowManager = RZGetWindowManager_0078E2F0();
		cIGZWin *parent = cIGZWinMgrPtr_0078E2F0()->GetMainWindow();
		cIGZWin *previousModal = windowManager->GZGetFocus();
		cGZPersistResourceKey key(0, 0x96a006b0, dialogKey);
		cRZAutoRefCount<cIGZWin> dialog;
		cRZAutoRefCount<cIGZWinGen_0078E2F0> dialogControl;
		cRZAutoRefCount<cIGZWinProc_0078E2F0> winProc;
		SC4CreateDialog_0078E2F0(key, parent, dialogId, 0x22ba0121, dialog.AsPPVoid());
		if (dialog)
		{
			cSC4AutoGamePause_0078E2F0 pause_0078E2F0(false, false, true, true);
			dialog->PullToFront();
			dialog->GZWinMoveTo((parent->GetW() - dialog->GetW()) / 2, (parent->GetH() - dialog->GetH()) / 3);
			if (dialog->QueryInterface(0x5386d516, dialogControl.AsPPVoid()))
			{
				winProc = new cNotificationWinProc_0078E2F0;
				dialogControl->SetWinProc(winProc);
			}
			DAT_00b43ce0_0078E2F0->Push(dialog, 1);
			int result = windowManager->DoModalWin(dialog);
			DAT_00b43ce0_0078E2F0->Pop(dialog);
			dialogControl->SetWinProc(0);
			winProc = 0;
			windowManager->DestroyWindow(dialog);
			if (windowManager->IsWindowValid(previousModal))
				windowManager->GZSetFocus(previousModal);
			return result;
		}
	}
	return 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
