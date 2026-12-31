#ifndef SC4_CIGZMOUSEMESSAGE_H
#define SC4_CIGZMOUSEMESSAGE_H
// cIGZMouseMessage (IID 0x1A0C615F): 13 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "cIGZMessage2.h"

struct cRZPoint;

class cIGZMouseMessage : public cIGZMessage2
{
public:
	virtual void Initialize(int32_t dwMouseEventID, const cRZPoint &sPosition, uint32_t dwKeyFlags, int32_t lWheelDelta) = 0;   // slot 8
	virtual int32_t EventType() const = 0;
	virtual cRZPoint Position() const = 0;   // slot 10
	virtual int32_t WheelDelta() const = 0;
	virtual uint32_t KeyFlags() const = 0;
};

#endif
