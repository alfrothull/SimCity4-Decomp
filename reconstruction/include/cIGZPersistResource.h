#ifndef SC4_CIGZPERSISTRESOURCE_H
#define SC4_CIGZPERSISTRESOURCE_H
// cIGZPersistResource (IID 0x456B8F1D): 12 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

struct cGZPersistResourceKey;

class cIGZPersistResource : public cIGZUnknown
{
public:
	virtual cGZPersistResourceKey GetKey() const = 0;   // slot 3; by value: the Mac build has no argument
	virtual bool SetKey(const cGZPersistResourceKey &key) = 0;
	virtual uint32_t GetType() const = 0;
	virtual uint32_t GetGroup() const = 0;
	virtual uint32_t GetInstance() const = 0;
	virtual bool SetType(uint32_t type) = 0;
	virtual bool SetGroup(uint32_t group) = 0;
	virtual bool SetInstance(uint32_t instance) = 0;   // slot 10
	virtual uint32_t GetRefCount() const = 0;
};

#endif
