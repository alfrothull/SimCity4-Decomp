#include <vector>
#include <string>
#include <math.h>
#include "cRZString.h"
#pragma intrinsic(sqrt)
union tUnsetComponent_0059C280                                 // as in the matched sibling 0x0059D1D0
{
	int bits;
	float value;
};
extern tUnsetComponent_0059C280 gVectorUnset_0059C280;                  // 0xB22CC0
extern const float gVectorOne_0059C280;                        // 0xB0A508
inline float UnsetValue_0059C280()
{
	tUnsetComponent_0059C280 unset;
	unset.bits = gVectorUnset_0059C280.bits;
	return unset.value;
}
struct cS3DVector3_0059C280
{
	float x, y, z;
	cS3DVector3_0059C280() : x(gVectorUnset_0059C280.value), y(gVectorUnset_0059C280.value), z(gVectorUnset_0059C280.value) {}
	explicit cS3DVector3_0059C280(const float &v) : x(v), y(v), z(v) {}
	cS3DVector3_0059C280(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_0059C280(const cS3DVector3_0059C280 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_0059C280 &operator=(const cS3DVector3_0059C280 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3_0059C280 operator-(const cS3DVector3_0059C280 &o) const { return cS3DVector3_0059C280(x - o.x, y - o.y, z - o.z); }
	cS3DVector3_0059C280 operator+(const cS3DVector3_0059C280 &o) const { return cS3DVector3_0059C280(x + o.x, y + o.y, z + o.z); }
	cS3DVector3_0059C280 operator*(float s) const { return cS3DVector3_0059C280(x * s, y * s, z * s); }
	cS3DVector3_0059C280 &operator*=(float s) { x *= s; y *= s; z *= s; return *this; }
	float LengthSquared_0059C280() const { return x * x + y * y + z * z; }
	float Length() const { return (float)sqrt(LengthSquared_0059C280()); }
	cS3DVector3_0059C280 Normalized() const { return *this * (gVectorOne_0059C280 / Length()); }
	// codegen-only: __forceinline (tested: plain inline leaves two calls)
	__forceinline float Normalize()   // returns the old length
	{
		float length = 0.0f;
		float lengthSquared = z * z;
		lengthSquared += y * y;
		lengthSquared += x * x;
		if (lengthSquared > 0.0f)
		{
			length = (float)sqrt(lengthSquared);
			*this *= gVectorOne_0059C280 / length;
		}
		return length;
	}
};
struct cS3DBox_0059C280
{
	cS3DVector3_0059C280 low, high;
	cS3DBox_0059C280() {}
	void Set(const cS3DVector3_0059C280 &low_, const cS3DVector3_0059C280 &high_) { high = high_; low = low_; }
};
struct FloatRange_0059C280
{
	float first, last;
	FloatRange_0059C280() {}
	FloatRange_0059C280(float first_, float last_) : first(first_), last(last_) {}
	FloatRange_0059C280 &operator=(const FloatRange_0059C280 &o) { first = o.first; last = o.last; return *this; }
};
// codegen-only: explicit specialisation declared without a body, because the original calls this instantiation out of line
namespace std
{
template <> float *vector<float>::erase(float *first, float *last);   // 0x464180
}
typedef std::vector<cRZString> ArgumentList_0059C280;
typedef std::vector<unsigned long> ArgumentIndices_0059C280;
// codegen-only: the same for the end-of-storage holder of the string vector
namespace std
{
template <> _STLP_alloc_proxy<cRZString *, cRZString, allocator<cRZString> >::_STLP_alloc_proxy(const allocator<cRZString> &allocator, cRZString *value);   // 0x423260
}
// the game's vector takes the fill value of resize by reference (0x464130)
struct FloatVector_0059C280 : public std::vector<float>
{
	void resize(size_t count, const float &value = 0.0f);
};
struct cParseError_0059C280                                    // vptr, code, cRZString
{
	char data[0x1c];
	cParseError_0059C280(const char *format, ...);             // 0x67A250
};
__declspec(noreturn) void __stdcall ThrowException_0059C280(void *object, const void *throwInfo);   // 0x9EF84F
extern const char gParseErrorThrowInfo_0059C280[];             // 0xB024F4
bool FindSwitch_0059C280(ArgumentIndices_0059C280 *out, ArgumentList_0059C280 *arguments, const char *name, uint32_t minimumCount);   // 0x67A7D0
float ParseFloat_0059C280(const cRZString &text);              // 0x67BBA0
uint32_t ParseUnsigned_0059C280(const cRZString &text);        // 0x67BC70
cS3DVector3_0059C280 ParseVector3_0059C280(const cRZString &text);      // 0x67C060
FloatRange_0059C280 ParseRange_0059C280(const ArgumentList_0059C280 &arguments, const ArgumentIndices_0059C280 &indices);   // 0x5965B0
bool SplitVector_0059C280(ArgumentList_0059C280 *parts, const cRZString &text);                           // 0x67B3B0
extern ArgumentIndices_0059C280 gIndices_0059C280;                      // 0xB22D2C
// TODO(layout): only the members used here are known
struct cParticleDescription_0059C280
{
	char pad_0x000[0xf0];
	uint32_t flags;              // +0x0F0
	char pad_0x0f4[0x10];
	float cycleLength;           // +0x104
	int cycleCount;              // +0x108
	char pad_0x10c[4];
	FloatRange_0059C280 delay;            // +0x110
	FloatRange_0059C280 trigger;          // +0x118
	cS3DBox_0059C280 direction;           // +0x120
	FloatRange_0059C280 speed;            // +0x138
	char pad_0x140[0x38];
	FloatVector_0059C280 rate;            // +0x178
};
class cParticleEmitCommand_0059C280
{
public:
	virtual void vfn_0x00_0059C280(); virtual void vfn_0x04_0059C280(); virtual void vfn_0x08_0059C280();
	virtual void Parse(ArgumentList_0059C280 &arguments, cParticleDescription_0059C280 &particle);   // +0xC
};
#pragma code_seg(".text$0059C280")
void cParticleEmitCommand_0059C280::Parse(ArgumentList_0059C280 &arguments, cParticleDescription_0059C280 &particle)
{
	if (FindSwitch_0059C280(&gIndices_0059C280, &arguments, "inject", 1))
	{
		particle.rate.resize(1);
		particle.rate[0] = ParseFloat_0059C280(arguments[gIndices_0059C280[0]]);
		particle.flags |= 2;
	}
	else if (FindSwitch_0059C280(&gIndices_0059C280, &arguments, "rate", 1))
	{
		particle.rate.clear();
		for (unsigned i = 0; i < gIndices_0059C280.size(); ++i)
			particle.rate.push_back(ParseFloat_0059C280(arguments[gIndices_0059C280[i]]));
	}
	if (FindSwitch_0059C280(&gIndices_0059C280, &arguments, "loop", 1))
	{
		particle.cycleLength = ParseFloat_0059C280(arguments[gIndices_0059C280[0]]);
		if (gIndices_0059C280.size() > 1)
			particle.cycleCount = ParseUnsigned_0059C280(arguments[gIndices_0059C280[1]]);
	}
	if (FindSwitch_0059C280(&gIndices_0059C280, &arguments, "single", 0))
	{
		if (gIndices_0059C280.size() > 0)
			particle.cycleLength = ParseFloat_0059C280(arguments[gIndices_0059C280[0]]);
		else
			particle.cycleLength = 0.001f;
		particle.cycleCount = 1;
	}
	if (FindSwitch_0059C280(&gIndices_0059C280, &arguments, "sustain", 0))
		particle.flags |= 8;
	if (FindSwitch_0059C280(&gIndices_0059C280, &arguments, "scale", 0))
		particle.flags |= 0x80000;
	if (FindSwitch_0059C280(&gIndices_0059C280, &arguments, "areaScale", 0))
		particle.flags |= 0x100000;
	if (FindSwitch_0059C280(&gIndices_0059C280, &arguments, "volumeScale", 0))
		particle.flags |= 0x200000;
	if (FindSwitch_0059C280(&gIndices_0059C280, &arguments, "delay", 1))
		particle.delay = ParseRange_0059C280(arguments, gIndices_0059C280);
	if (FindSwitch_0059C280(&gIndices_0059C280, &arguments, "trigger", 1) || FindSwitch_0059C280(&gIndices_0059C280, &arguments, "retrigger", 1))
		particle.trigger = ParseRange_0059C280(arguments, gIndices_0059C280);
	if (FindSwitch_0059C280(&gIndices_0059C280, &arguments, "velocity", 1))
	{
		float speed = 1.0f;
		float spread_0059C280 = 0.0f;
		cS3DVector3_0059C280 direction;
		direction = ParseVector3_0059C280(arguments[gIndices_0059C280[0]]);
		if (gIndices_0059C280.size() > 1)
			speed = ParseFloat_0059C280(arguments[gIndices_0059C280[1]]);
		if (gIndices_0059C280.size() > 2)
			spread_0059C280 = ParseFloat_0059C280(arguments[gIndices_0059C280[2]]);
		cS3DVector3_0059C280 unit = direction.Normalized();
		particle.direction.low.x = unit.x - spread_0059C280;
		particle.direction.low.y = unit.y - spread_0059C280;
		particle.direction.low.z = unit.z - spread_0059C280;
		particle.direction.high.x = unit.x + spread_0059C280;
		particle.direction.high.y = unit.y + spread_0059C280;
		particle.direction.high.z = unit.z + spread_0059C280;
		particle.speed.first = (1.0f - spread_0059C280) * speed;
		particle.speed.last = (spread_0059C280 + 1.0f) * speed;
	}
	if (FindSwitch_0059C280(&gIndices_0059C280, &arguments, "speed", 1))
	{
		float speed = 0.0f;
		float spread_0059C280 = 0.0f;
		speed = ParseFloat_0059C280(arguments[gIndices_0059C280[0]]);
		if (gIndices_0059C280.size() > 1)
			spread_0059C280 = ParseFloat_0059C280(arguments[gIndices_0059C280[1]]);
		particle.speed = FloatRange_0059C280(speed - spread_0059C280, speed + spread_0059C280);
	}
	if (FindSwitch_0059C280(&gIndices_0059C280, &arguments, "dir", 1))
	{
		cS3DVector3_0059C280 direction = ParseVector3_0059C280(arguments[gIndices_0059C280[0]]);
		cS3DVector3_0059C280 spread_0059C280(UnsetValue_0059C280());
		if (gIndices_0059C280.size() > 1)
		{
			ArgumentList_0059C280 parts;
			SplitVector_0059C280(&parts, arguments[gIndices_0059C280[1]]);
			if (parts.size() == 1)
			{
				float value = ParseFloat_0059C280(parts[0]);
				spread_0059C280 = cS3DVector3_0059C280(value, value, value);
			}
			else if (parts.size() == 3)
				spread_0059C280 = cS3DVector3_0059C280(ParseFloat_0059C280(parts[0]), ParseFloat_0059C280(parts[1]), ParseFloat_0059C280(parts[2]));
			else
			{
				cParseError_0059C280 error("Expecting float or vector3 for second -dir argument");
				ThrowException_0059C280(&error, gParseErrorThrowInfo_0059C280);
			}
		}
		direction.Normalize();
		particle.direction.Set(direction - spread_0059C280, direction + spread_0059C280);
	}
	if (FindSwitch_0059C280(&gIndices_0059C280, &arguments, "vel", 1))
	{
		cS3DVector3_0059C280 velocity = ParseVector3_0059C280(arguments[gIndices_0059C280[0]]);
		float speed = velocity.Normalize();
		particle.speed.first = speed;
		particle.speed.last = speed;
		particle.direction.Set(velocity, velocity);
	}
	if (FindSwitch_0059C280(&gIndices_0059C280, &arguments, "base", 0))
		particle.flags |= 0x20;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
