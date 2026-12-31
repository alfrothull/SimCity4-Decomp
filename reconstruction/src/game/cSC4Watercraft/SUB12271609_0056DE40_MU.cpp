#include <vector>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include <math.h>
#include "cS3DVector3.h"
#include "cIGZMessageServer2.h"
#include "cIGZMessageTarget2.h"
#include "cISC4City.h"
#include "cISC4EffectsManager.h"
#include "cISC4VisualEffect.h"

extern const float g_one_b0a18c_0056DE40;
#define SLOT_(n) virtual void vfn_##n() = 0;
#define SLOT_0056DE40(n) SLOT_(n)
#define SLOT4_0056DE40(n) SLOT_0056DE40(n##0) SLOT_0056DE40(n##4) SLOT_0056DE40(n##8) SLOT_0056DE40(n##c)

// sqrt takes a float in Length(), so it is the float overload of <math.h>; with a plain double sqrt the last push and mov ecx
// (0x0056E27A) come three stores later. The matched 0x005A9FF0 needs a float version for the same Length() too.
inline void Normalize(cS3DVector3 &v)
{
	float scale = g_one_b0a18c_0056DE40 / v.Length();
	v.x *= scale;
	v.y *= scale;
	v.z *= scale;
}
extern cISC4City *g_b43cec_0056DE40;
extern cIGZMessageServer2 *g_b43ccc_0056DE40;

typedef std::vector<uint8_t> RouteBytes_0056DE40;
struct FerryStruct_0056DE40                                                               // copied by 0x0056D920
{
	cRZAutoRefCount<cIGZUnknown> station;                                        // +0x00
	RouteBytes_0056DE40 route;                                                            // +0x04
	cS3DVector3 position;                                                        // +0x10
	cS3DVector3 direction;                                                       // +0x1c
	bool field_0x28;
	int cellsTravelled;                                                          // +0x2c
	bool field_0x30;
	bool active;                                                                 // +0x31
};
struct sPathStep_0056DE40 { int field_0x00, field_0x04, field_0x08, field_0x0c; };        // 16 bytes, copied by 0x007257C0

class cSC4Occupant_0056DE40
{
public:
	SLOT4_0056DE40(0x0) SLOT_0056DE40(0x10)
	virtual bool IsInitialized() = 0;                                            // +0x14

