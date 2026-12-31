// flags: o1
// near miss: PostChangeMessage differs only in esi/edi swap (this vs message pointer)
// cGZThreadService (inferred name; clsid 0xE953DA68, interface 0xE953DA64,
// vtable 0x00ADA628, 0x30 bytes): a named background-thread service. The
// thread bookkeeping (running flag, stop request, wake-up event, the thread
// object and a lock) lives in a separate 0x20-byte state block (inferred name
// cThreadServiceState) at +0x2C. Slot meanings are partly unknown.
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZCriticalSection.h"
#include "cRZAutoRefCount.h"
#include "cIGZMessage2.h"
#include "cIGZMessageServer2.h"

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

class cIGZMessage2Standard : public cIGZMessage2
{
public:
	virtual bool GetHasData1() const = 0;
	virtual uint32_t GetData1() const = 0;
	virtual void *GetVoid1() const = 0;
	virtual void SetData1(uint32_t data) = 0;
	virtual void SetVoid1(void *data) = 0;
	virtual bool GetHasData2() const = 0;
	virtual uint32_t GetData2() const = 0;
	virtual void *GetVoid2() const = 0;
	virtual void SetData2(uint32_t data) = 0;
	virtual void SetVoid2(void *data) = 0;
	virtual bool GetHasData3() const = 0;
	virtual uint32_t GetData3() const = 0;
	virtual void *GetVoid3() const = 0;
	virtual void SetData3(uint32_t data) = 0;
	virtual void SetVoid3(void *data) = 0;
	virtual bool GetHasData4() const = 0;
	virtual uint32_t GetData4() const = 0;
	virtual void *GetVoid4() const = 0;
	virtual void SetData4(uint32_t data) = 0;
	virtual void SetVoid4(void *data) = 0;
	virtual bool GetHasString() const = 0;
	virtual bool GetString(uint32_t iid, void **outPtr) = 0;
	virtual void SetString(cIGZString *str) = 0;
};
class cRZMessage2Standard : public cIGZMessage2Standard
{
public:
	static void *operator new(unsigned int size);   // 0x009133DA
	cRZMessage2Standard();                          // 0x009134D6
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType() const;
	virtual void SetType(uint32_t type);
	virtual bool operator==(cIGZMessage2 const &other) const;
	virtual bool operator<(cIGZMessage2 const &other) const;
	virtual bool GetHasData1() const;
	virtual uint32_t GetData1() const;
	virtual void *GetVoid1() const;
	virtual void SetData1(uint32_t data);
	virtual void SetVoid1(void *data);
	virtual bool GetHasData2() const;
	virtual uint32_t GetData2() const;
	virtual void *GetVoid2() const;
	virtual void SetData2(uint32_t data);
	virtual void SetVoid2(void *data);
	virtual bool GetHasData3() const;
	virtual uint32_t GetData3() const;
	virtual void *GetVoid3() const;
	virtual void SetData3(uint32_t data);
	virtual void SetVoid3(void *data);
	virtual bool GetHasData4() const;
	virtual uint32_t GetData4() const;
	virtual void *GetVoid4() const;
	virtual void SetData4(uint32_t data);
	virtual void SetVoid4(void *data);
	virtual bool GetHasString() const;
	virtual bool GetString(uint32_t iid, void **outPtr);
	virtual void SetString(cIGZString *str);
	uint8_t data[0x2C - 4];
};
template <class T> class cRZAutoRefCountU
{
public:
	cRZAutoRefCountU(T *q);   // 0x004F20C0 (out of line; game code)
	T *p;
};
class cIGZMessageTarget2;
cIGZMessageServer2 *GetMessageServer2();   // 0x00913BC3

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

// Adds a reference to a new object and returns it; the caller releases it.
__forceinline cIGZMessage2 *AddReference_009851F9(cIGZMessage2 *object)
{
	cRZAutoRefCountU<cIGZMessage2> reference(object);
	return reference.p;
}

#pragma code_seg(".text$009851F9")
bool cGZThreadService::PostChangeMessage()
{
	state->lock.Lock();
	cIGZMessageServer2 *server = GetMessageServer2();
	if (server)
	{
		cIGZMessage2Standard *standard = static_cast<cIGZMessage2Standard *>(AddReference_009851F9(new cRZMessage2Standard));
		standard->SetType(0x6AE76406);
		standard->SetData1(field28);
		standard->SetString(new cRZString(name, 0, (uint32_t)-1));
		if (owner.p)
			server->GeneralMessagePostToTarget(standard, reinterpret_cast<cIGZMessageTarget2 *>(owner.p));
		else
			server->MessagePost(standard, false);
		standard->Release();
	}
	state->lock.Unlock();
	return false;
}

#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
