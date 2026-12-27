#include <math.h>
#pragma intrinsic(sqrt)
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot_,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

extern float g35o_one_005000B0;          // 1.0f, numerator of the normalisation

struct cS3DVector3_005000B0
{
	float x, y, z;
	cS3DVector3_005000B0() {}
	cS3DVector3_005000B0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_005000B0 operator-() const { return cS3DVector3_005000B0(-x, -y, -z); }
	cS3DVector3_005000B0 operator-(const cS3DVector3_005000B0 &o) const { return cS3DVector3_005000B0(x - o.x, y - o.y, z - o.z); }
	cS3DVector3_005000B0 operator*(float s) const { return cS3DVector3_005000B0(x * s, y * s, z * s); }
	cS3DVector3_005000B0 &operator=(const cS3DVector3_005000B0 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	void operator-=(const cS3DVector3_005000B0 &o) { x -= o.x; y -= o.y; z -= o.z; }
	void operator+=(const cS3DVector3_005000B0 &o) { x += o.x; y += o.y; z += o.z; }
	float Length() const { return (float)sqrt(z * z + y * y + x * x); }
};
inline cS3DVector3_005000B0 operator*(float s, const cS3DVector3_005000B0 &v) { return cS3DVector3_005000B0(s * v.x, s * v.y, s * v.z); }
inline float Dot_005000B0(const cS3DVector3_005000B0 &a, const cS3DVector3_005000B0 &b) { return a.z * b.z + a.y * b.y + a.x * b.x; }
inline cS3DVector3_005000B0 Cross_005000B0(const cS3DVector3_005000B0 &a, const cS3DVector3_005000B0 &b) { return cS3DVector3_005000B0(a.z * b.y - a.y * b.z, a.x * b.z - a.z * b.x, a.y * b.x - a.x * b.y); }
inline const float &Max(const float &a, const float &b) { return a < b ? b : a; }

class cISC4City_005000B0
{
public:
	V64 V16 V4 V4 V1
	virtual float SizeX();              // +0x164
	virtual float SizeZ();              // +0x168
};
class cISC4SeaLevel_005000B0
{
public:
	V4 V4 V1 V1
	virtual float GetWaterHeight();     // +0x28
};
class cISTETerrain_005000B0
{
public:
	V16 V4 V1 V1
	virtual float MaxHeight();       // +0x58
};
extern cISC4City_005000B0 *g35o_w_005000B0;
extern cISC4SeaLevel_005000B0 *g35o_m_005000B0;
extern cISTETerrain_005000B0 *g35o_t_005000B0;
extern cS3DVector3_005000B0 g35o_up_005000B0;

class cSC4Airplane_005000B0
{
public:
	void ClipToWorld_005000B0(cS3DVector3_005000B0 *position);
	void PlanApproach(const cS3DVector3_005000B0 *position, const cS3DVector3_005000B0 *direction);
private:
	char pad_0x000[0x290];
	float mGlideSlope;                  // +0x290
	char pad_0x294[0x2bc - 0x294];
	cS3DVector3_005000B0 mApproach[4];           // +0x2bc
};

#pragma code_seg(".text$005000B0")
// Lays out the four points of the landing approach, from the runway outwards.
void cSC4Airplane_005000B0::PlanApproach(const cS3DVector3_005000B0 *position, const cS3DVector3_005000B0 *direction)
{
	cISC4City_005000B0 *city = g35o_w_005000B0;
	float citySize = city->SizeZ();
	float sizeX = city->SizeX();
	citySize = Max(sizeX, citySize);
	float centerZ = city->SizeZ() * 0.5f;
	float centerX = city->SizeX() * 0.5f;
	cS3DVector3_005000B0 cross = Cross_005000B0(g35o_up_005000B0, *direction);
	cS3DVector3_005000B0 normal = cross * (g35o_one_005000B0 / cross.Length());
	cS3DVector3_005000B0 toCenter_005000B0(centerX - position->x, -position->y, centerZ - position->z);
	cS3DVector3_005000B0 side = Dot_005000B0(normal, toCenter_005000B0) > 0.0f ? normal : -normal;
	cISC4SeaLevel_005000B0 *sea = g35o_m_005000B0;
	cISTETerrain_005000B0 *terrain = g35o_t_005000B0;
	float waterHeight = sea->GetWaterHeight();
	float landHeight = terrain->MaxHeight();
	float needed = (Max(landHeight, waterHeight) - position->y) / mGlideSlope;
	float distance;
	if (needed < 500.0f)
		distance = 500.0f;
	else if (needed > citySize)
		distance = citySize;
	else
		distance = needed;
	cS3DVector3_005000B0 point(position->x, position->y, position->z);
	mApproach[3] = point;
	point -= distance * *direction;
	ClipToWorld_005000B0(&point);
	float length = (point - mApproach[3]).Length();
	point.y = length * mGlideSlope + position->y;
	mApproach[2] = point;
	point += side * distance;
	ClipToWorld_005000B0(&point);
	length = (point - mApproach[2]).Length() + length;
	point.y = length * mGlideSlope + position->y;
	mApproach[1] = point;
	point += distance * *direction;
	ClipToWorld_005000B0(&point);
	point.y = ((point - mApproach[1]).Length() + length) * mGlideSlope + position->y;
	mApproach[0] = point;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
