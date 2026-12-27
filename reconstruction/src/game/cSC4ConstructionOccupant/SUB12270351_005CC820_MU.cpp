#include <math.h>
#include "gzcom.h"
#pragma intrinsic(sin, cos)
#define SLOT_005CC820(n) virtual void vfn_##n() = 0;
#define SLOT4(n) SLOT_005CC820(n##0) SLOT_005CC820(n##4) SLOT_005CC820(n##8) SLOT_005CC820(n##c)
struct cS3DVector3_005CC820
{
	float x, y, z;
	cS3DVector3_005CC820() {}
	cS3DVector3_005CC820(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_005CC820(const cS3DVector3_005CC820 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_005CC820 &operator=(const cS3DVector3_005CC820 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3_005CC820 operator-(const cS3DVector3_005CC820 &o) const { return cS3DVector3_005CC820(x - o.x, y - o.y, z - o.z); }
	cS3DVector3_005CC820 operator+(const cS3DVector3_005CC820 &o) const { return cS3DVector3_005CC820(x + o.x, y + o.y, z + o.z); }
	cS3DVector3_005CC820 operator*(const float &f) const { return cS3DVector3_005CC820(x * f, y * f, z * f); }
	void Set(float x_, float y_, float z_) { x = x_; y = y_; z = z_; }
	float &operator[](int i) { return (&x)[i]; }
	const float &operator[](int i) const { return (&x)[i]; }
};
// codegen-only: __forceinline on the two constructors and the two RotateY, as in 00547EF0 and 0055E550: a plain inline RotateY
// leaves a call here (tested), the binary has none
struct cS3DMatrix3_005CC820
{
	cS3DVector3_005CC820 rows[3];
	inline cS3DMatrix3_005CC820() {}
	void SetIdentity()
	{
		SetColumn_005CC820(0, cS3DVector3_005CC820(1.0f, 0.0f, 0.0f));
		SetColumn_005CC820(1, cS3DVector3_005CC820(0.0f, 1.0f, 0.0f));
		SetColumn_005CC820(2, cS3DVector3_005CC820(0.0f, 0.0f, 1.0f));
	}
	cS3DVector3_005CC820 Column_005CC820(int i) const { return cS3DVector3_005CC820(rows[0][i], rows[1][i], rows[2][i]); }
	void SetColumn_005CC820(int i, const cS3DVector3_005CC820 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
	__forceinline void RotateY(float angle)
	{
		float cosine = (float)cos(angle);
		float sine = (float)sin(angle);
		cS3DVector3_005CC820 side = Column_005CC820(0);
		cS3DVector3_005CC820 front = Column_005CC820(2);
		SetColumn_005CC820(0, side * cosine - front * sine);
		SetColumn_005CC820(2, side * sine + front * cosine);
	}
};

struct cS3DTransform_005CC820
{
	enum { kTranslated = 1, kScaled = 2, kRotated = 4 };

	unsigned char changeCount;     // +0x00
	unsigned char changeFlags;     // +0x01
	cS3DMatrix3_005CC820 rotation;          // +0x04
	cS3DVector3_005CC820 position;          // +0x28
	float scale;                   // +0x34

	inline cS3DTransform_005CC820()
	{
		rotation.SetIdentity();
		scale = 1.0f;
		position.Set(0.0f, 0.0f, 0.0f);
		changeFlags = 0;
		changeCount = 0;
	}
	void SetPosition(const cS3DVector3_005CC820 &newPosition)
	{
		position = newPosition;
		changeFlags |= kTranslated;
		++changeCount;
	}
	__forceinline void RotateY(float angle)
	{
		rotation.RotateY(angle);
		changeFlags |= kRotated;
		++changeCount;
	}
};
class cISC4ModelInstance_005CC820 : public cIGZUnknown         // the interface names are guesses
{
public:
	SLOT_005CC820(0x0c)
	virtual void Attach(void *owner) = 0;             // +0x10
	SLOT_005CC820(0x14) SLOT_005CC820(0x18) SLOT_005CC820(0x1c) SLOT_005CC820(0x20)
	virtual void GetTransform(cS3DTransform_005CC820 *transform) = 0;   // +0x24
	virtual void SetTransform(cS3DTransform_005CC820 *transform) = 0;   // +0x28
};
class cISC4ModelResource_005CC820 : public cIGZUnknown
{
public:
	SLOT_005CC820(0x0c) SLOT_005CC820(0x10)
	virtual void CreateInstance(int, cISC4ModelInstance_005CC820 **instance) = 0;   // +0x14
};
struct cGZPersistResourceKey
{
	uint32_t type, group, instance;
	cGZPersistResourceKey(uint32_t t, uint32_t g, uint32_t i) : type(t), group(g), instance(i) {}
};
class cIGZPersistResourceManager_005CC820 : public cIGZUnknown
{
public:
	virtual bool GetResource(const cGZPersistResourceKey &key, uint32_t interfaceID, void **result, uint32_t, void *) = 0;   // +0x0c
};
extern cIGZPersistResourceManager_005CC820 *DAT_00b43ca8_005CC820;
extern const uint32_t DAT_00aa1e7c_005CC820[];                 // crane model instance by type
extern float DAT_00b0a7e0_005CC820;                            // 1.5f, crane base size
struct cCraneVertex_005CC820
{
	float x, y, z;
	uint8_t color[4];
};
class cSC4ConstructionOccupant_005CC820
{
public:
	void CreateCrane(float x, float z, int type);

	char pad_0x000[8];
	char ownerPart[0xac - 8];                         // +0x08, a second base
	float baseHeight;                                 // +0xac
	char pad_0x0b0[0x104 - 0xb0];
	cISC4ModelInstance_005CC820 *craneModel;                   // +0x104
	cS3DVector3_005CC820 cranePosition;                        // +0x108
	cCraneVertex_005CC820 *craneVertices;                      // +0x114
	char pad_0x118[0x178 - 0x118];
	float craneMinAngle;                                 // +0x178
	float craneMaxAngle;                                 // +0x17c
};
#pragma code_seg(".text$005CC820")
void cSC4ConstructionOccupant_005CC820::CreateCrane(float x, float z, int type)
{
	cISC4ModelResource_005CC820 *resource;
	cISC4ModelInstance_005CC820 *instance = 0;
	cGZPersistResourceKey key(0x5ad0e817, 0xbadb57f1, DAT_00aa1e7c_005CC820[type]);
	if (DAT_00b43ca8_005CC820->GetResource(key, 0x9ad0e7e3, (void **)&resource, 0, 0))
	{
		resource->CreateInstance(0, &instance);
		if (instance)
		{
			craneModel = instance;
			cS3DTransform_005CC820 transform;
			instance->GetTransform(&transform);
			cranePosition = cS3DVector3_005CC820(x, 0.0f, z);
			transform.SetPosition(cranePosition);
			transform.RotateY(craneMinAngle + (craneMaxAngle - craneMinAngle * 0.5f));
			instance->SetTransform(&transform);
			instance->Attach(ownerPart);
		}
		resource->Release();
	}
	if (craneVertices)
		delete[] craneVertices;
	craneVertices = new cCraneVertex_005CC820[16];
	static float half = DAT_00b0a7e0_005CC820 * 0.5f;
	static float corners[4][2] = { { -half, -half }, { half, -half }, { half, half }, { -half, half } };
	float bottom = baseHeight;
	float top = bottom + 0.1;
	cCraneVertex_005CC820 *vertex = craneVertices;
	vertex->x = corners[0][0] + x;
	vertex->y = bottom;
	vertex->z = corners[0][1] + z;
	vertex++;
	*vertex = vertex[-1];
	vertex->y = top;
	vertex++;
	vertex->x = corners[1][0] + x;
	vertex->y = top;
	vertex->z = corners[1][1] + z;
	vertex++;
	*vertex = vertex[-1];
	vertex->y = bottom;
	vertex++;
	vertex->x = corners[1][0] + x;
	vertex->y = bottom;
	vertex->z = corners[1][1] + z;
	vertex++;
	*vertex = vertex[-1];
	vertex->y = top;
	vertex++;
	vertex->x = corners[2][0] + x;
	vertex->y = top;
	vertex->z = corners[2][1] + z;
	vertex++;
	*vertex = vertex[-1];
	vertex->y = bottom;
	vertex++;
	vertex->x = corners[2][0] + x;
	vertex->y = bottom;
	vertex->z = corners[2][1] + z;
	vertex++;
	*vertex = vertex[-1];
	vertex->y = top;
	vertex++;
	vertex->x = corners[3][0] + x;
	vertex->y = top;
	vertex->z = corners[3][1] + z;
	vertex++;
	*vertex = vertex[-1];
	vertex->y = bottom;
	vertex++;
	vertex->x = corners[3][0] + x;
	vertex->y = bottom;
	vertex->z = corners[3][1] + z;
	vertex++;
	*vertex = vertex[-1];
	vertex->y = top;
	vertex++;
	vertex->x = corners[0][0] + x;
	vertex->y = top;
	vertex->z = corners[0][1] + z;
	vertex++;
	*vertex = vertex[-1];
	vertex->y = bottom;
	vertex++;
	vertex = craneVertices;
	for (int i = 0; i < 16; i++, vertex++)
	{
		vertex->color[3] = 0xff;
		vertex->color[0] = 0x80;
		vertex->color[1] = 0x80;
		vertex->color[2] = 0x80;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
