#include "gzcom.h"
#include "cIGZGraphicSystem.h"
#include "cIGZMessageTarget.h"
#include "cIGZMessageTarget2.h"
#include "cISC4App.h"
#include "cISC4City.h"

class cGZMessage;
template <class T> class cRZAutoRefCount;

// pauses the game while a dialog is up
class cSC4AutoGamePause_004543B0
{
public:
	cSC4AutoGamePause_004543B0(bool option0, bool option1, bool option2, bool option3);   // 0x005F9320
	~cSC4AutoGamePause_004543B0();                                                        // 0x005F9360
	bool options[4];
};

class cIGZWinMessageTarget_004543B0 : public cIGZUnknown { public: virtual bool DoMessage(void *window, cGZMessage &message) = 0; };

uint32_t ShowMessageDialog_004543B0(uint32_t textID, uint32_t captionID);   // 0x0078E2F0, returns the id of the button pressed
bool RZIsKeyDownNow_004543B0(uint32_t key);                                 // 0x00891AE4

class cWinSC4App_004543B0
{
public:
	bool CreateRegionScreen();    // 0x004E0D40
	bool DestroyCurrentScreen();  // 0x004E0E70
};

cIGZGraphicSystem *RZGetGraphicSystem();   // 0x00913C1A
#undef SLOT4

class cSC4App_004543B0 : public cIGZMessageTarget, public cIGZMessageTarget2, public cIGZWinMessageTarget_004543B0, public cISC4App
{
public:
	virtual bool RequestGoToRegionView(bool showDialog);
	char pad_0x10[0x50 - 0x10];
	cWinSC4App_004543B0 *mainWindow;   // +0x50
	char pad_0x54[0x5c - 0x54];
	cISC4City *city;          // +0x5C
};

#pragma code_seg(".text$004543B0")
bool cSC4App_004543B0::RequestGoToRegionView(bool showDialog)
{
	if (showDialog)
	{
		cSC4AutoGamePause_004543B0 pause_004543B0(false, true, true, true);
		if (city && city->IsSaveDisabled())
		{
			if (ShowMessageDialog_004543B0(0x4a89b3f2, 0x2a96ed21) != 0xea57da59)
				return false;
		}
		else
		{
			uint32_t button = ShowMessageDialog_004543B0(0x6a553aa4, 0xaa921f4f);
			if (button == 0x8a921f5b)
			{
				RunMessageServerPump(100, 500, 5000);
				RunMessageServer2Pump(100, 500, 5000);
				// (own stack slot in the binary: written as a byte, pushed as a dword)
				bool fastSave = RZIsKeyDownNow_004543B0(0x12);
				RequestSaveCity(false, fastSave);
			}
			else if (button != 0x8a921f65)
				return false;
		}
	}
	RZGetGraphicSystem()->Draw();
	RZGetGraphicSystem()->Draw();
	CloseCity();
	if (!city)
	{
		mainWindow->DestroyCurrentScreen();
		mainWindow->CreateRegionScreen();
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
