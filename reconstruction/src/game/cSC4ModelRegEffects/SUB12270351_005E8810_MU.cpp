#pragma intrinsic(memcmp)
#include <string.h>
#include <string>
#include <map>
#include "cRZString.h"
#include "cISC4City.h"
#include "cISC4EffectsManager.h"
#include "cISC4VisualEffect.h"

extern cISC4City *gCity_005E8810; // 0xB43CEC
struct sEffectEntry_005E8810
{
	cISC4VisualEffect *effect;
	uint32_t records;
	cRZString name;
};
typedef std::map<cRZString, sEffectEntry_005E8810> EffectMap_005E8810;
struct cSC4ModelRegEffects_005E8810
{
	virtual void vfn_0x00_005E8810(); virtual void vfn_0x04_005E8810(); virtual void vfn_0x08_005E8810(); virtual void vfn_0x0c_005E8810(); virtual void vfn_0x10_005E8810(); virtual void vfn_0x14_005E8810(); virtual void vfn_0x18_005E8810(); virtual void vfn_0x1c_005E8810();
	virtual cISC4VisualEffect *AddEffect(const cRZString &key, const cRZString &effectName, uint32_t records); // +0x20
	uint32_t field_0x04;
	EffectMap_005E8810 effects; // +0x08
};
#pragma code_seg(".text$005E8810")
cISC4VisualEffect *cSC4ModelRegEffects_005E8810::AddEffect(const cRZString &key, const cRZString &effectName, uint32_t records)
{
	cISC4VisualEffect *result = 0;
	cISC4EffectsManager *manager = gCity_005E8810->GetEffectsManager();
	EffectMap_005E8810::iterator it = effects.find(key);
	if (it != effects.end())
	{
		if (it->second.effect)
		{
			it->second.effect->Stop(true);
			it->second.effect->Release();
			it->second.effect = 0;
		}
	}
	else
	{
		std::pair<EffectMap_005E8810::iterator, bool> inserted = effects.insert(EffectMap_005E8810::value_type(key, sEffectEntry_005E8810()));
		if (inserted.second)
			it = inserted.first;
	}
	if (it != effects.end())
	{
		sEffectEntry_005E8810 &entry = it->second;
		entry.effect = 0;
		if (manager->CreateVisualEffect(effectName.ToChar(), &entry.effect))
		{
			entry.records = records;
			entry.name = effectName;
			result = entry.effect;
		}
		else
			effects.erase(it);
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
