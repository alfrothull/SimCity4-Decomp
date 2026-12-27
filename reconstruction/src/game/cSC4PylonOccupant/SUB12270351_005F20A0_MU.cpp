#include <math.h>
#pragma intrinsic(sin, cos, atan2)
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
struct cS3DVector3_005F20A0
{
	float x, y, z;
	cS3DVector3_005F20A0() {}
	cS3DVector3_005F20A0(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_005F20A0(const cS3DVector3_005F20A0 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_005F20A0 &operator=(const cS3DVector3_005F20A0 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3_005F20A0 operator-(const cS3DVector3_005F20A0 &o) const { return cS3DVector3_005F20A0(x - o.x, y - o.y, z - o.z); }
	cS3DVector3_005F20A0 operator+(const cS3DVector3_005F20A0 &o) const { return cS3DVector3_005F20A0(x + o.x, y + o.y, z + o.z); }
	cS3DVector3_005F20A0 &operator+=(const cS3DVector3_005F20A0 &o) { x += o.x; y += o.y; z += o.z; return *this; }
	cS3DVector3_005F20A0 &operator*=(float s) { x *= s; y *= s; z *= s; return *this; }
	float &operator[](int i) { return (&x)[i]; }
	const float &operator[](int i) const { return (&x)[i]; }
	float Dot(const cS3DVector3_005F20A0 &o) const { return x * o.x + y * o.y + z * o.z; }
	cS3DVector3_005F20A0 operator*(float s) const { return cS3DVector3_005F20A0(x * s, y * s, z * s); }
};
inline float Max(float a, float b) { return a > b ? a : b; }
inline float Min_005F20A0(float a, float b) { return a < b ? a : b; }
struct cS3DMatrix3_005F20A0
{
	cS3DVector3_005F20A0 rows[3];
	cS3DVector3_005F20A0 operator*(const cS3DVector3_005F20A0 &v) const { return cS3DVector3_005F20A0(rows[0].Dot(v), rows[1].Dot(v), rows[2].Dot(v)); }
	cS3DVector3_005F20A0 Column(int i) const { return cS3DVector3_005F20A0(rows[0][i], rows[1][i], rows[2][i]); }
	void SetColumn(int i, cS3DVector3_005F20A0 v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
	void SetIdentity()
	{
		SetColumn(0, cS3DVector3_005F20A0(1.0f, 0.0f, 0.0f));
		SetColumn(1, cS3DVector3_005F20A0(0.0f, 1.0f, 0.0f));
		SetColumn(2, cS3DVector3_005F20A0(0.0f, 0.0f, 1.0f));
	}
};
struct cS3DTransform_005F20A0
{
	uint8_t serial;           // +0x00, change counter
	uint8_t flags;            // +0x01: 1 = moved, 2 = scaled, 4 = rotated
	cS3DMatrix3_005F20A0 rotation;     // +0x04
	cS3DVector3_005F20A0 position;     // +0x28
	float scale;              // +0x34
	void ClearScale()
	{
		if (scale != 1.0f)
		{
			scale = 1.0f;
			flags &= ~2;
			serial++;
		}
	}
	void ClearRotation()
	{
		if (flags & 4)
		{
			rotation.SetIdentity();
			flags &= ~4;
			serial++;
		}
	}
	// codegen-only (tested: plain inline leaves a call): __forceinline
	__forceinline void RotateY(float angle)
	{
		float c = (float)cos(angle);
		float s = (float)sin(angle);
		cS3DVector3_005F20A0 side = rotation.Column(0);
		cS3DVector3_005F20A0 front = rotation.Column(2);
		rotation.SetColumn(0, side * c - front * s);
		rotation.SetColumn(2, side * s + front * c);
		flags |= 4;
		serial++;
	}
	// codegen-only (tested: plain inline leaves a call): __forceinline
	__forceinline cS3DVector3_005F20A0 TransformPoint(const cS3DVector3_005F20A0 &v) const 
	{
		cS3DVector3_005F20A0 result(rotation * v * scale);
		result += position;
		return result;
	}
};
struct cS3DBox3_005F20A0
{
	cS3DVector3_005F20A0 low, high;
};
struct sTextureVertex_005F20A0
{
	float x, y, z, u, v;
	void Set(float x_, float y_, float z_, float u_, float v_) { x = x_; y = y_; z = z_; u = u_; v = v_; }
};
class cSC4ViewCamera_005F20A0                                             // 0xB43DD8, name is a guess
{
public:
	char pad_0x00[0x18];
	float pitch;                                     // +0x18
	char pad_0x1c[0x38];
	cS3DVector3_005F20A0 direction;                           // +0x54
	float ViewportUnitsToWorldUnits(float units);    // 0x7F6690
};
class cISC4Occupant_005F20A0
{
public:
	virtual void vfn_0x00_005F20A0();
};
class cISC4OccupantManager_005F20A0
{
public:
	virtual void vfn_0x00_005F20A0(); virtual void vfn_0x04_005F20A0(); virtual void vfn_0x08_005F20A0(); virtual void vfn_0x0c_005F20A0(); virtual void vfn_0x10_005F20A0();
	virtual void vfn_0x14_005F20A0(); virtual void vfn_0x18_005F20A0(); virtual void vfn_0x1c_005F20A0(); virtual void vfn_0x20_005F20A0(); virtual void vfn_0x24_005F20A0();
	virtual void vfn_0x28_005F20A0(); virtual void vfn_0x2c_005F20A0(); virtual void vfn_0x30_005F20A0(); virtual void vfn_0x34_005F20A0(); virtual void vfn_0x38_005F20A0();
	virtual void vfn_0x3c_005F20A0(); virtual void vfn_0x40_005F20A0(); virtual void vfn_0x44_005F20A0(); virtual void vfn_0x48_005F20A0(); virtual void vfn_0x4c_005F20A0();
	virtual void vfn_0x50_005F20A0(); virtual void vfn_0x54_005F20A0(); virtual void vfn_0x58_005F20A0(); virtual void vfn_0x5c_005F20A0();
	virtual void vfn_0x60(cISC4Occupant_005F20A0 *occupant, int);   // +0x60
};
class cISC4City_005F20A0
{
public:
	virtual void vfn_0x00_005F20A0(); virtual void vfn_0x04_005F20A0(); virtual void vfn_0x08_005F20A0(); virtual void vfn_0x0c_005F20A0(); virtual void vfn_0x10_005F20A0();
	virtual void vfn_0x14_005F20A0(); virtual void vfn_0x18_005F20A0(); virtual void vfn_0x1c_005F20A0(); virtual void vfn_0x20_005F20A0(); virtual void vfn_0x24_005F20A0();
	virtual void vfn_0x28_005F20A0(); virtual void vfn_0x2c_005F20A0(); virtual void vfn_0x30_005F20A0(); virtual void vfn_0x34_005F20A0(); virtual void vfn_0x38_005F20A0();
	virtual void vfn_0x3c_005F20A0(); virtual void vfn_0x40_005F20A0(); virtual void vfn_0x44_005F20A0(); virtual void vfn_0x48_005F20A0(); virtual void vfn_0x4c_005F20A0();
	virtual void vfn_0x50_005F20A0(); virtual void vfn_0x54_005F20A0(); virtual void vfn_0x58_005F20A0(); virtual void vfn_0x5c_005F20A0(); virtual void vfn_0x60();
	virtual void vfn_0x64_005F20A0(); virtual void vfn_0x68_005F20A0(); virtual void vfn_0x6c_005F20A0(); virtual void vfn_0x70_005F20A0(); virtual void vfn_0x74_005F20A0();
	virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80_005F20A0(); virtual void vfn_0x84_005F20A0();
	virtual cISC4OccupantManager_005F20A0 *GetOccupantManager();    // +0x88
};
class cS3DModelInstance_005F20A0                                          // virtual base, name is a guess
{
public:
	virtual void vfn_0x00_005F20A0();
};
class cISC43DRender_005F20A0                                         // 0xB43DD0, name is a guess
{
public:
	virtual void vfn_0x00_005F20A0(); virtual void vfn_0x04_005F20A0(); virtual void vfn_0x08_005F20A0(); virtual void vfn_0x0c_005F20A0(); virtual void vfn_0x10_005F20A0();
	virtual void vfn_0x14_005F20A0(); virtual void vfn_0x18_005F20A0(); virtual void vfn_0x1c_005F20A0(); virtual void vfn_0x20_005F20A0(); virtual void vfn_0x24_005F20A0();
	virtual void vfn_0x28_005F20A0(); virtual void vfn_0x2c_005F20A0(); virtual void vfn_0x30_005F20A0(); virtual void vfn_0x34_005F20A0(); virtual void vfn_0x38_005F20A0();
	virtual void vfn_0x3c_005F20A0(); virtual void vfn_0x40_005F20A0(); virtual void vfn_0x44_005F20A0(); virtual void vfn_0x48_005F20A0(); virtual void vfn_0x4c_005F20A0();
	virtual void vfn_0x50_005F20A0(); virtual void vfn_0x54_005F20A0(); virtual void vfn_0x58_005F20A0(); virtual void vfn_0x5c_005F20A0(); virtual void vfn_0x60();
	virtual void vfn_0x64_005F20A0(); virtual void vfn_0x68_005F20A0(); virtual void vfn_0x6c_005F20A0(); virtual void vfn_0x70_005F20A0(); virtual void vfn_0x74_005F20A0();
	virtual void vfn_0x78(cS3DModelInstance_005F20A0 *model);       // +0x78
	virtual void vfn_0x7c(cS3DModelInstance_005F20A0 *model, int);  // +0x7C
};
extern cSC4ViewCamera_005F20A0 *gCamera_005F20A0;                                  // 0xB43DD8
extern cISC4City_005F20A0 *gCity_005F20A0;                                         // 0xB43CEC
extern cISC43DRender_005F20A0 *g3DRender_005F20A0;                       // 0xB43DD0
class cSC4PylonPart0_005F20A0
{
public:
	virtual void vfn_0x00_005F20A0();
	int field_0x04;
};
class cSC4PylonOccupantPart_005F20A0 : public cSC4PylonPart0_005F20A0, public cISC4Occupant_005F20A0
{
public:
	char pad_0x0c[0x37 - 0x0c];
	uint8_t placement;                               // +0x37: 1 = in the occupant manager, 2 = in the renderer
	char pad_0x38[8];
};
class cSC4PylonModelPart_005F20A0 : public virtual cS3DModelInstance_005F20A0 {};  // +0x40
class cSC4PylonOccupant_005F20A0 : public cSC4PylonOccupantPart_005F20A0, public cSC4PylonModelPart_005F20A0
{
public:
	bool RebuildCurrentTexture_005F20A0();                            // 0x5F1610
	void BuildCallNumberTexture_005F20A0(float width, float height);  // 0x5F1D00
	bool PlaceInOccupantManager_005F20A0(bool place);                 // 0x5F1010
	bool PlaceInRenderer_005F20A0(bool place);                        // 0x5F10B0
	void RebuildModel();
	char pad_0x44[0x68 - 0x44];
	bool needsRebuild;                               // +0x68
	int state;                                       // +0x6C
	char pad_0x70[4];
	int kind;                                        // +0x74
	char pad_0x78[4];
	cS3DTransform_005F20A0 transform;                         // +0x7C
	cS3DBox3_005F20A0 bounds;                                 // +0xB4
	cS3DBox3_005F20A0 worldBounds;                            // +0xCC
	sTextureVertex_005F20A0 vertices[4];                      // +0xE4
	char pad_0x134[0x18];
	short callNumber;                                // +0x14C
	char pad_0x14e[0x1a4 - 0x14e];
	bool selected;                                   // +0x1A4
};
#pragma code_seg(".text$005F20A0")
void cSC4PylonOccupant_005F20A0::RebuildModel()
{
	cSC4ViewCamera_005F20A0 *camera = gCamera_005F20A0;
	float width = camera->ViewportUnitsToWorldUnits(44.0f);
	float height = camera->ViewportUnitsToWorldUnits(150.0f);
	float halfWidth = width * 0.5f;
	height = height / (float)cos(camera->pitch);
	RebuildCurrentTexture_005F20A0();
	float bottom, step;
	if (kind != 4)
	{
		step = 0.171875f;
		bottom = 0.5859375f;
	}
	else
	{
		step = 0.203125f;
		bottom = 0.69247156f;
	}
	int column = state;
	if (selected)
		column = 3;
	else if (column == 0)
		column = 1;
	float left = (float)column * step;
	float right = step + left;
	vertices[0].x = -halfWidth;
	vertices[0].y = height;
	vertices[0].z = 0.0f;
	vertices[0].u = left;
	vertices[0].v = 0.0f;
	vertices[1].x = -halfWidth;
	vertices[1].y = 0.0f;
	vertices[1].z = 0.0f;
	vertices[1].u = left;
	vertices[1].v = bottom;
	vertices[2].x = halfWidth;
	vertices[2].y = 0.0f;
	vertices[2].z = 0.0f;
	vertices[2].u = right;
	vertices[2].v = bottom;
	vertices[3].x = halfWidth;
	vertices[3].y = height;
	vertices[3].z = 0.0f;
	vertices[3].u = right;
	vertices[3].v = 0.0f;
	transform.ClearScale();
	transform.ClearRotation();
	transform.RotateY((float)atan2(-camera->direction.x, -camera->direction.z));
	cS3DVector3_005F20A0 lowCorner_005F20A0(-halfWidth, 0.0f, 0.0f);
	cS3DVector3_005F20A0 highCorner_005F20A0(halfWidth, height, 0.0f);
	bounds.high = highCorner_005F20A0;
	bounds.low = lowCorner_005F20A0;
	cS3DVector3_005F20A0 first = transform.TransformPoint(lowCorner_005F20A0);
	cS3DVector3_005F20A0 second = transform.TransformPoint(highCorner_005F20A0);
	cS3DVector3_005F20A0 high(Max(first.x, second.x), Max(first.y, second.y), Max(first.z, second.z));
	cS3DVector3_005F20A0 low(Min_005F20A0(first.x, second.x), Min_005F20A0(first.y, second.y), Min_005F20A0(first.z, second.z));
	worldBounds.high = high;
	worldBounds.low = low;
	if (callNumber != 0)
		BuildCallNumberTexture_005F20A0(width, height);
	cISC43DRender_005F20A0 *renderer = g3DRender_005F20A0;
	cISC4OccupantManager_005F20A0 *manager = gCity_005F20A0->GetOccupantManager();
	if (placement & 2)
	{
		renderer->vfn_0x78(this);
		renderer->vfn_0x7c(this, 3);
		if (placement & 1)
			manager->vfn_0x60(this, 0);
	}
	else
	{
		if (placement & 1)
			manager->vfn_0x60(this, 0);
		else
			PlaceInOccupantManager_005F20A0(true);
		if (placement & 1)
			PlaceInRenderer_005F20A0(true);
	}
	needsRebuild = false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
