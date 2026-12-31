// Computes the two edges of the fault line: a start point, then three left/right pairs that step
// along the direction, each offset sideways by a random amount.
#include <vector>
#include <math.h>
#pragma intrinsic(sin, cos)
#include "cRZRandom.h"
#include "cS3DVector2.h"

inline void SetAngle(cS3DVector2 &v, float angle) { v.x = cosf(angle); v.y = sinf(angle); }

extern cRZRandom DAT_00b22ae8_00576640;
extern bool DAT_00b22ad9_00576640;          // start angle chosen
extern float DAT_00b22adc_00576640;         // start angle
extern float DAT_00b22b40_00576640;         // angle spread
extern const float DAT_00b0a1a0_00576640;   // sideways jitter

// TODO(layout): only the members this function uses
struct cSC4DisasterInstanceEarthquake_00576640
{
	char pad_0x00[0x28];
	cS3DVector2 epicentre;                 // +0x28, name inferred
	float maxX;                       // +0x30, city size - 1
	char pad_0x34[0x40 - 0x34];
	cS3DVector2 direction;                 // +0x40
	std::vector<cS3DVector2> left;
	std::vector<cS3DVector2> right;

	void ComputeFaultLine();
};

#pragma code_seg(".text$00576640")
void cSC4DisasterInstanceEarthquake_00576640::ComputeFaultLine()
{
	if (!DAT_00b22ad9_00576640)
	{
		DAT_00b22adc_00576640 = DAT_00b22ae8_00576640.RandomDoubleRangeUniform(0.0, 3.14159265f);
		DAT_00b22ad9_00576640 = true;
	}
	float startAngle = DAT_00b22adc_00576640;
	SetAngle(direction, DAT_00b22ae8_00576640.RandomDoubleRangeUniform(-DAT_00b22b40_00576640, DAT_00b22b40_00576640) + startAngle);
	cS3DVector2 perp(-direction.y, direction.x);
	cS3DVector2 side = direction * ((maxX + 1.0f) * 0.33333334f);
	cS3DVector2 leftPoint = epicentre;
	cS3DVector2 rightPoint = epicentre;
	left.push_back(epicentre);
	right.push_back(epicentre);
	float leftOffset = DAT_00b22ae8_00576640.RandomDoubleRangeUniform(-DAT_00b0a1a0_00576640, DAT_00b0a1a0_00576640);
	float rightOffset = -leftOffset;
	// The binary loads side first in the three sums for rightPoint and leftPoint first in the differences. Only the sum
	// written out by component next to operator-= gives that; operator+=, or both steps written out, load rightPoint first.
	// Matched 0x00545D60 has the same statement (np.x = np.x + v.x) next to its vector operators.
	leftPoint -= side;
	rightPoint.x = rightPoint.x + side.x;
	rightPoint.y = rightPoint.y + side.y;
	left.push_back(perp * leftOffset + leftPoint);
	right.push_back(perp * rightOffset + rightPoint);
	leftOffset = DAT_00b22ae8_00576640.RandomDoubleRangeUniform(-DAT_00b0a1a0_00576640, DAT_00b0a1a0_00576640);
	rightOffset = DAT_00b22ae8_00576640.RandomDoubleRangeUniform(-DAT_00b0a1a0_00576640, DAT_00b0a1a0_00576640);
	leftPoint -= side;
	rightPoint.x = rightPoint.x + side.x;
	rightPoint.y = rightPoint.y + side.y;
	left.push_back(perp * leftOffset + leftPoint);
	right.push_back(perp * rightOffset + rightPoint);
	leftOffset = DAT_00b22ae8_00576640.RandomDoubleRangeUniform(-DAT_00b0a1a0_00576640, DAT_00b0a1a0_00576640);
	rightOffset = DAT_00b22ae8_00576640.RandomDoubleRangeUniform(-DAT_00b0a1a0_00576640, DAT_00b0a1a0_00576640);
	leftPoint -= side;
	rightPoint.x = rightPoint.x + side.x;
	rightPoint.y = rightPoint.y + side.y;
	left.push_back(perp * leftOffset + leftPoint);
	right.push_back(perp * rightOffset + rightPoint);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
