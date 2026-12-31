// flags: o1
// cGZFramework, continued: copying the hook and service lists, calling the
// hooks, and the shutdown phases. Declarations as in GZFramework.cpp.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <algorithm>
#include <list>
#include <vector>
#include <map>
#include <hash_map>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZApp.h"
#include "cIGZCOM.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cIGZSystemService.h"
// (cRZAutoRefCount.h, with the copy constructor the original has)

// Smart pointer that releases a GZCOM interface when it goes out of scope.

class cIGZDebugStream;
class cIGZFrameworkHooks : public cIGZUnknown
{
public:
	virtual bool PreFrameworkInit() = 0;
	virtual bool PreAppInit() = 0;
	virtual bool PostAppInit() = 0;
	virtual bool PreAppShutdown() = 0;
	virtual bool PostAppShutdown() = 0;
	virtual bool PostSystemServiceShutdown() = 0;
	virtual bool AbortiveQuit() = 0;
	virtual bool OnInstall() = 0;
};
class cIGZUnknownEnumerator;
class cRZCmdLine;
class cRZExceptionNotification;

class cRZCriticalSection
{
public:
	cRZCriticalSection();   // 0x00930B91
	virtual ~cRZCriticalSection();
	virtual uint32_t Lock();
	virtual uint32_t Unlock();
private:
	void *platformData;
};

enum FrameworkState
{
	kFrameworkStateUnknown
};

class cIGZFramework : public cIGZUnknown
{
public:
	virtual bool AddSystemService(cIGZSystemService *service) = 0;
	virtual bool RemoveSystemService(cIGZSystemService *service) = 0;
	virtual bool GetSystemService(uint32_t serviceId, uint32_t iid, void **outPtr) = 0;
	virtual bool EnumSystemServices(cIGZUnknownEnumerator *enumerator, cIGZUnknown *context, uint32_t iid) = 0;
	virtual bool AddHook(cIGZFrameworkHooks *hook) = 0;
	virtual bool RemoveHook(cIGZFrameworkHooks *hook) = 0;
	virtual bool AddToTick(cIGZSystemService *service) = 0;
	virtual bool RemoveFromTick(cIGZSystemService *service) = 0;
	virtual bool AddToOnIdle(cIGZSystemService *service) = 0;
	virtual bool RemoveFromOnIdle(cIGZSystemService *service) = 0;
	virtual int32_t GetOnIdleInterval() const = 0;
	virtual void SetOnIdleInterval(int32_t idleFrameInterval) = 0;
	virtual void OnTick(uint32_t totalTickFrames) = 0;
	virtual void OnIdle() = 0;
	virtual bool IsTickEnabled() const = 0;
	virtual void ToggleTick(bool toggle) = 0;
	virtual void Quit(int exitCode) = 0;
	virtual void AbortiveQuit(int exitCode) = 0;
	virtual cRZCmdLine *CommandLine() = 0;
	virtual bool IsInstall() const = 0;
	virtual cIGZCOM *GetCOMObject() = 0;
	virtual FrameworkState GetState() const = 0;
	virtual cIGZDebugStream *GetDebugStream() = 0;
	virtual cIGZDebugStream *DefaultDebugStream() = 0;
	virtual cIGZDebugStream *DebugStream() = 0;
	virtual void SetDebugStream(cIGZDebugStream *debugStream) = 0;
	virtual void SetDebugLevel(int32_t level) = 0;
	virtual int GetDebugLevel() const = 0;
	virtual cIGZOStream *StdOut() = 0;
	virtual cIGZOStream *StdErr() = 0;
	virtual cIGZIStream *StdIn() = 0;
	virtual bool GetStream(int32_t streamNum, uint32_t iid, void **outPtr) = 0;
	virtual bool SetStream(int32_t streamNum, cIGZUnknown *stream) = 0;
	virtual void SetApplication(cIGZApp *app) = 0;
	virtual cIGZApp *Application() const = 0;
	virtual void ReportException(const char *exceptionReport) = 0;
	virtual cRZExceptionNotification *ExceptionNotificationObj() const = 0;
};

