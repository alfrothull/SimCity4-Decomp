#ifndef SC4_CGZPERSISTRESOURCEKEY_H
#define SC4_CGZPERSISTRESOURCEKEY_H
// cGZPersistResourceKey: type, group and instance of a resource.
#include "gzcom.h"

struct cGZPersistResourceKey
{
	cGZPersistResourceKey() : type(0), group(0), instance(0) {}   // 0x00932170 where it is not inlined
	cGZPersistResourceKey(uint32_t type, uint32_t group, uint32_t instance) : type(type), group(group), instance(instance) {}
	cGZPersistResourceKey(const cGZPersistResourceKey &other) : type(other.type), group(other.group), instance(other.instance) {}

	cGZPersistResourceKey &operator=(const cGZPersistResourceKey &other)
	{
		type = other.type;
		group = other.group;
		instance = other.instance;
		return *this;
	}
	bool operator==(const cGZPersistResourceKey &other) const;   // 0x00431180
	bool operator<(const cGZPersistResourceKey &other) const;    // 0x00662810

	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

#endif
