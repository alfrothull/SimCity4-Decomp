// flags: game
// Constructor of a window procedure that loads its window from a script and attaches itself to it (names inferred).
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZUnknown.h"
#include "cGZPersistResourceKey.h"

class cIGZWinProc_00764030 : public cIGZUnknown
{
public:
	virtual bool DoWinProcMessage_00764030(void *window, void *message);        // 0x0062C980 in the base table
	virtual bool DoWinMsg_00764030(void *window, uint32_t id, uint32_t a, uint32_t b, uint32_t c);
};

class cIGZMessageTarget_00764030 : public cIGZUnknown
{
public:
	virtual bool DoMessage(void *message) = 0;
};

class cIGZWin : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00764030();
	virtual void vfn_0x10_00764030();
	virtual void vfn_0x14_00764030();
	virtual void vfn_0x18_00764030();
	virtual void SetWindowManager(cIGZWinProc_00764030 *proc);                        // +0x1c
};

bool SC4CreateWindowFromScript_00764030(const cGZPersistResourceKey &key, cIGZWin *parent, uint32_t flags, uint32_t iid, void **window);   // 0x005F9480

class cScriptWindowProc_00764030 : public cRZUnknown, public cIGZWinProc_00764030, public cIGZMessageTarget_00764030
{
public:
	cScriptWindowProc_00764030();
	virtual ~cScriptWindowProc_00764030();         // 0x00764100, releases both pointers
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoWinProcMessage_00764030(void *window, void *message);
	virtual bool DoMessage(void *message);
private:
	bool mVisible_00764030;                         // +0x10
	cRZAutoRefCount<cIGZWin> mWindow;      // +0x14
	cRZAutoRefCount<cIGZUnknown> mObject;   // +0x18
	int field_0x1c;                        // not set here
	int field_0x20_00764030, field_0x24_00764030, field_0x28_00764030, field_0x2c_00764030, field_0x30_00764030, field_0x34_00764030, field_0x38_00764030, field_0x3c_00764030;
	int field_0x40_00764030, field_0x44_00764030, field_0x48_00764030, field_0x4c_00764030, field_0x50_00764030, field_0x54_00764030, field_0x58_00764030, field_0x5c_00764030;
};

#pragma code_seg(".text$00764030")
cScriptWindowProc_00764030::cScriptWindowProc_00764030()
	: mVisible_00764030(true), field_0x20_00764030(0), field_0x24_00764030(0), field_0x28_00764030(0), field_0x2c_00764030(0), field_0x30_00764030(0),
	  field_0x34_00764030(0), field_0x38_00764030(0), field_0x3c_00764030(0), field_0x40_00764030(0), field_0x44_00764030(0), field_0x48_00764030(0), field_0x4c_00764030(0),
	  field_0x50_00764030(0), field_0x54_00764030(0), field_0x58_00764030(0), field_0x5c_00764030(0)
{
	cGZPersistResourceKey key(0, 0x96a006b0, 0xe91a0fa3);
	if (SC4CreateWindowFromScript_00764030(key, 0, 0x10000000, 0x5386d516, mWindow.AsPPVoid()))
		mWindow->SetWindowManager(this);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
