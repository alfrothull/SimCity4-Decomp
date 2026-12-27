// cSC4GamePreferencesWinProc_0076B110::HandleControlMessage (0076B110)
#include "gzcom.h"
#include "cRZAutoRefCount.h"

class cIGZWinBtn_0076B110 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0076B110(); virtual void vfn_0x10_0076B110(); virtual void vfn_0x14_0076B110(); virtual void vfn_0x18_0076B110();
	virtual void vfn_0x1c_0076B110();
	virtual bool IsOn();   // 0x20
};
class cIGZWin : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0076B110(); virtual void vfn_0x10_0076B110(); virtual void vfn_0x14_0076B110(); virtual void vfn_0x18_0076B110();
	virtual void vfn_0x1c_0076B110(); virtual void vfn_0x20_0076B110(); virtual void vfn_0x24_0076B110(); virtual void vfn_0x28_0076B110();
	virtual void vfn_0x2c_0076B110(); virtual void vfn_0x30_0076B110(); virtual void vfn_0x34_0076B110(); virtual void vfn_0x38_0076B110();
	virtual void vfn_0x3c_0076B110(); virtual void vfn_0x40_0076B110(); virtual void vfn_0x44(); virtual void vfn_0x48_0076B110();
	virtual void vfn_0x4c_0076B110(); virtual void vfn_0x50_0076B110(); virtual void vfn_0x54_0076B110(); virtual void vfn_0x58_0076B110();
	virtual void vfn_0x5c_0076B110(); virtual void vfn_0x60(); virtual void vfn_0x64_0076B110(); virtual void vfn_0x68_0076B110();
	virtual void vfn_0x6c_0076B110(); virtual void vfn_0x70_0076B110(); virtual void vfn_0x74_0076B110(); virtual void vfn_0x78_0076B110();
	virtual void vfn_0x7c_0076B110(); virtual void vfn_0x80_0076B110(); virtual void vfn_0x84_0076B110(); virtual void vfn_0x88_0076B110();
	virtual cIGZWin *GetChildWindowFromIDRecursive(uint32_t id);   // 0x8c
	virtual void vfn_0x90();
	virtual bool GetChildAsRecursive(uint32_t id, uint32_t iid, void **object);   // 0x94
	virtual void vfn_0x98_0076B110(); virtual void vfn_0x9c_0076B110(); virtual void vfn_0xa0_0076B110(); virtual void vfn_0xa4_0076B110();
	virtual void vfn_0xa8_0076B110(); virtual void vfn_0xac_0076B110(); virtual void vfn_0xb0_0076B110(); virtual void vfn_0xb4_0076B110();
	virtual void vfn_0xb8_0076B110(); virtual void vfn_0xbc_0076B110(); virtual void vfn_0xc0_0076B110(); virtual void vfn_0xc4_0076B110();
	virtual void vfn_0xc8_0076B110(); virtual void vfn_0xcc_0076B110(); virtual void vfn_0xd0_0076B110(); virtual void vfn_0xd4_0076B110();
	virtual void vfn_0xd8_0076B110(); virtual void vfn_0xdc_0076B110(); virtual void vfn_0xe0_0076B110(); virtual void vfn_0xe4_0076B110();
	virtual void vfn_0xe8_0076B110(); virtual void vfn_0xec_0076B110(); virtual void vfn_0xf0_0076B110(); virtual void vfn_0xf4_0076B110();
	virtual void vfn_0xf8_0076B110(); virtual void vfn_0xfc_0076B110(); virtual void vfn_0x100_0076B110(); virtual void vfn_0x104_0076B110();
	virtual void vfn_0x108_0076B110(); virtual void vfn_0x10c_0076B110();
	virtual uint32_t SetFlag(uint32_t flag, bool value);   // 0x110
};
// the dialog of this window procedure
class cIGZDialog_0076B110 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();   // 0x0c
};
// system service 0xA417445E, interface 0x000005A4; the slots as in the integrated 0x0076AB50
class cIGZService000005A4_0076B110 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0076B110(); virtual void vfn_0x10_0076B110(); virtual void vfn_0x14_0076B110(); virtual void vfn_0x18_0076B110();
	virtual void vfn_0x1c_0076B110(); virtual void vfn_0x20_0076B110(); virtual void vfn_0x24_0076B110(); virtual void vfn_0x28_0076B110();
	virtual void vfn_0x2c_0076B110(); virtual void vfn_0x30_0076B110(); virtual void vfn_0x34_0076B110(); virtual void vfn_0x38_0076B110();
	virtual void vfn_0x3c_0076B110(); virtual void vfn_0x40_0076B110(); virtual void vfn_0x44(); virtual void vfn_0x48_0076B110();
	virtual void vfn_0x4c_0076B110(); virtual void vfn_0x50_0076B110(); virtual void vfn_0x54_0076B110(); virtual void vfn_0x58_0076B110();
	virtual void vfn_0x5c_0076B110();
	virtual bool vfn_0x60(int id);   // 0x60
	virtual void vfn_0x64_0076B110(); virtual void vfn_0x68_0076B110(); virtual void vfn_0x6c_0076B110(); virtual void vfn_0x70_0076B110();
	virtual void vfn_0x74_0076B110(); virtual void vfn_0x78_0076B110(); virtual void vfn_0x7c_0076B110(); virtual void vfn_0x80_0076B110();
	virtual void vfn_0x84_0076B110(); virtual void vfn_0x88_0076B110(); virtual void vfn_0x8c_0076B110();
	virtual int vfn_0x90();   // 0x90
	virtual void vfn_0x94(int id);   // 0x94
};
class cIGZFramework : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0076B110(); virtual void vfn_0x10_0076B110();
	virtual bool GetSystemService(uint32_t service, uint32_t iid, void **object);   // 0x14
};
cIGZFramework *RZGetFramework();   // 0x008793EC
// the smart pointer of a system service
class cService000005A4Ptr_0076B110
{
public:
	cService000005A4Ptr_0076B110() : service(0)
	{
		cIGZFramework *framework = RZGetFramework();
		if (framework)
			framework->GetSystemService(0xa417445e, 0x000005a4, (void **)&service);
	}
	~cService000005A4Ptr_0076B110();   // 0x004177F0
	operator cIGZService000005A4_0076B110 *() const { return service; }

private:
	cIGZService000005A4_0076B110 *service;
};

