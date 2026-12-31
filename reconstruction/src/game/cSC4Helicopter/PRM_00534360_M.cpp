#include <list>
#include <math.h>
#include "cS3DVector3.h"

extern const float kEpsilon_00534360;   // 0x00A98E94

inline bool operator==(const cS3DVector3 &v, const cS3DVector3 &other)
{
	return fabs(v.x - other.x) < kEpsilon_00534360 && fabs(v.y - other.y) < kEpsilon_00534360 && fabs(v.z - other.z) < kEpsilon_00534360;
}

typedef std::list<cS3DVector3>::iterator tPointIterator_00534360;

#pragma code_seg(".text$00534360")
// std::find over a list of points.
tPointIterator_00534360 FindPoint_00534360(tPointIterator_00534360 first, tPointIterator_00534360 last, const cS3DVector3 &point)
{
	while (first != last && !(*first == point))
		++first;
	return first;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
