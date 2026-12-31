// flags: o1
// cGZFramework_0087A812: the application framework (system services, hooks, the tick
// and idle lists, standard streams, quitting). Interface order follows Scion;
// the field layout comes from the methods below.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <algorithm>
#include <list>
#include <vector>
#include <map>
#include <hash_map>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZCriticalSection.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cIGZSystemService.h"

class cIGZApp_0087A812;
class cIGZCOM;
class cIGZDebugStream_0087A812;
class cIGZFrameworkHooks : public cIGZUnknown
{
};
class cIGZUnknownEnumerator_0087A812;
class cRZCmdLine_0087A812;
class cRZExceptionNotification_0087A812;

enum FrameworkState_0087A812
{
	kFrameworkStateUnknown
};

class cIGZFramework : public cIGZUnknown
{
public:
	virtual bool AddSystemService(cIGZSystemService *service) = 0;
	virtual bool RemoveSystemService_0087A812(cIGZSystemService *service) = 0;
	virtual bool GetSystemService_0087A812(uint32_t serviceId, uint32_t iid, void **outPtr) = 0;
	virtual bool EnumSystemServices_0087A812(cIGZUnknownEnumerator_0087A812 *enumerator, cIGZUnknown *context, uint32_t iid) = 0;
	virtual bool AddHook(cIGZFrameworkHooks *hook) = 0;
	virtual bool RemoveHook_0087A812(cIGZFrameworkHooks *hook) = 0;
	virtual bool AddToTick_0087A812(cIGZSystemService *service) = 0;
	virtual bool RemoveFromTick_0087A812(cIGZSystemService *service) = 0;
	virtual bool AddToOnIdle_0087A812(cIGZSystemService *service) = 0;
	virtual bool RemoveFromOnIdle_0087A812(cIGZSystemService *service) = 0;
	virtual int32_t GetOnIdleInterval_0087A812() const = 0;
	virtual void SetOnIdleInterval_0087A812(int32_t idleFrameInterval) = 0;
	virtual void OnTick_0087A812(uint32_t totalTickFrames) = 0;
	virtual void OnIdle() = 0;
	virtual bool IsTickEnabled_0087A812() const = 0;
	virtual void ToggleTick_0087A812(bool toggle) = 0;
	virtual void Quit_0087A812(int exitCode) = 0;
	virtual void AbortiveQuit(int exitCode) = 0;
	virtual cRZCmdLine_0087A812 *CommandLine_0087A812() = 0;
	virtual bool IsInstall_0087A812() const = 0;
	virtual cIGZCOM *GetCOMObject_0087A812() = 0;
	virtual FrameworkState_0087A812 GetState_0087A812() const = 0;
	virtual cIGZDebugStream_0087A812 *GetDebugStream_0087A812() = 0;
	virtual cIGZDebugStream_0087A812 *DefaultDebugStream_0087A812() = 0;
	virtual cIGZDebugStream_0087A812 *DebugStream_0087A812() = 0;
	virtual void SetDebugStream_0087A812(cIGZDebugStream_0087A812 *debugStream) = 0;
	virtual void SetDebugLevel_0087A812(int32_t level) = 0;
	virtual int GetDebugLevel_0087A812() const = 0;
	virtual cIGZOStream *StdOut_0087A812() = 0;
	virtual cIGZOStream *StdErr_0087A812() = 0;
	virtual cIGZIStream *StdIn_0087A812() = 0;
	virtual bool GetStream_0087A812(int32_t streamNum, uint32_t iid, void **outPtr) = 0;
	virtual bool SetStream_0087A812(int32_t streamNum, cIGZUnknown *stream) = 0;
	virtual void SetApplication_0087A812(cIGZApp_0087A812 *app) = 0;
	virtual cIGZApp_0087A812 *Application_0087A812() const = 0;
	virtual void ReportException_0087A812(const char *exceptionReport) = 0;
	virtual cRZExceptionNotification_0087A812 *ExceptionNotificationObj_0087A812() const = 0;
};

class cIGZFrameworkW32_0087A812 : public cIGZUnknown
{
};

