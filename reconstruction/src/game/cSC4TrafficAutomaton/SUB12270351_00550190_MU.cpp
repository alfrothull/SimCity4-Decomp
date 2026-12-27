// cSC4TrafficAutomaton_00550190::DoStraightLineTick: moves the automaton straight towards its target over the terrain.
#include <math.h>
#pragma intrinsic(sqrt)

extern const float DAT_00b0a07c_00550190;    // 1.0f
extern float DAT_00b2293c_00550190;          // fill value of an unset vector component

struct cS3DVector3_00550190
{
	float x, y, z;
	cS3DVector3_00550190() : x(DAT_00b2293c_00550190), y(DAT_00b2293c_00550190), z(DAT_00b2293c_00550190) {}
	cS3DVector3_00550190(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_00550190(const cS3DVector3_00550190 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_00550190 &operator=(const cS3DVector3_00550190 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3_00550190 operator-(const cS3DVector3_00550190 &o) const { return cS3DVector3_00550190(x - o.x, y - o.y, z - o.z); }
	cS3DVector3_00550190 operator+(const cS3DVector3_00550190 &o) const { return cS3DVector3_00550190(x + o.x, y + o.y, z + o.z); }
	cS3DVector3_00550190 operator*(float f) const { return cS3DVector3_00550190(x * f, y * f, z * f); }
	float LengthSquared_00550190() const { return x * x + y * y + z * z; }
	cS3DVector3_00550190 Normalized() const { return *this * (DAT_00b0a07c_00550190 / Length()); }
	float Length() const { return (float)sqrt(LengthSquared_00550190()); }
};

#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

class cISC4TrafficNetwork_00550190
{
public:
	V16 V1 V1
	virtual float GetRoadAltitude(float x, float z);                                // +0x48
	V16 V4 V4 V1
	virtual bool ConstrainVectorToNetworkTile(const cS3DVector3_00550190 &from, cS3DVector3_00550190 &to, int surfaces);   // +0xb0
};
class cISC4City_00550190
{
public:
	V16 V16 V4 V4
	virtual cISC4TrafficNetwork_00550190 *GetTrafficNetwork();                         // +0xa0
	V16 V16 V16
	virtual float SizeX();                                                   // +0x164
	virtual float SizeZ();                                                   // +0x168
};
extern cISC4City_00550190 *DAT_00b43cec_00550190;

class cSC4TrafficAutomaton_00550190
{
public:
	V4 V4 V4 V1
	virtual void Remove(bool visible);                                      // +0x34
	V1 V1
	virtual void MoveTo(const cS3DVector3_00550190 &position, const cS3DVector3_00550190 &direction_00550190);   // +0x40
	V4 V4 V4 V1
	virtual void SetAutomataFlag_00550190(int flag, bool on);                                    // +0x78
	virtual bool CheckAutomataFlag_00550190(int flag);                                             // +0x7c
	V1 V1
	virtual float GetCurrentSpeed_00550190();                                            // +0x88
	V64 V1 V1 V1
	virtual void vfn_0x198_00550190(int, int);
	V16 V4
	virtual int vfn_0x1ec_00550190(float);
	V1
	virtual float GetSpeedModifier_00550190();                                           // +0x1f4
	V4 V4 V4 V1 V1 V1
	virtual bool vfn_0x234_00550190();
	V4 V4 V4 V1
	virtual void UpdateOrientation_00550190(const cS3DVector3_00550190 &position, cS3DVector3_00550190 &direction_00550190);   // +0x26c

	bool DoStraightLineTick(float distance);

	char pad_0x004[0x40 - 4];
	cS3DVector3_00550190 position;               // +0x40
	cS3DVector3_00550190 target;                 // +0x4c
};

#pragma code_seg(".text$00550190")
bool cSC4TrafficAutomaton_00550190::DoStraightLineTick(float distance)
{
	cS3DVector3_00550190 start(position);
	cS3DVector3_00550190 direction_00550190(0.0f, 0.0f, 0.0f);
	cS3DVector3_00550190 next;
	if (target.x < 0.0f || target.y < 0.0f || target.z < 0.0f)
		target = start;
	start.y = target.y;
	cS3DVector3_00550190 step = target - start;
	float remaining = step.Length();
	distance *= GetSpeedModifier_00550190() * GetCurrentSpeed_00550190();
	if (remaining > 0.0f && distance > 0.0f)
	{
		if (CheckAutomataFlag_00550190(8) && vfn_0x1ec_00550190(1.0f))
			remaining = 0.0f;
		step = step.Normalized() * distance;
		if (step.Length() >= remaining)
		{
			SetAutomataFlag_00550190(0x20, true);
			SetAutomataFlag_00550190(4, true);
			vfn_0x198_00550190(4, 0);
			return true;
		}
		SetAutomataFlag_00550190(0x20, false);
		next = position + step;
		if (next.x < 0.0f || next.z < 0.0f || DAT_00b43cec_00550190->SizeX() <= next.x || DAT_00b43cec_00550190->SizeZ() <= next.z)
			return false;
		UpdateOrientation_00550190(next, direction_00550190);
		cISC4TrafficNetwork_00550190 *automataManager = DAT_00b43cec_00550190->GetTrafficNetwork();
		if (!CheckAutomataFlag_00550190(0x20000))
		{
			int surfaces = vfn_0x234_00550190() ? 2 : 0xc49;
			if (!automataManager->ConstrainVectorToNetworkTile(position, next, surfaces))
				Remove(false);
			else
				next.y = automataManager->GetRoadAltitude(next.x, next.z);
		}
		MoveTo(next, direction_00550190);
		return true;
	}
	SetAutomataFlag_00550190(0x20, true);
	SetAutomataFlag_00550190(4, true);
	vfn_0x198_00550190(4, 0);
	return true;
}
#pragma code_seg()
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
