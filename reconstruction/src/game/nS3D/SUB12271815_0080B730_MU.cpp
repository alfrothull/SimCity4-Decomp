#include <math.h>
#include "cS3DVector3.h"
#include "cRZRandom.h"

extern float gOne_00B0EC64_0080B730;   // 1.0f

// components are written through operator[] here, as the direct neighbour 0080B490 reads them
inline void Normalize(cS3DVector3 &v) { float inverse = gOne_00B0EC64_0080B730 / v.Length(); v.x *= inverse; v.y *= inverse; v.z *= inverse; }

// random point on the unit sphere: points of the cube outside the sphere are rejected
#pragma code_seg(".text$0080B730")
cS3DVector3 RandomUnitVector_0080B730(cRZRandom &random)
{
	cS3DVector3 v;
	float lengthSquared;
	do
	{
		v[0] = (float)random.RandomDoubleRangeUniform(-1.0, 1.0);
		v[1] = (float)random.RandomDoubleRangeUniform(-1.0, 1.0);
		v[2] = (float)random.RandomDoubleRangeUniform(-1.0, 1.0);
		lengthSquared = v.LengthSquared();
	}
	while (lengthSquared > 1.0f || lengthSquared < 0.0001);
	Normalize(v);
	return v;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
