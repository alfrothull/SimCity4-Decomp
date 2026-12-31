#ifndef SC4_CISC4PROPOCCUPANTVISUALEFFECT_H
#define SC4_CISC4PROPOCCUPANTVISUALEFFECT_H
// cISC4PropOccupantVisualEffect (IID 0x2977AA49): 9 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cISC4Occupant;
class cISC4PropOccupant;

class cISC4PropOccupantVisualEffect : public cIGZUnknown
{
public:
	virtual cISC4Occupant *AsOccupant() = 0;   // slot 3
	virtual cISC4PropOccupant *AsPropOccupant() = 0;
	virtual void SetEffectType(const char *effectName) = 0;   // slot 6
	virtual void SetEffectType(uint32_t effectType) = 0;   // slot 5
	virtual bool StartEffect(bool unknown1) = 0;
	virtual bool StopEffect(bool unknown1) = 0;
};

#endif
