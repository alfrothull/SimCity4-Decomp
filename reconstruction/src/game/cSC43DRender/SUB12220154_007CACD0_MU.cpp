#include <list>
#include <vector>
#include "cRZTimer.h"
struct cS3DVector2_007CACD0 { float x, y; cS3DVector2_007CACD0() : x(0), y(0) {} cS3DVector2_007CACD0(float a, float b) : x(a), y(b) {} };
struct cSC4ShakeDescription_007CACD0
{
	int field_0x00, field_0x04;
	std::vector<float> curve_0x08;
	std::vector<float> curve_0x14;
	int field_0x20, field_0x24;
};
struct cScreenShake_007CACD0
{
	float elapsed[2];
	bool hasPosition;                   // +0x08
	cS3DVector2_007CACD0 position;               // +0x0C
	cSC4ShakeDescription_007CACD0 description;   // +0x14
	int id;                             // +0x3C
};
class cSC43DRender_007CACD0
{
public:
	int StartScreenShake(const cSC4ShakeDescription_007CACD0 &description, const cS3DVector2_007CACD0 *position);
	char pad_0x0[0x234];
	std::list<cScreenShake_007CACD0> shakes;     // +0x234
	int shakeCount;                     // +0x238
	char pad_0x23c[4];
	cRZTimer shakeTimer;              // +0x240
	char pad_0x258[8];
	int field_0x260;
};
#pragma code_seg(".text$007CACD0")
int cSC43DRender_007CACD0::StartScreenShake(const cSC4ShakeDescription_007CACD0 &description, const cS3DVector2_007CACD0 *position)
{
	if (shakes.empty())
	{
		shakeTimer.Restart();
		field_0x260 = 0;
	}
	shakes.push_front(cScreenShake_007CACD0());
	cScreenShake_007CACD0 &shake = shakes.front();
	shake.description = description;
	if (position)
		shake.position = *position;
	shake.hasPosition = position != 0;
	shakeTimer.GetElapsedTime(shake.elapsed);
	shake.elapsed[1] = 0;
	shake.id = shakeCount++;
	return shake.id;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
