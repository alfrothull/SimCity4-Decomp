#include <string>
#include <vector>
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cRZRandom.h"
#include "cISC4EffectsManager.h"

extern cRZRandom DAT_00b22c38_005843B0;

extern cIGZString *(*DAT_00a8087c_005843B0)(cRZString *text, const char *format, ...);   // sprintf into a string

extern cISC4EffectsManager *DAT_00b43d1c_005843B0;

class cSC4DynamicParticleDescription_005843B0
{
public:
	virtual ~cSC4DynamicParticleDescription_005843B0();
	virtual void Release();                                                 // +0x04
	virtual void AddRef();                                                  // +0x08

	char pad_0x04[0xc - 0x04];
	std::string effectName;                                                 // +0x0c
	char pad_0x18[0x30 - 0x18];
	uint32_t modelID;                                                       // +0x30, 0 or -1: none
	std::vector<uint32_t> modelIDs;                                         // +0x34, one of them is picked at random
};

class cSC4DynamicParticleEffect_005843B0
{
public:
	virtual void Start(int transition);
	virtual void Stop_005843B0(int transition);
	virtual bool IsStarted_005843B0() const;
	virtual void vfn_0x0c_005843B0();
	virtual void ApplyEffect_005843B0(float deltaTime);                              // +0x10
	virtual void vfn_0x14_005843B0();
	virtual void vfn_0x18_005843B0();
	virtual void vfn_0x1c_005843B0();
	virtual void vfn_0x20_005843B0();
	virtual void vfn_0x24_005843B0();
	virtual void vfn_0x28_005843B0();
	virtual void SetModel_005843B0(uint32_t modelID);                                // +0x2c
	void SetDescription(cSC4DynamicParticleDescription_005843B0 *newDescription);

	char pad_0x04[0x94 - 0x04];
	cRZAutoRefCount<cSC4DynamicParticleDescription_005843B0> description;            // +0x94
	void *attachedEffect;                                                   // +0x98
	bool field_0x9c;
	bool hasCollisionEffect;                                                // +0x9d
};

#pragma code_seg(".text$005843B0")
void cSC4DynamicParticleEffect_005843B0::SetDescription(cSC4DynamicParticleDescription_005843B0 *newDescription)
{
	description = newDescription;

	uint32_t modelID = newDescription->modelID;
	if ((modelID != 0 && modelID != (uint32_t)-1) || !newDescription->modelIDs.empty())
	{
		if (!newDescription->modelIDs.empty())
			SetModel_005843B0(newDescription->modelIDs[DAT_00b22c38_005843B0.RandomUint32Uniform(newDescription->modelIDs.size())]);
		else
			SetModel_005843B0(modelID);
	}

	cRZString name;
	cIGZString *text = DAT_00a8087c_005843B0(&name, "%s_collide", description->effectName.c_str());
	cISC4EffectsManager *effectsManager = DAT_00b43d1c_005843B0;
	hasCollisionEffect = effectsManager->HasVisualEffect(text->ToChar());
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
