// Opens the query dialog of a zone type, runs it as a modal dialog and reports whether it was confirmed.
// Class, member and function names are inferred.
typedef unsigned int uint32_t;

#define SC4_SLOT_(line, n) virtual void vfn_##line##_##n();
#define SC4_SLOT(line, n) SC4_SLOT_(line, n)
#define SC4_SLOTS4_004CCCB0(n) SC4_SLOT(__LINE__, n##0) SC4_SLOT(__LINE__, n##1) SC4_SLOT(__LINE__, n##2) SC4_SLOT(__LINE__, n##3)
#define SC4_SLOTS16_004CCCB0(n) SC4_SLOTS4_004CCCB0(n##0) SC4_SLOTS4_004CCCB0(n##1) SC4_SLOTS4_004CCCB0(n##2) SC4_SLOTS4_004CCCB0(n##3)

class cAdvisorSystem_004CCCB0
{
public:
	virtual void vfn_0x00_004CCCB0(); virtual void AddRef(); virtual void Release();
	SC4_SLOTS4_004CCCB0(a) SC4_SLOTS4_004CCCB0(b)
	virtual void vfn_0x2c(int, uint32_t id, int, int, int);
};
class cDialogWindow_004CCCB0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out); virtual void AddRef(); virtual void Release();
	SC4_SLOTS16_004CCCB0(a) SC4_SLOTS4_004CCCB0(b)
	virtual void vfn_0x5c();
	SC4_SLOTS4_004CCCB0(c) SC4_SLOTS4_004CCCB0(d)
	virtual void SetCallback(uint32_t id, void *callback, void *data);   // +0x80
};
class cWinProcHost_004CCCB0
{
public:
	virtual void vfn_0x00_004CCCB0(); virtual void vfn_0x04_004CCCB0(); virtual void Release();
	SC4_SLOTS4_004CCCB0(a)
	virtual void AddWinProc(void *winProc);                              // +0x1c
};
class cRefCounted_004CCCB0
{
public:
	virtual void vfn_0x00_004CCCB0(); virtual void AddRef(); virtual void Release();
	int refCount;
};
class cWinProcInterface_004CCCB0
{
public:
	virtual void vfn_0x00_004CCCB0();
};
class cDialogWinProc_004CCCB0 : public cRefCounted_004CCCB0, public cWinProcInterface_004CCCB0
{
public:
	cDialogWinProc_004CCCB0(cWinProcHost_004CCCB0 *host);
	char pad_0x0c[0xc];
};
class cDialogCallback_004CCCB0
{
public:
	virtual void vfn_0x00_004CCCB0(); virtual void AddRef(); virtual void Release();
};
class cIGZWin;
class cIGZWinMgr
{
public:
	SC4_SLOTS16_004CCCB0(a) SC4_SLOTS4_004CCCB0(b)
	virtual void vfn_0x50_004CCCB0(); virtual void vfn_0x54_004CCCB0(); virtual void vfn_0x58_004CCCB0();
	virtual void DestroyWindow(cDialogWindow_004CCCB0 *dialog);                    // +0x5c
	SC4_SLOTS4_004CCCB0(c) SC4_SLOTS4_004CCCB0(d) SC4_SLOTS4_004CCCB0(e)
	virtual void vfn_0x90_004CCCB0();
	virtual void GZSetFocus(cIGZWin *window);                                   // +0x94
	virtual void vfn_0x98_004CCCB0(); virtual void vfn_0x9c_004CCCB0(); virtual void vfn_0xa0_004CCCB0();
	virtual int DoModalWin(cDialogWindow_004CCCB0 *dialog);                         // +0xa4
};
class cModalWindowHost_004CCCB0
{
public:
	SC4_SLOTS4_004CCCB0(a)
	virtual void vfn_0x10_004CCCB0(); virtual void vfn_0x14_004CCCB0();
	virtual void Pop(cDialogWindow_004CCCB0 *dialog);                             // +0x18
	virtual void vfn_0x1c_004CCCB0(); virtual void vfn_0x20_004CCCB0(); virtual void vfn_0x24_004CCCB0();
	virtual void Push(cDialogWindow_004CCCB0 *dialog, int);                       // +0x28
};
class cISC4View3DWin_004CCCB0
{
public:
	virtual void vfn_0x00_004CCCB0(); virtual void vfn_0x04_004CCCB0(); virtual void vfn_0x08_004CCCB0();
	virtual cIGZWin *AsIGZWin();                                             // +0x0c
};
struct cGZPersistResourceKey
{
	uint32_t type, group, instance;
};
struct tQueryContext_004CCCB0
{
	int x, z;
	int flags;
	int field_0x0c;
};

