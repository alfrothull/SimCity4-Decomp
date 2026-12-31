// codegen-only: the root interface has no vtable stores in this object (see gzcom.h). Plain: rel 0.212.
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cGZMessage.h"
#include "cGZPersistResourceKey.h"
#include "cIGZWin.h"
#include "cIGZWinGen.h"
#include "cISC4App.h"

#define SLOT_007EB320(n) virtual void vfn_##n();
#define SLOT4_007EB320(n) SLOT_007EB320(n##0) SLOT_007EB320(n##4) SLOT_007EB320(n##8) SLOT_007EB320(n##c)
class cIGZWinMessageFilter
{
public:
	SLOT_007EB320(0x00)
	virtual uint32_t AddRef();                            // +0x04
	virtual uint32_t Release();                           // +0x08
};
class cIGZWinTextEdit_007EB320
{
public:
	SLOT_007EB320(0x00)
	virtual uint32_t AddRef();                            // +0x04
	virtual uint32_t Release();                           // +0x08
	SLOT_007EB320(0x0c) SLOT_007EB320(0x10)
	virtual cIGZWin *AsIGZWin();                          // +0x14
	SLOT_007EB320(0x18) SLOT_007EB320(0x1c) SLOT4_007EB320(0x2) SLOT4_007EB320(0x3) SLOT4_007EB320(0x4) SLOT4_007EB320(0x5) SLOT4_007EB320(0x6) SLOT4_007EB320(0x7) SLOT_007EB320(0x80)
	virtual void vfn_0x84(uint32_t);                      // +0x84
	SLOT_007EB320(0x88) SLOT_007EB320(0x8c) SLOT4_007EB320(0x9) SLOT4_007EB320(0xa) SLOT_007EB320(0xb0)
	virtual void GetText(cIGZString &text);               // +0xb4
	SLOT_007EB320(0xb8)
	virtual uint32_t GetTextLength();                     // +0xbc
	virtual void SetText(const cIGZString &text, bool);   // +0xc0
	SLOT_007EB320(0xc4) SLOT_007EB320(0xc8) SLOT_007EB320(0xcc) SLOT4_007EB320(0xd) SLOT4_007EB320(0xe) SLOT4_007EB320(0xf) SLOT4_007EB320(0x10) SLOT4_007EB320(0x11)
	SLOT_007EB320(0x120) SLOT_007EB320(0x124) SLOT_007EB320(0x128)
	virtual void SetSelection(uint32_t first, uint32_t last);   // +0x12c
	virtual void vfn_0x130(uint32_t);                     // +0x130
};
class cIGZWinProc;
void *AllocateItem_007EB320(size_t size);   // 0x005E55E0
class cIGZWinProc
{
public:
	void *operator new(size_t size) { return AllocateItem_007EB320(size); }
	cIGZWinProc(cIGZWinGen *window);         // 0x0076A840
	SLOT_007EB320(0x00)
	virtual uint32_t AddRef();                            // +0x04
	virtual uint32_t Release();                           // +0x08
	bool Shutdown();                                      // 0x0076A4E0
	int field_0x04, field_0x08, field_0x0c, field_0x10, field_0x14;
	int difficulty;                                       // +0x18
	cIGZWinGen *window;                                   // +0x1c
};
class cSC4TextEntryFilter_007EB320 : public cIGZWinMessageFilter
{
public:
	void *operator new(size_t size) { return AllocateItem_007EB320(size); }
	cSC4TextEntryFilter_007EB320(cIGZWin *dialog);                 // 0x0076A3C0
	int field_0x04, field_0x08, field_0x0c, field_0x10, field_0x14;
	cIGZWin *dialog;                                      // +0x18
};
class cIGZWinMgr
{
public:
	SLOT4_007EB320(0x0) SLOT4_007EB320(0x1) SLOT4_007EB320(0x2) SLOT4_007EB320(0x3) SLOT4_007EB320(0x4) SLOT_007EB320(0x50) SLOT_007EB320(0x54) SLOT_007EB320(0x58)
	virtual void vfn_0x5c(cIGZWin *window);               // +0x5c
	SLOT4_007EB320(0x6) SLOT4_007EB320(0x7) SLOT4_007EB320(0x8) SLOT4_007EB320(0x9) SLOT_007EB320(0xa0)
	virtual int DoModalWin(cIGZWin *window);                // +0xa4
};
class cModalWindowHost_007EB320
{
public:
	SLOT4_007EB320(0x0) SLOT_007EB320(0x10) SLOT_007EB320(0x14)
	virtual void RemoveWindow(cIGZWin *window);           // +0x18
	SLOT_007EB320(0x1c) SLOT_007EB320(0x20) SLOT_007EB320(0x24)
	virtual void AddWindow(cIGZWin *window, int);         // +0x28
};
// TODO(layout): only the members used here are named.
struct SC4Preferences
{
	char pad_0x000[0x6c];
	char cityName[0x200];                                 // +0x6c
	char mayorName[0x200];                                // +0x26c
	int difficulty;                                       // +0x46c
};
class cISC4City_007EB320
{
public:
	SLOT4_007EB320(0x0) SLOT4_007EB320(0x1) SLOT4_007EB320(0x2) SLOT_007EB320(0x30)
	virtual void SetCityName(const cIGZString &name);     // +0x34
	SLOT_007EB320(0x38)
	virtual void vfn_0x3c(bool);                          // +0x3c
	SLOT_007EB320(0x40)
	virtual void SetMayorName(const cIGZString &name);    // +0x44
	SLOT_007EB320(0x48) SLOT_007EB320(0x4c) SLOT_007EB320(0x50) SLOT_007EB320(0x54) SLOT_007EB320(0x58)
	virtual void vfn_0x5c(bool);                          // +0x5c
	SLOT_007EB320(0x60)
	virtual void SetDifficultyLevel(int difficulty);           // +0x64
};
extern cISC4App *gApp_007EB320;             // 0x00B43C94
extern cModalWindowHost_007EB320 *gModalWindows_007EB320; // 0x00B43CE0
extern cISC4City_007EB320 *gCity_007EB320;                 // 0x00B43CEC
cIGZWin *CreateWindowFromScript_007EB320(const cGZPersistResourceKey &key, cIGZWin *parent, uint32_t id);   // 0x005F9390
bool SC4LimitStringLength_007EB320(cIGZString &text, uint32_t maxLength);                                   // 0x005F88D0

