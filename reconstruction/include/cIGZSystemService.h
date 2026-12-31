#ifndef SC4_CIGZSYSTEMSERVICE_H
#define SC4_CIGZSYSTEMSERVICE_H
// cIGZSystemService (IID 0x287FB697): 13 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZSystemService : public cIGZUnknown
{
public:
	virtual uint32_t GetServiceID() = 0;   // slot 3
	virtual void SetServiceID(uint32_t dwServiceId) = 0;
	virtual int32_t GetServicePriority() = 0;
	virtual bool IsServiceRunning() = 0;
	virtual void SetServiceRunning(bool bRunning) = 0;
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool OnTick(uint32_t unknown1) = 0;   // slot 10
	virtual bool OnIdle(uint32_t unknown1) = 0;
	virtual int32_t GetServiceTickPriority() = 0;
};

#endif

