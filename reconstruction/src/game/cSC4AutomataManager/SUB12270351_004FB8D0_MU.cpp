// cSC4AircraftManager_004FB8D0: an occupant was removed from the city. Its aircraft goes with it, and so does its landing pad.
// Counterpart of HandleOccupantInserted (0x004FBFE0), which shares the types below.
#include <algorithm>
#include <list>
#include <map>
#include <math.h>
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned char uint8_t;

extern float DAT_00b21af8_004FB8D0;         // coordinate of a point that was not set yet
extern const float DAT_00a944a0_004FB8D0;   // largest difference between equal coordinates

class cS3DVector3_004FB8D0
{
public:
	cS3DVector3_004FB8D0() {}
	cS3DVector3_004FB8D0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_004FB8D0(const cS3DVector3_004FB8D0 &other) : x(other.x), y(other.y), z(other.z) {}
	float x, y, z;
};

class cISCPropertyHolder_004FB8D0;
bool GetPropertyValue_004FB8D0(cISCPropertyHolder_004FB8D0 *holder, uint32_t property, uint8_t &value);   // 0x005FD3C0

class cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
class cISC4Occupant_004FB8D0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004FB8D0(); virtual void vfn_0x10_004FB8D0(); virtual void vfn_0x14_004FB8D0();
	virtual cISCPropertyHolder_004FB8D0 *AsPropertyHolder();     // +0x18
	virtual void vfn_0x1c_004FB8D0();
	virtual void GetPosition(cS3DVector3_004FB8D0 &position);    // +0x20
};
class cSC4Aircraft_004FB8D0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004FB8D0(); virtual void vfn_0x10_004FB8D0(); virtual void vfn_0x14_004FB8D0(); virtual void vfn_0x18_004FB8D0(); virtual void vfn_0x1c_004FB8D0();
	virtual void vfn_0x20_004FB8D0(); virtual void vfn_0x24_004FB8D0(); virtual void vfn_0x28_004FB8D0(); virtual void vfn_0x2c_004FB8D0(); virtual void vfn_0x30_004FB8D0();
	virtual void vfn_0x34(int32_t value);
};

struct cLandingPad_004FB8D0
{
	cLandingPad_004FB8D0() : position(DAT_00b21af8_004FB8D0, DAT_00b21af8_004FB8D0, DAT_00b21af8_004FB8D0) {}
	cS3DVector3_004FB8D0 position;
	uint8_t kind;
};
// Expanded in the search 0x004FB2B0
inline bool operator==(const cLandingPad_004FB8D0 &a, const cLandingPad_004FB8D0 &b)
{
	return a.kind == b.kind && fabsf(a.position.x - b.position.x) < DAT_00a944a0_004FB8D0
		&& fabsf(a.position.y - b.position.y) < DAT_00a944a0_004FB8D0 && fabsf(a.position.z - b.position.z) < DAT_00a944a0_004FB8D0;
}

class cSC4AircraftManager_004FB8D0
{
public:
	virtual void vfn_0x00_004FB8D0();
	void HandleOccupantRemoved(cISC4Occupant_004FB8D0 *occupant);

	char pad_0x04[0xa84];
	std::map<cISC4Occupant_004FB8D0 *, cSC4Aircraft_004FB8D0 *> mAircraft;   // +0xa88
	std::list<cLandingPad_004FB8D0> mLandingPads;                   // +0xa94
};

#pragma code_seg(".text$004FB8D0")
void cSC4AircraftManager_004FB8D0::HandleOccupantRemoved(cISC4Occupant_004FB8D0 *occupant)
{
	std::map<cISC4Occupant_004FB8D0 *, cSC4Aircraft_004FB8D0 *>::iterator entry = mAircraft.find(occupant);
	if (entry != mAircraft.end())
	{
		cSC4Aircraft_004FB8D0 *aircraft = entry->second;
		aircraft->vfn_0x34(0);
		mAircraft.erase(entry);
		aircraft->Release();
		occupant->Release();
	}
	uint8_t landingPad = 0;
	GetPropertyValue_004FB8D0(occupant->AsPropertyHolder(), 0x8bfb1072, landingPad);
	if (landingPad > 0)
	{
		cLandingPad_004FB8D0 pad;
		occupant->GetPosition(pad.position);
		pad.kind = landingPad;
		std::list<cLandingPad_004FB8D0>::iterator found = std::find(mLandingPads.begin(), mLandingPads.end(), pad);
		if (found != mLandingPads.end())
			mLandingPads.erase(found);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