class cGZFramework_0087A812 : public cIGZFramework, public cIGZFrameworkW32_0087A812
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool AddSystemService(cIGZSystemService *service);
	virtual bool RemoveSystemService_0087A812(cIGZSystemService *service);
	virtual bool GetSystemService_0087A812(uint32_t serviceId, uint32_t iid, void **outPtr);
	virtual bool EnumSystemServices_0087A812(cIGZUnknownEnumerator_0087A812 *enumerator, cIGZUnknown *context, uint32_t iid);
	virtual bool AddHook(cIGZFrameworkHooks *hook);
	virtual bool RemoveHook_0087A812(cIGZFrameworkHooks *hook);
	virtual bool AddToTick_0087A812(cIGZSystemService *service);
	virtual bool RemoveFromTick_0087A812(cIGZSystemService *service);
	virtual bool AddToOnIdle_0087A812(cIGZSystemService *service);
	virtual bool RemoveFromOnIdle_0087A812(cIGZSystemService *service);
	virtual int32_t GetOnIdleInterval_0087A812() const;
	virtual void SetOnIdleInterval_0087A812(int32_t idleFrameInterval);
	virtual void OnTick_0087A812(uint32_t totalTickFrames);
	virtual void OnIdle();
	virtual bool IsTickEnabled_0087A812() const;
	virtual void ToggleTick_0087A812(bool toggle);
	virtual void Quit_0087A812(int exitCode);
	virtual void AbortiveQuit(int exitCode);
	virtual cRZCmdLine_0087A812 *CommandLine_0087A812();
	virtual bool IsInstall_0087A812() const;
	virtual cIGZCOM *GetCOMObject_0087A812();
	virtual FrameworkState_0087A812 GetState_0087A812() const;
	virtual cIGZDebugStream_0087A812 *GetDebugStream_0087A812();
	virtual cIGZDebugStream_0087A812 *DefaultDebugStream_0087A812();
	virtual cIGZDebugStream_0087A812 *DebugStream_0087A812();
	virtual void SetDebugStream_0087A812(cIGZDebugStream_0087A812 *debugStream);
	virtual void SetDebugLevel_0087A812(int32_t level);
	virtual int GetDebugLevel_0087A812() const;
	virtual cIGZOStream *StdOut_0087A812();
	virtual cIGZOStream *StdErr_0087A812();
	virtual cIGZIStream *StdIn_0087A812();
	virtual bool GetStream_0087A812(int32_t streamNum, uint32_t iid, void **outPtr);
	virtual bool SetStream_0087A812(int32_t streamNum, cIGZUnknown *stream);
	virtual void SetApplication_0087A812(cIGZApp_0087A812 *app);
	virtual cIGZApp_0087A812 *Application_0087A812() const;
	virtual void ReportException_0087A812(const char *exceptionReport);
	virtual cRZExceptionNotification_0087A812 *ExceptionNotificationObj_0087A812() const;

	static cIGZApp_0087A812 *mpApp;

protected:
	void ShutdownFramework_0087A812();  // 0x0087A466
	bool ClearHooks_0087A812();

	typedef std::list<cRZAutoRefCount<cIGZFrameworkHooks> > tHooksList_0087A812;
	typedef std::list<cRZAutoRefCount<cIGZSystemService> > tServicesList_0087A812;
	typedef std::hash_map<uint32_t, cRZAutoRefCount<cIGZSystemService> > tServicesIdMap_0087A812;
	typedef std::multimap<int32_t, cRZAutoRefCount<cIGZSystemService> > tServicesPriorityMap_0087A812;

	uint8_t com[0x78];                     // +0x08 cGZCOM
	uint32_t refCount;                     // +0x80
	tHooksList_0087A812 hooks;                      // +0x84
	tServicesPriorityMap_0087A812 servicesByPriority;  // +0x88
	tServicesIdMap_0087A812 servicesById;           // +0x94
	tServicesList_0087A812 activeIdleListeners;     // +0xA8
	tServicesList_0087A812 removedIdleListeners;    // +0xAC
	tServicesList_0087A812 activeTickListeners;     // +0xB0
	tServicesList_0087A812 removedTickListeners;    // +0xB4
	bool ticksEnabled;                     // +0xB8
	int32_t onIdleInterval;                // +0xBC
	uint32_t totalTickFrames;              // +0xC0
	uint32_t totalIdleFrames;              // +0xC4
	bool isInstall;                        // +0xC8
	FrameworkState_0087A812 state;                  // +0xCC
	uint8_t isServicePriorityMapLocked;    // +0xD0
	uint8_t isServiceIdMapLocked;          // +0xD1
	uint8_t isOnIdleListLocked;            // +0xD2
	uint8_t isOnTickListLocked;            // +0xD3
	uint8_t isHookListLocked;              // +0xD4
	int32_t pendingIdleFrames;             // +0xD8
	int32_t pendingTickFrames;             // +0xDC
	cRZCriticalSection criticalSection;    // +0xE0
	uint8_t cmdLine[0x3C];                 // +0xE8 cRZCmdLine_0087A812
	bool inMainLoop;                       // +0x124
	cIGZDebugStream_0087A812 *debugStream;          // +0x128
	cRZAutoRefCount<cIGZOStream> stdOut;   // +0x12C
	cRZAutoRefCount<cIGZOStream> stdErr;   // +0x130
	cRZAutoRefCount<cIGZIStream> stdIn;    // +0x134
	int debugLevel;                        // +0x138
	cRZExceptionNotification_0087A812 *exceptionNotification;  // +0x13C
	bool hasQuit;                          // +0x140
	int exitCode;                          // +0x144
};

#pragma code_seg(".text$0087A812")
// Runs a tick, and every onIdleInterval ticks calls OnIdle() on a copy of the
// idle listener list, so that listeners can change the list while being called.
void cGZFramework_0087A812::OnIdle()
{
	OnTick_0087A812(totalTickFrames++);
	criticalSection.Lock();
	++pendingIdleFrames;
	if (totalTickFrames % onIdleInterval == 0)
	{
		tServicesList_0087A812::iterator itEnd = activeIdleListeners.end();
		uint32_t idleFrames = ++totalIdleFrames;
		std::vector<cIGZSystemService *> listeners;
		isOnIdleListLocked = true;
		for (tServicesList_0087A812::iterator it = activeIdleListeners.begin(); it != itEnd; ++it)
		{
			cIGZSystemService *service = *it;
			listeners.push_back(service);
		}
		isOnIdleListLocked = false;
		criticalSection.Unlock();
		std::vector<cIGZSystemService *>::iterator listener = listeners.begin();
		std::vector<cIGZSystemService *>::iterator listenersEnd = listeners.end();
		for (; listener != listenersEnd; ++listener)
			(*listener)->OnIdle(idleFrames);
		listeners.clear();
	}
	else
		criticalSection.Unlock();
	if (pendingIdleFrames == 1)
		removedIdleListeners.clear();
	--pendingIdleFrames;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
