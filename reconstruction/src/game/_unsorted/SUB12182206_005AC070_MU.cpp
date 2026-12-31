// cSC4ParticlesEffect::RenderActiveParticles (vtable 0x00AA0EA0, slot 17): writes one quad per particle into the primitive
// pool and draws them. Member names are taken from what this function does with them; classes as in 0x005B2B50 and 0x005A6520.
// codegen-only: the __forceinline marks; the original expands the box Add, the curve lookups (plain forms tested in 0x005B8DC0 and
// 0x005A6520), TransformPoint (stays a call here as a plain member) and ComputeParticleAxes. That the last one is a helper which
// gets the axes by reference shows in its six products of an axis with a scalar: x loads the scalar first, y and z the axis. Its
// name and where exactly it begins and ends are inferred.
#include <list>
#include <vector>
#include <algorithm>
#include <math.h>
#include "cRZAutoRefCount.h"
#pragma intrinsic(sqrt, sin, cos)
#include "cS3DVector2.h"
#include "cISC4EffectsManager.h"
#include "cISC4VisualEffect.h"

extern float DAT_00b0a664_005B3DA0;                                     // 1.0f, the w of a vector made from three components
extern float DAT_00b22d70_005B3DA0;                                     // fill value of an unset vector component (see 0x005B2B50)

struct cS3DVector3_005B3DA0
{
	float x, y, z;

