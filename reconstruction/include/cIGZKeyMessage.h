#ifndef SC4_CIGZKEYMESSAGE_H
#define SC4_CIGZKEYMESSAGE_H
// cIGZKeyMessage (IID 0x1A104742): 13 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "cIGZMessage2.h"

class cIGZKeyMessage : public cIGZMessage2
{
public:
	virtual void Initialize(int32_t dwKeyEventID, uint32_t dwKey, uint32_t dwKeyFlags, uint32_t dwRepeatCount) = 0;   // slot 8
	virtual int32_t EventType() = 0;
	virtual uint32_t Key() = 0;   // slot 10
	virtual uint32_t KeyFlags() = 0;
	virtual uint32_t RepeatCount() = 0;
};

#endif
