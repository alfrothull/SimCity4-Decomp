#ifndef SC4_CISC4FLORAOCCUPANT_H
#define SC4_CISC4FLORAOCCUPANT_H
// cISC4FloraOccupant (IID 0xC83DD057): 15 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 5, 7, 9 is not the one of gzcom-dll: the program returns something else, or nothing.
// Open: the function in slots 11, 13 may return nothing; the result here is the one of gzcom-dll.
#include "gzcom.h"

class cISC4Occupant;
class cSC4StaticFloraData;

class cISC4FloraOccupant : public cIGZUnknown
{
public:
	virtual cISC4Occupant *AsOccupant() = 0;   // slot 3
	virtual uint32_t GetFloraType() = 0;
	virtual void SetFloraType(uint32_t) = 0;
	virtual uint32_t GetBirthDate() = 0;
	virtual void SetBirthDate(uint32_t) = 0;
	virtual uint32_t GetLastSeedingDate() = 0;
	virtual void SetLastSeedingDate(uint32_t) = 0;
	virtual int32_t GetState() = 0;   // slot 10
	virtual bool SetState(int32_t) = 0;
	virtual uint32_t GetOrientation() = 0;
	virtual bool SetOrientation(uint32_t) = 0;
	virtual bool SetStaticFloraData(cSC4StaticFloraData *) = 0;
};

#endif
