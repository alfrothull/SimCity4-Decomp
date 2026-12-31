#include "cISC4Occupant.h"
struct cISCPropertyHolder;
bool __cdecl GetPropertyValue(cISCPropertyHolder *h, unsigned long id, unsigned long *out);
struct cSC4PollutionSimulator { bool GetMaxCapacity(unsigned long id, cISC4Occupant *occ, unsigned long &out) const; };
#pragma code_seg(".text$006E2DA0")
bool cSC4PollutionSimulator::GetMaxCapacity(unsigned long id, cISC4Occupant *occ, unsigned long &out) const
{
	out = 0;
	return GetPropertyValue(occ->AsPropertyHolder(), id, &out);
}
#pragma code_seg()
