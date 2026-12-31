#include <math.h>
#pragma intrinsic(sqrt, fabs)
#include "cS3DVector3.h"

extern float DAT_00b21640_00470EC0;                            // 0.0f
extern float DAT_00b21660_00470EC0;
extern const float DAT_00b07fb8_00470EC0;                      // 1.0f
inline void Normalize(cS3DVector3 &v)
{
	float inv = DAT_00b07fb8_00470EC0 / v.Length();
	v.x *= inv;
	v.y *= inv;
	v.z *= inv;
}
extern const cS3DVector3 DAT_00b07fbc_00470EC0;                // the up vector
float TwiceArea_00470EC0(const cS3DVector3 *a, const cS3DVector3 *b, const cS3DVector3 *c);   // 0x005D75D0
struct cS3DTransform_00470EC0;

// same members as in 00471CF0
struct tMeshTriangle_00470EC0
{
	bool isFacingReference;                     // normal against a constant direction
	float cumulativeArea;                       // +0x04, including the triangles before it
	const cS3DTransform_00470EC0 *transform;             // +0x08
	const cS3DVector3 *corner0_00470EC0;                 // +0x0c
	const cS3DVector3 *corner1_00470EC0;                 // +0x10
	const cS3DVector3 *corner2_00470EC0;                 // +0x14
	cS3DVector3 normal;                         // +0x18
	unsigned int side;                          // +0x24, 0 to 3

	tMeshTriangle_00470EC0(float areaBefore, const cS3DTransform_00470EC0 *transform, const cS3DVector3 *corner0_00470EC0,
	              const cS3DVector3 *corner1_00470EC0, const cS3DVector3 *corner2_00470EC0);
	cS3DVector3 GetNormal_00470EC0() const { return normal; }
};
#pragma code_seg(".text$00470EC0")
tMeshTriangle_00470EC0::tMeshTriangle_00470EC0(float areaBefore, const cS3DTransform_00470EC0 *transform_, const cS3DVector3 *corner0_,
	const cS3DVector3 *corner1_, const cS3DVector3 *corner2_) : transform(transform_), corner0_00470EC0(corner0_), corner1_00470EC0(corner1_), corner2_00470EC0(corner2_), normal(DAT_00b21640_00470EC0) {
	cumulativeArea = TwiceArea_00470EC0(corner0_00470EC0, corner1_00470EC0, corner2_00470EC0) + areaBefore;
	normal = (*corner1_00470EC0 - *corner0_00470EC0).Cross(*corner2_00470EC0 - *corner0_00470EC0);
	Normalize(normal);
	isFacingReference = normal.Dot(DAT_00b07fbc_00470EC0) > DAT_00b21660_00470EC0;
	// by index, as operator[] of this class is declared in other matched files: the binary reads normal again after each store
	side = fabsf(normal[0]) < fabsf(normal[2]) ? 1 : 0;
	side += normal[0] < normal[2] ? 2 : 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
