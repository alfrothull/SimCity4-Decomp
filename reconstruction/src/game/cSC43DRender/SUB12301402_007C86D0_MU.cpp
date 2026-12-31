#include <vector>
#include <list>
#include <algorithm>
#include <math.h>
#include "cRZTimer.h"
#include "cS3DVector3.h"
#include "cRZRandom.h"
#include "SC4DrawContext.h"

// One component of a vector: a float with its own assignment (inferred; the binary keeps the by-value copy of the fill
// value on the stack, which a plain float never does; same in 007CC290, 005A8ED0, 005EE360).
struct cVectorComponent_007C86D0
{
	float value;
	cVectorComponent_007C86D0() {}
	cVectorComponent_007C86D0 &operator=(const cVectorComponent_007C86D0 &other) { value = other.value; return *this; }
};
extern cVectorComponent_007C86D0 DAT_00b4e1f8_007C86D0; // fill value of an unset vector component
struct cS3DVector2_007C86D0
{
	cVectorComponent_007C86D0 component[2];
	cS3DVector2_007C86D0() { Fill(DAT_00b4e1f8_007C86D0); }
	cS3DVector2_007C86D0(float x, float y) { component[0].value = x; component[1].value = y; }
	void Fill(cVectorComponent_007C86D0 value)
	{
		component[0] = value;
		component[1] = value;
	}
	float &X() { return component[0].value; }
	float &Y() { return component[1].value; }
	float X() const { return component[0].value; }
	float Y() const { return component[1].value; }
	// codegen-only: copies the floats, not the components; known only from the bytes
	cS3DVector2_007C86D0(const cS3DVector2_007C86D0 &other) { component[0].value = other.component[0].value; component[1].value = other.component[1].value; }
	cS3DVector2_007C86D0 &operator=(const cS3DVector2_007C86D0 &other) { component[0] = other.component[0]; component[1] = other.component[1]; return *this; }
	// codegen-only: x is added in place and y through a new vector; known only from the bytes
	cS3DVector2_007C86D0 &operator+=(const cS3DVector2_007C86D0 &other) { X() += other.X(); *this = cS3DVector2_007C86D0(X(), Y() + other.Y()); return *this; }
};
inline cS3DVector2_007C86D0 operator+(const cS3DVector2_007C86D0 &a, const cS3DVector2_007C86D0 &b) { return cS3DVector2_007C86D0(a.X() + b.X(), a.Y() + b.Y()); }
inline cS3DVector2_007C86D0 operator*(const cS3DVector2_007C86D0 &a, float scale)
{
	cS3DVector2_007C86D0 result(0.0f, 0.0f);
	result.X() = a.X() * scale;
	result.Y() = a.Y() * scale;
	return result;
}
inline cS3DVector2_007C86D0 operator*(const cS3DVector2_007C86D0 &a, const cS3DVector2_007C86D0 &b)
{
	cS3DVector2_007C86D0 result(0.0f, 0.0f);
	result.X() = a.X() * b.X();
	result.Y() = a.Y() * b.Y();
	return result;
}

extern cRZRandom gShakeRandom_007C86D0; // 0x00B4E240
extern std::vector<cS3DVector2_007C86D0> gRandomShake_007C86D0; // 0x00B4E224
extern std::vector<cS3DVector2_007C86D0> gSineShake_007C86D0; // 0x00B4E230

