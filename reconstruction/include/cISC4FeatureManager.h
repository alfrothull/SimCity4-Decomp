#ifndef SC4_CISC4FEATUREMANAGER_H
#define SC4_CISC4FEATUREMANAGER_H
// cISC4FeatureManager: 8 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cISC4FeatureManager : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool IsFeatureEnabled(uint32_t dwFeatureID) = 0;
	virtual bool IsExpansionPackInstalled(uint32_t dwEPID) = 0;
	virtual uint32_t GetCurrentExpansionPack() = 0;
};

#endif
