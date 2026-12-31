#ifndef SC4_CISC4EFFECTSMANAGER_H
#define SC4_CISC4EFFECTSMANAGER_H
// cISC4EffectsManager: 11 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZString;
class cISC4EffectMaps;
class cISC4VisualEffect;

class cISC4EffectsManager : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool HasVisualEffect(const char *name) = 0;
	virtual bool CreateVisualEffect(const char *name, cISC4VisualEffect **ppEffect) = 0;   // slot 7
	virtual bool CreateVisualEffect(uint32_t unknown1, uint32_t unknown2, cISC4VisualEffect **ppEffect) = 0;   // slot 6
	virtual void GetStatsString(cIGZString &stats) = 0;
	virtual cISC4EffectMaps *GetEffectMaps() = 0;
	virtual float GetTallestBuildingAltitude() = 0;   // slot 10
};

#endif
