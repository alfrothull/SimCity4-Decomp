#ifndef SC4_CIGZCANVASMESSAGING_H
#define SC4_CIGZCANVASMESSAGING_H
// cIGZCanvasMessaging (IID 0x3AC7A210): 4 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZMessageServer2;

class cIGZCanvasMessaging : public cIGZUnknown
{
public:
	virtual cIGZMessageServer2 *MessageServer() const = 0;   // slot 3
};

#endif
