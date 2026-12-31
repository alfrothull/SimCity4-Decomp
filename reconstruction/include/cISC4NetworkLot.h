#ifndef SC4_CISC4NETWORKLOT_H
#define SC4_CISC4NETWORKLOT_H
// cISC4NetworkLot: 6 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include <vector>
#include "gzcom.h"

class cISC4NetworkOccupant;
class cSC4LotConfigurationObject;

class cISC4NetworkLot : public cIGZUnknown
{
public:
	virtual cISC4NetworkOccupant *GetNetworkOccupant() const = 0;   // slot 3
	virtual uint32_t GetLotConfigurationObjectCount() = 0;
	virtual std::vector<cSC4LotConfigurationObject> *GetLotConfigurationObjectArray() = 0;
};

#endif
