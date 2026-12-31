// flags: /O2 /G6
#include "cRZAutoRefCount.h"
#include "cIGZMessageServer.h"
#include "cIGZMessageTarget.h"
#include "gzcom.h"

class cISC4TutorialSystem_0043F330 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
};

class cIGZMessageTarget2_0043F330 : public cIGZUnknown
{
public:
	virtual bool DoMessage(void *message) = 0;
};

class cIGZCheatCodeManager_0043F330 : public cIGZUnknown
{
public:
	virtual bool RegisterCheatCode_0043F330(unsigned long id, const void *name) = 0;
	virtual bool UnregisterCheatCode(unsigned long id) = 0;
	virtual bool AddNotification_0043F330(cIGZMessageTarget2_0043F330 *target, unsigned long id) = 0;
	virtual bool RemoveNotification(cIGZMessageTarget2_0043F330 *target, unsigned long id) = 0;
};

class cSC4TutorialUIWinProc_0043F330 : public cIGZUnknown
{
public:
	void Shutdown();   // 0x00442C80
};

extern cIGZCheatCodeManager_0043F330 *gpCheatCodeManager_0043F330;   // 0x00B43CAC
extern cIGZMessageServer *gpMessageServer_0043F330;         // 0x00B43CCC

class cSC4TutorialSystem_0043F330 : public cISC4TutorialSystem_0043F330, public cIGZMessageTarget, public cIGZMessageTarget2_0043F330
{
public:
	virtual bool Shutdown();
	void CloseWindow_0043F330()
	{
		if (window)
		{
			window->Shutdown();
			window->Release();
			window = 0;
		}
	}

	char pad_0x0c[0x34];
	cRZAutoRefCount<cSC4TutorialUIWinProc_0043F330> window;   // +0x40
};

#pragma code_seg(".text$0043F330")
bool cSC4TutorialSystem_0043F330::Shutdown()
{
	cIGZCheatCodeManager_0043F330 *cheats = gpCheatCodeManager_0043F330;
	if (cheats)
	{
		cheats->RemoveNotification(this, 0);
		cheats->UnregisterCheatCode(0x6a382baf);
	}
	if (window)
	{
		window->Shutdown();
		window->Release();
		window = 0;
	}
	cIGZMessageServer *server = gpMessageServer_0043F330;
	if (server)
	{
		server->RemoveNotification(this, 0xaa3840e6);
		server->RemoveNotification(this, 0xea8ae29a);
		server->RemoveNotification(this, 0x26c63343);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
