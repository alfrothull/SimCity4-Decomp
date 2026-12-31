#ifndef SC4_CISC4NEIGHBORCONNECTION_H
#define SC4_CISC4NEIGHBORCONNECTION_H
// cISC4NeighborConnection: 15 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cISC4RegionalCity;
class cISC4TrafficSource;
class cISCPropertyHolder;

class cISC4NeighborConnection : public cIGZUnknown
{
public:
	virtual cISCPropertyHolder *AsISCPropertyHolder() = 0;   // slot 3
	virtual cISC4TrafficSource *AsTrafficSource() = 0;
	virtual int32_t GetType() const = 0;
	virtual void GetConnectionCell(int32_t &cellX, int32_t &cellZ) const = 0;
	virtual bool GetConnectionInnerCell(int32_t &cellX, int32_t &cellZ) const = 0;
	virtual void GetRegionCellOnOtherSideOfConnection(int32_t &cellX, int32_t &cellZ) const = 0;
	virtual cISC4RegionalCity *GetCityOnOtherSideOfConnection() const = 0;
	virtual void Repair(cISC4RegionalCity *pCity) = 0;   // slot 10
	virtual bool GetVisitedThisCycle() const = 0;
	virtual void SetVisitedThisCycle(bool visited) = 0;
	virtual bool GetIsActive() const = 0;
	virtual void SetIsActive(bool active) = 0;
};

#endif
