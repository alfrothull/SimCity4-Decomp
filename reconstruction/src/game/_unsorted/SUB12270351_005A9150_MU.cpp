// Splits a quad of a mesh into divisions x divisions pieces and adds each as a particle with its own triangle, all in
// world space. Member names are taken from what this function does with them; classes as in 0x005A9820.
// codegen-only: the four __forceinline marks, the original expands all of them; tested here one at a time, the plain forms
// stay calls (matrix copy 0.546, transform copy 0.667, TransformVector 0.666, TransformPoint 0.517).
#include <vector>

extern float DAT_00b22d40_005A9150;                                     // fill value of an unset vector component (see 0x5A6340)

struct cS3DVector3_005A9150
{
	float x, y, z;

	cS3DVector3_005A9150() : x(DAT_00b22d40_005A9150), y(DAT_00b22d40_005A9150), z(DAT_00b22d40_005A9150) {}
	cS3DVector3_005A9150(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_005A9150(const cS3DVector3_005A9150 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_005A9150 &operator=(const cS3DVector3_005A9150 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3_005A9150 &operator*=(float factor) { x *= factor; y *= factor; z *= factor; return *this; }
	cS3DVector3_005A9150 &operator+=(const cS3DVector3_005A9150 &o) { x += o.x; y += o.y; z += o.z; return *this; }
	cS3DVector3_005A9150 operator+(const cS3DVector3_005A9150 &o) const { return cS3DVector3_005A9150(x + o.x, y + o.y, z + o.z); }
	cS3DVector3_005A9150 operator-(const cS3DVector3_005A9150 &o) const { return cS3DVector3_005A9150(x - o.x, y - o.y, z - o.z); }
	cS3DVector3_005A9150 operator-() const { return cS3DVector3_005A9150(-x, -y, -z); }
};
inline cS3DVector3_005A9150 operator*(const cS3DVector3_005A9150 &v, float factor) { return cS3DVector3_005A9150(v.x * factor, v.y * factor, v.z * factor); }

struct cS3DMatrix3_005A9150
{
	cS3DVector3_005A9150 rows[3];

	__forceinline cS3DMatrix3_005A9150(const cS3DMatrix3_005A9150 &o) { rows[0] = o.rows[0]; rows[1] = o.rows[1]; rows[2] = o.rows[2]; }
	cS3DMatrix3_005A9150 &operator=(const cS3DMatrix3_005A9150 &o) { rows[0] = o.rows[0]; rows[1] = o.rows[1]; rows[2] = o.rows[2]; return *this; }
};
inline cS3DVector3_005A9150 operator*(const cS3DMatrix3_005A9150 &a, const cS3DVector3_005A9150 &v)
{
	return cS3DVector3_005A9150(a.rows[0].x * v.x + a.rows[0].y * v.y + a.rows[0].z * v.z,
	                   a.rows[1].x * v.x + a.rows[1].y * v.y + a.rows[1].z * v.z,
	                   a.rows[2].x * v.x + a.rows[2].y * v.y + a.rows[2].z * v.z);
}

struct cS3DTransform_005A9150
{
	unsigned char changeCount_005A9150;
	unsigned char flags;                                        // 0 while it is the identity
	cS3DMatrix3_005A9150 rotation;                                       // +0x04
	cS3DVector3_005A9150 position;                                       // +0x28
	float scale;                                                // +0x34

	__forceinline cS3DTransform_005A9150(const cS3DTransform_005A9150 &o)
		: changeCount_005A9150(0), rotation(o.rotation), position(o.position), scale(o.scale)
	{
		flags = o.flags;
	}
	__forceinline void TransformVector(cS3DVector3_005A9150 &v) const { v = rotation * v; v *= scale; }
	__forceinline void TransformPoint(cS3DVector3_005A9150 &v) const { v = rotation * v; v *= scale; v += position; }
};

struct cS3DVector2_005A9150
{
	float x, y;

	cS3DVector2_005A9150() : x(0.0f), y(0.0f) {}
	cS3DVector2_005A9150(float ax, float ay) : x(ax), y(ay) {}
	cS3DVector2_005A9150(const cS3DVector2_005A9150 &o) : x(o.x), y(o.y) {}
	cS3DVector2_005A9150 &operator=(const cS3DVector2_005A9150 &o) { x = o.x; y = o.y; return *this; }
	cS3DVector2_005A9150 operator+(const cS3DVector2_005A9150 &o) const { return cS3DVector2_005A9150(x + o.x, y + o.y); }
	cS3DVector2_005A9150 &operator+=(const cS3DVector2_005A9150 &o) { x += o.x; y += o.y; return *this; }
	cS3DVector2_005A9150 operator-(const cS3DVector2_005A9150 &o) const { return cS3DVector2_005A9150(x - o.x, y - o.y); }
};

inline cS3DVector2_005A9150 operator*(const cS3DVector2_005A9150 &v, float factor) { return cS3DVector2_005A9150(v.x * factor, v.y * factor); }

struct cSC4EffectsParticle_005A9150
{
	unsigned char pad_0x00[0x18];
	unsigned char field_0x18;
	unsigned char pad_0x19[0x44 - 0x19];
	int triangle;                                               // +0x44, index into mTriangles
};

struct tTriangle_005A9150                                                // 0x3c bytes
{
	tTriangle_005A9150() {}                                              // 0x5A6340, expanded here
	tTriangle_005A9150(const tTriangle_005A9150 &o);                              // 0x5A6220

	cS3DVector3_005A9150 corners[3];                                     // seen from the particle's position
	cS3DVector2_005A9150 texCoords[3];                                   // +0x24
};

#define SLOT_005A9150(n) virtual void vfn_0x##n();   // slots without a known role are named after their vtable offset
#define SLOT4_005A9150(n) SLOT_005A9150(n##0) SLOT_005A9150(n##4) SLOT_005A9150(n##8) SLOT_005A9150(n##c)
class cISC4VisualEffect_005A9150
{
public:
	SLOT4_005A9150(0) SLOT4_005A9150(1) SLOT_005A9150(20)
};
class cIParticleHandler_005A9150
{
public:
	SLOT4_005A9150(0) SLOT4_005A9150(1) SLOT_005A9150(20) SLOT_005A9150(24) SLOT_005A9150(28)
	virtual void InitParticle_005A9150(cSC4EffectsParticle_005A9150 *particle);   // +0x2c
};

class cSC4ParticlesEffect_005A9150 : public cISC4VisualEffect_005A9150, public cIParticleHandler_005A9150
{
public:
	cSC4EffectsParticle_005A9150 *CreateParticle_005A9150(const cS3DVector3_005A9150 &position);   // 0x5A8930

protected:
	unsigned char pad_0x008[0x8c - 8];
	cS3DTransform_005A9150 mTransform;                                   // +0x8c
	unsigned char pad_0x0c4[0x220 - 0xc4];
};

class cSC4TriangleParticlesEffect_005A9150 : public cSC4ParticlesEffect_005A9150
{
public:
	void AddQuad(const cS3DVector3_005A9150 *vertices, const cS3DVector2_005A9150 *texCoords, unsigned int divisions, unsigned char flag);

private:
	std::vector<tTriangle_005A9150> mTriangles;                          // +0x220
};

#pragma code_seg(".text$005A9150")
void cSC4TriangleParticlesEffect_005A9150::AddQuad(const cS3DVector3_005A9150 *vertices, const cS3DVector2_005A9150 *texCoords, unsigned int divisions, unsigned char flag)
{
	cS3DTransform_005A9150 transform(mTransform);
	float step = 1.0 / divisions;
	cS3DVector3_005A9150 rowEdge_005A9150((vertices[1] - vertices[2]) * step);
	cS3DVector3_005A9150 columnEdge_005A9150((vertices[3] - vertices[2]) * step);
	cS3DVector3_005A9150 center_005A9150((vertices[0] - vertices[2]) * step * 0.5f);
	transform.TransformVector(rowEdge_005A9150);
	transform.TransformVector(columnEdge_005A9150);
	transform.TransformVector(center_005A9150);
	cS3DVector3_005A9150 origin(vertices[2]);
	transform.TransformPoint(origin);
	cS3DVector2_005A9150 rowTexEdge_005A9150((texCoords[1] - texCoords[2]) * step);
	cS3DVector2_005A9150 columnTexEdge_005A9150((texCoords[3] - texCoords[2]) * step);

	int index = mTriangles.size();
	for (unsigned int row = 0; row < divisions; ++row)
	{
		cS3DVector3_005A9150 position(rowEdge_005A9150 * row + origin);
		cS3DVector2_005A9150 texCoord_005A9150(rowTexEdge_005A9150 * row + texCoords[2]);
		for (unsigned int column = 0; column < divisions; ++column)
		{
			tTriangle_005A9150 triangle;
			triangle.corners[0] = -center_005A9150;
			triangle.corners[1] = columnEdge_005A9150;
			triangle.corners[2] = rowEdge_005A9150;
			triangle.texCoords[0] = texCoord_005A9150;
			triangle.texCoords[1] = texCoord_005A9150 + columnTexEdge_005A9150;
			triangle.texCoords[2] = texCoord_005A9150 + rowTexEdge_005A9150;
			mTriangles.push_back(triangle);
			cSC4EffectsParticle_005A9150 *particle = CreateParticle_005A9150(position + center_005A9150);
			particle->field_0x18 = flag;
			particle->triangle = index;
			InitParticle_005A9150(particle);
			++index;
			position += columnEdge_005A9150;
			texCoord_005A9150 += columnTexEdge_005A9150;
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
