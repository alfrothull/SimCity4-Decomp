#include "cISC4BuildingOccupant.h"
struct cSC4Occupant { virtual void q0(); bool QueryInterface(unsigned id, void **pp); };
struct cSC4BuildingOccupant : public cISC4BuildingOccupant, public cSC4Occupant {
	virtual bool QueryInterface(unsigned id, void **pp);
	virtual unsigned AddRef();
};
#pragma code_seg(".text$004587D0")
bool cSC4BuildingOccupant::QueryInterface(unsigned id, void **pp)
{
	if (id != 0x87dda3a9) return cSC4Occupant::QueryInterface(id, pp);
	*pp = this; AddRef(); return true;
}
#pragma code_seg()
