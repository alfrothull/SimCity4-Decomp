#ifndef SC4_CIGZPERSISTRESOURCEKEYLIST_H
#define SC4_CIGZPERSISTRESOURCEKEYLIST_H
// cIGZPersistResourceKeyList (IID 0x656B8F12): 11 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

struct cGZPersistResourceKey;

class cIGZPersistResourceKeyList : public cIGZUnknown
{
public:
	typedef void (*EnumKeysFunctionPtr)(const cGZPersistResourceKey &key, void *pContext);

	virtual bool Insert(const cGZPersistResourceKey &key) = 0;   // slot 4
	virtual bool Insert(const cIGZPersistResourceKeyList &list) = 0;   // slot 3
	virtual bool Erase(const cGZPersistResourceKey &key) = 0;
	virtual bool EraseAll() = 0;
	virtual void EnumKeys(EnumKeysFunctionPtr pCallback, void *pContext) const = 0;
	virtual bool IsPresent(const cGZPersistResourceKey &key) const = 0;
	virtual uint32_t Size() const = 0;
	virtual const cGZPersistResourceKey &GetKey(uint32_t index) const = 0;   // slot 10
};

#endif
