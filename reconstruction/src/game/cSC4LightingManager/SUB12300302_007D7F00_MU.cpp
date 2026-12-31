// cSC4LightingManager::GetTerrainVertexColors (vtable 0x00ABB530, slot 28): colors a row of terrain vertices
#include <vector>
#include "cS3DVector3.h"

inline cS3DVector3 operator*(const cS3DVector3 &v, const cS3DVector3 &o) { return cS3DVector3(v.x * o.x, v.y * o.y, v.z * o.z); }

inline unsigned char ColorToByte_007D7F00(float value)
{
	float biased = value + 49152.0f;
	unsigned int fixed = *reinterpret_cast<unsigned int *>(&biased) - 0x47400000;
	return static_cast<unsigned char>(fixed - (fixed >> 8));
}

#define SLOT(n) virtual void vfn_0x##n();   // slots are named after their vtable offset
#define SLOT4(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)
class cSC4LightingManager
{
public:
	SLOT4(0) SLOT4(1) SLOT4(2) SLOT4(3) SLOT4(4) SLOT(50) SLOT(54) SLOT(58)
	virtual cS3DVector3 GetColor(const cS3DVector3 &normal);   // +0x5c
	cS3DVector3 BendShadowedNormal(const cS3DVector3 &normal, float shadowDepth);   // 0x007D68B0
	void GetTerrainVertexColors(int z, int x, int count, const cS3DVector3 *normals, int normalStride,
		unsigned char *colors, int colorStride);

private:
	float GetHeight(int x, int z) const { return mHeights[mXStride * x + mZStride * z + mFirstVertex]; }
	float GetShadowDepth(int x, int z) const { return GetShade(x, z) - GetHeight(x, z); }
	float GetShade(int x, int z) const { return mShades[mXStride * x + mZStride * z + mFirstVertex]; }

	char pad_0x004[0x70 - 4];
	cS3DVector3 mTerrainTint;            // +0x70
	char pad_0x07c[0x144 - 0x7c];
	float mCellSize;                     // +0x144
	char pad_0x148[4];
	cS3DVector3 mFloorLightPosition;     // +0x14c
	cS3DVector3 mFloorLightDirection;    // +0x158
	float field_0x164;
	cS3DVector3 mFloorLightColor;        // +0x168
	char pad_0x174[0x18c - 0x174];
	std::vector<float> mHeights;         // +0x18c
	std::vector<float> mShades;          // +0x198
	char pad_0x1a4[0x1c8 - 0x1a4];
	int mXStride;                        // +0x1c8
	int mZStride;                        // +0x1cc
	int mFirstVertex;                    // +0x1d0
	bool mShadowsEnabled;                // +0x1d4
};

inline void StoreColor_007D7F00(const cS3DVector3 &color, unsigned char *red, unsigned char *green, unsigned char *blue)
{
	*red = ColorToByte_007D7F00(color.x);
	*green = ColorToByte_007D7F00(color.y);
	*blue = ColorToByte_007D7F00(color.z);
}

#pragma code_seg(".text$007D7F00")
void cSC4LightingManager::GetTerrainVertexColors(int z, int x, int count, const cS3DVector3 *normals, int normalStride,
	unsigned char *colors, int colorStride)
{
	const char *normal = reinterpret_cast<const char *>(normals);
	cS3DVector3 color;
	if (mShadowsEnabled)
	{
		cS3DVector3 position(x * mCellSize, 0.0f, z * mCellSize);
		unsigned char *pixel = colors;
		for (int i = 0; i < count; ++i)
		{
			float floorLight = (position - mFloorLightPosition).Dot(mFloorLightDirection);
			floorLight = floorLight * floorLight;
			int column = x + i;
			float shadowDepth = GetShadowDepth(column, z);
			if (shadowDepth > 0.0f)
				color = GetColor(BendShadowedNormal(*reinterpret_cast<const cS3DVector3 *>(normal), shadowDepth));
			else
				color = GetColor(*reinterpret_cast<const cS3DVector3 *>(normal));
			cS3DVector3 wallColor = color * (1.0f - floorLight);
			StoreColor_007D7F00(wallColor, &pixel[0], &pixel[1], &pixel[2]);
			cS3DVector3 floorColor = mFloorLightColor * floorLight + color * mTerrainTint;
			StoreColor_007D7F00(floorColor, &pixel[3], &pixel[4], &pixel[5]);
			position.x += mCellSize;
			normal += normalStride;
			pixel += colorStride;
		}
	}
	else
	{
		unsigned char *pixel = colors;
		for (int i = 0; i < count; ++i)
		{
			color = GetColor(*reinterpret_cast<const cS3DVector3 *>(normal));
			StoreColor_007D7F00(color, &pixel[0], &pixel[1], &pixel[2]);
			cS3DVector3 floorColor = color * mTerrainTint;
			StoreColor_007D7F00(floorColor, &pixel[3], &pixel[4], &pixel[5]);
			normal += normalStride;
			pixel += colorStride;
		}
	}
}

#pragma code_seg()
