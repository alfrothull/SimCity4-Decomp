#include <math.h>
#include <algorithm>
#include "gzcom.h"
#pragma intrinsic(sqrt)
#include "cS3DVector3.h"
#include "cRZAutoRefCount.h"
#include "cS3DVector2.h"
#include "cIGZMessageServer2.h"
#define SLOT_(n) virtual void vfn_##n();
#define SLOT_007D9DF0(n) SLOT_(n)
#define SLOT4_007D9DF0(n) SLOT_007D9DF0(n##0) SLOT_007D9DF0(n##4) SLOT_007D9DF0(n##8) SLOT_007D9DF0(n##c)

class cIGZMessage2                  // 0x2c bytes
{
public:
	cIGZMessage2();                                                       // 0x009134D6
	static void *operator new(uint32_t size);                                    // 0x009133DA
	SLOT_007D9DF0(0x00)
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	SLOT_007D9DF0(0x0c) SLOT_007D9DF0(0x10)
	virtual void SetType(uint32_t type);                                         // +0x14
	SLOT_007D9DF0(0x18) SLOT_007D9DF0(0x1c) SLOT_007D9DF0(0x20) SLOT_007D9DF0(0x24) SLOT_007D9DF0(0x28)
	virtual void SetData1(float data);                                           // +0x2c
	SLOT4_007D9DF0(0x3)
	virtual void SetData2(float data);                                           // +0x40
	char pad_0x04[0x28];
};
class cISC4Simulator_007D9DF0
{
public:
	SLOT4_007D9DF0(0x0) SLOT4_007D9DF0(0x1) SLOT4_007D9DF0(0x2) SLOT_007D9DF0(0x30) SLOT_007D9DF0(0x34) SLOT_007D9DF0(0x38)
	virtual int GetDayNumber();                                                  // +0x3c
};
struct cGraphicsOptions_007D9DF0
{
	struct sSettings_007D9DF0 { char pad_0x000[0x39c]; bool noDayNightSwitch; };
	char pad_0x00[0xc];
	sSettings_007D9DF0 *settings;                       // +0x0c
};
extern cISC4Simulator_007D9DF0 *gSimulator_007D9DF0;                                                   // 0x00B43DAC
extern cIGZMessageServer2 *gMessageServer_007D9DF0;                                           // 0x00B43CCC
extern cGraphicsOptions_007D9DF0 *gGraphicsOptions_007D9DF0;                                           // 0x00B43CC4
extern float gLightChangeThreshold_007D9DF0;                                                  // 0x00B0DC6C (0.0001)
extern float gNightThreshold_007D9DF0;                                                        // 0x00B0DC70 (0.8)

class cSC4LightingManager_007D9DF0
{
public:
	SLOT4_007D9DF0(0x0) SLOT_007D9DF0(0x10) SLOT_007D9DF0(0x14)
	virtual bool SetTimeOfDay(float time);                                       // +0x18
	void SetTimeDependentLightingValues_007D9DF0();                                       // 0x007D9820

	char pad_0x04[0x14 - 4];
	cIGZUnknown *terrain;                  // +0x14
	int field_0x18;
	float timeOfDay;                       // +0x1c
	int day;                               // +0x20
	bool isNight;                          // +0x24
	char pad_0x25[0x8c - 0x25];
	cS3DVector3 lightColor;                // +0x8c
	cS3DVector3 lightLevel;                // +0x98
	cS3DVector3 lastLightColor;            // +0xa4
	cS3DVector3 lastLightLevel;            // +0xb0
	cS3DVector2 factors;                   // +0xbc (day, night)
	char pad_0xc4[0xd4 - 0xc4];
	float nightLevel;                      // +0xd4
};

#pragma code_seg(".text$007D9DF0")
bool cSC4LightingManager_007D9DF0::SetTimeOfDay(float time)
{
	if (time < timeOfDay)
		day = gSimulator_007D9DF0->GetDayNumber() - 1;
	timeOfDay = time;
	SetTimeDependentLightingValues_007D9DF0();

	bool changed = (lastLightColor - lightColor).Length() > gLightChangeThreshold_007D9DF0;
	if (changed && terrain)
	{
		cIGZMessageServer2 *messageServer = gMessageServer_007D9DF0;
		bool wasNight = lastLightLevel.x < gNightThreshold_007D9DF0;
		bool night = lightLevel.x < gNightThreshold_007D9DF0;
		if (messageServer)
		{
			if (wasNight != night && !gGraphicsOptions_007D9DF0->settings->noDayNightSwitch)
			{
				cRZAutoRefCount<cIGZMessage2> message(new cIGZMessage2);
				if (wasNight)
					message->SetType(0xc9da96e8);
				else
					message->SetType(0xc9da96e9);
				messageServer->MessagePost(message, 0);
			}
			float range = gNightThreshold_007D9DF0 - nightLevel;
			if (range == 0.0f)
				range = 0.0001f;
			factors[0] = std::max((lightLevel.x - gNightThreshold_007D9DF0) / (1.0f - gNightThreshold_007D9DF0), 0.0f);
			factors[1] = std::max(1.0f - (lightLevel.x - nightLevel) / range, 0.0f);
			cRZAutoRefCount<cIGZMessage2> message(new cIGZMessage2);
			message->SetType(0xc9da96ea);
			message->SetData1(factors[0]);
			message->SetData2(factors[1]);
			messageServer->MessageSend(message);
		}
		lastLightColor = lightColor;
		lastLightLevel = lightLevel;
		isNight = night;
	}
	return changed;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
