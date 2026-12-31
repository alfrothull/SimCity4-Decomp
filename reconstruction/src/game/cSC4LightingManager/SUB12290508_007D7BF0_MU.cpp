// cSC4LightingManager::GetVertexColors (vtable 0x00ABB530, slot 27): lights a run of vertex normals with
// the six directional colors and writes them as BGRA
#include "cS3DVector3.h"

inline float Dot(const cS3DVector3 &v, const cS3DVector3 &o) { return v.x * o[0] + v.y * o[1] + v.z * o[2]; }
struct cS3DMatrix3_007D7BF0
{
	cS3DVector3 rows[3];

	cS3DVector3 operator*(const cS3DVector3 &v) const
	{
		const cS3DVector3 &row0 = rows[0], &row1 = rows[1], &row2 = rows[2];
		cS3DVector3 result;
		result.x = Dot(row0, v);
		result.y = Dot(row1, v);
		result.z = Dot(row2, v);
		return result;
	}
};

inline unsigned char ColorToByte_007D7BF0(float value)
{
	float biased = value + 49152.0f;
	unsigned int fixed = *reinterpret_cast<unsigned int *>(&biased) - 0x47400000;
	return static_cast<unsigned char>(fixed - (fixed >> 8));
}

#define SLOT(n) virtual void vfn_0x##n();   // slots are named after their vtable offset
#define SLOT4(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)
class cSC4LightingManager_007D7BF0
{
public:
	SLOT4(0) SLOT4(1) SLOT4(2) SLOT4(3) SLOT4(4) SLOT4(5) SLOT(60) SLOT(64) SLOT(68)
	virtual void GetVertexColors(int count, const cS3DVector3 *normals, int normalStride,
		unsigned char *colors, int colorStride, const cS3DMatrix3_007D7BF0 &rotation);   // +0x6c

private:
	char pad_0x004[0xe4 - 4];
	cS3DVector3 mAxisColors[6];   // +0xe4: +x, -x, +y, -y, +z, -z
};

#pragma code_seg(".text$007D7BF0")
void cSC4LightingManager_007D7BF0::GetVertexColors(int count, const cS3DVector3 *normals, int normalStride,
	unsigned char *colors, int colorStride, const cS3DMatrix3_007D7BF0 &rotation)
{
	for (int i = 0; i < count; ++i)
	{
		const cS3DVector3 &source = *reinterpret_cast<const cS3DVector3 *>(reinterpret_cast<const char *>(normals) + i * normalStride);
		cS3DVector3 normal = rotation * source;
		cS3DVector3 color;
		if (normal.x >= 0.0f)
			color = mAxisColors[0] * normal[0];
		else
			color = -mAxisColors[1] * normal[0];
		if (normal.y >= 0.0f)
			color += mAxisColors[2] * normal[1];
		else
			color -= mAxisColors[3] * normal[1];
		if (normal.z >= 0.0f)
			color += mAxisColors[4] * normal[2];
		else
			color -= mAxisColors[5] * normal[2];

		if (color[0] > 1.0)
			color[0] = 1.0f;
		if (color[1] > 1.0)
			color[1] = 1.0f;
		if (color[2] > 1.0)
			color[2] = 1.0f;

		colors[i * colorStride + 2] = ColorToByte_007D7BF0(color[0]);
		colors[i * colorStride + 1] = ColorToByte_007D7BF0(color[1]);
		colors[i * colorStride] = ColorToByte_007D7BF0(color[2]);
		colors[i * colorStride + 3] = 255;
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
