// cSC4EffectsManager_005908A0: starts the sounds and screen animations of a sequence effect at its world position
// (member and type names inferred from their use; vector and transform classes as in 0x005A9150)
#include <vector>
#include "cS3DMatrix3.h"
#include "cS3DVector2.h"

extern float DAT_00b22d40_005908A0;                                     // fill value of an unset vector component

struct cS3DTransform_005908A0
{
	unsigned char changeCount;
	unsigned char flags;                                        // 0 while it is the identity
	cS3DMatrix3 rotation;                                       // +0x04
	cS3DVector3 position;                                       // +0x28
	float scale;                                                // +0x34

	// codegen-only: expanded in the original, the plain form stays a call here (0.482)
	__forceinline cS3DVector3 TransformPoint(const cS3DVector3 &point) const { cS3DVector3 result(rotation * point); result *= scale; result += position; return result; }
};

struct cSoundDesc_005908A0
{
	char pad_0x00[0x28];
};
struct cScreenAnimation_005908A0                                         // 0x1c bytes
{
	std::vector<cS3DVector3> colors;                            // +0x00, operator= 0x0050C540
	std::vector<float> alphas;                                  // +0x0c, operator= 0x00464430
	float duration;                                             // +0x18
};
struct cSequenceEntry_005908A0                                           // 0x18 bytes
{
	enum { kSound = 0, kPositioned = 1, kAnimation = 2, kGlobalAnimation = 3 };
	unsigned int flags;
	int pad_0x04[3];
	unsigned int argument;                                      // +0x10
	int index;                                                  // +0x14
	bool Has(int flag) const { return ((flags >> flag) & 1) != 0; }
};
struct cSequenceDesc_005908A0                                            // 0x38 bytes
{
	char pad_0x00[0x14];
	std::vector<cSequenceEntry_005908A0> entries;                        // +0x14
	char pad_0x20[0x38 - 0x20];
};
class cISC43DRender_005908A0
{
public:
	virtual void vfn_0x00_005908A0(); virtual void vfn_0x04_005908A0(); virtual void vfn_0x08_005908A0(); virtual void vfn_0x0c_005908A0();
	virtual void vfn_0x10_005908A0(); virtual void vfn_0x14_005908A0(); virtual void vfn_0x18_005908A0(); virtual void vfn_0x1c_005908A0();
	virtual void vfn_0x20_005908A0(); virtual void vfn_0x24_005908A0(); virtual void vfn_0x28_005908A0(); virtual void vfn_0x2c_005908A0();
	virtual void vfn_0x30_005908A0(); virtual void vfn_0x34_005908A0(); virtual void vfn_0x38_005908A0(); virtual void vfn_0x3c_005908A0();
	virtual void vfn_0x40_005908A0(); virtual void vfn_0x44_005908A0(); virtual void vfn_0x48_005908A0(); virtual void vfn_0x4c_005908A0();
	virtual void vfn_0x50_005908A0(); virtual void vfn_0x54_005908A0(); virtual void vfn_0x58_005908A0(); virtual void vfn_0x5c_005908A0();
	virtual void vfn_0x60_005908A0(); virtual void vfn_0x64_005908A0(); virtual void vfn_0x68_005908A0(); virtual void vfn_0x6c_005908A0();
	virtual void vfn_0x70_005908A0(); virtual void vfn_0x74_005908A0(); virtual void vfn_0x78_005908A0(); virtual void vfn_0x7c_005908A0();
	virtual void vfn_0x80_005908A0(); virtual void vfn_0x84_005908A0(); virtual void vfn_0x88_005908A0(); virtual void vfn_0x8c_005908A0();
	virtual void vfn_0x90_005908A0(); virtual void vfn_0x94_005908A0(); virtual void vfn_0x98_005908A0(); virtual void vfn_0x9c_005908A0();
	virtual void vfn_0xa0_005908A0(); virtual void vfn_0xa4_005908A0();
	virtual int StartScreenShake(const cSoundDesc_005908A0 *sound, const cS3DVector2 *position);   // +0xa8
};
extern cISC43DRender_005908A0 *g3DRender_005908A0;              // 0x00B43DD0

struct cSC4SequenceEffect_005908A0
{
	cS3DVector3 GetPosition() const { return position; }

	char pad_0x00[0x20];
	int descIndex;                                              // +0x20
	char pad_0x24[0x34 - 0x24];
	cS3DTransform_005908A0 transform;                                    // +0x34
	char pad_0x6c[0x94 - 0x6c];
	cS3DVector3 position;                                       // +0x94
	char pad_0xa0[0x144 - 0xa0];
	int soundID;                                                // +0x144
};

class cSC4EffectsManager_005908A0
{
public:
	void StartSequence(cSC4SequenceEffect_005908A0 *effect);
	void StartAnimation_005908A0(const cScreenAnimation_005908A0 &source, const cS3DVector2 *position, unsigned int argument);   // 0x00590540
	void StartGlobalAnimation_005908A0(const cScreenAnimation_005908A0 &source);   // 0x0058FE70

private:
	char pad_0x000[0xac];
	std::vector<cSequenceDesc_005908A0> sequences;                       // +0xac
	char pad_0x0b8[0x12c - 0xb8];
	std::vector<cSoundDesc_005908A0> sounds;                             // +0x12c
	char pad_0x138[0x14c - 0x138];
	std::vector<cScreenAnimation_005908A0> animations;                   // +0x14c
	char pad_0x158[0xd28 - 0x158];
	cScreenAnimation_005908A0 animation;                                 // +0xd28
	int animationTime;                                          // +0xd44
	float animationRate;                                        // +0xd48
	bool animationPositioned;                                   // +0xd4c
};

#pragma code_seg(".text$005908A0")
void cSC4EffectsManager_005908A0::StartSequence(cSC4SequenceEffect_005908A0 *effect)
{
	const cSequenceDesc_005908A0 &desc = sequences[effect->descIndex];
	cS3DVector3 position(effect->transform.TransformPoint(effect->GetPosition()));
	effect->soundID = 0;
	for (std::vector<cSequenceEntry_005908A0>::const_iterator entry = desc.entries.begin(); entry != desc.entries.end(); ++entry)
	{
		if (entry->Has(cSequenceEntry_005908A0::kSound))
		{
			if (entry->Has(cSequenceEntry_005908A0::kPositioned))
			{
				cISC43DRender_005908A0 *player = g3DRender_005908A0;
				cS3DVector2 ground_005908A0(position.x, position.z);
				effect->soundID = player->StartScreenShake(&sounds[entry->index], &ground_005908A0);
			}
			else
			{
				cISC43DRender_005908A0 *player = g3DRender_005908A0;
				effect->soundID = player->StartScreenShake(&sounds[entry->index], 0);
			}
		}
		else if (entry->Has(cSequenceEntry_005908A0::kAnimation))
		{
			if (entry->Has(cSequenceEntry_005908A0::kPositioned))
			{
				cS3DVector2 ground_005908A0(position.x, position.z);
				StartAnimation_005908A0(animations[entry->index], &ground_005908A0, entry->argument);
			}
			else
			{
				animation = animations[entry->index];
				animationTime = 0;
				animationRate = 1.0f / animation.duration;
				animationPositioned = false;
			}
		}
		else if (entry->Has(cSequenceEntry_005908A0::kGlobalAnimation))
			StartGlobalAnimation_005908A0(animations[entry->index]);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
