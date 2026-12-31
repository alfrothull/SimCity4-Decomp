#include "cISC4CitySituationAdvice.h"
//@@block 00524660
struct cSC4AdviceView_0052BC50 { void FlashIndicator(int indicator, int on, float period); };
struct G84F_00524660_00524660 {
	char pad_0x000[0x9f4];
	cISC4CitySituationAdvice *situation;  // +0x9f4
	char pad_0x9f8[0xa2c - 0x9f8];
	cSC4AdviceView_0052BC50 *view;      // +0xa2c
	int indicator;                      // +0xa30
	char pad_0xa34[0xa48 - 0xa34];
	int status;                         // +0xa48
	char pad_0xa4c[0xa7c - 0xa4c];
	float timeAtTarget;                 // +0xa7c, milliseconds
	float M(float x);
	float GetDistanceToTarget(bool useOccupantPosition);   // 0x526A20
	bool ChooseNextTarget();
	void HandleStatusChanged(int newStatus);
	int CheckDistanceSuccess(float elapsed);
};
#pragma code_seg(".text$00524660")
float G84F_00524660_00524660::M(float x)
{
	float v = x * 0.004f;
	v = v * 0.3f + 0.2f;
	if (v < 0.2f) return 0.2f;
	if (v > 0.5f) return 0.5f;
	return v;
}
#pragma code_seg()
#pragma code_seg(".text$0052BC50")
int G84F_00524660_00524660::CheckDistanceSuccess(float elapsed)
{
	int newStatus = status;
	float distance = GetDistanceToTarget(false) - situation->GetActiveRadius();
	if (view)
	{
		if (indicator)
			view->FlashIndicator(indicator, 1, M(distance));
	}
	if (distance < situation->GetSuccessDistance())
	{
		timeAtTarget += elapsed;
		float seconds = timeAtTarget * 0.001f;
		if (situation->GetSuccessTimeout() <= seconds)
			newStatus = 1;
	}
	else
		timeAtTarget = 0;
	if (newStatus == 1 && ChooseNextTarget())
		newStatus = 3;
	HandleStatusChanged(newStatus);
	return newStatus;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/cSC4CitySituationManager/GM1584_00524660_MU.cpp
// merge-vas: 0052BC50
