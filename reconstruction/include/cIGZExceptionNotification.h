#ifndef SC4_CIGZEXCEPTIONNOTIFICATION_H
#define SC4_CIGZEXCEPTIONNOTIFICATION_H
// cIGZExceptionNotification: 4 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZExceptionNotification : public cIGZUnknown
{
public:
	virtual bool Notify(const char *szModule, int32_t nLine) = 0;   // slot 3
};

#endif
