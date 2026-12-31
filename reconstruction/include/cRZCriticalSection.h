#ifndef SC4_CRZCRITICALSECTION_H
#define SC4_CRZCRITICALSECTION_H
// cIGZCriticalSection (6 slots, not over cIGZUnknown), cRZCriticalSection and cRZCriticalSectionHolder, which locks for its lifetime.
// Slots and names: work/gx/classtables (vtable 0x00AD1EF4).
#include "gzcom.h"

struct CriticalSectionPlatformData;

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
	cRZCriticalSection();   // 0x00930B91
	virtual ~cRZCriticalSection();   // 0x00930B02
	virtual uint32_t Release();
	virtual uint32_t Lock();   // 0x00930B35
	virtual uint32_t Unlock();   // 0x00930B6D
	virtual uint32_t TryLock();
	virtual uint32_t IsValid();
	virtual uint32_t IsLocked();   // 0x00930B2E, the lock count
protected:
	virtual uint32_t GetCriticalSectionHandle(void *handleOut);
private:
	CriticalSectionPlatformData *data;   // the CRITICAL_SECTION and the lock count (RZCriticalSection.cpp)
};

// The constructor stores the vtable 0x00A8ED58; a destructor that is expanded inline does not store it again.
class __declspec(novtable) cRZCriticalSectionHolder
{
public:
	cRZCriticalSectionHolder(cRZCriticalSection &ref);   // 0x0048C9F0
	virtual ~cRZCriticalSectionHolder() { criticalSection.Unlock(); }
private:
	cRZCriticalSection &criticalSection;
};

#endif
