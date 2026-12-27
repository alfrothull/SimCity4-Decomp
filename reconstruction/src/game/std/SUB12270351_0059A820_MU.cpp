// Reads the motion settings of a particle effect: gravity, wind, attractors, tractor path, terrain
// repulsion and explosion.
#include <stddef.h>
#include <math.h>
#include <vector>
typedef unsigned int uint32_t;

extern float gOne_0059A820;                                      // 0xB0A508, 1.0f

struct cS3DVector3_0059A820
{
	float x, y, z;
	cS3DVector3_0059A820() {}
	cS3DVector3_0059A820(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_0059A820(const cS3DVector3_0059A820 &other) : x(other.x), y(other.y), z(other.z) {}
	cS3DVector3_0059A820 &operator=(const cS3DVector3_0059A820 &other) { x = other.x; y = other.y; z = other.z; return *this; }
	cS3DVector3_0059A820 &operator+=(const cS3DVector3_0059A820 &other) { x += other.x; y += other.y; z += other.z; return *this; }
	cS3DVector3_0059A820 &operator/=(float divisor) { float factor = gOne_0059A820 / divisor; x *= factor; y *= factor; z *= factor; return *this; }
	cS3DVector3_0059A820 &operator*=(float factor) { x *= factor; y *= factor; z *= factor; return *this; }
	void SetLength(float length)
	{
		float lengthSquared = x * x;
		lengthSquared += z * z;
		lengthSquared += y * y;
		if (lengthSquared > 0.0f)
			*this *= length / sqrtf(lengthSquared);
	}
	float LengthSquared_0059A820() const { return x * x + y * y + z * z; }
	float Length() const { return sqrtf(LengthSquared_0059A820()); }
	cS3DVector3_0059A820 Normalized() const
	{
		float factor = gOne_0059A820 / Length();
		return cS3DVector3_0059A820(factor * x, factor * y, factor * z);
	}
};
inline cS3DVector3_0059A820 operator-(const cS3DVector3_0059A820 &a, const cS3DVector3_0059A820 &b) { return cS3DVector3_0059A820(a.x - b.x, a.y - b.y, a.z - b.z); }
inline cS3DVector3_0059A820 operator/(const cS3DVector3_0059A820 &v, float divisor)
{
	float factor = gOne_0059A820 / divisor;
	return cS3DVector3_0059A820(factor * v.x, factor * v.y, factor * v.z);
}
class cS3DBox_0059A820 { public: cS3DVector3_0059A820 GetCenter() const; float bounds[6]; };   // 0x0046FFC0

struct tArgument_0059A820 { char data[0x14]; };
typedef std::vector<tArgument_0059A820> tArgumentList_0059A820;
typedef std::vector<uint32_t> tIndexList_0059A820;
extern tIndexList_0059A820 gArgumentIndices_0059A820;                     // 0xB22D2C, positions of the values of the option found last
bool FindOption_0059A820(tIndexList_0059A820 &indices, const tArgumentList_0059A820 &arguments, const char *name, int minValues);   // 0x0067A7D0
int GetArgumentCount_0059A820(const tArgument_0059A820 &argument);        // 0x0067A320, number of components in the value
float GetFloat(const tArgument_0059A820 &argument);              // 0x0067BBA0
uint32_t GetId_0059A820(const tArgument_0059A820 &argument);              // 0x0067BC70
cS3DVector3_0059A820 GetVector_0059A820(const tArgument_0059A820 &argument);       // 0x0067C060

struct cTractorPoint_0059A820
{
	cS3DVector3_0059A820 position;
	cS3DVector3_0059A820 velocity;                               // +0x0c
	float startTime;                                    // +0x18
	float endTime;                                      // +0x1c
	cTractorPoint_0059A820();                                    // 0x0059B450
	cTractorPoint_0059A820(const cTractorPoint_0059A820 &other);
	cTractorPoint_0059A820 &operator=(const cTractorPoint_0059A820 &other);   // 0x0059B530
};
// codegen-only: these stay calls in the binary; with their bodies visible cl expands them here
// (tested in the draft before this version: 0.234)
template <> float *std::vector<float>::erase(float *first, float *last);                             // 0x00464180
template <> cTractorPoint_0059A820 *std::vector<cTractorPoint_0059A820>::erase(cTractorPoint_0059A820 *first, cTractorPoint_0059A820 *last);   // 0x0059B490
template <> void std::vector<cTractorPoint_0059A820>::push_back(const cTractorPoint_0059A820 &point);                  // 0x0059B4E0
// as in the matched 0x00597140 and 0x005B7030: the binary stores every flag update on its own
struct tEffectFlags_0059A820
{
	uint32_t bits;
	tEffectFlags_0059A820 &operator|=(uint32_t mask) { bits |= mask; return *this; }
};
struct cParticlesDescription_0059A820
{
	enum { kTerrainRepel = 0x400, kAlphaAttractor = 0x4000000, kMotherDuck = 0x8000000, kTractor = 0x10000000 };
	enum { kNeedsAlpha = 0x10 };
	char pad_0x000[0xf0];
	tEffectFlags_0059A820 flags;                                   // +0x0f0
	int field_0x0f4;
	tEffectFlags_0059A820 renderFlags;                             // +0x0f8
	float field_0x0fc, field_0x100;                     // times, scaled by tractorTimeScale
	char pad_0x104[0x140 - 0x104];
	cS3DBox_0059A820 emitBox;                                    // +0x140
	char pad_0x158[0x1d0 - 0x158];
	cS3DVector3_0059A820 gravity;                                // +0x1d0
	float globalWind;                                   // +0x1dc
	float bombStrength;                                 // +0x1e0
	cS3DVector3_0059A820 bombPosition;                           // +0x1e4
	float drag;                                         // +0x1f0
	float screwRate;                                    // +0x1f4
	char pad_0x1f8[0x22c - 0x1f8];
	float repelStrength;                                // +0x22c
	float repelHeight;                                  // +0x230
	float field_0x234, field_0x238, field_0x23c;
	char pad_0x240[0x294 - 0x240];
	std::vector<float> attractorStrengths;              // +0x294
	float attractorRange;                               // +0x2a0
	uint32_t automataId;                                // +0x2a4
	std::vector<cTractorPoint_0059A820> tractorPoints;           // +0x2a8
	float tractorResetSpeed;                            // +0x2b4
	char pad_0x2b8[0x2dc - 0x2b8];
	float explosionRange;                               // +0x2dc
	float explosionFrontWidth;                          // +0x2e0
	std::vector<float> explosionStrengths;              // +0x2e4
	float explosionFrontSpeed;                          // +0x2f0
	char pad_0x2f4[0x494 - 0x2f4];
	float tractorTime;                                  // +0x494
	float tractorTimeScale;                             // +0x498
};
#define VALUE(i) arguments[gArgumentIndices_0059A820[i]]

#pragma code_seg(".text$0059A820")
void __stdcall ParseMotionOptions_0059A820(const tArgumentList_0059A820 &arguments, cParticlesDescription_0059A820 &description)
{
	if (FindOption_0059A820(gArgumentIndices_0059A820, arguments, "reset", 0))
	{
		description.gravity.x = 0.0f;
		description.gravity.y = 0.0f;
		description.gravity.z = 0.0f;
		description.tractorPoints.clear();
	}
	if (FindOption_0059A820(gArgumentIndices_0059A820, arguments, "gravity", 1))
	{
		float strength = GetFloat(VALUE(0));
		description.gravity += cS3DVector3_0059A820(0.0f, -strength, 0.0f);
	}
	if (FindOption_0059A820(gArgumentIndices_0059A820, arguments, "wind", 1))
	{
		cS3DVector3_0059A820 wind = GetVector_0059A820(VALUE(0)).Normalized();
		if (gArgumentIndices_0059A820.size() >= 2)
			wind *= GetFloat(VALUE(1));
		description.gravity += wind;
	}
	if (FindOption_0059A820(gArgumentIndices_0059A820, arguments, "global_wind", 1))
		description.globalWind = GetFloat(VALUE(0));
	if (FindOption_0059A820(gArgumentIndices_0059A820, arguments, "screw", 1))
		description.screwRate = GetFloat(VALUE(0)) * 0.02;
	if (FindOption_0059A820(gArgumentIndices_0059A820, arguments, "bomb", 1))
	{
		description.bombStrength = GetFloat(VALUE(0));
		if (gArgumentIndices_0059A820.size() >= 2)
			description.bombPosition = GetVector_0059A820(VALUE(1));
	}
	if (FindOption_0059A820(gArgumentIndices_0059A820, arguments, "drag", 1))
		description.drag = GetFloat(VALUE(0));

	if (FindOption_0059A820(gArgumentIndices_0059A820, arguments, "motherDuck", 1))
	{
		description.attractorRange = GetFloat(VALUE(0));
		description.attractorStrengths.clear();
		for (uint32_t i = 1; i < gArgumentIndices_0059A820.size(); ++i)
			description.attractorStrengths.push_back(GetFloat(VALUE(i)));
		description.flags |= cParticlesDescription_0059A820::kMotherDuck;
	}
	else if (FindOption_0059A820(gArgumentIndices_0059A820, arguments, "attractor", 1))
	{
		description.attractorRange = GetFloat(VALUE(0));
		description.attractorStrengths.clear();
		for (uint32_t i = 1; i < gArgumentIndices_0059A820.size(); ++i)
			description.attractorStrengths.push_back(GetFloat(VALUE(i)));
	}
	else if (FindOption_0059A820(gArgumentIndices_0059A820, arguments, "alphaAttractor", 1))
	{
		description.attractorRange = GetFloat(VALUE(0));
		description.attractorStrengths.clear();
		for (uint32_t i = 1; i < gArgumentIndices_0059A820.size(); ++i)
			description.attractorStrengths.push_back(GetFloat(VALUE(i)));
		description.flags |= cParticlesDescription_0059A820::kAlphaAttractor;
		description.renderFlags |= cParticlesDescription_0059A820::kNeedsAlpha;
	}
	else if (FindOption_0059A820(gArgumentIndices_0059A820, arguments, "automata", 2))
	{
		if (description.attractorStrengths.empty() || description.automataId != 0)
		{
			description.attractorRange = 1.0f;
			description.automataId = GetId_0059A820(VALUE(0));
			description.attractorStrengths.clear();
			description.attractorStrengths.push_back(GetFloat(VALUE(1)));
		}
	}

	bool relative = FindOption_0059A820(gArgumentIndices_0059A820, arguments, "tractorRel", 2);
	if (relative || FindOption_0059A820(gArgumentIndices_0059A820, arguments, "tractor", 2))
	{
		std::vector<cTractorPoint_0059A820> &tractorPoints = description.tractorPoints;
		cTractorPoint_0059A820 point;
		float timeScale = description.tractorTimeScale;
		point.position = GetVector_0059A820(VALUE(0));
		if (GetArgumentCount_0059A820(VALUE(1)) == 1)
		{
			// a speed: head for this point from the previous one, or from the middle of the source
			float speed = GetFloat(VALUE(1)) / timeScale;
			if (!tractorPoints.empty())
				point.velocity = point.position - tractorPoints.back().position;
			else
				point.velocity = point.position - description.emitBox.GetCenter();
			point.velocity.SetLength(speed);
		}
		else
			point.velocity = GetVector_0059A820(VALUE(1)) / timeScale;
		if (relative && !tractorPoints.empty())
			point.position += description.tractorPoints.back().position;
		point.startTime = description.tractorTime;
		if (gArgumentIndices_0059A820.size() > 2)
			point.endTime = description.tractorTime += GetFloat(VALUE(2)) * timeScale;
		tractorPoints.push_back(point);
		description.flags |= cParticlesDescription_0059A820::kTractor;
	}
	if (FindOption_0059A820(gArgumentIndices_0059A820, arguments, "tractorResetSpeed", 1))
		description.tractorResetSpeed = GetFloat(VALUE(0));
	if (FindOption_0059A820(gArgumentIndices_0059A820, arguments, "tractorTimeScale", 1))
	{
		float timeScale = GetFloat(VALUE(0));
		description.tractorTimeScale = timeScale;
		description.tractorTime *= timeScale;
		description.field_0x0fc *= timeScale;
		description.field_0x100 *= timeScale;
		std::vector<cTractorPoint_0059A820> &tractorPoints = description.tractorPoints;
		for (uint32_t i = 0; i < tractorPoints.size(); ++i)
		{
			tractorPoints[i].velocity /= timeScale;
			tractorPoints[i].startTime *= timeScale;
			tractorPoints[i].endTime *= timeScale;
		}
	}
	if (FindOption_0059A820(gArgumentIndices_0059A820, arguments, "terrainRepel", 2))
	{
		description.repelStrength = GetFloat(VALUE(0));
		description.repelHeight = GetFloat(VALUE(1));
		description.flags |= cParticlesDescription_0059A820::kTerrainRepel;
		if (gArgumentIndices_0059A820.size() > 2)
			description.field_0x234 = GetFloat(VALUE(2));
		if (gArgumentIndices_0059A820.size() > 3)
			description.field_0x238 = GetFloat(VALUE(3));
		if (gArgumentIndices_0059A820.size() > 4)
			description.field_0x23c = GetFloat(VALUE(4));
	}
	if (FindOption_0059A820(gArgumentIndices_0059A820, arguments, "explosion", 2))
	{
		description.explosionRange = GetFloat(VALUE(0));
		description.explosionStrengths.clear();
		for (uint32_t i = 1; i < gArgumentIndices_0059A820.size(); ++i)
			description.explosionStrengths.push_back(GetFloat(VALUE(i)));
	}
	if (FindOption_0059A820(gArgumentIndices_0059A820, arguments, "explosionFront", 2))
	{
		description.explosionFrontSpeed = GetFloat(VALUE(0));
		description.explosionFrontWidth = GetFloat(VALUE(1));
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
