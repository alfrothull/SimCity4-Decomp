#include <stdlib.h>
#include "cRZTimer.h"
#include "cS3DVector3.h"
#include "cRZAutoRefCount.h"
#include "cISC4Automaton.h"
#include "cISC4Occupant.h"

struct tSoundPosition_004EDE20
{
	float x, y, z;
	tSoundPosition_004EDE20(const cS3DVector3 &o) : x(o.x), y(o.y), z(o.z) {}
};

class cIGZMessage2_004EDE20 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004EDE20() = 0;
	virtual uint32_t GetType() = 0;
	virtual void vfn_0x14_004EDE20() = 0;
	virtual void vfn_0x18_004EDE20() = 0;
	virtual void vfn_0x1c_004EDE20() = 0;
	virtual bool HasData1() = 0;
	virtual int GetData1() = 0;
	virtual void vfn_0x28_004EDE20() = 0;
	virtual void vfn_0x2c_004EDE20() = 0;
	virtual void vfn_0x30_004EDE20() = 0;
	virtual bool HasData2() = 0;
	virtual int GetData2() = 0;
	virtual void vfn_0x3c_004EDE20() = 0;
	virtual void vfn_0x40_004EDE20() = 0;
	virtual void vfn_0x44_004EDE20() = 0;
	virtual void vfn_0x48_004EDE20() = 0;
	virtual void vfn_0x4c_004EDE20() = 0;
	virtual void vfn_0x50_004EDE20() = 0;
	virtual void vfn_0x54_004EDE20() = 0;
	virtual void vfn_0x58_004EDE20() = 0;
	virtual void vfn_0x5c_004EDE20() = 0;
	virtual void vfn_0x60_004EDE20() = 0;
	virtual void vfn_0x64_004EDE20() = 0;
	virtual void vfn_0x68_004EDE20() = 0;
	virtual void vfn_0x6c_004EDE20() = 0;
	virtual void vfn_0x70_004EDE20() = 0;
	virtual void vfn_0x74_004EDE20() = 0;
	virtual void vfn_0x78_004EDE20() = 0;
	virtual void vfn_0x7c_004EDE20() = 0;
	virtual cIGZUnknown *GetObject() = 0;
};

class cIGZLuaInterface_004EDE20
{
public:
	virtual void vfn_0x00_004EDE20() = 0;
	virtual void vfn_0x04_004EDE20() = 0;
	virtual void vfn_0x08_004EDE20() = 0;
	virtual void vfn_0x0c_004EDE20() = 0;
	virtual void vfn_0x10_004EDE20() = 0;
	virtual void vfn_0x14_004EDE20() = 0;
	virtual void vfn_0x18_004EDE20() = 0;
	virtual void vfn_0x1c_004EDE20() = 0;
	virtual void vfn_0x20_004EDE20() = 0;
	virtual void vfn_0x24_004EDE20() = 0;
	virtual void vfn_0x28_004EDE20() = 0;
	virtual void PostEvent(uint32_t event, int a, int b, int c, int d) = 0;
};

class cISoundServer_004EDE20
{
public:
	virtual void vfn_0x00_004EDE20() = 0;
	virtual void vfn_0x04_004EDE20() = 0;
	virtual void vfn_0x08_004EDE20() = 0;
	virtual void vfn_0x0c_004EDE20() = 0;
	virtual void vfn_0x10_004EDE20() = 0;
	virtual void vfn_0x14_004EDE20() = 0;
	virtual void vfn_0x18_004EDE20() = 0;
	virtual void vfn_0x1c_004EDE20() = 0;
	virtual void vfn_0x20_004EDE20() = 0;
	virtual void vfn_0x24_004EDE20() = 0;
	virtual void vfn_0x28_004EDE20() = 0;
	virtual void vfn_0x2c_004EDE20() = 0;
	virtual void vfn_0x30_004EDE20() = 0;
	virtual void Play(uint32_t sound, void *owner, const tSoundPosition_004EDE20 &position, float radius) = 0;
	virtual void Stop(uint32_t sound, void *owner) = 0;
};

class cSC4AudioSoundManager_004EDE20 { public: static void *CreateOwnerId(); };   // 0x004F7BB0
cSC4AudioSoundManager_004EDE20 *GetSoundManager_004EDE20();                                // 0x004BB9E0

extern float gDefaultCoordinate_004EDE20;             // 0x00B21A04

