// Distance of a point from the line through "origin" along "direction".
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

struct cS3DVector3
{
	float x, y, z;
	cS3DVector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	float Dot(const cS3DVector3 &other) const { return x * other.x + (y * other.y + z * other.z); }
};
inline float Dot(const cS3DVector3 &a, const cS3DVector3 &b)
{
	return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float LengthSquared(const cS3DVector3 &v)
{
	return v.x * v.x + v.y * v.y + v.z * v.z;
}

#pragma code_seg(".text$005D71F0")
float PointDistanceToRay(const cS3DVector3 &point, const cS3DVector3 &origin, const cS3DVector3 &direction)
{
	// codegen-only: two Dot functions with different brackets, and the differences in the order z, y, x; known only from the bytes
	float t = (point.Dot(direction) - Dot(origin, direction)) / LengthSquared(direction);
	cS3DVector3 closest(t * direction.x + origin.x, t * direction.y + origin.y, t * direction.z + origin.z);
	float dz = point.z - closest.z;
	float dy = point.y - closest.y;
	float dx = point.x - closest.x;
	return (float)sqrt(dx * dx + dy * dy + dz * dz);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