// 0x2c bytes, the class of RZMessage2Standard.cpp
class cRZMessage2Standard_0076B110 : public cIGZUnknown
{
public:
	cRZMessage2Standard_0076B110();                // 0x009134D6
	static void *operator new(size_t size);   // 0x009133DA
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_0076B110(); virtual void vfn_0x10_0076B110();
	virtual void SetType(uint32_t type);   // 0x14

private:
	uint8_t pad_0x04[0x2c - 4];
};
class cIGZMessageServer2_0076B110 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0076B110();
	virtual void MessagePost(cRZMessage2Standard_0076B110 *message, uint32_t flags);   // 0x10
};
class cISC4App_0076B110 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0076B110(); virtual void vfn_0x10_0076B110(); virtual void vfn_0x14_0076B110(); virtual void vfn_0x18_0076B110();
	virtual void vfn_0x1c_0076B110(); virtual void vfn_0x20_0076B110(); virtual void vfn_0x24_0076B110(); virtual void vfn_0x28_0076B110();
	virtual void vfn_0x2c_0076B110(); virtual void vfn_0x30_0076B110(); virtual void vfn_0x34_0076B110(); virtual void vfn_0x38_0076B110();
	virtual void vfn_0x3c_0076B110(); virtual void vfn_0x40_0076B110();
	virtual void vfn_0x44();   // 0x44
};
extern cIGZMessageServer2_0076B110 *DAT_00b43ccc_0076B110;
extern cISC4App_0076B110 *DAT_00b43c94_0076B110;
bool __cdecl FUN_005f98f0_0076B110(uint32_t command, int a, int b, int c, int d, int e);   // 0x005F98F0

class cSC4CreditsWinProc_0076B110 : public cIGZUnknown
{
public:
	cSC4CreditsWinProc_0076B110();          // 0x0076A060
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	bool ShowDialog(int unused);   // 0x0076A2C0
	bool RunModal();               // 0x00769F70

private:
	uint32_t field_0x04, field_0x08, field_0x0c;
};

