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
	virtual void Slot3();
	virtual void Wait();
	virtual void Start();
	virtual void Slot6();
	virtual void Signal();
	virtual void Join(int timeout);
	virtual uint32_t Slot9();
	virtual uint32_t Slot10();
	virtual int IsRunning();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void GetThreadId(uint32_t *out);
	virtual void Slot16();
private:
	void *data;
};

class cThreadServiceState
{
public:
	cThreadServiceState();    // 0x00984FA0
	~cThreadServiceState();   // 0x00984FC4

	bool running;             // +0x00
	uint32_t field04;         // +0x04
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
	virtual void Slot3();
	virtual void Slot4();
	virtual bool Shutdown();
	virtual bool Start();
	virtual bool Stop();
	virtual void SetOwner(cIGZUnknown *newOwner);   // slot 8 (name inferred; was Slot8)
	virtual void SetField28(uint32_t value);
	virtual void Configure(cIGZString const &name, uint32_t first, uint32_t second);
	virtual bool IsRunning();
	virtual bool GetName(cIGZString &out);
	virtual void Slot13();
	virtual ~cGZThreadService();   // 0x0098518D

	static void __cdecl ThreadMain(void *service);   // 0x009852AF

protected:
	uint32_t refCount;                          // +0x04
	cRZString name;                             // +0x08
	uint32_t field1C;                           // +0x1C
	uint32_t field20;                           // +0x20
	cRZAutoRefCount<cIGZUnknown> owner;         // +0x24
	uint32_t field28;                           // +0x28
	cThreadServiceState *state;                 // +0x2C
};

#pragma code_seg(".text$00985140")
void cGZThreadService::SetOwner(cIGZUnknown *newOwner)
{
	owner = newOwner;
}
#pragma code_seg()
