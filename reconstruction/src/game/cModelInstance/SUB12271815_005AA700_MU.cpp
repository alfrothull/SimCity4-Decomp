#include <vector>
#include <algorithm>
#include "cRZAutoRefCount.h"
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;

extern float DAT_00b22d40_005AA700;                                     // fill value of an unset vector component (see 0x5A6340)

struct cS3DVector3_005AA700
{
	float x, y, z;

	cS3DVector3_005AA700() : x(DAT_00b22d40_005AA700), y(DAT_00b22d40_005AA700), z(DAT_00b22d40_005AA700) {}
	cS3DVector3_005AA700(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_005AA700(const cS3DVector3_005AA700 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_005AA700 &operator=(const cS3DVector3_005AA700 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3_005AA700 &operator*=(float factor) { x *= factor; y *= factor; z *= factor; return *this; }
	cS3DVector3_005AA700 &operator+=(const cS3DVector3_005AA700 &o) { x += o[0]; y += o[1]; z += o[2]; return *this; }
	cS3DVector3_005AA700 operator-() const { return cS3DVector3_005AA700(-x, -y, -z); }
	float &operator[](int i) { return (&x)[i]; }
	float operator[](int i) const { return (&x)[i]; }
};
inline cS3DVector3_005AA700 operator+(const cS3DVector3_005AA700 &a, const cS3DVector3_005AA700 &b) { return cS3DVector3_005AA700(a.x + b.x, a.y + b.y, a.z + b.z); }
inline cS3DVector3_005AA700 operator-(const cS3DVector3_005AA700 &a, const cS3DVector3_005AA700 &b) { return cS3DVector3_005AA700(a.x - b.x, a.y - b.y, a.z - b.z); }
inline cS3DVector3_005AA700 operator*(const cS3DVector3_005AA700 &v, float factor) { return cS3DVector3_005AA700(v.x * factor, v.y * factor, v.z * factor); }

// divides by loading 1.0f from .data, it is never folded
extern float DAT_00b0a57c_005AA700;
inline cS3DVector3_005AA700 operator/(const cS3DVector3_005AA700 &v, float divisor) { float inverse = DAT_00b0a57c_005AA700 / divisor; return v * inverse; }

inline float Dot_005AA700(const cS3DVector3_005AA700 &a, const cS3DVector3_005AA700 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
struct cS3DMatrix3_005AA700
{
	cS3DVector3_005AA700 rows[3];

	__forceinline cS3DMatrix3_005AA700(const cS3DMatrix3_005AA700 &o) { rows[0] = o.rows[0]; rows[1] = o.rows[1]; rows[2] = o.rows[2]; }
	cS3DMatrix3_005AA700 &operator=(const cS3DMatrix3_005AA700 &o) { rows[0] = o.rows[0]; rows[1] = o.rows[1]; rows[2] = o.rows[2]; return *this; }
};
inline cS3DVector3_005AA700 operator*(const cS3DMatrix3_005AA700 &a, const cS3DVector3_005AA700 &v)
{
	return cS3DVector3_005AA700(Dot_005AA700(a.rows[0], v), Dot_005AA700(a.rows[1], v), Dot_005AA700(a.rows[2], v));
}

struct cS3DTransform_005AA700
{
	unsigned char changeCount;
	unsigned char flags;                                        // 0 while it is the identity
	cS3DMatrix3_005AA700 rotation;                                       // +0x04
	cS3DVector3_005AA700 position;                                       // +0x28
	float scale;                                                // +0x34

	__forceinline cS3DTransform_005AA700(const cS3DTransform_005AA700 &o)
		: changeCount(0), rotation(o.rotation), position(o.position), scale(o.scale)
	{
		flags = o.flags;
	}
	__forceinline void TransformVector(cS3DVector3_005AA700 &v) const { v = rotation * v; v *= scale; }
	__forceinline void TransformPoint(cS3DVector3_005AA700 &v) const { v = rotation * v; v *= scale; v += position; }
};

struct cVertexBuffer_005AA700
{
	int vertexFormat;       // 0x00
	uint16_t stride;
	uint16_t vertexCount;   // 0x06
	const char *vertices;   // 0x08
};
struct tPrimitive_005AA700 { uint32_t field_0x00, field_0x04, indexCount; };   // as in 0x005AC610
struct cPrimitiveSet_005AA700
{
	int field_0x00;
	std::vector<tPrimitive_005AA700> primitives;   // 0x04
};
struct tMeshGroup_005AA700
{
	cVertexBuffer_005AA700 *vertexBuffer;   // 0x00
	int field_0x04;
	cPrimitiveSet_005AA700 *primitiveSet;   // 0x08
};
class cIS3DMeshAndMaterial_005AA700
{
public:
	virtual bool QueryInterface(uint32_t id, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual uint32_t GetGroupCount();          // 0x0c
	virtual tMeshGroup_005AA700 *GetGroup(uint32_t index);   // 0x10
};
// copies the elements of one kind out of a vertex buffer, 0x008D0520
void __cdecl ExtractElements_005AA700(uint32_t count, const char *vertices, cS3DVector3_005AA700 *dst, int vertexFormat, uint32_t element, uint32_t index);

class cSC4GeometrySourcedParticlesEffect_005AA700
{
public:
	void PlaceWaveCenter(const cS3DVector3_005AA700 &point, const cS3DVector3_005AA700 &direction);

	char pad_0x000[0xb4];
	cS3DVector3_005AA700 mCenter;        // 0x0b4, as in 0x005ADD50
	int field_0x0c0;
	cS3DTransform_005AA700 mTransform;   // 0x0c4
	char pad_0x0fc[0x254 - 0xfc];
	cRZAutoRefCount<cIS3DMeshAndMaterial_005AA700> model;             // 0x254
	bool field_0x258;           // one byte: constructor 0x005A8ED0
	cS3DVector3_005AA700 mWaveCenter;    // 0x25c, mCenter in 0x005A6520
	char pad_0x268[0x278 - 0x268];
	float field_0x278;           // 0x278
};
#pragma code_seg(".text$005AA700")
// Puts the centre of the wave on the line through `point`, halfway through the model's extent along `direction`.
// SetFloatParams (0x005AAC90) calls it for parameter 9; the name is not known.
void cSC4GeometrySourcedParticlesEffect_005AA700::PlaceWaveCenter(const cS3DVector3_005AA700 &point, const cS3DVector3_005AA700 &direction)
{
	if (!model)
		return;
	std::vector<cS3DVector3_005AA700> vertices;
	uint32_t meshCount = model->GetGroupCount();
	uint32_t first = 0;
	for (uint32_t i = 0; i < meshCount; i++)
	{
		tMeshGroup_005AA700 *mesh = model->GetGroup(i);
		for (uint32_t j = 0; j < mesh->primitiveSet->primitives.size(); j++)
		{
			cVertexBuffer_005AA700 *buffer = mesh->vertexBuffer;
			vertices.resize(first + buffer->vertexCount);
			ExtractElements_005AA700(buffer->vertexCount, buffer->vertices, &vertices[first], buffer->vertexFormat, 0, 0);
			first += buffer->vertexCount;
		}
	}
	if (vertices.empty())
		return;
	cS3DVector3_005AA700 offset(mCenter);
	mTransform.TransformPoint(offset);
	float distance = Dot_005AA700(offset + vertices[0], direction);
	float nearest = distance;
	float farthest = distance;
	for (uint32_t k = 1; k < vertices.size(); k++)
	{
		distance = Dot_005AA700(offset + vertices[k], direction);
		nearest = std::min(distance, nearest);
		farthest = std::max(distance, farthest);
	}
	float middle = (nearest + farthest) * 0.5;
	float shift = middle - Dot_005AA700(point, direction) + field_0x278;
	mWaveCenter = direction * shift + point;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