// the preferences the check boxes are written to
struct cSC4GamePreferences_0076B110
{
	uint8_t pad_0x000[0x4ec];
	bool option_0x4ec;
	uint8_t pad_0x4ed[0xf08 - 0x4ed];
	bool option_0xf08, option_0xf09, option_0xf0a, option_0xf0b;
};

class cSC4GamePreferencesWinProc_0076B110
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object);
	bool HandleControlMessage(uint32_t control, void *data);
	void CloseDialog_0076B110();   // 0x0076AAB0

private:
	cIGZDialog_0076B110 *mDialog;                  // +0x04
	cSC4GamePreferences_0076B110 *mPreferences;    // +0x08
};

#pragma code_seg(".text$0076B110")
bool cSC4GamePreferencesWinProc_0076B110::HandleControlMessage(uint32_t control, void *)
{
	switch (control)
	{
	case 0xea57da59:   // store the check boxes
	{
		if (mPreferences)
		{
			cRZAutoRefCount<cIGZWinBtn_0076B110> button;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x4a7f19f2, 0x8810, button.AsPPVoid()))
			{
				if (button->IsOn())
					mPreferences->option_0xf08 = true;
				else
					mPreferences->option_0xf08 = false;
			}
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x4a7f19f3, 0x8810, button.AsPPVoid()))
			{
				if (button->IsOn())
					mPreferences->option_0xf09 = true;
				else
					mPreferences->option_0xf09 = false;
			}
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x4a7f19f4, 0x8810, button.AsPPVoid()))
			{
				if (button->IsOn())
					mPreferences->option_0x4ec = true;
				else
					mPreferences->option_0x4ec = false;
			}
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x4a7f19f5, 0x8810, button.AsPPVoid()))
			{
				if (button->IsOn())
					mPreferences->option_0xf0b = true;
				else
					mPreferences->option_0xf0b = false;
			}
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0x4a7f19f6, 0x8810, button.AsPPVoid()))
			{
				if (button->IsOn())
					mPreferences->option_0xf0a = true;
				else
					mPreferences->option_0xf0a = false;
			}
		}
		// (read before the message is allocated, as in the original)
		cIGZMessageServer2_0076B110 *server = DAT_00b43ccc_0076B110;
		cRZAutoRefCount<cRZMessage2Standard_0076B110> message(new cRZMessage2Standard_0076B110());
		message->SetType(0x231bbf91);
		server->MessagePost(message, 0);
		cRZAutoRefCount<cISC4App_0076B110> app(DAT_00b43c94_0076B110);
		app->vfn_0x44();
		CloseDialog_0076B110();
		return true;
	}
	case 0x0a57da65:   // credits_0076B110
	{
		cIGZService000005A4_0076B110 *service = cService000005A4Ptr_0076B110();
		int current = service->vfn_0x90();
		cRZAutoRefCount<cSC4CreditsWinProc_0076B110> credits_0076B110(new cSC4CreditsWinProc_0076B110());
		credits_0076B110->ShowDialog(0);
		credits_0076B110->RunModal();
		if (service->vfn_0x60(current))
			service->vfn_0x94(current);
		return true;
	}
	case 0xea57db7e:
		mDialog->AsIGZWin()->GetChildWindowFromIDRecursive(0x2a57dc83)->SetFlag(1, false);
		mDialog->AsIGZWin()->GetChildWindowFromIDRecursive(0x2a57db84)->SetFlag(1, true);
		return true;
	case 0xea5e99d9:
		mDialog->AsIGZWin()->GetChildWindowFromIDRecursive(0x2a57dc83)->SetFlag(1, true);
		mDialog->AsIGZWin()->GetChildWindowFromIDRecursive(0x2a57db84)->SetFlag(1, false);
		return true;
	case 0xea57db7f:
		if (!DAT_00b43c94_0076B110)
			break;
		FUN_005f98f0_0076B110(0xac3b3fa6, 0, 0, 0, 0, 0);
		// fall through: close the dialog
	case 0x6a57da48:
		CloseDialog_0076B110();
		break;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
