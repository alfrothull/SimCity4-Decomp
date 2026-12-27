//@@block 0054FDC0
// cSC4TrafficAutomaton_0054FDC0::DoPathTick (slot +0x204): one step along the path. Returns false when the automaton gave up
// (its removal state was set) because it could not move on.
#include <math.h>

extern float DAT_00b2293c_0054FDC0;          // fill value of an unset vector component

struct cS3DVector3_0054FDC0
{
	float x, y, z;
	cS3DVector3_0054FDC0() { x = DAT_00b2293c_0054FDC0; y = DAT_00b2293c_0054FDC0; z = DAT_00b2293c_0054FDC0; }
};

template <class T> inline T Clamp_0054FDC0(T value, T low, T high) { return value < low ? low : (value > high ? high : value); }
inline float HorizontalDistance_0054FDC0(const cS3DVector3_0054FDC0 &a, const cS3DVector3_0054FDC0 &b)
{
	float dx = a.x - b.x;
	float dz = a.z - b.z;
	return (float)sqrt(dz * dz + dx * dx);
}

#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4

class cISC4City_0054FDC0
{
public:
	V16 V16 V4 V4
	virtual void vfn_0xa0();
	V16 V16 V16
	virtual float SizeX();                        // +0x164
	virtual float SizeZ();                        // +0x168
};
class cISC4Automaton_0054FDC0
{
public:
	V16 V16 V1 V1
	virtual float vfn_0x88(float factor);                 // a speed
};
class cIPathObject_0054FDC0
{
public:
	V16
	virtual bool vfn_0x40();                              // true: the path supplies the height
};
class cISC4NetworkOccupant_0054FDC0
{
public:
	V16 V16 V16 V4 V4
	virtual float GetAltitude(float x, float z);          // +0xe0
};
extern cISC4City_0054FDC0 *DAT_00b43cec_0054FDC0;

class cSC4TrafficAutomaton_0054FDC0
{
public:
	V4 V4 V4 V1
	virtual void vfn_0x34_0054FDC0(int);
	V1 V1
	virtual void MoveTo(const cS3DVector3_0054FDC0 *position, const cS3DVector3_0054FDC0 *direction); // +0x40
	virtual float GetRadius_0054FDC0();                            // +0x44
	V4 V4 V4
	virtual void SetAutomataFlag_0054FDC0(int flag, int on);               // +0x78
	virtual bool CheckAutomataFlag_0054FDC0(int flag);                       // +0x7c
	V1 V1
	virtual float GetCurrentSpeed_0054FDC0();                      // +0x88
	V1
	virtual void SetSpeed_0054FDC0(float speed);                   // +0x90
	V16 V16 V4 V4 V1 V1
	virtual void vfn_0x13c_0054FDC0();
	V4 V4
	virtual bool vfn_0x160_0054FDC0();
	V4 V4 V4 V1
	virtual void vfn_0x198_0054FDC0(int, int);
	V16 V4 V1 V1
	virtual float vfn_0x1f4_0054FDC0();
	V4 V1 V1 V1
	virtual bool vfn_0x214_0054FDC0(float distance, cS3DVector3_0054FDC0 *from, cS3DVector3_0054FDC0 *to, int, int, int);
	V16 V1
	virtual float GetSafeDistance_0054FDC0();                      // +0x25c, 0x551300
	V1 V1 V1
	virtual void vfn_0x26c_0054FDC0(cS3DVector3_0054FDC0 *position, cS3DVector3_0054FDC0 *direction);
	V4 V1
	virtual void vfn_0x284_0054FDC0();
	V4 V4 V4
	virtual void vfn_0x2b8_0054FDC0();

	bool DoPathTick(float distance);

	char pad_0x004[0x40 - 4];
	cS3DVector3_0054FDC0 mPosition;              // +0x40
	cS3DVector3_0054FDC0 mNextPosition;          // +0x4c
	char pad_0x058[0xb0 - 0x58];
	cISC4Automaton_0054FDC0 *mObstacle;          // +0xb0
	char pad_0x0b4[0x1ec - 0xb4];
	cISC4NetworkOccupant_0054FDC0 *mNetworkOccupant;             // +0x1ec
	cIPathObject_0054FDC0 *mPathObject;          // +0x1f0
	char pad_0x1f4[0x204 - 0x1f4];
	int field_0x204;
	char pad_0x208[0x214 - 0x208];
	int field_0x214;
	char pad_0x218[0x22c - 0x218];
	int field_0x22c;
	char pad_0x230[0x23c - 0x230];
	int field_0x23c;
};

#pragma code_seg(".text$0054FDC0")
bool cSC4TrafficAutomaton_0054FDC0::DoPathTick(float distance)
{
	bool result = true;
	cS3DVector3_0054FDC0 direction;
	DAT_00b43cec_0054FDC0->vfn_0xa0();
	vfn_0x2b8_0054FDC0();
	float speed = GetCurrentSpeed_0054FDC0();
	distance = vfn_0x1f4_0054FDC0() * speed * distance;
	if (vfn_0x160_0054FDC0() && field_0x23c == field_0x22c && field_0x214 == field_0x204 && CheckAutomataFlag_0054FDC0(0x20))
	{
		vfn_0x13c_0054FDC0();
		return true;
	}

	vfn_0x284_0054FDC0();
	float safeDistance = GetSafeDistance_0054FDC0();
	if (mObstacle && safeDistance < 16.0f)
		SetSpeed_0054FDC0(mObstacle->vfn_0x88(0.5f));
	if (!(distance < safeDistance))
		distance = safeDistance;
	if (distance > 0.0f)
	{
		if (!vfn_0x214_0054FDC0(distance, &mPosition, &mNextPosition, 0, 0, 0))
		{
			SetAutomataFlag_0054FDC0(4, 1);
			vfn_0x198_0054FDC0(4, 0);
		}
		mNextPosition.x = Clamp_0054FDC0(mNextPosition.x, 0.0f, DAT_00b43cec_0054FDC0->SizeX() - 0.5f);
		mNextPosition.z = Clamp_0054FDC0(mNextPosition.z, 0.0f, DAT_00b43cec_0054FDC0->SizeZ() - 0.5f);
		if (HorizontalDistance_0054FDC0(mNextPosition, mPosition) > 0.001f)
		{
			SetAutomataFlag_0054FDC0(0x20, 0);
			if (!mPathObject->vfn_0x40())
				mNextPosition.y = mNetworkOccupant->GetAltitude(mNextPosition.x, mNextPosition.z);
			vfn_0x26c_0054FDC0(&mNextPosition, &direction);
			MoveTo(&mNextPosition, &direction);
		}
		else
		{
			MoveTo(&mNextPosition, 0);
			SetAutomataFlag_0054FDC0(0x20, 1);
		}
	}
	else
	{
		SetAutomataFlag_0054FDC0(0x20, 1);
		if (-GetRadius_0054FDC0() > distance && !CheckAutomataFlag_0054FDC0(0x40))
		{
			vfn_0x34_0054FDC0(0);
			result = false;
		}
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
