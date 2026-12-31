// 005560D0: point where the cross line through a position meets a path segment (names inferred).
#include <math.h>
#include "cS3DVector3.h"
#include "cS3DVector2.h"

extern const float gOne_005560D0;   // 0x00B0A088

// codegen-only: double parameters; with float ones cl reuses the differences already computed for the
// direction, the original computes them again. (free helper so all three axes read the same)
__forceinline bool AreNear_005560D0(double a, double b) { return (float)fabs(a - b) < 0.0001f; }

inline bool IsNear(const cS3DVector3 &v, const cS3DVector3 &o) { return AreNear_005560D0(v.x, o.x) && AreNear_005560D0(v.y, o.y) && AreNear_005560D0(v.z, o.z); }

bool __cdecl Intersect2D_005560D0(const cS3DVector2 &a, const cS3DVector2 &b, const cS3DVector2 &c, const cS3DVector2 &d, cS3DVector2 &out);   // 0x005D74D0
float __cdecl Distance2D_005560D0(const cS3DVector2 &a, const cS3DVector2 &b);   // 0x005D6FC0

#pragma code_seg(".text$005560D0")
bool __stdcall GetPointOnSegment_005560D0(const cS3DVector3 &position, const cS3DVector3 &start, const cS3DVector3 &end, cS3DVector3 &result)
{
	cS3DVector3 difference = end - start;
	if (!IsNear(end, start))
	{
		float scale = gOne_005560D0 / difference.Length();
		cS3DVector3 direction = difference * scale;
		cS3DVector2 left, right;
		float sideX = direction.z * 100.0f;
		left.x = position.x + sideX;
		float sideZ = direction.x * 100.0f;
		left.y = position.z - sideZ;
		right.x = position.x - sideX;
		right.y = position.z + sideZ;
		cS3DVector2 from(start.x, start.z);
		cS3DVector2 to(end.x, end.z);
		cS3DVector2 hit;
		if (Intersect2D_005560D0(left, right, from, to, hit))
		{
			result.x = hit.x;
			result.z = hit.y;
			float length = Distance2D_005560D0(from, to);
			float along = Distance2D_005560D0(from, hit);
			float t = length > 1e-05f ? along / length : 0.0f;
			result.y = (end.y - start.y) * t + start.y;
			return true;
		}
		return false;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
