#include <math.h>
#pragma intrinsic(sqrt, fabs)
extern float DAT_00b21640_00470EC0;                            // 0.0f
extern float DAT_00b21660_00470EC0;
extern const float DAT_00b07fb8_00470EC0;                      // 1.0f
struct cS3DVector3_00470EC0
{
	float x, y, z;
	cS3DVector3_00470EC0() : x(DAT_00b21640_00470EC0), y(DAT_00b21640_00470EC0), z(DAT_00b21640_00470EC0) {}
	cS3DVector3_00470EC0(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_00470EC0(const cS3DVector3_00470EC0 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_00470EC0 &operator=(const cS3DVector3_00470EC0 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3_00470EC0 operator-(const cS3DVector3_00470EC0 &o) const { return cS3DVector3_00470EC0(x - o.x, y - o.y, z - o.z); }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
	void Normalize()
	{
		float inv = DAT_00b07fb8_00470EC0 / Length();
		x *= inv;
		y *= inv;
		z *= inv;
	}
	float &operator[](int i) { return (&x)[i]; }
	const float &operator[](int i) const { return (&x)[i]; }
	float Dot(const cS3DVector3_00470EC0 &o) const { return x * o.x + y * o.y + z * o.z; }
};
inline cS3DVector3_00470EC0 Cross_00470EC0(const cS3DVector3_00470EC0 &a, const cS3DVector3_00470EC0 &b)
{
	return cS3DVector3_00470EC0(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
extern const cS3DVector3_00470EC0 DAT_00b07fbc_00470EC0;                // the up vector
float TwiceArea_00470EC0(const cS3DVector3_00470EC0 *a, const cS3DVector3_00470EC0 *b, const cS3DVector3_00470EC0 *c);   // 0x005D75D0
struct cS3DTransform_00470EC0;

// same members as in 00471CF0
struct tMeshTriangle_00470EC0
{
	bool isFacingReference;                     // normal against a constant direction
	float cumulativeArea;                       // +0x04, including the triangles before it
	const cS3DTransform_00470EC0 *transform;             // +0x08
	const cS3DVector3_00470EC0 *corner0_00470EC0;                 // +0x0c
	const cS3DVector3_00470EC0 *corner1_00470EC0;                 // +0x10
	const cS3DVector3_00470EC0 *corner2_00470EC0;                 // +0x14
	cS3DVector3_00470EC0 normal;                         // +0x18
	unsigned int side;                          // +0x24, 0 to 3

	tMeshTriangle_00470EC0(float areaBefore, const cS3DTransform_00470EC0 *transform, const cS3DVector3_00470EC0 *corner0_00470EC0,
	              const cS3DVector3_00470EC0 *corner1_00470EC0, const cS3DVector3_00470EC0 *corner2_00470EC0);
	cS3DVector3_00470EC0 GetNormal_00470EC0() const { return normal; }
};
#pragma code_seg(".text$00470EC0")
tMeshTriangle_00470EC0::tMeshTriangle_00470EC0(float areaBefore, const cS3DTransform_00470EC0 *transform_, const cS3DVector3_00470EC0 *corner0_,
	const cS3DVector3_00470EC0 *corner1_, const cS3DVector3_00470EC0 *corner2_)
	: transform(transform_), corner0_00470EC0(corner0_), corner1_00470EC0(corner1_), corner2_00470EC0(corner2_)
{
	cumulativeArea = TwiceArea_00470EC0(corner0_00470EC0, corner1_00470EC0, corner2_00470EC0) + areaBefore;
	normal = Cross_00470EC0(*corner1_00470EC0 - *corner0_00470EC0, *corner2_00470EC0 - *corner0_00470EC0);
	normal.Normalize();
	isFacingReference = normal.Dot(DAT_00b07fbc_00470EC0) > DAT_00b21660_00470EC0;
	// by index, as operator[] of this class is declared in other matched files: the binary reads normal again after each store
	side = fabsf(normal[0]) < fabsf(normal[2]) ? 1 : 0;
	side += normal[0] < normal[2] ? 2 : 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
