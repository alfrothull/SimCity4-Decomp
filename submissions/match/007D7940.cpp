// cSC4LightingManager::GetTerrainColor (vtable 0x00ABB530, slot 25): color of a terrain point, less the share of the floor light
struct cS3DVector3
{
	float x, y, z;
	cS3DVector3() {}
	cS3DVector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3(const cS3DVector3 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3 &operator=(const cS3DVector3 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3 operator-(const cS3DVector3 &o) const { return cS3DVector3(x - o.x, y - o.y, z - o.z); }
	cS3DVector3 operator*(float factor) const { return cS3DVector3(x * factor, y * factor, z * factor); }
	float Dot(const cS3DVector3 &o) const { return x * o.x + y * o.y + z * o.z; }
};

inline unsigned char ColorToByte(float value)
{
	float biased = value + 49152.0f;
	unsigned int fixed = *reinterpret_cast<unsigned int *>(&biased) - 0x47400000;
	return static_cast<unsigned char>(fixed - (fixed >> 8));
}

// codegen-only: the altitude goes through a double temporary; known only from the bytes
inline float GetLandAltitude(const double &altitude, float heightAboveLand)
{
	return static_cast<float>(altitude - heightAboveLand);
}

// codegen-only: a function of its own, with the double 1.0; known only from the bytes
inline cS3DVector3 GetWallColor(const cS3DVector3 &color, float light)
{
	return color * (1.0 - light * light);
}

#define SLOT(n) virtual void vfn_0x##n();   // slots are named after their vtable offset
#define SLOT4(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)
class cSC4LightingManager
{
public:
	SLOT4(0) SLOT4(1) SLOT4(2) SLOT4(3) SLOT4(4) SLOT(50) SLOT(54) SLOT(58)
	virtual cS3DVector3 GetColor(const cS3DVector3 &normal);                        // +0x5c
	float GetHeightAboveLand(const cS3DVector3 &position);                          // 0x007D6A00
	float GetShadowDepth(const cS3DVector3 &position);                              // 0x007D6950
	cS3DVector3 BendShadowedNormal(const cS3DVector3 &normal, float shadowDepth);   // 0x007D68B0
	void GetTerrainColor(const cS3DVector3 &position, const cS3DVector3 &normal,
		unsigned char *red, unsigned char *green, unsigned char *blue);

private:
	float GetFloorLight(const cS3DVector3 &position) const { return (position - mFloorLightPosition).Dot(mFloorLightDirection); }

	char pad_0x004[0x14c - 4];
	cS3DVector3 mFloorLightPosition;     // +0x14c
	cS3DVector3 mFloorLightDirection;    // +0x158
	char pad_0x164[0x1d4 - 0x164];
	bool mShadowsEnabled;                // +0x1d4
};

#pragma code_seg(".text$007D7940")
void cSC4LightingManager::GetTerrainColor(const cS3DVector3 &position, const cS3DVector3 &normal,
	unsigned char *red, unsigned char *green, unsigned char *blue)
{
	float shadowDepth = 0.0f;
	if (mShadowsEnabled)
	{
		cS3DVector3 land;
		land.x = position.x;
		float height = GetHeightAboveLand(position);
		land.y = GetLandAltitude(position.y, height);
		land.z = position.z;
		shadowDepth = GetShadowDepth(land);
	}
	if (shadowDepth > 0.0f)
	{
		cS3DVector3 bentNormal = BendShadowedNormal(normal, shadowDepth);
		float light = GetFloorLight(position);
		cS3DVector3 wallColor = GetWallColor(GetColor(bentNormal), light);
		*red = ColorToByte(wallColor.x);
		*green = ColorToByte(wallColor.y);
		*blue = ColorToByte(wallColor.z);
	}
	else
	{
		float light = GetFloorLight(position);
		cS3DVector3 wallColor = GetWallColor(GetColor(normal), light);
		*red = ColorToByte(wallColor.x);
		*green = ColorToByte(wallColor.y);
		*blue = ColorToByte(wallColor.z);
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
