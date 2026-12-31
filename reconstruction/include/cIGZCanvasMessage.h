#ifndef SC4_CIGZCANVASMESSAGE_H
#define SC4_CIGZCANVASMESSAGE_H
// cIGZCanvasMessage (IID 0xDA1062FA): 10 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "cIGZMessage2.h"

class cIGZCanvasMessage : public cIGZMessage2
{
public:
	virtual void Initialize(int32_t dwCanvasEventID) = 0;   // slot 8
	virtual int32_t EventType() const = 0;
};

#endif