class cGZWin : public cIGZWin
{
public:
	bool WinMgrCall37();                                  // 0x0099BDE4
	void SetChildFocus_007EB320(cIGZWin *child);                   // 0x0099C9DF
	cIGZWinMgr *windowManager;                            // +0x04
	int field_0x08;
};
class cISC4View3DWin_007EB320
{
public:
	SLOT_007EB320(0x00)
	char pad_0x04[8];
};
class cSC4View3DWin_007EB320 : public cISC4View3DWin_007EB320, public cGZWin
{
public:
	bool DoEstablishCityDialog();
};
#undef SLOT4
#undef SLOT
#pragma code_seg(".text$007EB320")
bool cSC4View3DWin_007EB320::DoEstablishCityDialog()
{
	bool accepted = false;
	SC4Preferences *preferences = gApp_007EB320->GetPreferences();
	cGZPersistResourceKey key(0, 0x96a006b0, 0x2a41436b);
	cIGZWin *dialog = CreateWindowFromScript_007EB320(key, this, 0x6a414973);
	cRZAutoRefCount<cIGZWinGen> dialogGen;
	cRZAutoRefCount<cIGZWinProc> winProc;
	if (dialog)
	{
		gCity_007EB320->SetDifficultyLevel(preferences->difficulty);
		dialog->PullToFront();
		dialog->GZWinMoveTo((GetW() - dialog->GetW()) / 2, (GetH() - dialog->GetH()) / 3);
		if (dialog->QueryInterface(0x5386d516, dialogGen.AsPPVoid()))
		{
			winProc = new cIGZWinProc(dialogGen);
			dialogGen->SetWinProc(winProc);
		}
		cIGZWinTextEdit_007EB320 *textEdit;
		if (dialog->GetChildAsRecursive(0xaa4149bf, 0x231a1c57, reinterpret_cast<void **>(&textEdit)))
		{
			textEdit->vfn_0x130(0x800);
			cRZAutoRefCount<cIGZWinMessageFilter> filter(new cSC4TextEntryFilter_007EB320(dialog));
			textEdit->AsIGZWin()->AddMessageFilter(filter);
			textEdit->vfn_0x84(0x80);
			uint32_t length = textEdit->GetTextLength();
			textEdit->SetSelection(0, length);
			SetChildFocus_007EB320(textEdit->AsIGZWin());
			textEdit->Release();
		}
		if (dialog->GetChildAsRecursive(0xaa4149d2, 0x231a1c57, reinterpret_cast<void **>(&textEdit)))
		{
			if (preferences->mayorName[0])
				textEdit->SetText(cRZString(preferences->mayorName), false);
			textEdit->vfn_0x130(0x800);
			cRZAutoRefCount<cIGZWinMessageFilter> filter(new cSC4TextEntryFilter_007EB320(dialog));
			textEdit->AsIGZWin()->AddMessageFilter(filter);
			textEdit->vfn_0x84(0x80);
			textEdit->Release();
			cGZMessage message;
			message.data2 = 0;
			message.data3 = 0;
			message.type = 0x9b1552d8;
			message.data1 = reinterpret_cast<uint32_t>(textEdit);
			dialogGen->AsIGZWin()->DoMessage(message);
		}
		gModalWindows_007EB320->AddWindow(dialog, 1);
		int result = windowManager->DoModalWin(dialog);
		gModalWindows_007EB320->RemoveWindow(dialog);
		accepted = result == 0;
		if (accepted)
		{
			cRZString name;
			int difficulty = winProc->difficulty;
			gCity_007EB320->SetDifficultyLevel(difficulty);
			preferences->difficulty = difficulty;
			cIGZWinTextEdit_007EB320 *nameEdit;
			if (dialog->GetChildAsRecursive(0xaa4149bf, 0x231a1c57, reinterpret_cast<void **>(&nameEdit)))
			{
				nameEdit->GetText(name);
				SC4LimitStringLength_007EB320(name, 0x1ff);
				strcpy(preferences->cityName, name.c_str());
				gCity_007EB320->SetCityName(name);
				gCity_007EB320->vfn_0x3c(true);
				nameEdit->Release();
			}
			if (dialog->GetChildAsRecursive(0xaa4149d2, 0x231a1c57, reinterpret_cast<void **>(&nameEdit)))
			{
				nameEdit->GetText(name);
				SC4LimitStringLength_007EB320(name, 0x1ff);
				strcpy(preferences->mayorName, name.c_str());
				gCity_007EB320->SetMayorName(name);
				nameEdit->Release();
			}
			cRZAutoRefCount<cISC4App> app(gApp_007EB320);
			app->SavePreferences();
			gCity_007EB320->vfn_0x5c(true);
		}
		winProc->Shutdown();
		windowManager->vfn_0x5c(dialog);
		WinMgrCall37();
		dialog->Release();
	}
	return accepted;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
