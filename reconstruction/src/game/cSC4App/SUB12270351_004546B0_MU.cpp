#include "gzcom.h"
#include "cIGZMessageServer2.h"
#include "cIGZMessageTarget.h"
#include "cIGZMessageTarget2.h"
#include "cISC4App.h"
#include "cISC4City.h"

class cIGZMessage2;
class cGZMessage;
template <class T> class cRZAutoRefCount;

// pauses the game while a dialog is up
class cSC4AutoGamePause_004546B0
{
public:
	cSC4AutoGamePause_004546B0(bool option0, bool option1, bool option2, bool option3);   // 0x005F9320
	~cSC4AutoGamePause_004546B0();                                                        // 0x005F9360
	bool options[4];
};

class cIGZWinMessageTarget_004546B0 : public cIGZUnknown { public: virtual bool DoMessage(void *window, cGZMessage &message) = 0; };

uint32_t ShowMessageDialog_004546B0(uint32_t textID, uint32_t captionID);   // 0x0078E2F0, returns the id of the button pressed
bool RZIsKeyDownNow_004546B0(uint32_t key);                                 // 0x00891AE4

#undef SLOT4

class cIGZMessage2 : public cIGZUnknown
{
public:
	cIGZMessage2();                         // 0x009134D6
	static void *operator new(unsigned int size);  // 0x009133DA
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType_004546B0() const;
	virtual void SetType(uint32_t type);           // +0x14
	char pad_0x04[0x2c - 4];
};
extern cIGZMessageServer2 *gMessageServer_004546B0;   // 0x00B43CCC

class cSC4App_004546B0 : public cIGZMessageTarget, public cIGZMessageTarget2, public cIGZWinMessageTarget_004546B0, public cISC4App
{
public:
	virtual bool RequestQuit(bool showDialog, bool saveFirst);
	char pad_0x10[0x5c - 0x10];
	cISC4City *city;          // +0x5C
};

// answers of the "save before quitting" dialog
const uint32_t kSaveAndQuit = 0x8a921f5b;
const uint32_t kQuitWithoutSaving = 0x8a921f65;

#pragma code_seg(".text$004546B0")
bool cSC4App_004546B0::RequestQuit(bool showDialog, bool saveFirst)
{
	cSC4AutoGamePause_004546B0 pause_004546B0(false, true, true, true);
	if (city && city->IsSaveDisabled())
	{
		if (showDialog && ShowMessageDialog_004546B0(0x4a89b3f2, 0x2a96ed21) != 0xea57da59)
			return false;
	}
	else
	{
		uint32_t button;
		if (showDialog)
			button = ShowMessageDialog_004546B0(0x0a55161d, 0xaa921f4f);
		else if (saveFirst)
			button = kSaveAndQuit;
		else
			button = kQuitWithoutSaving;
		if (button == kSaveAndQuit)
		{
			RunMessageServerPump(100, 500, 5000);
			RunMessageServer2Pump(100, 500, 5000);
			bool fastSave = RZIsKeyDownNow_004546B0(0x12);
			RequestSaveCity(false, fastSave);
		}
		else if (button != kQuitWithoutSaving)
			return false;
	}

	cIGZMessageServer2 *server = gMessageServer_004546B0;
	cIGZMessage2 *message = new cIGZMessage2;
	if (message)
		message->AddRef();
	message->SetType(0x29a89b05);
	server->GeneralMessagePostToTarget(message, this);
	message->Release();
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
