#include <math.h>
#pragma intrinsic(sqrt)
#include "cS3DVector3.h"

extern float gUnsetComponent_00B22978_0055C350;   // default fill value of an unset vector component

class cSC4Vehicle_0055C350
{
public:
	// 0x55BB10: number of crossing points of the segment with the circle around center (0 to 2)
	unsigned char Check2DIntersection(const cS3DVector3 &from, const cS3DVector3 &to, const cS3DVector3 &center,
		float radius, cS3DVector3 &first, cS3DVector3 &second);
	void Check2DIntersection(float x1, float z1, float x2, float z2, const cS3DVector3 &center, float radius,
		cS3DVector3 &nearest, float &nearestDistance);
};
#pragma code_seg(".text$0055C350")
void cSC4Vehicle_0055C350::Check2DIntersection(float x1, float z1, float x2, float z2, const cS3DVector3 &center,
	float radius, cS3DVector3 &nearest, float &nearestDistance)
{
	cS3DVector3 from(x1, center.y, z1);
	cS3DVector3 to(x2, center.y, z2);
	cS3DVector3 first(gUnsetComponent_00B22978_0055C350), second(gUnsetComponent_00B22978_0055C350);
	unsigned char count = Check2DIntersection(from, to, center, radius, first, second);
	if (count == 2)
	{
		float distance = (second - center).Length();
		if (distance < nearestDistance)
		{
			nearestDistance = distance;
			nearest = second;
		}
	}
	else if (count < 1)
		return;
	float distance = (first - center).Length();
	if (distance < nearestDistance)
	{
		nearestDistance = distance;
		nearest = first;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
