#ifndef SC4_CIGZALLOCATORSERVICE_H
#define SC4_CIGZALLOCATORSERVICE_H
// cIGZAllocatorService: 6 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZAllocatorService : public cIGZUnknown
{
public:
	virtual void *Allocate(uint32_t dwSize) = 0;   // slot 3
	virtual bool Deallocate(void *pData) = 0;
	virtual void *Reallocate(void *pData, uint32_t dwNewSize) = 0;
};

#endif
