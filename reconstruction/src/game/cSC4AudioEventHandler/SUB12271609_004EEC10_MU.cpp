#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cIGZMessage2.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "gzcom.h"

class cIGZMessage2Standard_004EEC10 : public cIGZMessage2   // interface 0x65297976
{
public:
	virtual bool GetHasData1() const = 0;
	virtual uint32_t GetData1() const = 0;
	virtual void *GetVoid1_004EEC10() const = 0;
	virtual void vfn_0x2c_004EEC10() = 0;
	virtual void vfn_0x30_004EEC10() = 0;
	virtual bool GetHasData2() const = 0;
	virtual uint32_t GetData2() const = 0;
	virtual void vfn_0x3c() = 0;
	virtual void vfn_0x40_004EEC10() = 0;
	virtual void vfn_0x44_004EEC10() = 0;
	virtual void vfn_0x48_004EEC10() = 0;
	virtual uint32_t GetData3() const = 0;
	virtual void vfn_0x50_004EEC10() = 0;
	virtual void vfn_0x54_004EEC10() = 0;
	virtual void vfn_0x58_004EEC10() = 0;
	virtual void vfn_0x5c_004EEC10() = 0;
	virtual void vfn_0x60_004EEC10() = 0;
	virtual void vfn_0x64_004EEC10() = 0;
	virtual void vfn_0x68_004EEC10() = 0;
	virtual void vfn_0x6c_004EEC10() = 0;
	virtual void vfn_0x70_004EEC10() = 0;
	virtual void vfn_0x74_004EEC10() = 0;
	virtual void vfn_0x78_004EEC10() = 0;
	virtual void vfn_0x7c_004EEC10() = 0;
	virtual cIGZUnknown *GetIGZUnknown() = 0;   // +0x80
};

// Interface declared as in the matched 0x004EE560; name and radius of the slot at +0x3c are not known.
class cISoundServer_004EEC10
{
public:
	virtual void vfn_0x00_004EEC10() = 0;
	virtual void vfn_0x04_004EEC10() = 0;
	virtual void vfn_0x08_004EEC10() = 0;
	virtual void vfn_0x0c_004EEC10() = 0;
	virtual void vfn_0x10_004EEC10() = 0;
	virtual void vfn_0x14_004EEC10() = 0;
	virtual void vfn_0x18_004EEC10() = 0;
	virtual void vfn_0x1c_004EEC10() = 0;
	virtual void vfn_0x20_004EEC10() = 0;
	virtual void vfn_0x24_004EEC10() = 0;
	virtual void vfn_0x28_004EEC10() = 0;
	virtual void vfn_0x2c_004EEC10() = 0;
	virtual void vfn_0x30_004EEC10() = 0;
	virtual void Play(uint32_t sound, void *owner, const cS3DVector3 &position, float radius) = 0;
	virtual void Stop(uint32_t sound, void *owner) = 0;
	virtual void vfn_0x3c(uint32_t sound, void *owner, const cS3DVector3 &position, float radius) = 0;
};

class cSC4AudioEventHandler_004EEC10
{
public:
	bool HandleConstructionMessages(cIGZMessage2 *genericMessage);

	char pad_0x00[0x18];
	cRZAutoRefCount<cISoundServer_004EEC10> soundServer;   // +0x18
};

#pragma code_seg(".text$004EEC10")
// 0x004EEC10
bool cSC4AudioEventHandler_004EEC10::HandleConstructionMessages(cIGZMessage2 *genericMessage)
{
	if (!soundServer)
		return false;
	if (!genericMessage)
		return false;
	cRZAutoRefCount<cIGZMessage2Standard_004EEC10> message;
	genericMessage->QueryInterface(0x65297976, (void **)&message.p);
	if (!message)
		return false;
	switch (genericMessage->GetType())
	{
	case 0x89f10866:
	{
		void *owner = (void *)message->GetData1();
		bool hasPosition = message->GetHasData2() ? message->GetData2() != 0 : false;
		uint32_t sound;
		if (message->GetData3() & 2)
			sound = 0xea62c800;
		else
			sound = 0xaa62c82a;
		if (hasPosition)
		{
			cRZAutoRefCount<cISC4NetworkOccupant> networkOccupant;
			message->GetIGZUnknown()->QueryInterface(0xa821ef94, networkOccupant.AsPPVoid());
			if (networkOccupant)
			{
				cS3DVector3 position;
				networkOccupant->AsOccupant()->GetPosition(reinterpret_cast<cS3DVector3 *>(&position));
				soundServer->Play(sound, owner, cS3DVector3(position.x, position.y, position.z), 0.0f);
			}
		}
		else
			soundServer->Stop(sound, owner);
		break;
	}
	case 0x49e7b1e2:
	{
		if (!message->GetIGZUnknown())
			return false;
		cRZAutoRefCount<cISC4Occupant> occupant;
		if (!message->GetIGZUnknown()->QueryInterface(0x26bb767e, occupant.AsPPVoid()))
			return false;
		if (!soundServer)
			return false;
		cS3DVector3 position;
		occupant->GetPosition(reinterpret_cast<cS3DVector3 *>(&position));
		soundServer->Play(0xc9dc0a61, occupant, cS3DVector3(position.x, position.y, position.z), 0.0f);
		break;
	}
	case 0xa9f10e45:
	{
		if (!message->GetIGZUnknown())
			return false;
		void *owner = (void *)message->GetData1();
		uint32_t flags = message->GetData3();
		cRZAutoRefCount<cISC4NetworkOccupant> networkOccupant;
		message->GetIGZUnknown()->QueryInterface(0xa821ef94, networkOccupant.AsPPVoid());
		if (networkOccupant)
		{
			if (!soundServer)
				return false;
			cS3DVector3 position;
			networkOccupant->AsOccupant()->GetPosition(reinterpret_cast<cS3DVector3 *>(&position));
			uint32_t sound;
			if (flags & 2)
				sound = 0xea62c800;
			else
				sound = 0xaa62c82a;
			soundServer->vfn_0x3c(sound, owner, cS3DVector3(position.x, position.y, position.z), 0.0f);
		}
		break;
	}
	case 0xc9e7b1e8:
	{
		if (!message->GetIGZUnknown())
			return false;
		cRZAutoRefCount<cISC4Occupant> occupant;
		if (!message->GetIGZUnknown()->QueryInterface(0x26bb767e, occupant.AsPPVoid()))
			return false;
		if (!soundServer)
			return false;
		if (!message->GetHasData1())
			return false;
		bool isStarting = message->GetData1() != 0;
		cS3DVector3 position;
		occupant->GetPosition(reinterpret_cast<cS3DVector3 *>(&position));
		if (isStarting)
			soundServer->Play(0x49e7b4b0, occupant, cS3DVector3(position.x, position.y, position.z), 0.0f);
		else
			soundServer->Stop(0x49e7b4b0, occupant);
		break;
	}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