	char pad_0x08[0x38 - 0x08];
};
class cSC4Automaton_0056DE40
{
public:
	SLOT_0056DE40(0x00) SLOT_0056DE40(0x04) SLOT_0056DE40(0x08)
	virtual bool Init();                                                         // +0x0c, 0x005101D0
	SLOT4_0056DE40(0x1) SLOT4_0056DE40(0x2) SLOT4_0056DE40(0x3) SLOT4_0056DE40(0x4) SLOT4_0056DE40(0x5) SLOT4_0056DE40(0x6) SLOT_0056DE40(0x70) SLOT_0056DE40(0x74)
	virtual void SetAutomataFlag_0056DE40(uint32_t flag, bool on) = 0;                    // +0x78
	SLOT_0056DE40(0x7c) SLOT4_0056DE40(0x8) SLOT4_0056DE40(0x9) SLOT4_0056DE40(0xa) SLOT4_0056DE40(0xb) SLOT4_0056DE40(0xc) SLOT4_0056DE40(0xd) SLOT4_0056DE40(0xe) SLOT4_0056DE40(0xf)
	SLOT4_0056DE40(0x10) SLOT4_0056DE40(0x11) SLOT4_0056DE40(0x12) SLOT_0056DE40(0x130)
	virtual void EnableActiveSound_0056DE40(bool enable) = 0;                             // +0x134
};
class cSC4AutomatonData0x3c_0056DE40
{
public:
	int field_0x3c;
	cS3DVector3 position;                                                        // +0x40
	char pad_0x4c[0x58 - 0x4c];
	cS3DVector3 forward;                                                         // +0x58
	char pad_0x64[0x1e4 - 0x64];
};
class cSC4Watercraft_0056DE40 : public cSC4Automaton_0056DE40, public cSC4Occupant_0056DE40, public cIGZMessageTarget2,
	public cSC4AutomatonData0x3c_0056DE40
{
public:
	virtual bool Init();
	void LoadDriveParameters_00567310_0056DE40();

	FerryStruct_0056DE40 ferry[3];                                                        // +0x1e4
	cRZAutoRefCount<cIGZUnknown> field_0x280, field_0x284;
	bool field_0x288, field_0x289;
	char pad_0x28a[0x2a4 - 0x28a];
	std::vector<sPathStep_0056DE40> path;                                                 // +0x2a4
	bool field_0x2b0, field_0x2b1, field_0x2b2;
	int field_0x2b4, field_0x2b8, field_0x2bc, field_0x2c0, field_0x2c4;
	char pad_0x2c8[2];
	bool field_0x2ca, field_0x2cb, field_0x2cc;
	int field_0x2d0, field_0x2d4;
	bool field_0x2d8;
	int field_0x2dc, field_0x2e0, field_0x2e4;
	cS3DVector3 lastPosition, targetPosition;                                    // +0x2e8, +0x2f4
	cS3DVector3 lastForward, targetForward;                                      // +0x300, +0x30c
	cRZAutoRefCount<cIGZUnknown> field_0x318;
	char pad_0x31c[0x340 - 0x31c];
	bool field_0x340;
	char pad_0x341[0xdac - 0x341];
	int field_0xdac;
	cRZAutoRefCount<cISC4VisualEffect> cloudEffect, groundingEffect, splashEffect;      // +0xdb0
	cRZAutoRefCount<cISC4VisualEffect> ropeThrowEffect, ropeConnectionEffect, waterskiEffect;   // +0xdbc
};
#pragma code_seg(".text$0056DE40")
bool cSC4Watercraft_0056DE40::Init()
{
	if (!IsInitialized())
	{
		cSC4Automaton_0056DE40::Init();
		LoadDriveParameters_00567310_0056DE40();
		field_0x280.AsPPVoid();
		field_0x284.AsPPVoid();
		cISC4EffectsManager *effects = g_b43cec_0056DE40->GetEffectsManager();
		cRZString cloudName_0056DE40("SMLmushroomcloud");
		cRZString groundingName_0056DE40("boat_grounding");
		cRZString splashName_0056DE40("boat_splash");
		cRZString ropeThrowName_0056DE40("tugropethrow");
		cRZString ropeConnectionName_0056DE40("tugropeconnection");
		cRZString waterskiName_0056DE40("waterski");
		effects->CreateVisualEffect(cloudName_0056DE40.ToChar(), reinterpret_cast<cISC4VisualEffect **>(cloudEffect.AsPPVoid()));
		effects->CreateVisualEffect(groundingName_0056DE40.ToChar(), reinterpret_cast<cISC4VisualEffect **>(groundingEffect.AsPPVoid()));
		effects->CreateVisualEffect(splashName_0056DE40.ToChar(), reinterpret_cast<cISC4VisualEffect **>(splashEffect.AsPPVoid()));
		effects->CreateVisualEffect(ropeThrowName_0056DE40.ToChar(), reinterpret_cast<cISC4VisualEffect **>(ropeThrowEffect.AsPPVoid()));
		effects->CreateVisualEffect(ropeConnectionName_0056DE40.ToChar(), reinterpret_cast<cISC4VisualEffect **>(ropeConnectionEffect.AsPPVoid()));
		effects->CreateVisualEffect(waterskiName_0056DE40.ToChar(), reinterpret_cast<cISC4VisualEffect **>(waterskiEffect.AsPPVoid()));
		SetAutomataFlag_0056DE40(0x8000, true);
		SetAutomataFlag_0056DE40(0x2000, true);
		SetAutomataFlag_0056DE40(0x20000, true);
		SetAutomataFlag_0056DE40(4, true);
		if (g_b43ccc_0056DE40)
			g_b43ccc_0056DE40->AddNotification(this, 0xac400a31);
		field_0x2d8 = false;
		ferry[0].active = false;
		ferry[0].station.AsPPVoid();
		ferry[1].active = false;
		ferry[1].station.AsPPVoid();
		ferry[2].active = false;
		ferry[2].station.AsPPVoid();
		path.clear();
		field_0xdac = 0;
		field_0x288 = false;
		field_0x289 = false;
		field_0x2b0 = false;
		field_0x2b1 = false;
		field_0x2b2 = false;
		field_0x2cb = false;
		field_0x2cc = false;
		field_0x340 = false;
		field_0x318.AsPPVoid();
		field_0x2b4 = 0;
		field_0x2b8 = 0;
		field_0x2d0 = 0;
		field_0x2d4 = 0;
		field_0x2dc = 0;
		field_0x2e4 = 0;
		field_0x2e0 = 0;
		field_0x2c0 = 0;
		field_0x2c4 = 0;
		lastForward = forward;
		targetForward = forward;
		lastPosition = position;
		targetPosition = position;
		field_0x2ca = true;
		Normalize(lastForward);
		Normalize(targetForward);
		field_0x2bc = 0;
		EnableActiveSound_0056DE40(true);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
