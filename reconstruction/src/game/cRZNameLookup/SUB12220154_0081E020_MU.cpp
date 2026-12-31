#include <map>
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include <time.h>
#include "cRZString.h"
#include "cRZCriticalSection.h"
struct CachedAddress_0081E020
{
	CachedAddress_0081E020(uint32_t a, uint32_t l) : address(a), lifetime(l), added(time(0)) {}
	uint32_t address;
	uint32_t lifetime;
	time_t added;
};
typedef std::map<cRZString, CachedAddress_0081E020> NameCache_0081E020;
extern cRZCriticalSection gNameCacheLock_0081E020;   // 0xB4FE14
extern NameCache_0081E020 gNameCache_0081E020;                // 0xB4FE4C
class cRZNameLookup_0081E020
{
public:
	static bool AddNameToCache(cRZString *name, uint32_t address, uint32_t lifetime);
};
#pragma code_seg(".text$0081E020")
bool cRZNameLookup_0081E020::AddNameToCache(cRZString *name, uint32_t address, uint32_t lifetime)
{
	if (lifetime == 0)
		lifetime = 1800;
	name->MakeLower();
	gNameCacheLock_0081E020.Lock();
	NameCache_0081E020::iterator found = gNameCache_0081E020.find(*name);
	if (found == gNameCache_0081E020.end())
	{
		gNameCache_0081E020.insert(NameCache_0081E020::value_type(*name, CachedAddress_0081E020(address, lifetime)));
	}
	else
	{
		(*found).second.address = address;
		(*found).second.lifetime = lifetime;
		(*found).second.added = time(0);
	}
	gNameCacheLock_0081E020.Unlock();
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