extern cAdvisorSystem_004CCCB0 *DAT_00b43cb8_004CCCB0;
extern cModalWindowHost_004CCCB0 *DAT_00b43ce0_004CCCB0;
extern cISC4View3DWin_004CCCB0 *DAT_00b43dc4_004CCCB0;
extern tQueryContext_004CCCB0 *DAT_00b21840_004CCCB0;
extern int DAT_00b21844_004CCCB0;
extern void *DAT_00b21848_004CCCB0;
extern cDialogWindow_004CCCB0 *DAT_00b2184c_004CCCB0;
extern "C" cDialogWindow_004CCCB0 *__cdecl CreateDialogFromKey_004CCCB0(cGZPersistResourceKey *key, int, uint32_t);   // 0x005F9390
cIGZWinMgr *RZGetWinMgr();
void FUN_004c4340_004CCCB0();
void FUN_004c4370_004CCCB0();
void FUN_004cc660_004CCCB0();
void FUN_004cc6a0_004CCCB0();

#pragma code_seg(".text$004CCCB0")
bool DoZoneBasedQueryDialog_004CCCB0(int type, int x, int z)
{
	bool result = false;
	// zone types other than these three leave id unset, as in the original: it reads the stack slot that id shares
	// with the type (0x004CCD07), although the type is still in eax there
	uint32_t id;
	switch (type)
	{
		case 0xe:
		{
			id = 0xaa561f93;
			cAdvisorSystem_004CCCB0 *advisors = DAT_00b43cb8_004CCCB0;
			if (advisors)
			{
				advisors->AddRef();
				advisors->vfn_0x2c(1, 0x2a62c927, 0, 0, 0);
				advisors->Release();
			}
			break;
		}
		case 0xc:
			id = 0x4a562da5;
			break;
		case 0xb:
			id = 0x6a561b3a;
			break;
	}
	cGZPersistResourceKey key;
	key.type = 0;
	key.group = 0x96a006b0;
	key.instance = id;
	cDialogWindow_004CCCB0 *dialog = CreateDialogFromKey_004CCCB0(&key, 0, 0x10000005);
	if (dialog)
	{
		dialog->vfn_0x5c();
		cDialogWinProc_004CCCB0 *winProc = 0;
		cWinProcHost_004CCCB0 *host;
		if (dialog->QueryInterface(0x5386d516, (void **)&host))
		{
			cDialogWinProc_004CCCB0 *newWinProc = new cDialogWinProc_004CCCB0(host);
			if (newWinProc)
			{
				newWinProc->AddRef();
				winProc = newWinProc;
			}
			host->AddWinProc((cWinProcInterface_004CCCB0 *)newWinProc);
			host->Release();
		}
		cDialogCallback_004CCCB0 *callback = new cDialogCallback_004CCCB0;
		if (callback)
		{
			callback->AddRef();
		}
		dialog->SetCallback(0x22ba0121, (void *)FUN_004c4340_004CCCB0, callback);
		tQueryContext_004CCCB0 context;
		context.x = x;
		context.z = z;
		DAT_00b21840_004CCCB0 = &context;
		DAT_00b21844_004CCCB0 = 0;
		DAT_00b21848_004CCCB0 = (void *)FUN_004cc660_004CCCB0;
		DAT_00b2184c_004CCCB0 = dialog;
		context.flags = 0x200;
		context.field_0x0c = 0;
		dialog->AddRef();
		dialog->SetCallback(0x22ba0121, (void *)FUN_004cc660_004CCCB0, &context);
		cIGZWinMgr *windowManager = RZGetWinMgr();
		DAT_00b43ce0_004CCCB0->Push(dialog, 1);
		int answer = windowManager->DoModalWin(dialog);
		DAT_00b43ce0_004CCCB0->Pop(dialog);
		DAT_00b21848_004CCCB0 = 0;
		DAT_00b21840_004CCCB0 = 0;
		DAT_00b21844_004CCCB0 = 0;
		bool confirmed = answer == 0;
		dialog->Release();
		DAT_00b2184c_004CCCB0 = 0;
		if (confirmed)
		{
			dialog->SetCallback(0x22ba0121, (void *)FUN_004cc6a0_004CCCB0, &context);
		}
		dialog->SetCallback(0x22ba0121, (void *)FUN_004c4370_004CCCB0, callback);
		windowManager->DestroyWindow(dialog);
		dialog->Release();
		windowManager->GZSetFocus(DAT_00b43dc4_004CCCB0->AsIGZWin());
		if (callback)
		{
			callback->Release();
		}
		if (winProc)
		{
			winProc->Release();
		}
		result = confirmed;
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
