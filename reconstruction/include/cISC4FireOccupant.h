#ifndef SC4_CISC4FIREOCCUPANT_H
#define SC4_CISC4FIREOCCUPANT_H
// cISC4FireOccupant: 15 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 8, 10, 12, 14 is not the one of gzcom-dll: the program returns something else, or nothing.
#include "gzcom.h"

class cISC4Occupant;

class cISC4FireOccupant : public cIGZUnknown
{
public:
	virtual cISC4Occupant *AsOccupant() = 0;   // slot 3
	virtual bool SetTarget(cISC4Occupant *) = 0;
	virtual cISC4Occupant *GetTarget() = 0;
	virtual uint32_t GetStage() = 0;
	virtual uint32_t GetMaxStage() = 0;
	virtual void SetStage(uint32_t) = 0;
	virtual uint32_t GetCounter() = 0;
	virtual void SetCounter(uint32_t) = 0;   // slot 10
	virtual bool GetHosed() = 0;
	virtual void SetHosed(int32_t) = 0;
	virtual uint32_t GetFamily() = 0;
	virtual void SetFamily(uint32_t) = 0;
};

#endif
