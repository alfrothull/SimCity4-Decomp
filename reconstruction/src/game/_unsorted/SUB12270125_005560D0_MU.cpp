// 005560D0: point where the cross line through a position meets a path segment (names inferred).
#include <math.h>
extern const float gOne_005560D0;   // 0x00B0A088

// codegen-only: double parameters; with float ones cl reuses the differences already computed for the
// direction, the original computes them again. (free helper so all three axes read the same)
__forceinline bool AreNear_005560D0(double a, double b) { return (float)fabs(a - b) < 0.0001f; }

struct cS3DVector2_005560D0
{
	float x, y;
	cS3DVector2_005560D0() {}
	cS3DVector2_005560D0(float x_, float y_) : x(x_), y(y_) {}
};
struct cS3DVector3_005560D0
{
	float x, y, z;
	cS3DVector3_005560D0() {}
	cS3DVector3_005560D0(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_005560D0(const cS3DVector3_005560D0 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_005560D0 operator-(const cS3DVector3_005560D0 &o) const { return cS3DVector3_005560D0(x - o.x, y - o.y, z - o.z); }
	cS3DVector3_005560D0 operator*(float f) const { return cS3DVector3_005560D0(x * f, y * f, z * f); }
	float Length() const { return (float)sqrt(x * x + y * y + z * z); }
	bool IsNear(const cS3DVector3_005560D0 &o) const { return AreNear_005560D0(x, o.x) && AreNear_005560D0(y, o.y) && AreNear_005560D0(z, o.z); }
};

bool __cdecl Intersect2D_005560D0(const cS3DVector2_005560D0 &a, const cS3DVector2_005560D0 &b, const cS3DVector2_005560D0 &c, const cS3DVector2_005560D0 &d, cS3DVector2_005560D0 &out);   // 0x005D74D0
float __cdecl Distance2D_005560D0(const cS3DVector2_005560D0 &a, const cS3DVector2_005560D0 &b);   // 0x005D6FC0

#pragma code_seg(".text$005560D0")
bool __stdcall GetPointOnSegment_005560D0(const cS3DVector3_005560D0 &position, const cS3DVector3_005560D0 &start, const cS3DVector3_005560D0 &end, cS3DVector3_005560D0 &result)
{
	cS3DVector3_005560D0 difference = end - start;
	if (!end.IsNear(start))
	{
		float scale = gOne_005560D0 / difference.Length();
		cS3DVector3_005560D0 direction = difference * scale;
		cS3DVector2_005560D0 left, right;
		float sideX = direction.z * 100.0f;
		left.x = position.x + sideX;
		float sideZ = direction.x * 100.0f;
		left.y = position.z - sideZ;
		right.x = position.x - sideX;
		right.y = position.z + sideZ;
		cS3DVector2_005560D0 from(start.x, start.z);
		cS3DVector2_005560D0 to(end.x, end.z);
		cS3DVector2_005560D0 hit;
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
