#ifndef SC4_CIGZMESSAGETARGET2_H
#define SC4_CIGZMESSAGETARGET2_H
// cIGZMessageTarget2: 4 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZMessage2;

class cIGZMessageTarget2 : public cIGZUnknown
{
public:
	virtual bool DoMessage(cIGZMessage2 *pMessage) = 0;   // slot 3
};

#endif
