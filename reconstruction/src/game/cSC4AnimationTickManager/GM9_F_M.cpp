#include "cRZTimer.h"
struct cSC4AnimationTickManager {
	char pad_0xad[0x8d]; bool autoStep; char pad_0xad2[2]; int stepInterval; char pad_0xad3[4]; cRZTimer timer;
	void EnableAutoStep(bool en, int interval);
};

#pragma code_seg(".text$00447F90")
void cSC4AnimationTickManager::EnableAutoStep(bool en, int interval)
{
	stepInterval = interval;
	if (autoStep != en) {
		autoStep = en;
		if (en)
			timer.Restart();
		else
			timer.Reset();
	}
}
#pragma code_seg()
