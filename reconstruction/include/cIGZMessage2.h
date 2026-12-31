#ifndef SC4_CIGZMESSAGE2_H
#define SC4_CIGZMESSAGE2_H
// cIGZMessage2: 8 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZMessage2 : public cIGZUnknown
{
public:
	virtual bool Create(uint32_t dwTypeIID, void **ppUnknown) const = 0;   // slot 3
	virtual uint32_t GetType() const = 0;
	virtual void SetType(uint32_t dwType) = 0;
	virtual bool operator==(const cIGZMessage2 &msgOther) const = 0;
	virtual bool operator<(const cIGZMessage2 &msgOther) const = 0;
};

#endif
