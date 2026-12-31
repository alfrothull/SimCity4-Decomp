// cSC4GeometrySourcedParticlesEffect::RenderActiveParticles (vtable 0x00AA0B88, slot 17): draws the source geometry while it is
// whole, later its triangles as particles, one primitive pool for each texture. Member names are taken from what this function
// does with them; transform classes as in the matched 0x005AE6E0 and 0x005A9150, curves and bounds as in 0x005B3DA0.
// codegen-only: the __forceinline marks; the original expands all of these functions, as plain inline functions they
// stay calls. Also codegen-only: GetRow, SetPosition and the named result of operator-.
#include <list>
#include <vector>
#include <math.h>
#include "cRZAutoRefCount.h"
#pragma intrinsic(sin, cos)
#include "cS3DVector2.h"
#include "cISC4VisualEffect.h"

extern float DAT_00b22d40_005A6990;                                     // fill value of an unset vector component (see 0x5A6340)

#define SLOT(n) virtual void vfn_0x##n();   // slots without a known role are named after their vtable offset
struct cS3DVector3_005A6990
{
	float x, y, z;
	float &operator[](int i) { return (&x)[i]; }
	float operator[](int i) const { return (&x)[i]; }

	cS3DVector3_005A6990() : x(DAT_00b22d40_005A6990), y(DAT_00b22d40_005A6990), z(DAT_00b22d40_005A6990) {}
	cS3DVector3_005A6990(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_005A6990(const cS3DVector3_005A6990 &o) : x(o[0]), y(o[1]), z(o[2]) {}
	cS3DVector3_005A6990 &operator=(const cS3DVector3_005A6990 &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
inline cS3DVector3_005A6990 operator+(const cS3DVector3_005A6990 &a, const cS3DVector3_005A6990 &b) { return cS3DVector3_005A6990(a.x + b.x, a.y + b.y, a.z + b.z); }
inline cS3DVector3_005A6990 operator-(const cS3DVector3_005A6990 &a, const cS3DVector3_005A6990 &b) { cS3DVector3_005A6990 result(a.x - b.x, a.y - b.y, a.z - b.z); return result; }
inline cS3DVector3_005A6990 operator*(const cS3DVector3_005A6990 &v, float factor) { return cS3DVector3_005A6990(v.x * factor, v.y * factor, v.z * factor); }
inline cS3DVector3_005A6990 operator*(const cS3DVector3_005A6990 &a, const cS3DVector3_005A6990 &b) { return cS3DVector3_005A6990(a.x * b.x, a.y * b.y, a.z * b.z); }

struct cS3DMatrix3_005A6990
{
	cS3DVector3_005A6990 rows[3];

	const cS3DVector3_005A6990 &GetRow(int i) const { return rows[i]; }
	__forceinline cS3DMatrix3_005A6990() {}
	cS3DMatrix3_005A6990 &operator=(const cS3DMatrix3_005A6990 &o) { rows[0] = o.rows[0]; rows[1] = o.rows[1]; rows[2] = o.rows[2]; return *this; }
	__forceinline cS3DMatrix3_005A6990(const cS3DVector3_005A6990 &row0, const cS3DVector3_005A6990 &row1, const cS3DVector3_005A6990 &row2) { rows[0] = row0; rows[1] = row1; rows[2] = row2; }
};
inline cS3DVector3_005A6990 operator*(const cS3DMatrix3_005A6990 &a, const cS3DVector3_005A6990 &v)
{
	return cS3DVector3_005A6990(a.GetRow(0).x * v.x + a.GetRow(0).y * v.y + a.GetRow(0).z * v.z,
		a.GetRow(1).x * v.x + a.GetRow(1).y * v.y + a.GetRow(1).z * v.z,
		a.GetRow(2).x * v.x + a.GetRow(2).y * v.y + a.GetRow(2).z * v.z);
}
__forceinline cS3DMatrix3_005A6990 operator*(const cS3DMatrix3_005A6990 &a, const cS3DMatrix3_005A6990 &b)
{
	return cS3DMatrix3_005A6990(
		cS3DVector3_005A6990((a.GetRow(0).x * b.GetRow(0)[0] + a.GetRow(0).y * b.GetRow(1)[0] + a.GetRow(0).z * b.GetRow(2)[0]),
			(a.GetRow(0).x * b.GetRow(0)[1] + a.GetRow(0).y * b.GetRow(1)[1] + a.GetRow(0).z * b.GetRow(2)[1]),
			(a.GetRow(0).x * b.GetRow(0)[2] + a.GetRow(0).y * b.GetRow(1)[2] + a.GetRow(0).z * b.GetRow(2)[2])),
		cS3DVector3_005A6990((a.GetRow(1).x * b.GetRow(0)[0] + a.GetRow(1).y * b.GetRow(1)[0] + a.GetRow(1).z * b.GetRow(2)[0]),
			(a.GetRow(1).x * b.GetRow(0)[1] + a.GetRow(1).y * b.GetRow(1)[1] + a.GetRow(1).z * b.GetRow(2)[1]),
			(a.GetRow(1).x * b.GetRow(0)[2] + a.GetRow(1).y * b.GetRow(1)[2] + a.GetRow(1).z * b.GetRow(2)[2])),
		cS3DVector3_005A6990((a.GetRow(2).x * b.GetRow(0)[0] + a.GetRow(2).y * b.GetRow(1)[0] + a.GetRow(2).z * b.GetRow(2)[0]),
			(a.GetRow(2).x * b.GetRow(0)[1] + a.GetRow(2).y * b.GetRow(1)[1] + a.GetRow(2).z * b.GetRow(2)[1]),
			(a.GetRow(2).x * b.GetRow(0)[2] + a.GetRow(2).y * b.GetRow(1)[2] + a.GetRow(2).z * b.GetRow(2)[2])));
}

struct cS3DTransform_005A6990
{
	uint8_t changeCount;
	uint8_t flags;                                              // 0 while it is the identity
	cS3DMatrix3_005A6990 rotation;                                       // +0x04
	cS3DVector3_005A6990 position;                                       // +0x28
	float scale;                                                // +0x34

	__forceinline cS3DTransform_005A6990(const cS3DTransform_005A6990 &o) { changeCount = 0; rotation = o.rotation; position = o.position; scale = o.scale; flags = o.flags; }
	__forceinline cS3DTransform_005A6990 &operator=(const cS3DTransform_005A6990 &o)
	{
		++changeCount;
		rotation = o.rotation;
		position = o.position;
		scale = o.scale;
		flags = o.flags;
		return *this;
	}
	__forceinline cS3DVector3_005A6990 Transformed(const cS3DVector3_005A6990 &point) const { return rotation * point * scale + position; }
	void SetPosition(const cS3DVector3_005A6990 &p) { position = p; }
	// this = this * o
	__forceinline void Multiply(const cS3DTransform_005A6990 &o)
	{
		if (!o.flags)
			return;
		if (flags)
		{
			SetPosition(Transformed(o.position));
			rotation = rotation * o.rotation;
			scale *= o.scale;
			flags |= o.flags;
			++changeCount;
		}
		else
			*this = o;
	}
};

__forceinline cS3DTransform_005A6990 operator*(const cS3DTransform_005A6990 &a, const cS3DTransform_005A6990 &b)
{
	cS3DTransform_005A6990 result(a);
	result.Multiply(b);
	return result;
}

inline float Max(float a, float b) { return a > b ? a : b; }
inline float Min_005A6990(float a, float b) { return a < b ? a : b; }

struct cS3DBox3_005A6990
{
	cS3DVector3_005A6990 min, max;

	bool IsEmpty() const { return min.x > max.x; }
	__forceinline void Add(const cS3DVector3_005A6990 &point)
	{
		if (!IsEmpty())
		{
			max.x = Max(max.x, point.x);
			min.x = Min_005A6990(min.x, point.x);
			max.y = Max(max.y, point.y);
			min.y = Min_005A6990(min.y, point.y);
			max.z = Max(max.z, point.z);
			min.z = Min_005A6990(min.z, point.z);
		}
		else
		{
			max = point;
			min = point;
		}
	}
};

inline int FloorToInt_005A6990(float value)
{
	float shifted = value - 0.5f + 12582912.0f;
	int result = *reinterpret_cast<int *>(&shifted) - 0x4B400000;
	if (static_cast<float>(result + 1) == value)
		result = result + 1;
	return result;
}

// value of a curve with evenly spaced points at a position from 0 to 1 (as in 0x005A6520)
__forceinline float EvaluateCurve_005A6990(const std::vector<float> &curve, float position)
{
	unsigned int last = curve.size() - 1;
	if (last == 0)
		return curve[0];
	float scaled = position * last;
	unsigned int index = FloorToInt_005A6990(scaled);
	float fraction = scaled - index;
	if (fraction > 0.0f)
		return (curve[index + 1] - curve[index]) * fraction + curve[index];
	return curve[index];
}
// the number of its last point is worked out once for all particles
__forceinline cS3DVector3_005A6990 EvaluateCurve_005A6990(const std::vector<cS3DVector3_005A6990> &curve, unsigned int last, float position)
{
	if (last == 0)
		return curve[0];
	float scaled = position * last;
	unsigned int index = FloorToInt_005A6990(scaled);
	float fraction = scaled - index;
	if (fraction > 0.0f)
		return curve[index] * (1.0f - fraction) + curve[index + 1] * fraction;
	return curve[index];
}

inline uint8_t UnitToByte_005A6990(float value)
{
	float shifted = value + 49152.0f;
	unsigned int bits = *reinterpret_cast<unsigned int *>(&shifted) - 0x47400000;
	return static_cast<uint8_t>(bits - (bits >> 8));
}

struct tColor_005A6990
{
	uint8_t blue, green, red, alpha;

	__forceinline void Set(const cS3DVector3_005A6990 &color, float opacity)
	{
		red = UnitToByte_005A6990(color[0]);
		green = UnitToByte_005A6990(color[1]);
		blue = UnitToByte_005A6990(color[2]);
		alpha = UnitToByte_005A6990(opacity);
	}
};
struct tParticleVertex_005A6990                                         // 24 bytes
{
	cS3DVector3_005A6990 position;
	tColor_005A6990 color;                                               // +0x0c
	cS3DVector2 texCoord;                                       // +0x10
};

struct cSC4EffectsParticle_005A6990
{
	bool active;
	float age;                                                  // +0x04
	float lifetime;                                             // +0x08
	cS3DVector3_005A6990 position;                                       // +0x0c
	uint8_t textureIndex;                                       // +0x18
	uint8_t pad_0x19[0x30 - 0x19];
	float rotation;                                             // +0x30
	uint8_t pad_0x34[0x44 - 0x34];
	int triangle;                                               // +0x44, index into mTriangles
};

struct tTriangle_005A6990                                                // 0x3c bytes
{
	cS3DVector3_005A6990 corners[3];                                     // corner 0 seen from the particle's position, then the edges from it to corners 1 and 2
	cS3DVector2 texCoords[3];                                   // +0x24
};

struct tParticlesDescription_005A6990
{
	uint8_t pad_0x000[0x94];
	std::vector<cS3DVector3_005A6990> colorCurve;                        // +0x94
	std::vector<float> alphaCurve;                              // +0xa0
	std::vector<float> sizeCurve;                               // +0xac
	std::vector<float> aspectCurve;                             // +0xb8
	std::vector<float> rotationCurve;                           // +0xc4
};

class cSC4Texture_005A6990;
struct SC4Material_005A6990;
struct tEffectsMesh_005A6990;
extern cS3DVector3_005A6990 DAT_00b0a580_005A6990;                                // (1, 1, 1)
struct tRenderStateChange_005A6990
{
	bool field_0x00;
	bool field_0x01;
	cS3DVector3_005A6990 color;                                          // +0x04
	float alpha;                                                // +0x10

	tRenderStateChange_005A6990() : field_0x00(false), field_0x01(false), color(DAT_00b0a580_005A6990), alpha(1.0f) {}
};
class SC4DrawContext_005A6990
{
public:
	void SetModelTransform(const cS3DTransform_005A6990 &transform);     // 0x007D3400
	void SetTexture(cSC4Texture_005A6990 *texture, int stage);           // 0x007D4070
	void RenderMesh(tEffectsMesh_005A6990 *mesh);                        // 0x007D4A80
	void SetRenderState(SC4Material_005A6990 *material, const tRenderStateChange_005A6990 *change);   // 0x007D5310
};
class cSC4PrimitivePool_005A6990                                         // 0x40 bytes
{
public:
	void Clear();                                               // 0x005EC4A0
	void Draw(SC4DrawContext_005A6990 *context);                         // 0x005EC5D0
	void AddIndices(int count);                                 // 0x005EC850
	void *AddVertices(int count);                               // 0x005EC8C0
	uint32_t GetVertexCount();                                  // 0x006BDD80

	uint32_t field_0x00;
	uint32_t field_0x04;
	int mVerticesPerPrimitive;                                  // +0x08
	uint32_t pad_0x0c[13];
};

class cISC4GeometrySource_005A6990
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual uint32_t GetItemCount();                            // +0x0c
	virtual tEffectsMesh_005A6990 *GetMesh(uint32_t index);              // +0x10
	SLOT(14)
	virtual SC4Material_005A6990 *GetMaterial(uint32_t index);      // +0x18
};

class cIParticleHandler_005A6990
{
public:
	virtual void vfn_0x00();
};
class cSC4GeometrySourcedParticlesEffect : public cISC4VisualEffect, public cIParticleHandler_005A6990
{
public:
	void RenderActiveParticles(SC4DrawContext_005A6990 *context);

private:
	uint8_t pad_0x008[0x14 - 8];
	std::list<cSC4EffectsParticle_005A6990 *> mActiveParticles;          // +0x14
	int mActiveCount;                                           // +0x18
	uint8_t pad_0x01c[0x24 - 0x1c];
	const tParticlesDescription_005A6990 *mDescription;                  // +0x24
	uint8_t pad_0x028[0x8c - 0x28];
	cS3DTransform_005A6990 mEmitterTransform;                            // +0x8c
	cS3DTransform_005A6990 mTransform;                                   // +0xc4
	uint8_t pad_0x0fc[0x194 - 0xfc];
	cS3DVector3_005A6990 mSourcePosition;                                // +0x194
	cS3DBox3_005A6990 mBounds;                                           // +0x1a0
	uint8_t pad_0x1b8[0x1d4 - 0x1b8];
	cS3DVector3_005A6990 mColor;                                         // +0x1d4
	uint8_t pad_0x1e0[0x220 - 0x1e0];
	std::vector<tTriangle_005A6990> mTriangles;                          // +0x220
	uint32_t field_0x22c;
	std::vector<cSC4PrimitivePool_005A6990> mPrimitivePools;             // +0x230, one for each texture
	std::vector<cSC4Texture_005A6990 *> mTextures;                       // +0x23c
	uint8_t pad_0x248[0x254 - 0x248];
	cRZAutoRefCount<cISC4GeometrySource_005A6990> mGeometry;            // +0x254
	bool mBroken;                                               // +0x258, the triangles fly on their own
};

#pragma code_seg(".text$005A6990")
void cSC4GeometrySourcedParticlesEffect::RenderActiveParticles(SC4DrawContext_005A6990 *context)
{
	if (!mBroken && mGeometry)
	{
		context->SetModelTransform(mTransform * mEmitterTransform);
		tRenderStateChange_005A6990 change;
		for (uint32_t i = 0; i < mGeometry->GetItemCount(); ++i)
		{
			SC4Material_005A6990 *material = mGeometry->GetMaterial(i);
			tEffectsMesh_005A6990 *mesh = mGeometry->GetMesh(i);
			context->SetRenderState(material, &change);
			context->RenderMesh(mesh);
		}
		mActiveCount = 0;
		return;
	}

	for (uint32_t i = 0; i < mPrimitivePools.size(); ++i)
		mPrimitivePools[i].Clear();
	unsigned int lastColor = mDescription->colorCurve.size() - 1;
	mBounds.min = mSourcePosition;
	mBounds.max = mSourcePosition;

	for (std::list<cSC4EffectsParticle_005A6990 *>::iterator it = mActiveParticles.begin(); it != mActiveParticles.end(); ++it)
	{
		const cSC4EffectsParticle_005A6990 *particle = *it;
		cSC4PrimitivePool_005A6990 &pool = mPrimitivePools[particle->textureIndex];
		bool isQuad = pool.mVerticesPerPrimitive == 4;
		pool.AddIndices(1);
		tParticleVertex_005A6990 *vertices = static_cast<tParticleVertex_005A6990 *>(pool.AddVertices(1));

		const tParticlesDescription_005A6990 *description = mDescription;
		float age = particle->age / particle->lifetime;
		float rotation = EvaluateCurve_005A6990(description->rotationCurve, age) * particle->rotation;
		float size = EvaluateCurve_005A6990(description->sizeCurve, age) * 0.02f;
		cS3DVector3_005A6990 color(EvaluateCurve_005A6990(description->colorCurve, lastColor, age) * mColor);
		float alpha = EvaluateCurve_005A6990(description->alphaCurve, age);

		const tTriangle_005A6990 &triangle = mTriangles[particle->triangle];
		cS3DVector3_005A6990 position(particle->position + triangle.corners[0]);
		cS3DVector3_005A6990 right(triangle.corners[1] * size);
		cS3DVector3_005A6990 up(triangle.corners[2] * size);
		if (rotation != 0.0)
		{
			float angle = rotation * 6.2831855f;
			float sine = sin(angle);
			float cosine = cos(angle);
			cS3DVector3_005A6990 rotatedUp(up * cosine - right * sine);
			right = right * cosine + up * sine;
			up = rotatedUp;
		}
		mBounds.Add(position);

		tColor_005A6990 vertexColor;
		vertexColor.Set(color, alpha);
		vertices[0].position = position + up;
		vertices[0].color = vertexColor;
		vertices[0].texCoord = triangle.texCoords[2];
		vertices[1].position = position;
		vertices[1].color = vertexColor;
		vertices[1].texCoord = triangle.texCoords[0];
		vertices[2].position = position + right;
		vertices[2].color = vertexColor;
		vertices[2].texCoord = triangle.texCoords[1];
		if (isQuad)
		{
			vertices[3].position = position + right + up;
			vertices[3].color = vertexColor;
			vertices[3].texCoord = triangle.texCoords[2] + triangle.texCoords[1] - triangle.texCoords[0];
		}
	}

	for (uint32_t i = 0; i < mPrimitivePools.size(); ++i)
	{
		if (mPrimitivePools[i].GetVertexCount() > 0)
		{
			context->SetTexture(mTextures[i], 0);
			mPrimitivePools[i].Draw(context);
		}
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