inline int RoundToInt(float value)
{
	float biased = value + 12582912.0f;
	return *reinterpret_cast<int *>(&biased) - 0x4b400000;
}
inline int RoundDown_007C86D0(float value)
{
	int index = RoundToInt(value - 0.5f);
	if (value == (float)(index + 1))
		index = index + 1;
	return index;
}
// linear interpolation in a curve of equally spaced values, t from 0 to 1
// codegen-only: __forceinline, the original has both calls expanded in UpdateShake
template <class V, class C> __forceinline V SampleCurve_007C86D0(const C &curve, float t)
{
	unsigned int last = curve.size() - 1;
	if (last == 0)
		return curve[0];
	float position = (float)last * t;
	unsigned int index = RoundDown_007C86D0(position);
	float fraction = position - (float)index;
	if (fraction > 0.0f)
		return Interpolate_007C86D0(curve[index], curve[index + 1], fraction);
	return curve[index];
}
// The same for a curve of floats.
// codegen-only: a function of its own, __forceinline, with if/else instead of early returns; known only from the bytes
template <class C> __forceinline float SampleFloatCurve_007C86D0(const C &curve, float t)
{
	unsigned int last = curve.size() - 1;
	float value;
	if (last == 0)
		value = curve[0];
	else
	{
		float position = (float)last * t;
		unsigned int index = RoundDown_007C86D0(position);
		float fraction = position - (float)index;
		if (fraction > 0.0f)
			value = Interpolate_007C86D0(curve[index], curve[index + 1], fraction);
		else
			value = curve[index];
	}
	return value;
}
inline cS3DVector2_007C86D0 Interpolate_007C86D0(const cS3DVector2_007C86D0 &from, const cS3DVector2_007C86D0 &to, float fraction) { return from * (1.0f - fraction) + to * fraction; }

// Element of the strength and speed curves. The written assignment (inferred) makes STLport copy the elements one by one
// with __copy (0x0048C980).
struct tCurveValue_007C86D0
{
	float value;
	tCurveValue_007C86D0 &operator=(const tCurveValue_007C86D0 &other) { value = other.value; return *this; }
	operator float() const { return value; }
};
_STLP_BEGIN_NAMESPACE
// codegen-only: written out so that the elements go through copy(); STLport's own copy constructor gives other code
template <> inline vector<tCurveValue_007C86D0>::vector(const vector<tCurveValue_007C86D0> &other)
	: _Vector_base<tCurveValue_007C86D0, allocator<tCurveValue_007C86D0> >(other.size(), other.get_allocator())
{
	this->_M_finish = copy(other.begin(), other.end(), this->_M_start);
}
_STLP_END_NAMESPACE
typedef std::vector<tCurveValue_007C86D0> tCurve_007C86D0;
inline float Interpolate_007C86D0(const tCurveValue_007C86D0 &from, const tCurveValue_007C86D0 &to, float fraction) { return (to.value - from.value) * fraction + from.value; }

struct cSC4ShakeDescription_007C86D0
{
	// codegen-only: __forceinline copy constructor, the original has the member copies expanded
	__forceinline cSC4ShakeDescription_007C86D0(const cSC4ShakeDescription_007C86D0 &other)
		: duration(other.duration), fadeOut(other.fadeOut), strength(other.strength), speed(other.speed), aspect(other.aspect), type(other.type) {}
	float duration; // node +0x1c
	float fadeOut; // node +0x20
	tCurve_007C86D0 strength; // node +0x24
	tCurve_007C86D0 speed; // node +0x30
	float aspect; // node +0x3c
	int type; // node +0x40, 0 random, 1 sine
};

struct cScreenShake_007C86D0
{
	float startTime; // node +0x8
	float phase; // node +0xc
	bool hasPosition; // node +0x10
	float x, z; // node +0x14
	cSC4ShakeDescription_007C86D0 description; // node +0x1c
	int id; // node +0x44
};

struct cSC4CameraControl_007C86D0 { char pad_0x0[0x134]; float unitsPerPixel; };

struct SC4ViewUtilities_007C86D0 { char pad_0x0[0x3dc]; cS3DVector3 terrainCentre; };

