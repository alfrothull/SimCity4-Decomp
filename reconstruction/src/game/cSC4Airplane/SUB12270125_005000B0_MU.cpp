#include <math.h>
#pragma intrinsic(sqrt)
#include "cS3DVector3.h"
#include "cISC4City.h"
#include "cISTETerrain.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot_,__COUNTER__)();
#define V4 V1 V1 V1 V1

extern float g35o_one_005000B0;          // 1.0f, numerator of the normalisation

inline float Length(const cS3DVector3 &v) { return (float)sqrt(v.z * v.z + v.y * v.y + v.x * v.x); }
inline cS3DVector3 operator*(float s, const cS3DVector3 &v) { return cS3DVector3(s * v.x, s * v.y, s * v.z); }
inline float Dot_005000B0(const cS3DVector3 &a, const cS3DVector3 &b) { return a.z * b.z + a.y * b.y + a.x * b.x; }
inline cS3DVector3 Cross_005000B0(const cS3DVector3 &a, const cS3DVector3 &b) { return cS3DVector3(a.z * b.y - a.y * b.z, a.x * b.z - a.z * b.x, a.y * b.x - a.x * b.y); }
inline const float &Max(const float &a, const float &b) { return a < b ? b : a; }

class cISC4SeaLevel_005000B0
{
public:
	V4 V4 V1 V1
	virtual float GetWaterHeight();     // +0x28
};
extern cISC4City *g35o_w_005000B0;
extern cISC4SeaLevel_005000B0 *g35o_m_005000B0;
extern cISTETerrain *g35o_t_005000B0;
extern cS3DVector3 g35o_up_005000B0;

class cSC4Airplane_005000B0
{
public:
	void ClipToWorld_005000B0(cS3DVector3 *position);
	void PlanApproach(const cS3DVector3 *position, const cS3DVector3 *direction);
private:
	char pad_0x000[0x290];
	float mGlideSlope;                  // +0x290
	char pad_0x294[0x2bc - 0x294];
	cS3DVector3 mApproach[4];           // +0x2bc
};

#pragma code_seg(".text$005000B0")
// Lays out the four points of the landing approach, from the runway outwards.
void cSC4Airplane_005000B0::PlanApproach(const cS3DVector3 *position, const cS3DVector3 *direction)
{
	cISC4City *city = g35o_w_005000B0;
	float citySize = city->SizeZ();
	float sizeX = city->SizeX();
	citySize = Max(sizeX, citySize);
	float centerZ = city->SizeZ() * 0.5f;
	float centerX = city->SizeX() * 0.5f;
	cS3DVector3 cross = Cross_005000B0(g35o_up_005000B0, *direction);
	cS3DVector3 normal = cross * (g35o_one_005000B0 / Length(cross));
	cS3DVector3 toCenter_005000B0(centerX - position->x, -position->y, centerZ - position->z);
	cS3DVector3 side = Dot_005000B0(normal, toCenter_005000B0) > 0.0f ? normal : -normal;
	cISC4SeaLevel_005000B0 *sea = g35o_m_005000B0;
	cISTETerrain *terrain = g35o_t_005000B0;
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
	cS3DVector3 point(position->x, position->y, position->z);
	mApproach[3] = point;
	point -= distance * *direction;
	ClipToWorld_005000B0(&point);
	float length = Length((point - mApproach[3]));
	point.y = length * mGlideSlope + position->y;
	mApproach[2] = point;
	point += side * distance;
	ClipToWorld_005000B0(&point);
	length = Length((point - mApproach[2])) + length;
	point.y = length * mGlideSlope + position->y;
	mApproach[1] = point;
	point += distance * *direction;
	ClipToWorld_005000B0(&point);
	point.y = (Length((point - mApproach[1])) + length) * mGlideSlope + position->y;
	mApproach[0] = point;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
