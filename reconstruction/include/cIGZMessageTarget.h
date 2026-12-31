#ifndef SC4_CIGZMESSAGETARGET_H
#define SC4_CIGZMESSAGETARGET_H
// cIGZMessageTarget (IID 0xE98B2F57): 4 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

struct cGZMessage;

class cIGZMessageTarget : public cIGZUnknown
{
public:
	virtual bool DoMessage(cGZMessage &sMessage) = 0;   // slot 3
};

#endif
