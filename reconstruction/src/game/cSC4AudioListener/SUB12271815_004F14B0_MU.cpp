#include <math.h>
#include <vector>
#include "cRZAutoRefCount.h"
#include "cIGZMessageServer2.h"
#include "cISC4City.h"
#include "cISC4OccupantManager.h"
#include "cISTETerrain.h"
#pragma intrinsic(sqrt)

#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot_,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4

extern const float DAT_00b0986c_004F14B0;    // 1.0f
extern float DAT_00b21a34_004F14B0;          // read by the default constructor, as in the constructor 0x004F1930 (integrated)

// copying, operator- and operator* as in the matched 0x0050CF90 and 0x0055CAF0
struct cS3DVector3_004F14B0
{
	float x, y, z;
	float &operator[](int i) { return (&x)[i]; }
	const float &operator[](int i) const { return (&x)[i]; }
	cS3DVector3_004F14B0() : x(DAT_00b21a34_004F14B0), y(DAT_00b21a34_004F14B0), z(DAT_00b21a34_004F14B0) {}
	cS3DVector3_004F14B0(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_004F14B0(const cS3DVector3_004F14B0 &o) : x(o[0]), y(o[1]), z(o[2]) {}
	cS3DVector3_004F14B0 &operator=(const cS3DVector3_004F14B0 &o) { x = o[0]; y = o[1]; z = o[2]; return *this; }
	cS3DVector3_004F14B0 operator-(const cS3DVector3_004F14B0 &o) const { return cS3DVector3_004F14B0(x - o[0], y - o[1], z - o[2]); }
	cS3DVector3_004F14B0 operator-() const { return cS3DVector3_004F14B0(-x, -y, -z); }
	cS3DVector3_004F14B0 operator*(float f) const { return cS3DVector3_004F14B0(x * f, y * f, z * f); }
	float Length() const { return (float)sqrt(x * x + y * y + z * z); }
	void Normalize() { float inverse = DAT_00b0986c_004F14B0 / Length(); x *= inverse; y *= inverse; z *= inverse; }
};
inline cS3DVector3_004F14B0 Cross_004F14B0(const cS3DVector3_004F14B0 &a, const cS3DVector3_004F14B0 &b) { return cS3DVector3_004F14B0(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x); }

struct cS3DPlane_004F14B0 { cS3DVector3_004F14B0 normal; float distance; };

bool RayIntersectsPlane_004F14B0(const cS3DVector3_004F14B0 *origin, const cS3DVector3_004F14B0 *direction, const cS3DPlane_004F14B0 *plane, cS3DVector3_004F14B0 *hit);    // 005D7360
float LengthOfLineSquared_004F14B0(const cS3DVector3_004F14B0 *from, const cS3DVector3_004F14B0 *to);                                                     // 005D6F90

class SC4ViewUtilities_004F14B0
{
public:
	char pad_0x0[0xc];
	int mZoom;                      // +0x0c
	char pad_0x10[0x3c - 0x10];
	cS3DVector3_004F14B0 mEyePosition;       // +0x3c
	cS3DVector3_004F14B0 mTargetPosition;    // +0x48
	char pad_0x54[0x6c - 0x54];
	cS3DVector3_004F14B0 mUp;                // +0x6c
};
extern cISC4OccupantManager *DAT_00b43d0c_004F14B0;
extern SC4ViewUtilities_004F14B0 *DAT_00b43dd8_004F14B0;
extern cISC4City *DAT_00b43cec_004F14B0;
extern cISTETerrain *DAT_00b43cf4_004F14B0;
extern float DAT_00b21a20_004F14B0[5];  // height of the listener above the ground for each zoom

class cIGZSoundListener_004F14B0
{
public:
	V1 virtual unsigned long AddRef(); virtual unsigned long Release(); V4
	virtual void SetPosition(float x, float y, float z);                                                    // +0x1c
	V1
	virtual void SetOrientation(float frontX, float frontY, float frontZ, float topX, float topY, float topZ);    // +0x24
};
class cIGZSoundSystem_004F14B0
{
public:
	V1 virtual unsigned long AddRef(); virtual unsigned long Release();
	virtual cIGZSoundListener_004F14B0 *GetListener();       // +0x0c
};

class cIGZMessage2
{
public:
	static void *operator new(unsigned int size);   // 0x009133DA
	cIGZMessage2();                          // 009134D6
	V1
	virtual unsigned long AddRef();
	virtual unsigned long Release();
	V1 V1
	virtual void SetType(unsigned long type);       // +0x14
	V4 V1
	virtual void SetData1(void *data);              // +0x2c
	V16 V4 V1
	virtual void SetIGZUnknown(void *sender);           // +0x84
	char pad_0x4[0x28];
};

class cSC4AudioListener_004F14B0
{
public:
	virtual int QueryInterface(unsigned long id, void **out);
	bool UpdateListener();

