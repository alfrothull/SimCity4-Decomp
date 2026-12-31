// cSC4Tank_0054B030::TranslatePlayerDriveCommands: turns the turret towards the cursor, fires, and sets elevation and power of the barrel
// from the player's keys, then starts or ends the sound events of turret and barrel. Field names and the names of the model, sound,
// effect and state classes are inferred from the use here and from 0x0054B7C0.
#include <math.h>
#include "cISC4AEMSEvents.h"
#include "cISC4View3DWin.h"
#pragma intrinsic(sqrt, fabs, acos)

extern const float DAT_00b0a078_0054B030;   // 1.0f
extern float DAT_00b22920_0054B030;         // fill value of an unset vector component

struct cS3DVector3_0054B030
{
	float x, y, z;
	float &operator[](int i) { return (&x)[i]; }
	const float &operator[](int i) const { return (&x)[i]; }
	cS3DVector3_0054B030() : x(DAT_00b22920_0054B030), y(DAT_00b22920_0054B030), z(DAT_00b22920_0054B030) {}
	cS3DVector3_0054B030(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_0054B030(const cS3DVector3_0054B030 &o) : x(o[0]), y(o[1]), z(o[2]) {}
	void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
	float Length() const { return (float)sqrt((double)(x * x + y * y + z * z)); }
	// codegen-only: __forceinline here and on the two constructors below; each one alone was compiled as a plain member and the function then differs
	__forceinline void Normalize() { float scale = DAT_00b0a078_0054B030 / Length(); x *= scale; y *= scale; z *= scale; }
};
inline cS3DVector3_0054B030 operator*(float factor, const cS3DVector3_0054B030 &v) { return cS3DVector3_0054B030(factor * v[0], factor * v[1], factor * v[2]); }

struct cS3DMatrix3_0054B030
{
	cS3DVector3_0054B030 rows[3];
	__forceinline cS3DMatrix3_0054B030() {}
	void SetColumn_0054B030(int i, const cS3DVector3_0054B030 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
	void SetIdentity()
	{
		SetColumn_0054B030(0, cS3DVector3_0054B030(1.0f, 0.0f, 0.0f));
		SetColumn_0054B030(1, cS3DVector3_0054B030(0.0f, 1.0f, 0.0f));
		SetColumn_0054B030(2, cS3DVector3_0054B030(0.0f, 0.0f, 1.0f));
	}
};
struct cS3DTransform_0054B030
{
	unsigned char changeCount, changeFlags;
	cS3DMatrix3_0054B030 rotation;              // +0x04
	cS3DVector3_0054B030 position;              // +0x28
	float scale;                       // +0x34
	__forceinline cS3DTransform_0054B030()
	{
		rotation.SetIdentity();
		scale = 1.0f;
		position.Set(0.0f, 0.0f, 0.0f);
		changeFlags = 0;
		changeCount = 0;
	}
};
#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct cModelBase_0054B030 { V4 V4 V1 virtual void vfn_0x24(cS3DTransform_0054B030* x); };
struct cGunModel_0054B030 : virtual cModelBase_0054B030 { virtual void d0_0054B030(); };
struct cSoundEffect_0054B030 { V1 V1 V1 virtual void vfn_0x0c(int); V4 V1 V1 V1 virtual void vfn_0x2c(int id, cS3DVector3_0054B030* v, int f); virtual void vfn_0x30(int id, float* v, int f); };
struct cGunEffect_0054B030 { V4 virtual void Set(cS3DVector3_0054B030* p, cS3DVector3_0054B030* v, int f); };
struct cTimedState_0054B030 { float a, b, c, d; float GetCurrent(); };
cISC4AEMSEvents* GetAEMSEvents_00602640_0054B030();   // 0x00602640: system service 0xAC1FAE31, interface 0x8C1FAEB7
extern cISC4View3DWin* DAT_00b43dc4_0054B030;
// codegen-only: with the plain global in place of this getter the function does not match
inline cISC4View3DWin* View3DWin_0054B030() { return DAT_00b43dc4_0054B030; }
static float soundCheckInterval = 50.0f;   // 0x00B0A074, in .data
extern float DAT_00b228fc_0054B030;
extern float DAT_00b228f8_0054B030;
inline float TurnRate_0054B030() { return (float)(0.12 * 3.14159265 / 180.0); }
inline float Clamp_0054B030(float v, float lo, float hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
struct tAutomataStatePlayerDrive_0054B030 {
	char p0[0x90]; float raiseKey, lowerKey, fireKey, aimKey, powerStep; int field_0xa4; float powerUp, powerDown;
	char pb0[0xc4 - 0xb0]; float lastRaise, lastLower; char pcc[0xdc - 0xcc]; float lastPowerUp, lastPowerDown;
	char pe4[0x178 - 0xe4]; int shotCount; char p17c[0x1e0 - 0x17c]; int field_0x1e0;
	char p1e4[0x1ff - 0x1e4]; char canFire; char p200[0x214 - 0x200]; int cursorX, cursorY;
	char p21c[0x250 - 0x21c]; float gunElevation; int p254, p258; float turretAngle; int p260, p264; float gunPower;
};
struct cSC4Vehicle_0054B030 {
	V16 V1 V1 virtual bool GetDisabled_0054B030() const;
	bool TranslatePlayerDriveCommands(tAutomataStatePlayerDrive_0054B030* c, float dt);   // 0x0055C600, slot 121
	char p4[0x40 - 4]; cS3DVector3_0054B030 position; char p4c[0x58 - 0x4c]; cS3DVector3_0054B030 direction; char p64[0x94 - 0x64]; int field_0x94;
	char p98[0x1a0 - 0x98]; cTimedState_0054B030 animation; char p1b0[0x340 - 0x1b0];
};
struct cSC4Tank_0054B030 : cSC4Vehicle_0054B030 {
	 char isDriven; char p341[3];
	float lastCursorX, lastCursorY, turretAngle, gunElevation, gunPower; int p358, p35c; cGunModel_0054B030* gun; cSoundEffect_0054B030* sound; cGunEffect_0054B030 gunEffect;
	bool TranslatePlayerDriveCommands(tAutomataStatePlayerDrive_0054B030* c, float dt);
};
#pragma code_seg(".text$0054B030")
bool cSC4Tank_0054B030::TranslatePlayerDriveCommands(tAutomataStatePlayerDrive_0054B030* c, float dt)
{
	isDriven = 1;
	float cursorX = (float)c->cursorX;
	float cursorY = (float)c->cursorY;
	if (GetDisabled_0054B030())
	{
		return cSC4Vehicle_0054B030::TranslatePlayerDriveCommands(c, dt);
	}
	while (turretAngle > 6.2831855f)
		turretAngle -= 6.2831855f;
	while (turretAngle < 0.0f)
		turretAngle += 6.2831855f;
	float oldAngle = turretAngle;
	float oldElevation = gunElevation;
	if (c->powerStep >= 250.0f)
	{
		c->powerStep = 0.0f;
		gunPower += 5.0f;
		if (gunPower > 100.0f)
		{
			gunPower = 30.0f;
		}
		gunPower = Clamp_0054B030(gunPower, 30.0f, 100.0f);
	}
	if (c->aimKey >= 0.0f)
	{
		cS3DVector3_0054B030 target;
		static float turnRate = TurnRate_0054B030();
		if (View3DWin_0054B030()->PickTerrain((int)cursorX, (int)cursorY, &target.x, false))
		{
			cS3DVector3_0054B030 toTarget_0054B030(target[0] - position[0], 0.0f, target[2] - position[2]);
			toTarget_0054B030.Normalize();
			cS3DVector3_0054B030 heading = direction;
			heading[1] = 0.0f;
			heading.Normalize();
			float a = (float)acos((double)heading[0] * toTarget_0054B030[0] + heading[1] * toTarget_0054B030[1] + heading[2] * toTarget_0054B030[2]);
			if (toTarget_0054B030[2] * heading[0] - heading[2] * toTarget_0054B030[0] > 0.0f)
			{
				a = 6.2831855f - a;
			}
			float step = a - turretAngle;
			float maxTurn = turnRate * dt;
			if (-maxTurn > a - turretAngle)
				step = -maxTurn;
			else if (step > maxTurn)
				step = maxTurn;
			if ((step > 0.0f ? a - turretAngle : turretAngle - a) > 3.1415927f)
				turretAngle -= step;
			else
				turretAngle += step;
		}
	}
	if (c->fireKey >= 0.0f && gun != 0 && c->canFire != 0)
	{
		c->field_0x1e0 = 0;
		c->canFire = 0;
		c->shotCount++;
		float power = gunPower * 0.01f;
		cS3DTransform_0054B030 transform;
		gun->vfn_0x24(&transform);
		cS3DVector3_0054B030 muzzle = transform.position;
		gunEffect.Set(&muzzle, &direction, field_0x94);
		cS3DVector3_0054B030 soundVelocity = animation.GetCurrent() * direction;
		sound->vfn_0x2c(0xf, &soundVelocity, 1);
		sound->vfn_0x30(0, &power, 1);
		sound->vfn_0x0c(0);
	}
	if (c->raiseKey >= 0.0f)
	{
		if (c->raiseKey - c->lastRaise > 0.0f)
		{
			gunElevation += (c->raiseKey - c->lastRaise) * 0.00025f;
			gunElevation = Clamp_0054B030(gunElevation, 0.0f, 0.4f);
		}
	}
	if (c->lowerKey >= 0.0f)
	{
		if (c->lowerKey - c->lastLower > 0.0f)
		{
			gunElevation -= (c->lowerKey - c->lastLower) * 0.00025f;
			gunElevation = Clamp_0054B030(gunElevation, 0.0f, 0.4f);
		}
	}
	if (c->powerUp >= 0.0f)
	{
		if (c->powerUp - c->lastPowerUp > 0.0f)
		{
			gunPower += (c->powerUp - c->lastPowerUp) * 0.02f;
			gunPower = Clamp_0054B030(gunPower, 30.0f, 100.0f);
		}
	}
	if (c->powerDown >= 0.0f)
	{
		if ((c->powerDown - c->lastPowerDown) > 0.0f)
		{
			gunPower -= (c->powerDown - c->lastPowerDown) * 0.02f;
			gunPower = Clamp_0054B030(gunPower, 30.0f, 100.0f);
		}
	}
	if (DAT_00b228fc_0054B030 > soundCheckInterval)
	{
		float change = turretAngle - oldAngle;
		DAT_00b228fc_0054B030 = 0.0f;
		if (fabs(change) > 0.0017453292f)   // 0.1 degrees
		{
			GetAEMSEvents_00602640_0054B030()->StartSound(0xc);
		}
		else
		{
			GetAEMSEvents_00602640_0054B030()->EndSound(0xc);
		}
	}
	else
	{
		DAT_00b228fc_0054B030 += dt;
	}
	if (DAT_00b228f8_0054B030 > soundCheckInterval)
	{
		float change = gunElevation - oldElevation;
		DAT_00b228f8_0054B030 = 0.0f;
		if (fabs(change) > 0.004f)
		{
			GetAEMSEvents_00602640_0054B030()->StartSound(0xf);
		}
		else
		{
			GetAEMSEvents_00602640_0054B030()->EndSound(0xf);
		}
	}
	else
	{
		DAT_00b228f8_0054B030 += dt;
	}
	lastCursorX = (float)c->cursorX;
	lastCursorY = (float)c->cursorY;
	c->gunElevation = gunElevation;
	c->turretAngle = 6.2831855f - turretAngle;
	c->gunPower = gunPower;
	return cSC4Vehicle_0054B030::TranslatePlayerDriveCommands(c, dt);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
