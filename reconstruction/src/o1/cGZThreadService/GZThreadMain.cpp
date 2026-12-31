// flags: o1
// cGZThreadService (inferred name; clsid 0xE953DA68, interface 0xE953DA64,
// vtable 0x00ADA628, 0x30 bytes): a named background-thread service. The
// thread bookkeeping (running flag, stop request, wake-up event, the thread
// object and a lock) lives in a separate 0x20-byte state block (inferred name
// cThreadServiceState) at +0x2C. Slot meanings are partly unknown.
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZAutoRefCount.h"

class cIGZCriticalSection
{
public:
	virtual uint32_t Release() = 0;
	virtual uint32_t Lock() = 0;
	virtual uint32_t Unlock() = 0;
	virtual uint32_t TryLock() = 0;
	virtual uint32_t IsValid() = 0;
	virtual uint32_t IsLocked() = 0;
};

class cRZCriticalSection : public cIGZCriticalSection
{
public:
	cRZCriticalSection();
	virtual ~cRZCriticalSection();
	virtual uint32_t Release();
	virtual uint32_t Lock();
	virtual uint32_t Unlock();
	virtual uint32_t TryLock();
	virtual uint32_t IsValid();
	virtual uint32_t IsLocked();
protected:
	virtual uint32_t GetCriticalSectionHandle(void *handleOut);
private:
	void *data;
};

class cRZThreadObj
{
public:
	cRZThreadObj();
	virtual ~cRZThreadObj();
	virtual void SetRunnable(void *runnable);
	virtual int Create(void *function, void *argument);
	virtual uint32_t Slot3();
	virtual void Wait();
	virtual void Start();
	virtual void Slot6();
	virtual void Signal();
	virtual void Join(int timeout);
	virtual uint32_t Slot9();
	virtual uint32_t Slot10();
	virtual int IsRunning();
	virtual void Slot12();
	virtual uint32_t Slot13();
	virtual void Slot14();
	virtual void GetThreadId(uint32_t *out);
	virtual void Slot16();
private:
	void *data;
};

extern "C" __declspec(dllimport) void *__stdcall FindFirstChangeNotificationA(const char *path, int subtree, uint32_t filter);
extern "C" __declspec(dllimport) int __stdcall FindNextChangeNotification(void *handle);
extern "C" __declspec(dllimport) int __stdcall FindCloseChangeNotification(void *handle);
extern "C" __declspec(dllimport) void *__stdcall CreateEventA(void *attributes, int manualReset, int initialState, const char *name);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *handle);
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForMultipleObjects(uint32_t count, void *const *handles, int waitAll, uint32_t milliseconds);

class cThreadServiceState
{
public:
	cThreadServiceState();    // 0x00984FA0
	~cThreadServiceState();   // 0x00984FC4

	bool running;             // +0x00
	void *changeHandle;       // +0x04
	void *wakeEvent;          // +0x08
	cRZThreadObj thread;      // +0x0C
	bool stopRequested;       // +0x14
	cRZCriticalSection lock;  // +0x18
};

class cGZThreadService
{
public:
	cGZThreadService();   // 0x00985148

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual uint32_t Slot3();
	virtual void Slot4();
	virtual bool Shutdown();
	virtual bool Start();
	virtual bool Stop();
	virtual void Slot8();
	virtual void SetField28(uint32_t value);
	virtual void Configure(cIGZString const &name, uint32_t first, uint32_t second);
	virtual bool IsRunning();
	virtual bool GetName(cIGZString &out);
	virtual uint32_t Slot13();
	virtual ~cGZThreadService();   // 0x0098518D

	bool PostChangeMessage();                          // 0x009851F9
	static unsigned __stdcall ThreadMain(void *service);   // 0x009852AF

protected:
	uint32_t refCount;                          // +0x04
	cRZString name;                             // +0x08
	uint32_t field1C;                           // +0x1C
	uint32_t field20;                           // +0x20
	cRZAutoRefCount<cIGZUnknown> owner;         // +0x24
	uint32_t field28;                           // +0x28
	cThreadServiceState *state;                 // +0x2C
};

#pragma code_seg(".text$009852AF")
unsigned __stdcall cGZThreadService::ThreadMain(void *arg)
{
	cGZThreadService *service = static_cast<cGZThreadService *>(arg);
	cThreadServiceState *st = service->state;
	uint32_t flags = service->Slot3();
	bool oneShot = ((flags >> 1) & 1) != 0;
	int subtree = flags & 1;
	uint32_t bits = service->Slot13();
	uint32_t filter = 0;
	int result = -1;
	cRZString path;
	if (bits & 1)
		filter = 1;
	if (bits & 2)
		filter |= 2;
	if (bits & 4)
		filter |= 4;
	if (bits & 8)
		filter |= 8;
	if (bits & 0x10)
		filter |= 0x10;
	if (bits & 0x20)
		filter |= 0x100;
	service->GetName(path);
	if (bits != 0 && !path.empty())
	{
		void *found = FindFirstChangeNotificationA(path.c_str(), subtree, filter);
		void **handles = &st->changeHandle;
		*handles = found;
		if (found != (void *)-1)
		{
			if (!st->stopRequested)
			{
				if (st->wakeEvent == 0)
					st->wakeEvent = CreateEventA(0, 1, 0, 0);
				if (WaitForMultipleObjects(2, handles, 0, (uint32_t)-1) == 0)
				{
					service->PostChangeMessage();
					if (!oneShot)
					{
						while (!st->stopRequested)
						{
							if (!FindNextChangeNotification(*handles))
								break;
							if (WaitForMultipleObjects(2, handles, 0, (uint32_t)-1) != 0)
								break;
							service->PostChangeMessage();
						}
					}
				}
			}
			if (*handles)
			{
				FindCloseChangeNotification(*handles);
				*handles = 0;
			}
			if (st->wakeEvent)
			{
				CloseHandle(st->wakeEvent);
				st->wakeEvent = 0;
			}
			result = 0;
		}
	}
	st->running = false;
	return result;
}

#pragma code_seg()