	char pad_0x4[8];
	cS3DVector3_004F14B0 mPosition;                  // +0x0c
	cS3DVector3_004F14B0 mNearPoint;                 // +0x18
	cS3DVector3_004F14B0 mTargetPosition;            // +0x24
	cS3DVector3_004F14B0 mLastEyePosition;           // +0x30
	std::vector<float> mZoomValues[3];      // +0x3c
	std::vector<float> mMoveThresholds;     // +0x60
	float mHeightScale;                     // +0x6c
	float mValue0x70;                       // 4.0 in the constructor
	cIGZSoundSystem_004F14B0 *mpSoundSystem;         // +0x74
	cIGZMessageServer2 *mpMessageServer;    // +0x78
};

// Inferred accessors, GetCity() as in the matched 0x004B04F0. The binary loads the city once for both calls and copies the
// manager pointer (0x4F152C); with plain reads of the globals cl loads the city again before the second call.
inline cISC4OccupantManager *GetOccupantManager_004F14B0() { return DAT_00b43d0c_004F14B0; }
inline cISC4City *GetCity_004F14B0() { return DAT_00b43cec_004F14B0; }
#pragma code_seg(".text$004F14B0")
bool cSC4AudioListener_004F14B0::UpdateListener()
{
	if (!GetOccupantManager_004F14B0())
		return false;
	SC4ViewUtilities_004F14B0 *camera = DAT_00b43dd8_004F14B0;
	if (!camera)
		return true;

	int zoom = camera->mZoom;
	cS3DVector3_004F14B0 eye(camera->mEyePosition);
	cS3DVector3_004F14B0 up(camera->mUp);
	cS3DVector3_004F14B0 target(camera->mTargetPosition);
	if (zoom < 2)
	{
		float x, z;
		GetOccupantManager_004F14B0()->StandardCityCellToPosition(GetCity_004F14B0()->CellCountX(), GetCity_004F14B0()->CellCountZ(), x, z);   // 0x0049DB20: cell * 16.0
		target[0] = x * 0.5f;
		target[2] = z * 0.5f;
	}
	cS3DVector3_004F14B0 direction(target - eye);
	direction.Normalize();
	cS3DVector3_004F14B0 right = Cross_004F14B0(direction, up);
	float waterLevel = DAT_00b43cf4_004F14B0->GetSeaLevel();
	if (target[1] < waterLevel)
	{
		cS3DPlane_004F14B0 plane;
		plane.normal = cS3DVector3_004F14B0(0.0f, 1.0f, 0.0f);
		plane.distance = -waterLevel;
		RayIntersectsPlane_004F14B0(&eye, &direction, &plane, &target);
	}
	float height = DAT_00b21a20_004F14B0[zoom];
	mPosition = target;
	mPosition[1] = target[1] + height;
	mNearPoint = target - direction * height;
	direction = target - mPosition;
	direction.Normalize();
	up = Cross_004F14B0(right, direction);
	up.Normalize();
	mTargetPosition = target;
	right = -up;
	cS3DVector3_004F14B0 position(mPosition);
	mpSoundSystem->GetListener()->SetOrientation(direction[0], direction[1], direction[2], right[0], right[1], right[2]);
	mpSoundSystem->GetListener()->SetPosition(position[0], position[1], position[2]);
	float distance = LengthOfLineSquared_004F14B0(&mLastEyePosition, &camera->mEyePosition);
	if (distance > mMoveThresholds[camera->mZoom])
	{
		mLastEyePosition = camera->mEyePosition;
		cRZAutoRefCount<cIGZMessage2> message(new cIGZMessage2);
		message->SetType(0x8a4a69c7);
		message->SetIGZUnknown(this);
		message->SetData1(&mPosition);
		mpMessageServer->MessagePost(message, 0);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
