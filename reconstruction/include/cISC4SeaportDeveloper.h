#ifndef SC4_CISC4SEAPORTDEVELOPER_H
#define SC4_CISC4SEAPORTDEVELOPER_H
// cISC4SeaportDeveloper: 17 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "cISC4PortDeveloper.h"

class cISC4Lot;

class cISC4SeaportDeveloper : public cISC4PortDeveloper
{
public:
	virtual cISC4PortDeveloper *AsISC4PortDeveloper() = 0;   // slot 10
	virtual uint32_t GetNumSeaports() = 0;
	virtual bool GetSeaportUsageValues(cISC4Lot *pLot, uint32_t &usage, uint32_t &capacity) = 0;
	virtual uint32_t GetNumSeaportTrips() = 0;
	virtual int64_t GetMaintenanceCost(cISC4Lot *pLot) = 0;
	virtual bool CityHasSea() = 0;
	virtual uint8_t GetCellSeaAccess(uint32_t cellX, uint32_t cellZ) = 0;
};

#endif
