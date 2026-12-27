// cSC4ParticlesEffect_005B2490::SetFloatParams (vtable 0x00AA0EA0, slot 5)
// 1.0f in .data, never folded; shared by the effect classes between 0x5B2490 and 0x5B9900
extern float DAT_00b0a664_005B2490;

struct cS3DVector3_005B2490
{
	float x, y, z;
	cS3DVector3_005B2490() {}
	cS3DVector3_005B2490(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_005B2490(const cS3DVector3_005B2490 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_005B2490 &operator=(const cS3DVector3_005B2490 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
	cS3DVector3_005B2490 &operator*=(float factor) { x *= factor; y *= factor; z *= factor; return *this; }
	cS3DVector3_005B2490 &operator+=(const cS3DVector3_005B2490 &o) { x += o.x; y += o.y; z += o.z; return *this; }
	// codegen-only: __forceinline on both, plain form tested here: they stay calls (0.413), the original expands them
	__forceinline cS3DVector3_005B2490 operator*(float factor) const { cS3DVector3_005B2490 result(*this); result *= factor; return result; }
	__forceinline cS3DVector3_005B2490 operator+(const cS3DVector3_005B2490 &o) const { cS3DVector3_005B2490 result(*this); result += o; return result; }
};
struct cS3DVector2_005B2490
{
	float x, y;
	void Set(float ax, float ay) { x = ax; y = ay; }
};
class cS3DBox3_005B2490
{
public:
	void GetCenter(cS3DVector3_005B2490 *center);                        // 0x46FFC0
	cS3DVector3_005B2490 min, max;
};

#define SLOT_005B2490(n) virtual void vfn_0x##n();   // slots without a known role are named after their vtable offset
#define SLOT4_005B2490(n) SLOT_005B2490(n##0) SLOT_005B2490(n##4) SLOT_005B2490(n##8) SLOT_005B2490(n##c)
class cISC4VisualEffect_005B2490
{
public:
	SLOT4_005B2490(0) SLOT_005B2490(10)
	virtual bool SetFloatParams(int type, const float *values, int count);   // +0x14
	SLOT_005B2490(18) SLOT_005B2490(1c) SLOT4_005B2490(2)
	virtual void SetColor(const float *color);                  // +0x30, slot of parameter type 5
};
class cSC4ParticlesEffect_005B2490 : public cISC4VisualEffect_005B2490
{
public:
	virtual bool SetFloatParams(int type, const float *values, int count);

private:
	char pad_0x004[0xfc - 4];
	cS3DVector3_005B2490 field_0xfc;
	char pad_0x108[0x178 - 0x108];
	cS3DVector3_005B2490 mPosition;                                      // +0x178
	float mPositionScale;                                       // +0x184
	char pad_0x188[0x1a0 - 0x188];
	cS3DBox3_005B2490 mBounds;                                           // +0x1a0
	char pad_0x1b8[0x1c4 - 0x1b8];
	cS3DVector2_005B2490 field_0x1c4;
	float field_0x1cc;
	float field_0x1d0;
	cS3DVector3_005B2490 field_0x1d4;
	float field_0x1e0;
	float field_0x1e4;
};

#pragma code_seg(".text$005B2490")
bool cSC4ParticlesEffect_005B2490::SetFloatParams(int type, const float *values, int)
{
	switch (type)
	{
	case 0:
		field_0x1cc = values[0];
		return true;
	case 1:
		field_0x1e4 = values[0];
		return true;
	case 2:
		field_0x1e0 = values[0];
		return true;
	case 3:
		field_0x1d0 = values[0];
		return true;
	case 4:
		field_0x1d4.Set(values[0], values[1], values[2]);
		return true;
	case 5:
		SetColor(values);
		return true;
	case 10:
		mPosition = *reinterpret_cast<const cS3DVector3_005B2490 *>(values);
		return true;
	case 11:
		mPositionScale = values[0];
		return true;
	case 9:
	{
		// a ray: values holds its origin and its direction; the position is where it meets the height of the box centre
		const cS3DVector3_005B2490 &origin = *reinterpret_cast<const cS3DVector3_005B2490 *>(values);
		cS3DVector3_005B2490 center;
		mBounds.GetCenter(&center);
		float height = center.y - values[1];
		cS3DVector3_005B2490 offset(height * values[3], height * values[4], height * values[5]);
		mPosition = offset * (DAT_00b0a664_005B2490 / values[4]) + origin;
		mPositionScale = 1.0f;
		return true;
	}
	case 15:
		field_0xfc = *reinterpret_cast<const cS3DVector3_005B2490 *>(values);
		return true;
	case 0x102:
		field_0x1c4.Set(values[0], values[1]);
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
