#include <string.h>
#include <string>

#include <list>
#include "cRZString.h"
#include "cRZCriticalSection.h"
#include "cIGZMessageTarget.h"

struct hostent_0081E400
{
	char *h_name;
	char **h_aliases;
	short h_addrtype;
	short h_length;
	char **h_addr_list;
};
hostent_0081E400 *__stdcall SKT_gethostbyname_0081E400(const char *name);   // 0x00823EF4
int __stdcall SKT_WSAGetLastError_0081E400();                      // 0x00823EFA

struct CachedAddress_0081E400
{
	uint32_t address;
	uint32_t lifetime;
	uint32_t added;
};

class cRZNameLookup_0081E400
{
public:
	enum { kLookupFailed = 0, kLookupDone = 1, kLookupPending = 2 };

	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c();   // called when a lookup is queued (vfn_0x10_0081E400 when it is finished)
	virtual void vfn_0x10_0081E400();

	int DoLookup(const cRZString *name, uint32_t *id, cIGZMessageTarget *target, uint32_t *address);

	static bool GetNameFromCache_0081E400(const cRZString *name, CachedAddress_0081E400 *cached);              // 0x0081DCB0
	static bool AddNameToCache_0081E400(cRZString *name, uint32_t address, uint32_t lifetime);        // 0x0081E020
};

struct cRZNameLookupEntry_0081E400
{
	cRZNameLookup_0081E400 *owner;
	uint32_t id;
	cRZString name;
	uint32_t field_0x1c;
	cIGZMessageTarget *target;
	uint32_t field_0x24;
	uint32_t field_0x28;
};

bool IsNumericAddress_0081E400(const char *name);     // 0x0081E720
uint32_t ParseAddress_0081E400(const char *name);     // 0x0081E6D0
void WakeLookupThread_0081E400();                     // 0x0081E350

extern cRZCriticalSection DAT_00b4fe14_0081E400;
extern std::list<cRZNameLookupEntry_0081E400> DAT_00b4fe2c_0081E400;   // the queue of the lookup threads
extern uint32_t DAT_00b4fdb4_0081E400;                        // last lookup ID

#pragma code_seg(".text$0081E400")
int cRZNameLookup_0081E400::DoLookup(const cRZString *name, uint32_t *id, cIGZMessageTarget *target, uint32_t *address)
{
	const char *hostName = name->c_str();
	if (IsNumericAddress_0081E400(hostName))
	{
		uint32_t parsed = ParseAddress_0081E400(hostName);
		if (address)
			*address = parsed;
		DAT_00b4fe14_0081E400.Lock();
		uint32_t newID = ++DAT_00b4fdb4_0081E400;
		if (id)
			*id = newID;
		DAT_00b4fe14_0081E400.Unlock();
		return parsed != 0;
	}

	// the cached address shares its stack slot with the string of the lookup below
	{
		DAT_00b4fe14_0081E400.Lock();
		CachedAddress_0081E400 cached;
		if (GetNameFromCache_0081E400(name, &cached))
		{
			if (address)
				*address = cached.address;
			uint32_t newID = ++DAT_00b4fdb4_0081E400;
			if (id)
				*id = newID;
			DAT_00b4fe14_0081E400.Unlock();
			return kLookupDone;
		}
		DAT_00b4fe14_0081E400.Unlock();
	}

	if (target == 0)
	{
		hostent_0081E400 *host = SKT_gethostbyname_0081E400(hostName);
		if (host)
		{
			uint32_t resolved = *reinterpret_cast<uint32_t *>(host->h_addr_list[0]);
			if (address)
				*address = resolved;
			DAT_00b4fe14_0081E400.Lock();
			uint32_t newID = ++DAT_00b4fdb4_0081E400;
			if (id)
				*id = newID;
			DAT_00b4fe14_0081E400.Unlock();
			cRZString key(*name);
			AddNameToCache_0081E400(&key, resolved, 0);
			return kLookupDone;
		}
		if (address)
			*address = 0;
		SKT_WSAGetLastError_0081E400();
		return kLookupFailed;
	}

	DAT_00b4fe14_0081E400.Lock();
	uint32_t newID = ++DAT_00b4fdb4_0081E400;
	if (id)
		*id = newID;
	cRZNameLookupEntry_0081E400 entry;
	entry.owner = this;
	entry.id = DAT_00b4fdb4_0081E400;
	entry.name = *name;
	entry.field_0x1c = 0;
	entry.target = target;
	entry.field_0x24 = 0;
	entry.field_0x28 = static_cast<uint32_t>(-1);
	entry.owner->vfn_0x0c();
	entry.target->AddRef();
	DAT_00b4fe2c_0081E400.push_back(entry);
	WakeLookupThread_0081E400();
	DAT_00b4fe14_0081E400.Unlock();
	return kLookupPending;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
