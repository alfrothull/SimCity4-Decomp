#ifndef SC4_CISC4POWERLINEOCCUPANT_H
#define SC4_CISC4POWERLINEOCCUPANT_H
// cISC4PowerLineOccupant: 8 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 4, 5 is not the one of gzcom-dll: the program returns something else, or nothing.
// Open: the function in slots 3, 7 may return nothing; the result here is the one of gzcom-dll.
#include "gzcom.h"

class cISC4PowerPoleOccupant;

class cISC4PowerLineOccupant : public cIGZUnknown
{
public:
	virtual bool GetConnectedPoles(cISC4PowerLineOccupant *&, cISC4PowerPoleOccupant *&, bool &) = 0;   // slot 3
	virtual void SetConnectedPoles(cISC4PowerPoleOccupant *, cISC4PowerPoleOccupant *, bool) = 0;
	virtual void GetCell(uint32_t &, uint32_t &) = 0;
	virtual bool IsPreview() = 0;
	virtual bool SetPreview(bool) = 0;
};

#endif
