#include <deque>
#include <map>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cIGZIStream.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4Automaton.h"
#include "cISC4MySim.h"
#include "cISC4Occupant.h"

// smart pointer with the copy operations that the location records use

class cISC4MySimVehicle_00437130 : public cIGZUnknown   // interface 0x681bd53a
{
};

// one step of the commute; type 0xfe marks a change of vehicle
struct SwitchPathSegment_00437130
{
	uint8_t cellX, cellZ;
	uint8_t travelType;
};
// three numbers that name the model, see SetModelOffset (0x00434FF0)
struct cModelKey_00437130
{
	uint32_t a, b, c;
	cModelKey_00437130() : a(0), b(0), c(0) {}
};
struct cModelOffset_00437130
{
	cModelKey_00437130 key;
	int32_t offset;
	cModelOffset_00437130() : offset(0) {}
};

// a city cell; its user-written copy constructor is expanded in 0x00425890
struct cCell_00437130
{
	int32_t x, z;
	cCell_00437130(int32_t cellX, int32_t cellZ) : x(cellX), z(cellZ) {}
	cCell_00437130(const cCell_00437130 &src) : x(src.x), z(src.z) {}
};
// where a commute starts or ends; copied member by member (0x00425890)
struct cLocation_00437130
{
	cRZAutoRefCount<cISC4Occupant> occupant;   // 0x00
	float x;                                   // 0x04
	float z;                                   // 0x08
	cCell_00437130 cell;                                // 0x0c
	cCell_00437130 neighbor_00437130;                            // 0x14
	bool inCity_00437130;                               // 0x1c
	bool isSet_00437130;                                // 0x1d
	int32_t field_0x20;
	int32_t field_0x24;

	cLocation_00437130() : cell(-1, -1), neighbor_00437130(-1, -1), inCity_00437130(true), isSet_00437130(false),
		field_0x20(0), field_0x24(0)
	{
		x = -16.0f;
		z = -16.0f;
	}
	bool Read(cIGZIStream &in);                // 0x00431590
};

class cSC4MySimDispatch_00437130 : public cRZUnknown, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	enum eState_00437130 { kStateNone, kStateTravelling = 2 };   // read through an int32_t, so not an integer member; other values unknown

	virtual bool Read(cIGZIStream &in);

	void SendChange_00437130(uint32_t property, int32_t oldValue, int32_t newValue, int32_t extra);   // 0x00431A30
	void FinishTrip_00437130();                               // 0x004320D0, name inferred
	void Update_00437130();                                   // 0x004365C0
	bool SetFlag(uint32_t mask, bool on);            // 0x00431BC0
	bool GoTo(cLocation_00437130 &destination);               // 0x00437130

	bool field_0x10;
	int32_t field_0x14;
	int32_t field_0x18;
	int32_t field_0x1c;
	int32_t field_0x20;
	int32_t field_0x24;
	int32_t field_0x28;
	int32_t legEnd;                                  // 0x2c, first segment behind the current leg
	int32_t legStart;                                // 0x30
	int32_t changeCount;                             // 0x34
	int32_t field_0x38;
	int32_t field_0x3c;
	eState_00437130 state;                                    // 0x40
	eState_00437130 previousState;                            // 0x44
	int32_t flags;                                   // 0x48
	int32_t field_0x4c;
	int32_t field_0x50;
	int32_t field_0x54;
	int32_t field_0x58;
	cLocation_00437130 field_0x5c;
	cLocation_00437130 home;                                  // 0x84
	cLocation_00437130 destination;                           // 0xac
	cLocation_00437130 field_0xd4;
	cRZAutoRefCount<cISC4Occupant> field_0xfc;
	int32_t field_0x100;
	cRZString field_0x104;
	cRZAutoRefCount<cISC4Occupant> traveler;         // 0x118
	cRZAutoRefCount<cISC4MySim> mySim;               // 0x11c
	cRZAutoRefCount<cISC4MySimVehicle_00437130> vehicle;      // 0x120
	void *picker;                                    // 0x124
	std::deque<SwitchPathSegment_00437130> path;              // 0x128
	std::map<long, cModelOffset_00437130> modelOffsets;       // 0x150
	eState_00437130 field_0x15c;
	std::deque<cLocation_00437130> locations;                 // 0x160
	bool isLoaded;                                   // 0x188
};
// 0x00431BC0 (integrated in cObj431.cpp). Its body is visible here: every call with constant arguments is
// expanded. (not byte-verified here)
inline bool cSC4MySimDispatch_00437130::SetFlag(uint32_t mask, bool on)
{
	uint32_t oldFlags = flags;
	if (on)
		flags |= mask;
	else
		flags &= ~mask;
	if (oldFlags != flags)
	{
		SendChange_00437130(0x4bb2d020, oldFlags, flags, 0);
		changeCount++;
	}
	return true;
}
#pragma code_seg(".text$00437130")
bool cSC4MySimDispatch_00437130::GoTo(cLocation_00437130 &target)
{
	cLocation_00437130 location(target);
	if (location.occupant && location.field_0x20 < field_0x20)
		location.field_0x20 = field_0x20;
	if (state == kStateTravelling)
	{
		locations.clear();
		destination = location;
		cRZAutoRefCount<cISC4Automaton> automaton;
		bool isMoving = traveler && traveler->QueryInterface(0xa9b40f05, reinterpret_cast<void **>(&automaton.p)) && automaton->CheckAutomataFlag(1);
		if (!isMoving)
		{
			SetFlag(0x5800, false);
			SetFlag(0x4000, true);
			Update_00437130();
			if (!path.empty() && legStart != legEnd)
				return true;
			FinishTrip_00437130();
			return false;
		}
		SetFlag(0x5800, false);
		SetFlag(0x4000, false);
		return true;
	}
	field_0x5c.field_0x24 = field_0x4c - 1;
	locations.clear();
	locations.push_back(location);
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
