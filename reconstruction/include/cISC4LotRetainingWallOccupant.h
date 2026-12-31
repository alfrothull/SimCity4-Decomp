#ifndef SC4_CISC4LOTRETAININGWALLOCCUPANT_H
#define SC4_CISC4LOTRETAININGWALLOCCUPANT_H
// cISC4LotRetainingWallOccupant: 13 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 6, 8, 9, 10, 12 is not the one of gzcom-dll: the program returns something else, or nothing.
#include "gzcom.h"

class cISC4Lot;
class cISC4Occupant;

class cISC4LotRetainingWallOccupant : public cIGZUnknown
{
public:
	virtual cISC4Occupant *AsOccupant() = 0;   // slot 3
	virtual bool SetSize(const float *) = 0;
	virtual cISC4Lot *GetLot() = 0;
	virtual void SetLot(cISC4Lot *) = 0;
	virtual int32_t GetEdgeFlags() = 0;
	virtual void SetEdgeFlags(int32_t) = 0;
	virtual void GetEdgeHashArray(int32_t *) = 0;
	virtual void SetEdgeHashArray(const int32_t *) = 0;   // slot 10
	virtual uint32_t GetRetainingWallType() = 0;
	virtual void SetRetainingWallType(uint32_t) = 0;
};

#endif