class cIGZFrameworkW32 : public cIGZUnknown
{
public:
	virtual cIGZFramework *AsIGZFramework() = 0;
	virtual HINSTANCE GetWindowsInstance() = 0;
	virtual HWND GetMainHWND() = 0;
	virtual void SetMainHWND(HWND hwnd) = 0;
};

// the embedded cGZCOM and cRZCmdLine, by their out-of-line constructors and
// destructors (0x0087B9A1/0x0087B881, 0x00913E97/0x00419490)
class tGZCOMMember
{
public:
	tGZCOMMember();
	~tGZCOMMember();
	uint8_t data[0x78];
};

class tCmdLineMember
{
public:
	tCmdLineMember();
	~tCmdLineMember();
	uint8_t data[0x3C];
};

class cRZExceptionNotification : public cIGZUnknown
{
public:
	cRZExceptionNotification();   // 0x00892B08
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
private:
	uint32_t refCount;
};

class cGZFramework : public cIGZFramework, public cIGZFrameworkW32
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool AddSystemService(cIGZSystemService *service);
	virtual bool RemoveSystemService(cIGZSystemService *service);
	virtual bool GetSystemService(uint32_t serviceId, uint32_t iid, void **outPtr);
	virtual bool EnumSystemServices(cIGZUnknownEnumerator *enumerator, cIGZUnknown *context, uint32_t iid);
	virtual bool AddHook(cIGZFrameworkHooks *hook);
	virtual bool RemoveHook(cIGZFrameworkHooks *hook);
	virtual bool AddToTick(cIGZSystemService *service);
	virtual bool RemoveFromTick(cIGZSystemService *service);
	virtual bool AddToOnIdle(cIGZSystemService *service);
	virtual bool RemoveFromOnIdle(cIGZSystemService *service);
	virtual int32_t GetOnIdleInterval() const;
	virtual void SetOnIdleInterval(int32_t idleFrameInterval);
	virtual void OnTick(uint32_t totalTickFrames);
	virtual void OnIdle();
	virtual bool IsTickEnabled() const;
	virtual void ToggleTick(bool toggle);
	virtual void Quit(int exitCode);
	virtual void AbortiveQuit(int exitCode);
	virtual cRZCmdLine *CommandLine();
	virtual bool IsInstall() const;
	virtual cIGZCOM *GetCOMObject();
	virtual FrameworkState GetState() const;
	virtual cIGZDebugStream *GetDebugStream();
	virtual cIGZDebugStream *DefaultDebugStream();
	virtual cIGZDebugStream *DebugStream();
	virtual void SetDebugStream(cIGZDebugStream *debugStream);
	virtual void SetDebugLevel(int32_t level);
	virtual int GetDebugLevel() const;
	virtual cIGZOStream *StdOut();
	virtual cIGZOStream *StdErr();
	virtual cIGZIStream *StdIn();
	virtual bool GetStream(int32_t streamNum, uint32_t iid, void **outPtr);
	virtual bool SetStream(int32_t streamNum, cIGZUnknown *stream);
	virtual void SetApplication(cIGZApp *app);
	virtual cIGZApp *Application() const;
	virtual void ReportException(const char *exceptionReport);
	virtual cRZExceptionNotification *ExceptionNotificationObj() const;

	static cIGZApp *mpApp;

protected:
	void ShutdownFramework();  // 0x0087A466
	bool ClearHooks();

	typedef std::list<cRZAutoRefCount<cIGZFrameworkHooks> > tHooksList;
	typedef std::list<cRZAutoRefCount<cIGZSystemService> > tServicesList;
	typedef std::hash_map<uint32_t, cRZAutoRefCount<cIGZSystemService> > tServicesIdMap;
	typedef std::multimap<int32_t, cRZAutoRefCount<cIGZSystemService> > tServicesPriorityMap;
