#ifndef SC4_CISC4NETWORKLOTCONFIGURATION_H
#define SC4_CISC4NETWORKLOTCONFIGURATION_H
// cISC4NetworkLotConfiguration: 7 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// Not compared with the program: no vtable of a class that implements it is known.
#include <vector>
#include "gzcom.h"

class cIGZString;
class cSC4LotConfigurationObject;

class cISC4NetworkLotConfiguration : public cIGZUnknown
{
public:
	virtual std::vector<cSC4LotConfigurationObject> *GetObjectArray() const = 0;   // slot 3
	virtual uint32_t GetID() const = 0;
	virtual void GetName(cIGZString &name) const = 0;
	virtual uint32_t GetNetworkPieceId() const = 0;
};

#endif
