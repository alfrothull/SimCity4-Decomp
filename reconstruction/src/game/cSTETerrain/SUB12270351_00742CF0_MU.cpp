#include <math.h>
#pragma intrinsic(sqrt)
#include "cS3DVector3.h"

extern const float DAT_00b0d688_00742CF0;  // cells per metre, 1/16
extern const float DAT_00b0d684_00742CF0;  // 1.0f

// rounds down through the mantissa of a float
inline int FloorToInt_00742CF0(float value)
{
	float biased = (value - 0.5f) + 12582912.0f;
	return *(int *)&biased - 0x4B400000;
}

struct cTerrainVertex_00742CF0
{
	float mAltitude;
	cS3DVector3 mNormal;             // +0x04
	unsigned char pad_0x10[0x14];
};

class cSTETerrain_00742CF0
{
public:
	virtual void vfn_0x00_00742CF0();
	virtual void vfn_0x04_00742CF0();
	virtual void vfn_0x08_00742CF0();
	virtual void vfn_0x0C_00742CF0();
	virtual void vfn_0x10_00742CF0();
	virtual void vfn_0x14_00742CF0();
	virtual void vfn_0x18_00742CF0();
	virtual void vfn_0x1C_00742CF0();
	virtual void vfn_0x20_00742CF0();
	virtual void vfn_0x24_00742CF0();
	virtual void vfn_0x28_00742CF0();
	virtual bool LocationIsInBounds_00742CF0(float x, float z);
	void GetLerpedNormal(float x, float z, cS3DVector3 &normal);

private:
	unsigned char pad_0x04[0x34];
	unsigned int mVertexPitch;       // +0x38
	unsigned char pad_0x3C[0x30];
	cTerrainVertex_00742CF0 *mVertices;       // +0x6C
};

// bilinear blend of the four vertex normals around the point, normalized
#pragma code_seg(".text$00742CF0")
void cSTETerrain_00742CF0::GetLerpedNormal(float x, float z, cS3DVector3 &normal)
{
	if (!LocationIsInBounds_00742CF0(x, z))
		return;

	float gridX = DAT_00b0d688_00742CF0 * x;
	float gridZ = DAT_00b0d688_00742CF0 * z;
	unsigned int cellX = FloorToInt_00742CF0(gridX);
	if ((float)(int)(cellX + 1) == gridX)
		++cellX;
	unsigned int cellZ = FloorToInt_00742CF0(gridZ);
	if ((float)(int)(cellZ + 1) == gridZ)
		++cellZ;
	float fractionX = gridX - (float)cellX;
	float fractionZ = gridZ - (float)cellZ;

	unsigned int index = mVertexPitch * cellZ + cellX;
	cS3DVector3 corners[4] =
	{
		mVertices[index].mNormal,
		mVertices[index + 1].mNormal,
		mVertices[index + mVertexPitch].mNormal,
		mVertices[index + mVertexPitch + 1].mNormal
	};
	cS3DVector3 topNormal = (corners[1] - corners[0]) * fractionX + corners[0];
	cS3DVector3 bottomNormal = (corners[3] - corners[2]) * fractionX + corners[2];
	cS3DVector3 result = (bottomNormal - topNormal) * fractionZ + topNormal;
	float scale = DAT_00b0d684_00742CF0 / result.Length();
	normal = result * scale;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