class cSC43DRender
{
public:
	char pad_0x0[0x8c];
	cSC4CameraControl_007C86D0 *cameraControl; // +0x8c
	char pad_0x90[0x84];
	SC4ViewUtilities_007C86D0 *viewUtilities; // +0x114
	char pad_0x118[4];
	SC4DrawContext *drawContext; // +0x11c
	char pad_0x120[0x114];
	std::list<cScreenShake_007C86D0> shakes; // +0x234
	int shakeCount; // +0x238
	char pad_0x23c[4];
	cRZTimer shakeTimer; // +0x240
	int shakeX, shakeY; // +0x258
	float lastShakeTime; // +0x260

	void UpdateShake();
};

// Camera shake: moves the view by the sum of the running shakes, each following a random or a sine path.
#pragma code_seg(".text$007C86D0")
void cSC43DRender::UpdateShake()
{
	if (gRandomShake_007C86D0.empty())
	{
		gShakeRandom_007C86D0.Seed(0x58);
		for (int i = 0; i < 64; ++i)
		{
			struct { float x, y; } p; // a two-float aggregate (as `center` below): x is kept in it across the second call
			p.x = (float)gShakeRandom_007C86D0.RandomDoubleRangeUniform(-10.0, 10.0);
			p.y = (float)gShakeRandom_007C86D0.RandomDoubleRangeUniform(-10.0, 10.0);
			gRandomShake_007C86D0.push_back(cS3DVector2_007C86D0(p.x, p.y));
		}
		for (unsigned int i = 0; i < 64; ++i)
		{
			cS3DVector2_007C86D0 point;
			point.X() = 0.0f;
			point.Y() = (float)sin((float)i * 0.09817477f) * 10.0f;
			gSineShake_007C86D0.push_back(point);
		}
	}
	shakeX = 0;
	shakeY = 0;
	if (shakes.empty())
		return;
	int zoomSteps = 4 - drawContext->zoom;
	struct { float x, z; } center; // codegen-only: a struct, not two floats
	center.x = viewUtilities->terrainCentre.x;
	center.z = viewUtilities->terrainCentre.z;
	float range = cameraControl->unitsPerPixel * 640.0f; // world size of 640 pixels
	float falloff = 1.0f / (range * range);
	float now;
	shakeTimer.GetElapsedTime(&now);
	float elapsed = now - lastShakeTime;
	lastShakeTime = now;
	cS3DVector2_007C86D0 total;
	std::list<cScreenShake_007C86D0>::iterator it = shakes.begin();
	while (it != shakes.end())
	{
		std::list<cScreenShake_007C86D0>::iterator current = it;
		++it;
		float age = now - current->startTime;
		if (age > current->description.duration)
		{
			shakes.erase(current);
			continue;
		}
		cSC4ShakeDescription_007C86D0 description = current->description;
		float strength = 1.0f;
		if (current->hasPosition)
		{
			float dx = current->x - center.x;
			float dz = current->z - center.z;
			strength = 1.0f - (dx * dx + dz * dz) * falloff;
			if (strength < 0.0f)
				continue;
		}
		float t = age / description.duration;
		strength *= SampleFloatCurve_007C86D0(description.strength, t);
		cS3DVector2_007C86D0 scale;
		scale.X() = strength / description.aspect;
		scale.Y() = strength * description.aspect;
		current->phase += SampleFloatCurve_007C86D0(description.speed, t) * std::min(elapsed, age);
		float position = current->phase / (float)gRandomShake_007C86D0.size();
		float cycle = position - (float)RoundDown_007C86D0(position);
		if (description.type == 0)
			total += SampleCurve_007C86D0<cS3DVector2_007C86D0>(gRandomShake_007C86D0, cycle) * scale;
		else if (description.type == 1)
			total += SampleCurve_007C86D0<cS3DVector2_007C86D0>(gSineShake_007C86D0, cycle) * scale;
	}
	float zoomScale = 1.0f;
	for (int i = 0; i < zoomSteps; ++i)
		zoomScale *= 0.6f;
	total.X() *= zoomScale;
	total.Y() *= zoomScale;
	shakeX = RoundToInt(total.X());
	shakeY = RoundToInt(total.Y());
}
#pragma code_seg()