class cSC4AudioEventHandler_004EDE20
{
public:
	bool DoMessage(cIGZMessage2_004EDE20 *genericMessage);

	char pad_0x00[0x14];
	cRZAutoRefCount<cIGZLuaInterface_004EDE20> director;   // +0x14
	cRZAutoRefCount<cISoundServer_004EDE20> soundServer;   // +0x18
	char pad_0x1c[0x14];
	cRZTimer disasterTimer;                       // +0x30
	uint32_t disasterDelay;                       // +0x48
};

#pragma code_seg(".text$004EDE20")
// 0x004EDE20
static __declspec(noinline) uint32_t GetVehicleSound_004EDE20(int vehicleType, bool isStarting)
{
	switch (vehicleType)
	{
	case 1:
		return isStarting ? 0x0a5e802c : 0x4a5e7ffc;
	case 2:
		return isStarting ? 0x0a5e7f51 : 0x2a5e7f2c;
	case 3:
		return isStarting ? 0x6a5e8088 : 0x2a5e8067;
	}
	return 0x69f01280;
}
#pragma code_seg()

#pragma code_seg(".text$004EE560")
bool cSC4AudioEventHandler_004EDE20::DoMessage(cIGZMessage2_004EDE20 *genericMessage)
{
	if (!soundServer)
		return false;
	if (!genericMessage)
		return false;
	cRZAutoRefCount<cIGZMessage2_004EDE20> message;
	genericMessage->QueryInterface(0x65297976, (void **)&message.p);
	if (!message)
		return false;
	if (!director)
		return false;
	switch (genericMessage->GetType())
	{
	case 0x8a385dd8:
	{
		if (message->GetData1() == 0xa9f14c47)
		{
			if (disasterTimer.IsTimerRunning() && disasterTimer.GetElapsedTime() < disasterDelay)
				break;
			disasterTimer.Restart();
			disasterDelay = (uint32_t)(rand() * 3000) / RAND_MAX + 1000;
		}
		cRZAutoRefCount<cISC4Automaton> automaton;
		if (!message->GetObject()->QueryInterface(0xa9b40f05, automaton.AsPPVoid()))
			return false;
		cS3DVector3 position(gDefaultCoordinate_004EDE20, gDefaultCoordinate_004EDE20, gDefaultCoordinate_004EDE20);
		automaton->GetPosition(position);
		director->PostEvent(0xea451903, message->GetData1(), message->GetData2(), 1, 0);
		director->PostEvent(0xca45190f, message->GetData2(), (int)position.x, (int)position.y, (int)position.z);
		break;
	}
	case 0xa9e3b6e3:
	{
		if (!message->GetObject())
			return false;
		if (!message->HasData1())
			return false;
		if (!message->HasData2())
			return false;
		int speed = message->GetData1();
		if (speed == 0)
		{
			soundServer->Stop(0x49de8a94, message->GetObject());
			soundServer->Stop(0xa9de8b59, message->GetObject());
			break;
		}
		uint32_t sound = speed > 0 ? 0x49de8a94 : 0xa9de8b59;
		cRZAutoRefCount<cISC4Occupant> occupant;
		if (!message->GetObject()->QueryInterface(0x26bb767e, occupant.AsPPVoid()))
			return false;
		cS3DVector3 position;
		occupant->GetPosition(reinterpret_cast<cS3DVector3 *>(&position));
		soundServer->Play(sound, message->GetObject(), position, 50.0f);
		break;
	}
	case 0xaa396960:
		director->PostEvent(0x6a451908, message->GetData2(), 0, 0, 0);
		break;
	case 0xea3ada33:
	{
		int vehicleType = -1;
		int state = -1;
		cS3DVector3 position;
		cRZAutoRefCount<cISC4Occupant> occupant;
		if (genericMessage->GetObject()->QueryInterface(0x26bb767e, occupant.AsPPVoid()))
		{
			occupant->GetPosition(reinterpret_cast<cS3DVector3 *>(&position));
			occupant = 0;
		}
		if (genericMessage->HasData1())
			state = genericMessage->GetData1();
		if (genericMessage->HasData2())
			vehicleType = genericMessage->GetData2();
		cSC4AudioSoundManager_004EDE20 *manager = GetSoundManager_004EDE20();
		soundServer->Play(GetVehicleSound_004EDE20(vehicleType, state != 0), manager->CreateOwnerId(), position, 50.0f);
		break;
	}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
