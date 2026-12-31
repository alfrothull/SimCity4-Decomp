#ifndef SC4_CIGZFRAMEWORK_H
#define SC4_CIGZFRAMEWORK_H
// cIGZFramework: 40 slots. Names and order: gzcom-dll, which spells it cIGZFrameWork (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZApp;
class cIGZCmdLine;
class cIGZCOM;
class cIGZExceptionNotification;
class cIGZFrameworkHooks;
class cIGZIStream;
class cIGZOStream;
class cIGZSystemService;
class cIGZUnknown;

class cIGZFramework : public cIGZUnknown
{
public:
	virtual bool AddSystemService(cIGZSystemService *pService) = 0;   // slot 3
	virtual bool RemoveSystemService(cIGZSystemService *pService) = 0;
	virtual bool GetSystemService(uint32_t srvid, uint32_t riid, void **ppService) = 0;
	virtual bool EnumSystemServices(void *enumerator, cIGZUnknown *pUnknown, uint32_t dwUnknown) = 0;
	virtual bool AddHook(cIGZFrameworkHooks *pHooks) = 0;
	virtual bool RemoveHook(cIGZFrameworkHooks *pHooks) = 0;
	virtual bool AddToTick(cIGZSystemService *pService) = 0;
	virtual bool RemoveFromTick(cIGZSystemService *pService) = 0;   // slot 10
	virtual bool AddToOnIdle(cIGZSystemService *pService) = 0;
	virtual bool RemoveFromOnIdle(cIGZSystemService *pService) = 0;
	virtual int32_t GetOnIdleInterval() = 0;
	virtual void SetOnIdleInterval(int32_t nInterval) = 0;   // 0x0087944F sets no result; gzcom-dll has bool
	virtual bool OnTick(uint32_t dwTimeElapsed) = 0;
	virtual bool OnIdle() = 0;
	virtual bool IsTickEnabled() = 0;
	virtual void ToggleTick(bool bTick) = 0;
	virtual void Quit(int32_t nQuitReason) = 0;
	virtual void AbortiveQuit(int32_t nQuitReason) = 0;   // slot 20
	virtual cIGZCmdLine *CommandLine() = 0;
	virtual bool IsInstall() = 0;
	virtual cIGZCOM *GetCOMObject() = 0;
	virtual int32_t GetState() = 0;
	virtual void *GetDebugStream() = 0;
	virtual int32_t DefaultDebugStream() = 0;
	virtual int32_t DebugStream() = 0;
	virtual void SetDebugStream(void *pIGZDebugStream) = 0;   // 0x008794BF sets no result; gzcom-dll has bool
	virtual bool SetDebugLevel(int32_t nLevel) = 0;
	virtual int32_t GetDebugLevel() = 0;   // slot 30
	virtual cIGZOStream *StdOut() = 0;
	virtual cIGZOStream *StdErr() = 0;
	virtual cIGZIStream *StdIn() = 0;
	virtual bool GetStream(int32_t type, uint32_t riid, void **ppvObj) = 0;
	virtual bool SetStream(int32_t type, cIGZUnknown *pUnknown) = 0;
	virtual bool SetApplication(cIGZApp *const pIGZApp) = 0;
	virtual cIGZApp *const Application() = 0;
	virtual void ReportException(const char *szExcText) = 0;
	virtual cIGZExceptionNotification *ExceptionNotificationObj() = 0;
};

#endif

