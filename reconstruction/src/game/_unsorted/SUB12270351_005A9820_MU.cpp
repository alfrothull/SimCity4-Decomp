// Adds one triangle of a mesh as a particle: the particle sits at the triangle's centre and the corners are kept
// relative to it, all in world space. Member names are taken from what this function does with them.
// codegen-only: the four marks; the original expands the transform code everywhere, plain forms stay calls
// (tested in 0x005A9150, which uses the same transform class).
#include <vector>

extern float DAT_00b22d40_005A9820;                                     // fill value of an unset vector component (see 0x5A6340)

struct cS3DVector3_005A9820
{
	float x, y, z;

	cS3DVector3_005A9820() : x(DAT_00b22d40_005A9820), y(DAT_00b22d40_005A9820), z(DAT_00b22d40_005A9820) {}
	cS3DVector3_005A9820(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_005A9820(const cS3DVector3_005A9820 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_005A9820 &operator=(const cS3DVector3_005A9820 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3_005A9820 &operator*=(float factor) { x *= factor; y *= factor; z *= factor; return *this; }
	cS3DVector3_005A9820 &operator+=(const cS3DVector3_005A9820 &o) { x += o[0]; y += o[1]; z += o[2]; return *this; }
	cS3DVector3_005A9820 operator-() const { return cS3DVector3_005A9820(-x, -y, -z); }
	float &operator[](int i) { return (&x)[i]; }
	float operator[](int i) const { return (&x)[i]; }
};
inline cS3DVector3_005A9820 operator+(const cS3DVector3_005A9820 &a, const cS3DVector3_005A9820 &b) { return cS3DVector3_005A9820(a.x + b.x, a.y + b.y, a.z + b.z); }
inline cS3DVector3_005A9820 operator-(const cS3DVector3_005A9820 &a, const cS3DVector3_005A9820 &b) { return cS3DVector3_005A9820(a.x - b.x, a.y - b.y, a.z - b.z); }
inline cS3DVector3_005A9820 operator*(const cS3DVector3_005A9820 &v, float factor) { return cS3DVector3_005A9820(v.x * factor, v.y * factor, v.z * factor); }

// divides by loading 1.0f from .data, it is never folded
extern float DAT_00b0a57c_005A9820;
inline cS3DVector3_005A9820 operator/(const cS3DVector3_005A9820 &v, float divisor) { float inverse = DAT_00b0a57c_005A9820 / divisor; return v * inverse; }

inline float Dot_005A9820(const cS3DVector3_005A9820 &a, const cS3DVector3_005A9820 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
struct cS3DMatrix3_005A9820
{
	cS3DVector3_005A9820 rows[3];

	__forceinline cS3DMatrix3_005A9820(const cS3DMatrix3_005A9820 &o) { rows[0] = o.rows[0]; rows[1] = o.rows[1]; rows[2] = o.rows[2]; }
	cS3DMatrix3_005A9820 &operator=(const cS3DMatrix3_005A9820 &o) { rows[0] = o.rows[0]; rows[1] = o.rows[1]; rows[2] = o.rows[2]; return *this; }
};
inline cS3DVector3_005A9820 operator*(const cS3DMatrix3_005A9820 &a, const cS3DVector3_005A9820 &v)
{
	return cS3DVector3_005A9820(Dot_005A9820(a.rows[0], v), Dot_005A9820(a.rows[1], v), Dot_005A9820(a.rows[2], v));
}

struct cS3DTransform_005A9820
{
	unsigned char changeCount_005A9820;
	unsigned char flags;                                        // 0 while it is the identity
	cS3DMatrix3_005A9820 rotation;                                       // +0x04
	cS3DVector3_005A9820 position;                                       // +0x28
	float scale;                                                // +0x34

	__forceinline cS3DTransform_005A9820(const cS3DTransform_005A9820 &o)
		: changeCount_005A9820(0), rotation(o.rotation), position(o.position), scale(o.scale)
	{
		flags = o.flags;
	}
	__forceinline void TransformVector(cS3DVector3_005A9820 &v) const { v = rotation * v; v *= scale; }
	__forceinline void TransformPoint(cS3DVector3_005A9820 &v) const { v = rotation * v; v *= scale; v += position; }
};

struct cS3DVector2_005A9820
{
	float x, y;

	cS3DVector2_005A9820() : x(0.0f), y(0.0f) {}
	cS3DVector2_005A9820(float ax, float ay) : x(ax), y(ay) {}
	cS3DVector2_005A9820(const cS3DVector2_005A9820 &o) : x(o.x), y(o.y) {}
	cS3DVector2_005A9820 &operator=(const cS3DVector2_005A9820 &o) { x = o.x; y = o.y; return *this; }
	cS3DVector2_005A9820 operator+(const cS3DVector2_005A9820 &o) const { return cS3DVector2_005A9820(x + o.x, y + o.y); }
	cS3DVector2_005A9820 operator-(const cS3DVector2_005A9820 &o) const { return cS3DVector2_005A9820(x - o.x, y - o.y); }
};

struct cSC4EffectsParticle_005A9820
{
	unsigned char pad_0x00[0x18];
	unsigned char field_0x18;
	unsigned char pad_0x19[0x44 - 0x19];
	int triangle;                                               // +0x44, index into mTriangles
};

struct tTriangle_005A9820                                                // 0x3c bytes
{
	tTriangle_005A9820();                                                // 0x5A6340
	tTriangle_005A9820(const tTriangle_005A9820 &o);                              // 0x5A6220

	cS3DVector3_005A9820 corners[3];                                     // seen from the particle's position
	cS3DVector2_005A9820 texCoords[3];                                   // +0x24
};

#define SLOT_005A9820(n) virtual void vfn_0x##n();   // slots without a known role are named after their vtable offset
#define SLOT4_005A9820(n) SLOT_005A9820(n##0) SLOT_005A9820(n##4) SLOT_005A9820(n##8) SLOT_005A9820(n##c)
class cISC4VisualEffect_005A9820
{
public:
	SLOT4_005A9820(0) SLOT4_005A9820(1) SLOT_005A9820(20)
};
class cIParticleHandler_005A9820
{
public:
	SLOT4_005A9820(0) SLOT4_005A9820(1) SLOT_005A9820(20) SLOT_005A9820(24) SLOT_005A9820(28)
	virtual void InitParticle_005A9820(cSC4EffectsParticle_005A9820 *particle);   // +0x2c
};

class cSC4ParticlesEffect_005A9820 : public cISC4VisualEffect_005A9820, public cIParticleHandler_005A9820
{
public:
	cSC4EffectsParticle_005A9820 *CreateParticle_005A9820(const cS3DVector3_005A9820 &position);   // 0x5A8930

protected:
	unsigned char pad_0x008[0x8c - 8];
	cS3DTransform_005A9820 mTransform;                                   // +0x8c
	unsigned char pad_0x0c4[0x220 - 0xc4];
};

class cSC4TriangleParticlesEffect_005A9820 : public cSC4ParticlesEffect_005A9820
{
public:
	void AddTriangle(const cS3DVector3_005A9820 *vertices, const cS3DVector2_005A9820 *texCoords, const int *indices, unsigned char flag);

private:
	std::vector<tTriangle_005A9820> mTriangles;                          // +0x220
};

#pragma code_seg(".text$005A9820")
void cSC4TriangleParticlesEffect_005A9820::AddTriangle(const cS3DVector3_005A9820 *vertices, const cS3DVector2_005A9820 *texCoords, const int *indices, unsigned char flag)
{
	// all three are read before the transform is copied and stay in registers
	int index0 = indices[0], index1 = indices[1], index2 = indices[2];
	cS3DTransform_005A9820 transform(mTransform);
	cS3DVector3_005A9820 edge0_005A9820(vertices[index0] - vertices[index1]);
	cS3DVector3_005A9820 edge2_005A9820(vertices[index2] - vertices[index1]);
	cS3DVector3_005A9820 center_005A9820((edge2_005A9820 + edge0_005A9820) / 3.0f);
	transform.TransformVector(edge0_005A9820);
	transform.TransformVector(edge2_005A9820);
	transform.TransformVector(center_005A9820);
	cS3DVector3_005A9820 origin(vertices[index1]);
	transform.TransformPoint(origin);

	cS3DVector2_005A9820 texEdge0_005A9820(texCoords[index0] - texCoords[index1]);
	cS3DVector2_005A9820 texEdge2_005A9820(texCoords[index2] - texCoords[index1]);
	cS3DVector2_005A9820 texOrigin_005A9820(texCoords[index1]);

	int index = mTriangles.size();
	tTriangle_005A9820 triangle;
	triangle.corners[0] = -center_005A9820;
	triangle.corners[1] = edge2_005A9820;
	triangle.corners[2] = edge0_005A9820;
	triangle.texCoords[0] = texOrigin_005A9820;
	triangle.texCoords[1] = texOrigin_005A9820 + texEdge2_005A9820;
	triangle.texCoords[2] = texOrigin_005A9820 + texEdge0_005A9820;
	mTriangles.push_back(triangle);

	cSC4EffectsParticle_005A9820 *particle = CreateParticle_005A9820(origin + center_005A9820);
	particle->field_0x18 = flag;
	particle->triangle = index;
	InitParticle_005A9820(particle);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
