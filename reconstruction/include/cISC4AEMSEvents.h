#ifndef SC4_CISC4AEMSEVENTS_H
#define SC4_CISC4AEMSEVENTS_H
// cISC4AEMSEvents (IID 0x8C1FAEB7): 10 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cISCPropertyHolder;
class SC4Percentage;

class cISC4AEMSEvents : public cIGZUnknown
{
public:
	virtual bool LoadSoundBank(const cISCPropertyHolder *propertyHolder, uint32_t propertyID) = 0;   // slot 3
	virtual bool UnloadSoundBank(const cISCPropertyHolder *propertyHolder, uint32_t propertyID) = 0;
	virtual bool StartSound(int32_t type) = 0;
	virtual bool EndSound(int32_t type) = 0;
	virtual bool SetParamVelocity(SC4Percentage velocity) = 0;
	virtual bool SetParamThrottle(SC4Percentage throttle) = 0;
	virtual bool SetParamWobble(SC4Percentage wobble) = 0;
};

#endif
