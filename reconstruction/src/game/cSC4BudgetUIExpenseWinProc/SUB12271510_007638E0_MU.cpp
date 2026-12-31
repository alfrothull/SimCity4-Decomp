// flags: game
// Constructor of a window procedure that loads its window from a script and attaches itself to it (names inferred).
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZUnknown.h"
#include "cGZPersistResourceKey.h"
#include "cIGZWinGen.h"

class cIGZWinProc : public cIGZUnknown
{
public:
	virtual bool DoWinProcMessage_007638E0(void *window, void *message);        // 0x0062C980 in the base table
	virtual bool DoWinMsg_007638E0(void *window, uint32_t id, uint32_t a, uint32_t b, uint32_t c);
};

class cIGZMessageTarget_007638E0 : public cIGZUnknown
{
public:
	virtual bool DoMessage(void *message) = 0;
};

bool SC4CreateWindowFromScript_007638E0(const cGZPersistResourceKey &key, cIGZWinGen *parent, uint32_t flags, uint32_t iid, void **window);   // 0x005F9480

class cScriptWindowProc_007638E0 : public cRZUnknown, public cIGZWinProc, public cIGZMessageTarget_007638E0
{
public:
	cScriptWindowProc_007638E0();
	virtual ~cScriptWindowProc_007638E0();
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoWinProcMessage_007638E0(void *window, void *message);
	virtual bool DoMessage(void *message);
private:
	cRZAutoRefCount<cIGZWinGen> mWindow;      // +0x10
	cRZAutoRefCount<cIGZUnknown> mObject;  // +0x14
	bool field_0x18_007638E0;
	int field_0x1c;                        // not set here
	int field_0x20_007638E0, field_0x24_007638E0;
};

#pragma code_seg(".text$007638E0")
cScriptWindowProc_007638E0::cScriptWindowProc_007638E0()
	: field_0x18_007638E0(true), field_0x20_007638E0(0), field_0x24_007638E0(0)
{
	cGZPersistResourceKey key(0, 0x96a006b0, 0x691a0fb4);
	if (SC4CreateWindowFromScript_007638E0(key, 0, 0x10000000, 0x5386d516, mWindow.AsPPVoid()))
		mWindow->SetWinProc(this);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
