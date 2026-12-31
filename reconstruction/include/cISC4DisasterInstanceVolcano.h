#ifndef SC4_CISC4DISASTERINSTANCEVOLCANO_H
#define SC4_CISC4DISASTERINSTANCEVOLCANO_H
// cISC4DisasterInstanceVolcano: 9 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slot 6 is not the one of gzcom-dll: the program returns something else, or nothing.
#include "gzcom.h"

class cISC4DisasterInstance;
struct cRZPoint;

class cISC4DisasterInstanceVolcano : public cIGZUnknown
{
public:
	virtual cISC4DisasterInstance *AsISC4DisasterInstance() = 0;   // slot 3
	virtual cISC4DisasterInstance *AsISC4DisasterInstance2() = 0;
	virtual bool SetLocation(const cRZPoint &location) = 0;
	virtual float GetLavaHeightByCityCell(int32_t nCellX, int32_t nCellZ) = 0;
	virtual int32_t GetState() = 0;
	virtual bool SetState(int32_t nState) = 0;
};

#endif