public:
	cGZFramework();
	virtual cIGZFramework *AsIGZFramework();
	virtual HINSTANCE GetWindowsInstance();
	virtual HWND GetMainHWND();
	virtual void SetMainHWND(HWND hwnd);
	virtual ~cGZFramework();
	virtual bool PreAppInit();
	virtual bool AppInit();
	virtual bool PostAppInit();
	virtual bool PreAppShutdown();
	virtual bool AppShutdown();
	virtual bool PostAppShutdown();
	virtual void Slot47();
	virtual void Run();

	static bool sInit(const cRZCmdLine &cmdLine, bool inMainLoop);
	static bool sShutdown();
	static bool sRun();
	static void sReleaseStatics();
	static cGZFramework *mpFramework;        // 0x00B540AC
	static cGZFramework *mpSavedFramework;   // 0x00B540B0
	static int mnReturnCode;                 // 0x00B540A8

protected:
	void MakeSystemServiceListCopy(tServicesList &dest, bool reversePriority);
	void MakeHookListCopy(tHooksList &dest);
	bool HookPreFrameworkInit();
	bool HookPreAppInit();
	bool HookPostAppInit();
	bool HookPreAppShutdown();
	bool HookPostAppShutdown();
	bool HookPostSystemServiceShutdown();
	bool HookAbortiveQuit();
	bool ClearSystemServices();
	void ShutdownCOM();   // (name not known)
	void SetCommandLine(const cRZCmdLine &cmdLine);   // (name not known)

	tGZCOMMember com;                      // +0x08 cGZCOM
	uint32_t refCount;                     // +0x80
	tHooksList hooks;                      // +0x84
	tServicesPriorityMap servicesByPriority;  // +0x88
	tServicesIdMap servicesById;           // +0x94
	tServicesList activeIdleListeners;     // +0xA8
	tServicesList removedIdleListeners;    // +0xAC
	tServicesList activeTickListeners;     // +0xB0
	tServicesList removedTickListeners;    // +0xB4
	bool ticksEnabled;                     // +0xB8
	int32_t onIdleInterval;                // +0xBC
	uint32_t totalTickFrames;              // +0xC0
	uint32_t totalIdleFrames;              // +0xC4
	bool isInstall;                        // +0xC8
	FrameworkState state;                  // +0xCC
	uint8_t isServicePriorityMapLocked;    // +0xD0
	uint8_t isServiceIdMapLocked;          // +0xD1
	uint8_t isOnIdleListLocked;            // +0xD2
	uint8_t isOnTickListLocked;            // +0xD3
	uint8_t isHookListLocked;              // +0xD4
	int32_t pendingIdleFrames;             // +0xD8
	int32_t pendingTickFrames;             // +0xDC
	cRZCriticalSection criticalSection;    // +0xE0
	tCmdLineMember cmdLine;                // +0xE8 cRZCmdLine
	bool inMainLoop;                       // +0x124
	cIGZDebugStream *debugStream;          // +0x128
	cRZAutoRefCount<cIGZOStream> stdOut;   // +0x12C
	cRZAutoRefCount<cIGZOStream> stdErr;   // +0x130
	cRZAutoRefCount<cIGZIStream> stdIn;    // +0x134
	int debugLevel;                        // +0x138
	cRZExceptionNotification *exceptionNotification;  // +0x13C
	bool hasQuit;                          // +0x140
	int exitCode;                          // +0x144
	HINSTANCE windowsInstance;             // +0x148
	HWND mainHwnd;                         // +0x14C
};

// (the copy assignment is the implicit one, out of line at 0x0087AEA8)
class cIGZCmdLine : public cIGZUnknown
{
};

class cRZCmdLine : public cIGZCmdLine
{
protected:
	uint32_t refCount;
	std::vector<cRZString> arguments;
	cRZString fullText;
	cRZString emptyStr;
};

class cIGZUnknownEnumerator : public cIGZUnknown
{
public:
	virtual void Enumerate(cIGZUnknown *object, cIGZUnknown *context, uint32_t iid) = 0;
};

// (reversePriority: lowest priority first; the copies are made by appending an
// empty pointer and assigning the service to it)

// MATCH 0087957A cGZFramework::sRun
#pragma code_seg(".text$0087957A")
bool cGZFramework::sRun()
{
	cIGZApp *app = mpFramework->Application();
	mpFramework->state = (FrameworkState)7;
	if (!app->GZRun())
		mpFramework->Run();
	return mnReturnCode == 0;
}
#pragma code_seg()
