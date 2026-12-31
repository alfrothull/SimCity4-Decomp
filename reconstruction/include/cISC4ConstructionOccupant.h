#ifndef SC4_CISC4CONSTRUCTIONOCCUPANT_H
#define SC4_CISC4CONSTRUCTIONOCCUPANT_H
// cISC4ConstructionOccupant: 5 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cISC4Lot;
class cISC4Occupant;

class cISC4ConstructionOccupant : public cIGZUnknown
{
public:
	virtual cISC4Occupant *AsOccupant() = 0;   // slot 3
	virtual bool SetLot(cISC4Lot *) = 0;
};

#endif