	cS3DVector3_005B3DA0() : x(DAT_00b22d70_005B3DA0), y(DAT_00b22d70_005B3DA0), z(DAT_00b22d70_005B3DA0) {}
	cS3DVector3_005B3DA0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_005B3DA0(const cS3DVector3_005B3DA0 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_005B3DA0 &operator=(const cS3DVector3_005B3DA0 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	inline cS3DVector3_005B3DA0 &operator+=(const cS3DVector3_005B3DA0 &o) { x += o.x; y += o.y; z += o.z; return *this; }
	inline cS3DVector3_005B3DA0 &operator*=(float factor) { x *= factor; y *= factor; z *= factor; return *this; }
	void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
	float operator[](int i) const { return (&x)[i]; }
};
inline cS3DVector3_005B3DA0 operator+(const cS3DVector3_005B3DA0 &a, const cS3DVector3_005B3DA0 &b) { return cS3DVector3_005B3DA0(a.x + b.x, a.y + b.y, a.z + b.z); }
inline cS3DVector3_005B3DA0 operator-(const cS3DVector3_005B3DA0 &a, const cS3DVector3_005B3DA0 &b) { return cS3DVector3_005B3DA0(a.x - b.x, a.y - b.y, a.z - b.z); }
inline cS3DVector3_005B3DA0 operator*(const cS3DVector3_005B3DA0 &v, float factor) { return cS3DVector3_005B3DA0(v.x * factor, v.y * factor, v.z * factor); }
inline cS3DVector3_005B3DA0 operator*(float factor, const cS3DVector3_005B3DA0 &v) { return cS3DVector3_005B3DA0(v.x * factor, v.y * factor, v.z * factor); }
inline cS3DVector3_005B3DA0 operator*(const cS3DVector3_005B3DA0 &a, const cS3DVector3_005B3DA0 &b) { return cS3DVector3_005B3DA0(a.x * b.x, a.y * b.y, a.z * b.z); }
inline float Dot_005B3DA0(const cS3DVector3_005B3DA0 &a, const cS3DVector3_005B3DA0 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

struct cS3DMatrix3_005B3DA0
{
	cS3DVector3_005B3DA0 rows[3];
};
inline cS3DVector3_005B3DA0 operator*(const cS3DMatrix3_005B3DA0 &a, const cS3DVector3_005B3DA0 &v)
{
	return cS3DVector3_005B3DA0(Dot_005B3DA0(a.rows[0], v), Dot_005B3DA0(a.rows[1], v), Dot_005B3DA0(a.rows[2], v));
}

struct cS3DTransform_005B3DA0
{
	uint8_t changeCount;
	uint8_t flags;                                              // 0 while it is the identity
	cS3DMatrix3_005B3DA0 rotation;                                       // +0x04
	cS3DVector3_005B3DA0 position;                                       // +0x28
	float scale;                                                // +0x34

	__forceinline void TransformPoint(cS3DVector3_005B3DA0 &v) const { v = rotation * v; v *= scale; v += position; }
};

struct cS3DVector4_005B3DA0
{
	float x, y, z, w;

	cS3DVector4_005B3DA0() : x(DAT_00b22d70_005B3DA0), y(DAT_00b22d70_005B3DA0), z(DAT_00b22d70_005B3DA0), w(DAT_00b22d70_005B3DA0) {}
	cS3DVector4_005B3DA0 &operator=(const cS3DVector3_005B3DA0 &v) { x = v[0]; y = v[1]; z = v[2]; w = DAT_00b0a664_005B3DA0; return *this; }
	float operator[](int i) const { return (&x)[i]; }
};

inline float Max(float a, float b) { return a > b ? a : b; }
inline float Min_005B3DA0(float a, float b) { return a < b ? a : b; }

struct cS3DBox3_005B3DA0
{
	cS3DVector3_005B3DA0 min, max;

	void SetEmpty() { min.Set(1.0f, 1.0f, 1.0f); max.Set(0.0f, 0.0f, 0.0f); }
	bool IsEmpty() const { return min[0] > max[0]; }
	__forceinline void Add(const cS3DVector3_005B3DA0 &point)
	{
		if (!IsEmpty())
		{
			max.x = Max(max[0], point[0]);
			min.x = Min_005B3DA0(min[0], point[0]);
			max.y = Max(max[1], point[1]);
			min.y = Min_005B3DA0(min[1], point[1]);
			max.z = Max(max[2], point[2]);
			min.z = Min_005B3DA0(min[2], point[2]);
		}
		else
		{
			max = point;
			min = point;
		}
	}
	void Inflate(float distance)
	{
		min.x -= distance; min.y -= distance; min.z -= distance;
		max.x += distance; max.y += distance; max.z += distance;
	}
};

inline int FloorToInt_005B3DA0(float value)
{
	float shifted = value - 0.5f + 12582912.0f;
	int result = *reinterpret_cast<int *>(&shifted) - 0x4B400000;
	if (static_cast<float>(result + 1) == value)
		result = result + 1;
	return result;
}

// value of a curve with evenly spaced points at a position from 0 to 1
__forceinline float EvaluateCurve_005B3DA0(const std::vector<float> &curve, float position)
{
	unsigned int last = curve.size() - 1;
	if (last == 0)
		return curve[0];
	position *= last;
	unsigned int index = FloorToInt_005B3DA0(position);
	position -= index;
	if (position > 0.0f)
		return curve[index] + (curve[index + 1] - curve[index]) * position;
	return curve[index];
}
// the number of its last point is worked out once for all particles
__forceinline cS3DVector3_005B3DA0 EvaluateCurve_005B3DA0(const std::vector<cS3DVector3_005B3DA0> &curve, unsigned int last, float position)
{
	if (last == 0)
		return curve[0];
	position *= last;
	unsigned int index = FloorToInt_005B3DA0(position);
	position -= index;
	if (position > 0.0f)
		return (1.0f - position) * curve[index] + position * curve[index + 1];
	return curve[index];
}

inline uint8_t UnitToByte_005B3DA0(float value)
{
	float shifted = value + 49152.0f;
	unsigned int bits = *reinterpret_cast<unsigned int *>(&shifted) - 0x47400000;
	return static_cast<uint8_t>(bits - (bits >> 8));
}

struct tColor_005B3DA0
{
	uint8_t blue, green, red, alpha;
};
struct tParticleVertex_005B3DA0                                         // 24 bytes
{
	cS3DVector3_005B3DA0 position;
	tColor_005B3DA0 color;                                               // +0x0c
	float u, v;                                                 // +0x10, set when the pool grows
};

struct tWarpWave_005B3DA0
{
	float frequency;
	cS3DVector3_005B3DA0 phase;
	cS3DVector3_005B3DA0 amplitude;
};
// Moves a position along a sum of sine waves. Its body was visible to the caller below: the binary keeps the description
// pointer in a register across the call.
#pragma code_seg(".text$005AC070")
void ApplyWarp_005B3DA0(float time, const std::vector<tWarpWave_005B3DA0> &waves, cS3DVector3_005B3DA0 *position)
{
	cS3DVector3_005B3DA0 start(*position);
	for (std::vector<tWarpWave_005B3DA0>::const_iterator wave = waves.begin(); wave != waves.end(); ++wave)
		*position += wave->amplitude * static_cast<float>(sin(time * wave->frequency + Dot_005B3DA0(wave->phase, start)));
}
#pragma code_seg()

struct cSC4EffectsParticle_005B3DA0
{
	bool active;
	float age;                                                  // +0x04
	float lifetime;                                             // +0x08
	cS3DVector3_005B3DA0 position;                                       // +0x0c
	uint8_t field_0x18;
	cS3DVector3_005B3DA0 velocity;                                       // +0x1c
	float size;                                                 // +0x28
	float aspect;                                               // +0x2c
	float rotation;                                             // +0x30
	float alpha;                                                // +0x34
	cS3DVector3_005B3DA0 color;                                          // +0x38
};

// reference-counted without virtual calls
class cSC4ParticlesDescription_005B3DA0
{
public:
	uint32_t AddRef();
	uint32_t Release();                                         // 0x005B1C80
	bool HasFlag(int bit) const { return (flags & (1 << bit)) != 0; }

	uint32_t flags;                                             // bit 29 mirrors the texture in x, bit 30 in y
	uint8_t pad_0x004[0x14 - 0x04];
	float warpSpeed;                                            // +0x14
	uint8_t pad_0x018[0x74 - 0x18];
	float rotationOffset;                                       // +0x74
	uint8_t pad_0x078[0x94 - 0x78];
	std::vector<cS3DVector3_005B3DA0> colorCurve;                        // +0x94
	std::vector<float> alphaCurve;                              // +0xa0
	std::vector<float> sizeCurve;                               // +0xac
	std::vector<float> aspectCurve;                             // +0xb8
	std::vector<float> rotationCurve;                           // +0xc4
	uint8_t pad_0x0d0[0xdc - 0xd0];
	float stretchLength;                                        // +0xdc, screen speed at which a particle has its normal length
	uint8_t pad_0x0e0[0x104 - 0xe0];
	float twist;                                                // +0x104, radians per metre of height
	std::vector<tWarpWave_005B3DA0> warpWaves;                           // +0x108
};

class cSC4Texture_005B3DA0;
class SC4DrawContext_005B3DA0
{
public:
	void SetTexture(cSC4Texture_005B3DA0 *texture, int stage);           // 0x007D4070
};
class cSC4PrimitivePool_005B3DA0
{
public:
	void Clear();                                               // 0x005EC4A0
	void Render(SC4DrawContext_005B3DA0 *context);                       // 0x005EC5D0
	void AddIndices(int count);                                 // 0x005EC850
	void *AddVertices(int count);                               // 0x005EC8C0
	uint32_t GetVertexCount();                                  // 0x006BDD80
	const uint16_t *GetIndices();                               // 0x004ABAD0
	int GetIndexCount();                                        // 0x0080BC00
	int GetVerticesPerPrimitive() const { return mVerticesPerPrimitive; }

private:
	uint32_t field_0x00;
	uint32_t field_0x04;
	int mVerticesPerPrimitive;                                  // +0x08
	uint32_t pad_0x0c[13];
};
struct tParticleVertex_005B4B90                                         // 32 bytes
{
	cS3DVector3_005B3DA0 position;
	tColor_005B3DA0 color;                                               // +0x0c
	cS3DVector2 texCoord;                                       // +0x10
	cS3DVector2 texCoord1;                                      // +0x18, not written here
};

#define SLOT(n) virtual void vfn_0x##n();   // slots without a known role are named after their vtable offset
class cIEffectVertexBuffer_005B4B90                                      // object at +0x1ec, slots named after their use here
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	SLOT(0c) SLOT(10)
	virtual uint32_t GetVertexCapacity(int stream);             // +0x14
	virtual tParticleVertex_005B4B90 *Lock(int stream, int vertexCount); // +0x18
	SLOT(1c)
	virtual void Unlock(int stream);                            // +0x20
	SLOT(24)
	virtual void Draw(int stream, int firstVertex, int indexCount, const uint16_t *indices);   // +0x28
	virtual void Reset();                                       // +0x2c, after a failure
};

struct tEffectsQuality_005B3DA0
{
	uint8_t pad_0x00[0x34];
	float maxParticleSize;                                      // +0x34
};

class cIParticleHandler_005B3DA0
{
public:
	virtual void vfn_0x00_005B3DA0();
};
class cSC4ParticlesEffect_005B3DA0 : public cISC4VisualEffect, public cIParticleHandler_005B3DA0
{
public:
	void RenderActiveParticles(SC4DrawContext_005B3DA0 *context);
	void RenderActiveParticlesVB(SC4DrawContext_005B3DA0 *context);
	void WarpPosition(cS3DVector3_005B3DA0 &position);
	void BuildQuad(const cSC4EffectsParticle_005B3DA0 *particle, float age, unsigned int lastColor, cS3DVector3_005B3DA0 &up, cS3DVector3_005B3DA0 &right,
		cS3DVector3_005B3DA0 &corner, tColor_005B3DA0 &vertexColor);
	__forceinline void ComputeParticleAxes(const cSC4EffectsParticle_005B3DA0 *particle, float &size, float aspect, float rotation, cS3DVector3_005B3DA0 &position, cS3DVector3_005B3DA0 &up, cS3DVector3_005B3DA0 &right);

private:
	uint8_t pad_0x008[0x14 - 8];
	std::list<cSC4EffectsParticle_005B3DA0 *> mActiveParticles;          // +0x14
	int mActiveCount;                                           // +0x18
	uint8_t pad_0x01c[0x24 - 0x1c];
	cRZAutoRefCount<cSC4ParticlesDescription_005B3DA0> mDescription;     // +0x24
	cSC4PrimitivePool_005B3DA0 mPrimitivePool;                           // +0x28
	cSC4Texture_005B3DA0 *mTexture;                                      // +0x68
	uint32_t field_0x06c;
	cS3DVector3_005B3DA0 mViewRight;                                     // +0x70
	cS3DVector3_005B3DA0 mViewUp;                                        // +0x7c
	uint32_t field_0x088;
	cS3DTransform_005B3DA0 mEmitterTransform;                            // +0x8c
	cS3DTransform_005B3DA0 mTransform;                                   // +0xc4
	uint8_t pad_0x0fc[0x120 - 0xfc];
	double mCyclePosition;                                      // +0x120
	uint8_t pad_0x128[0x1a0 - 0x128];
	cS3DBox3_005B3DA0 mBounds;                                           // +0x1a0
	uint8_t pad_0x1b8[0x1d0 - 0x1b8];
	float mAlpha;                                               // +0x1d0
	uint8_t pad_0x1d4[0x1e8 - 0x1d4];
	const tEffectsQuality_005B3DA0 *mQuality;                            // +0x1e8
	cRZAutoRefCount<cIEffectVertexBuffer_005B4B90> mVertexBuffer;        // +0x1ec
};

// moves a particle around the vertical axis of the emitter and along the warp waves
__forceinline void cSC4ParticlesEffect_005B3DA0::WarpPosition(cS3DVector3_005B3DA0 &position)
{
	if (mDescription->twist != 0.0)
	{
		cS3DVector3_005B3DA0 center(mEmitterTransform.position);
		cS3DVector3_005B3DA0 offset(position - center);
		float cosine = cos(offset.y * mDescription->twist);
		float sine = sin(offset.y * mDescription->twist);
		position.x = offset.x * cosine - offset.z * sine + center.x;
		position.z = offset.x * sine + offset.z * cosine + center.z;
	}
	if (!mDescription->warpWaves.empty())
		ApplyWarp_005B3DA0(mDescription->warpSpeed * mCyclePosition, mDescription->warpWaves, &position);
}
// Works out the scaled and rotated edges of the quad of a particle; also limits its size and moves its position by mTransform.
__forceinline void cSC4ParticlesEffect_005B3DA0::ComputeParticleAxes(const cSC4EffectsParticle_005B3DA0 *particle, float &size, float aspect, float rotation, cS3DVector3_005B3DA0 &position, cS3DVector3_005B3DA0 &up, cS3DVector3_005B3DA0 &right)
{
	if (mDescription->stretchLength != 0.0)
	{
		// turn the quad into the direction of movement on the screen
		float speedUp = Dot_005B3DA0(particle->velocity, mViewUp);
		float speedRight = Dot_005B3DA0(particle->velocity, mViewRight);
		float speed = sqrt(speedRight * speedRight + speedUp * speedUp);
		float inverse = 1.0 / speed;
		speedUp *= inverse;
		speedRight *= inverse;
		cS3DVector3_005B3DA0 direction(up * speedUp + right * speedRight);
		right = right * speedUp - up * speedRight;
		up = direction;
		if (speed > mDescription->stretchLength)
			up *= speed / mDescription->stretchLength;
	}
	if (size > mQuality->maxParticleSize)
		size = mQuality->maxParticleSize;
	up *= size;
	right *= size * aspect;
	if (rotation != 0.0)
	{
		float angle = rotation * 6.2831855f;
		float sine = sin(angle);
		float cosine = cos(angle);
		cS3DVector3_005B3DA0 rotatedUp(up * cosine - right * sine);
		right = right * cosine + up * sine;
		up = rotatedUp;
	}
	if (mTransform.flags)
	{
		mTransform.TransformPoint(position);
		up *= mTransform.scale;
		right *= mTransform.scale;
	}
}
#pragma code_seg(".text$005B3DA0")
void cSC4ParticlesEffect_005B3DA0::RenderActiveParticles(SC4DrawContext_005B3DA0 *context)
{
	if (!mTexture)
		return;
	mBounds.SetEmpty();
	mPrimitivePool.Clear();
	tParticleVertex_005B3DA0 *vertices = static_cast<tParticleVertex_005B3DA0 *>(mPrimitivePool.AddVertices(mActiveCount));
	mPrimitivePool.AddIndices(mActiveCount);
	unsigned int lastColor = mDescription->colorCurve.size() - 1;

	for (std::list<cSC4EffectsParticle_005B3DA0 *>::iterator it = mActiveParticles.begin(); it != mActiveParticles.end(); ++it)
	{
		const cSC4EffectsParticle_005B3DA0 *particle = *it;
		float age = particle->age / particle->lifetime;
		cS3DVector4_005B3DA0 color;
		color = EvaluateCurve_005B3DA0(mDescription->colorCurve, lastColor, age) * particle->color;
		color.w = EvaluateCurve_005B3DA0(mDescription->alphaCurve, age) * (particle->alpha * mAlpha);
		float aspect = EvaluateCurve_005B3DA0(mDescription->aspectCurve, age) * particle->aspect;
		float size = EvaluateCurve_005B3DA0(mDescription->sizeCurve, age) * particle->size;
		float rotation = EvaluateCurve_005B3DA0(mDescription->rotationCurve, age) * particle->rotation + mDescription->rotationOffset;
		cS3DVector3_005B3DA0 position(particle->position);

		WarpPosition(position);

		cS3DVector3_005B3DA0 up(mViewUp);
		cS3DVector3_005B3DA0 right(mViewRight);
		ComputeParticleAxes(particle, size, aspect, rotation, position, up, right);
		cS3DVector3_005B3DA0 corner(position - (right + up) * 0.5f);

		tColor_005B3DA0 vertexColor;
		vertexColor.red = UnitToByte_005B3DA0(color[0]);
		vertexColor.green = UnitToByte_005B3DA0(color[1]);
		vertexColor.blue = UnitToByte_005B3DA0(color[2]);
		vertexColor.alpha = UnitToByte_005B3DA0(color[3]);
		mBounds.Add(position);
		if (!(vertexColor.alpha < 0.01))
		{
			vertices[0].position = corner + up;
			vertices[0].color = vertexColor;
			vertices[1].position = corner;
			vertices[1].color = vertexColor;
			vertices[2].position = corner + right;
			vertices[2].color = vertexColor;
			vertices[3].position = corner + right + up;
			vertices[3].color = vertexColor;
			vertices += 4;
		}
	}

	if (mPrimitivePool.GetVertexCount() > 0)
	{
		context->SetTexture(mTexture, 0);
		mPrimitivePool.Render(context);
	}
	if (!mBounds.IsEmpty())
		mBounds.Inflate(mDescription->sizeCurve[0]);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6

// cSC4ParticlesEffect::RenderActiveParticlesVB (slot 18 of the same vtable): the same into the vertex buffer at +0x1ec, in batches of
// its size, without the primitive pool's vertices. Because of the __try block cl keeps a stack copy of every value an inline function
// returns or takes: the reads through the const operator[] are the ones that have such a copy in the binary.
// BuildQuad, WarpPosition and GetCorner are inferred, not named by the binary. codegen-only: their __forceinline marks, the cut, the
// parameters by reference and the axes declared outside of the particle loop; known only from the operand order of the x87 products.
// WarpPosition is used by 0x005B3DA0 as well: with it both functions are exact with the same plain copy constructor of the vector.
// the lower left corner of a quad with the given centre and edges
inline cS3DVector3_005B3DA0 GetCorner_005B4B90(const cS3DVector3_005B3DA0 &center, const cS3DVector3_005B3DA0 &right, const cS3DVector3_005B3DA0 &up) { return center - (right + up) * 0.5f; }

// works out the edges, the lower left corner and the color of the quad of one particle
__forceinline void cSC4ParticlesEffect_005B3DA0::BuildQuad(const cSC4EffectsParticle_005B3DA0 *particle, float age, unsigned int lastColor, cS3DVector3_005B3DA0 &up,
	cS3DVector3_005B3DA0 &right, cS3DVector3_005B3DA0 &corner, tColor_005B3DA0 &vertexColor)
{
	cS3DVector4_005B3DA0 color;
	color = EvaluateCurve_005B3DA0(mDescription->colorCurve, lastColor, age) * particle->color;
	color.w = EvaluateCurve_005B3DA0(mDescription->alphaCurve, age) * (particle->alpha * mAlpha);
	float aspect = EvaluateCurve_005B3DA0(mDescription->aspectCurve, age) * particle->aspect;
	float size = EvaluateCurve_005B3DA0(mDescription->sizeCurve, age) * particle->size;
	float rotation = EvaluateCurve_005B3DA0(mDescription->rotationCurve, age) * particle->rotation + mDescription->rotationOffset;
	cS3DVector3_005B3DA0 position(particle->position);
	WarpPosition(position);
	up = mViewUp;
	right = mViewRight;
	if (mDescription->stretchLength != 0.0)
	{
		// turn the quad into the direction of movement on the screen
		float speedUp = Dot_005B3DA0(particle->velocity, mViewUp);
		float speedRight = Dot_005B3DA0(particle->velocity, mViewRight);
		float speed = sqrt(speedRight * speedRight + speedUp * speedUp);
		float inverse = 1.0 / speed;
		speedUp *= inverse;
		speedRight *= inverse;
		cS3DVector3_005B3DA0 direction(up * speedUp + right * speedRight);
		right = right * speedUp - up * speedRight;
		up = direction;
		if (speed > mDescription->stretchLength)
			up *= speed / mDescription->stretchLength;
	}
	if (size > mQuality->maxParticleSize)
		size = mQuality->maxParticleSize;
	up *= size;
	right *= size * aspect;
	if (rotation != 0.0)
	{
		float sine = sin(rotation * 6.2831855f);
		float cosine = cos(rotation * 6.2831855f);
		cS3DVector3_005B3DA0 rotatedUp(up * cosine - right * sine);
		right = right * cosine + up * sine;
		up = rotatedUp;
	}
	if (mTransform.flags)
	{
		mTransform.TransformPoint(position);
		up *= mTransform.scale;
		right *= mTransform.scale;
	}
	corner = GetCorner_005B4B90(position, right, up);
	// codegen-only: a local for each component; known only from the bytes
	float red = color[0];
	vertexColor.red = UnitToByte_005B3DA0(red);
	float green = color[1];
	vertexColor.green = UnitToByte_005B3DA0(green);
	float blue = color[2];
	vertexColor.blue = UnitToByte_005B3DA0(blue);
	float alpha = color[3];
	vertexColor.alpha = UnitToByte_005B3DA0(alpha);
	mBounds.Add(position);
}
#pragma code_seg(".text$005B4B90")
void cSC4ParticlesEffect_005B3DA0::RenderActiveParticlesVB(SC4DrawContext_005B3DA0 *context)
{
	if (!mTexture)
		return;
	context->SetTexture(mTexture, 0);
	mBounds.SetEmpty();
	cS3DVector2 topLeft(0.0f, 0.0f);
	cS3DVector2 bottomLeft(0.0f, 1.0f);
	cS3DVector2 bottomRight(1.0f, 1.0f);
	cS3DVector2 topRight(1.0f, 0.0f);
	if (mDescription->HasFlag(30))
	{
		topLeft.y = 1.0f;
		bottomLeft.y = 0.0f;
		bottomRight.y = 0.0f;
		topRight.y = 1.0f;
	}
	if (mDescription->HasFlag(29))
	{
		topLeft.x = 1.0f;
		bottomLeft.x = 0.0f;
		bottomRight.x = 0.0f;
		topRight.x = 1.0f;
	}
	int remaining = mActiveCount;
	int capacity = mVertexBuffer->GetVertexCapacity(0) / 4;
	unsigned int lastColor = mDescription->colorCurve.size() - 1;
	std::list<cSC4EffectsParticle_005B3DA0 *>::iterator it = mActiveParticles.begin();
	while (remaining > 0)
	{
		cS3DVector3_005B3DA0 up, right, corner;
		int count = std::min(remaining, capacity);
		remaining -= count;
		mPrimitivePool.Clear();
		mPrimitivePool.AddIndices(count);
		// codegen-only: a value of its own as in 0x005A77F0: the product is complete (0x5B4D25) before mVertexBuffer is read (0x5B4D28)
		int vertexCount = mPrimitivePool.GetVerticesPerPrimitive() * count;
		tParticleVertex_005B4B90 *vertices = mVertexBuffer->Lock(0, vertexCount);
		if (!vertices)
			return;
		__try
		{
			for (uint32_t i = 0; i < count; ++i)
			{
				const cSC4EffectsParticle_005B3DA0 *particle = *it;
				float age = particle->age / particle->lifetime;
				tColor_005B3DA0 vertexColor;
				BuildQuad(particle, age, lastColor, up, right, corner, vertexColor);
				vertices[0].position = corner + up;
				vertices[0].color = vertexColor;
				vertices[0].texCoord = topLeft;
				vertices[1].position = corner;
				vertices[1].color = vertexColor;
				vertices[1].texCoord = bottomLeft;
				vertices[2].position = corner + right;
				vertices[2].color = vertexColor;
				vertices[2].texCoord = bottomRight;
				vertices[3].position = corner + right + up;
				vertices[3].color = vertexColor;
				vertices[3].texCoord = topRight;
				vertices += 4;
				++it;
			}
			mVertexBuffer->Unlock(0);
			mVertexBuffer->Draw(0, 0, mPrimitivePool.GetIndexCount(), mPrimitivePool.GetIndices());
		}
		__except (1)
		{
			mVertexBuffer->Unlock(0);
			mVertexBuffer->Reset();
		}
	}
	if (!mBounds.IsEmpty())
		mBounds.Inflate(mDescription->sizeCurve[0]);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// submitted: ploppable-llama; model claude-opus-5-5

// Fake perspective: scales and shifts an object by its depth, and lets it bounce off the camera (class and field names are inferred from use).
#include "cRZAutoRefCount.h"
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)
// codegen-only: the __forceinline marks here; with plain inline each of these stays a call in this function (tested)
struct cS3DVector3_005AD890
{
    float x, y, z;
    cS3DVector3_005AD890() {}
    cS3DVector3_005AD890(float a, float b, float c) : x(a), y(b), z(c) {}
    cS3DVector3_005AD890& operator=(const cS3DVector3_005AD890& o) { x = o.x; y = o.y; z = o.z; return *this; }
    __forceinline cS3DVector3_005AD890& operator+=(const cS3DVector3_005AD890& o) { x += o.x; y += o.y; z += o.z; return *this; }
    __forceinline cS3DVector3_005AD890& operator-=(const cS3DVector3_005AD890& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }
};
__forceinline cS3DVector3_005AD890 operator*(float s, const cS3DVector3_005AD890& v) { return cS3DVector3_005AD890(s * v.x, s * v.y, s * v.z); }
__forceinline cS3DVector3_005AD890 operator*(const cS3DVector3_005AD890& v, float s) { return cS3DVector3_005AD890(v.x * s, v.y * s, v.z * s); }
inline cS3DVector3_005AD890 operator+(const cS3DVector3_005AD890& a, const cS3DVector3_005AD890& b) { return cS3DVector3_005AD890(a.x + b.x, a.y + b.y, a.z + b.z); }
inline cS3DVector3_005AD890 operator-(const cS3DVector3_005AD890& a, const cS3DVector3_005AD890& b) { return cS3DVector3_005AD890(a.x - b.x, a.y - b.y, a.z - b.z); }
inline float Dot_005AD890(const cS3DVector3_005AD890& a, const cS3DVector3_005AD890& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
struct cCameraView_005AD890 { char p0[0x3c]; cS3DVector3_005AD890 eye; char p48[0x54 - 0x48]; cS3DVector3_005AD890 fwd; cS3DVector3_005AD890 right; cS3DVector3_005AD890 up; };
struct cPerspectiveSettings_005AD890 { char p0[0x20]; float minScale, scaleRange, nearDistance, bounceFactor, focalLength; };
struct cS3DTransform { unsigned char a, b; short pad; float m[9]; cS3DVector3_005AD890 t; float s;
    __forceinline cS3DTransform() { a = 0; b = 0; m[0] = 1.0f; m[3] = 0.0f; m[6] = 0.0f; m[1] = 0.0f; m[4] = 1.0f; m[7] = 0.0f; m[2] = 0.0f; m[5] = 0.0f; m[8] = 1.0f; s = 1.0f; } };
struct cFollowedObject_005AD890 { char p0[0x1c]; cS3DVector3_005AD890 vel; char p28[0x44 - 0x28]; cISC4VisualEffect* effect; };
extern cISC4EffectsManager* DAT_00b43d1c;
struct cSC4FakePerspective_005AD890 { char p0[0x188]; int startMode; int stopMode; char p190[0x1e8 - 0x190]; cPerspectiveSettings_005AD890* settings;
    bool ApplyFakePerspective(float bias, cCameraView_005AD890* cam, cFollowedObject_005AD890* object, cS3DVector3_005AD890* pos, float* scale); };
#pragma code_seg(".text$005AD890")
bool cSC4FakePerspective_005AD890::ApplyFakePerspective(float bias, cCameraView_005AD890* cam, cFollowedObject_005AD890* object, cS3DVector3_005AD890* pos, float* scale)
{
    float depth = Dot_005AD890(*pos, cam->fwd) + bias;
    float s = settings->focalLength / depth * *scale;
    *scale = s;
    cS3DVector3_005AD890 d = *pos - cam->eye;
    float rx = Dot_005AD890(d, cam->right);
    cS3DVector3_005AD890 d2 = *pos - cam->eye;
    float ry = Dot_005AD890(d2, cam->up);
    float t = (s - settings->minScale) / settings->scaleRange;
    if (t > 0.0f)
    {
        if (t > 1.0f)
        {
            t = 1.0f;
        }
        *pos += (s - 1.0f) * cam->right * t * rx;
        *pos += (*scale - 1.0f) * cam->up * t * ry;
    }
    if (depth < (float)fabs(*scale))
    {
        float v = Dot_005AD890(cam->fwd, object->vel);
        if (depth > 0.0f && v < 0.0f && (float)fabs(rx) < settings->nearDistance && (float)fabs(ry) < settings->nearDistance)
        {
            object->vel -= 2.0f * v * cam->fwd;
            object->vel += settings->bounceFactor * cam->right * rx;
            object->vel += settings->bounceFactor * cam->up * ry;
            cRZAutoRefCount<cISC4VisualEffect> effect;
            cISC4EffectsManager *effects = DAT_00b43d1c;
            if (effects->CreateVisualEffect("camera_collision", reinterpret_cast<cISC4VisualEffect **>(effect.AsPPVoid())))
            {
                cS3DTransform transform;
                transform.t = *pos;
                transform.b = 1;
                transform.a = 1;
                effect->SetSourceTransform(transform);
                effect->Start(startMode);
            }
        }
        else
        {
            if (object->effect && object->effect->IsStarted())
            {
                object->effect->Stop(stopMode);
                cISC4VisualEffect* e = object->effect;
                if (e)
                {
                    object->effect = 0;
                    e->Release();
                }
            }
            return false;
        }
    }
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/_unsorted/SUB12182206_005AC070_MU.cpp
// merge-vas: 005AD890
