#ifndef SC4_CISC4PORTDEVELOPER_H
#define SC4_CISC4PORTDEVELOPER_H
// cISC4PortDeveloper: 10 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include <vector>
#include "gzcom.h"

class cISC4Lot;
class SC4Percentage;
template <class T> struct SC4Point;

class cISC4PortDeveloper : public cIGZUnknown
{
public:
	class ePortSize;
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual SC4Percentage GetAvgEfficiency() = 0;
	virtual uint32_t GetSimulatorType() = 0;
	virtual bool GetLeastEfficientPort(SC4Percentage &, SC4Point<int32_t> &) = 0;
	virtual void GetAllPortLots(std::vector<cISC4Lot *> &) = 0;
	virtual uint32_t GetNumPorts(int32_t portSizeFlags, int32_t growthStages) = 0;
};

#endif
