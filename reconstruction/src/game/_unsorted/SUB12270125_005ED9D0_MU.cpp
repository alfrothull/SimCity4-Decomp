#include "cISC4VisualEffect.h"

class cSC4Occupant_005ED9D0
{
public:
	void SetAllFlags(uint32_t flags);   // 0x005E8B90

protected:
	char pad_0x00[0x2f];
	unsigned char mFlags;               // +0x2f
	char pad_0x30[0x30];
};

class cSC4PropOccupantVisualEffect_005ED9D0 : public cSC4Occupant_005ED9D0
{
public:
	void SetAllFlags(uint32_t flags);

private:
	cISC4VisualEffect *mEffect;         // +0x60
	char pad_0x64[0x20];
	bool mActive;                       // +0x84
	bool mFirst;                        // +0x85, cleared after the first call
};

#pragma code_seg(".text$005ED9D0")
void cSC4PropOccupantVisualEffect_005ED9D0::SetAllFlags(uint32_t flags)
{
	if (mEffect && mActive && ((mFlags ^ flags) & 2))
	{
		if (flags & 2)
		{
			if (mFirst)
				mEffect->Start(false);
			else
				mEffect->Start(true);
			mFirst = false;
		}
		else
			mEffect->Stop(true);
	}
	cSC4Occupant_005ED9D0::SetAllFlags(flags);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
