#ifndef SC4_CIGZPERSISTRESOURCEKEYFILTER_H
#define SC4_CIGZPERSISTRESOURCEKEYFILTER_H
// cIGZPersistResourceKeyFilter (IID 0x8865CD89): 4 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

struct cGZPersistResourceKey;

class cIGZPersistResourceKeyFilter : public cIGZUnknown
{
public:
	virtual bool IsKeyIncluded(const cGZPersistResourceKey &key) = 0;   // slot 3
};

#endif
