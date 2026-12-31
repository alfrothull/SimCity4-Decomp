// Replaces the merged near draft dec/sub12221900_005D7710_nm.cpp (PR 91, improved there since).
// RotateAbout_005D7710: turns a point about an origin in the plane of the two other axes.
#include <math.h>
#pragma intrinsic(sin, cos)
#include "cS3DVector3.h"
#include "cS3DVector2.h"

inline void Rotate(cS3DVector2 &v, float angle)
{
	float cosine = (float)cos(angle);
	float sine = (float)sin(angle);
	float oldX = v.x;
	v.x = cosine * v.x - sine * v.y;
	v.y = oldX * sine + cosine * v.y;
}
#pragma code_seg(".text$005D7710")
void RotateAbout_005D7710(const cS3DVector3 &origin, const cS3DVector3 &point, float angle, int axis, cS3DVector3 *result)
{
	int first, second = 2;
	if (axis == 0)
		first = 1;
	else
	{
		if (axis != 1)
			second = 1;
		first = 0;
	}
	cS3DVector2 delta(point[first] - origin[first], point[second] - origin[second]);
	Rotate(delta, angle);
	delta.x += origin[first];
	delta.y += origin[second];
	(*result)[first] = delta.x;
	(*result)[second] = delta.y;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
