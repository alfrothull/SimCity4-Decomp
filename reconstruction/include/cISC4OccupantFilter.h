#ifndef SC4_CISC4OCCUPANTFILTER_H
#define SC4_CISC4OCCUPANTFILTER_H
// cISC4OccupantFilter (IID 0x46A80026): 6 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cISC4Occupant;
class cISCPropertyHolder;

class cISC4OccupantFilter : public cIGZUnknown
{
public:
	virtual bool IsOccupantIncluded(cISC4Occupant *pOccupant) = 0;   // slot 3
	virtual bool IsOccupantTypeIncluded(uint32_t dwType) = 0;
	virtual bool IsPropertyHolderIncluded(cISCPropertyHolder *pProperties) = 0;
};

#endif
