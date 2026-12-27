#include <deque>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

class cRZRect
{
public:
	int32_t Width() const { return right - left; }
	int32_t Height() const { return bottom - top; }

	int32_t left, top, right, bottom;
};

class cIGZMessageTarget2_004365C0;
class cISC4Automaton_004365C0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_004365C0(); virtual void vfn_0x10_004365C0(); virtual void vfn_0x14_004365C0(); virtual void vfn_0x18_004365C0();
	virtual void vfn_0x1C_004365C0(); virtual void vfn_0x20_004365C0(); virtual void vfn_0x24_004365C0(); virtual void vfn_0x28_004365C0();
	virtual void vfn_0x2C_004365C0(); virtual void vfn_0x30_004365C0();
	virtual bool Remove(bool deleteNow);   // +0x34
	virtual void vfn_0x38_004365C0(); virtual void vfn_0x3C_004365C0(); virtual void vfn_0x40_004365C0(); virtual void vfn_0x44_004365C0();
	virtual void vfn_0x48_004365C0(); virtual void vfn_0x4C_004365C0(); virtual void vfn_0x50_004365C0(); virtual void vfn_0x54_004365C0();
	virtual void vfn_0x58_004365C0(); virtual void vfn_0x5C_004365C0(); virtual void vfn_0x60_004365C0(); virtual void vfn_0x64_004365C0();
	virtual void vfn_0x68_004365C0(); virtual void vfn_0x6C_004365C0(); virtual void vfn_0x70_004365C0(); virtual void vfn_0x74_004365C0();
	virtual void vfn_0x78_004365C0(); virtual void vfn_0x7C_004365C0(); virtual void vfn_0x80_004365C0(); virtual void vfn_0x84_004365C0();
	virtual void vfn_0x88_004365C0(); virtual void vfn_0x8C_004365C0(); virtual void vfn_0x90_004365C0(); virtual void vfn_0x94_004365C0();
	virtual void vfn_0x98_004365C0(); virtual void vfn_0x9C_004365C0();
	virtual bool RemoveCallback(cIGZMessageTarget2_004365C0 *target);   // +0xA0
};
class cISC4PathFinder_004365C0;
class cISC4Occupant_004365C0 : public cIGZUnknown
{
public:
};

class cISC4PathFinder_004365C0 : public cIGZUnknown
{
public:
	// One step of a route: a cell and how it is travelled.
	struct RouteData_004365C0
	{
		RouteData_004365C0(uint8_t cellX, uint8_t cellZ, uint8_t type) : x(cellX), z(cellZ), travelType(type) {}
		uint8_t x, z, travelType;
	};
	enum TripSettings_004365C0 { kTripSetting1 = 1, kTripSetting16 = 16 };
	enum TripDestinationFilter_004365C0 { kFilterRect = 3 };

	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetFlag(TripSettings_004365C0 flag);                                    // +0x14
	virtual void ClearFlag_004365C0(TripSettings_004365C0 flag);
	virtual void ClearAllFlags_004365C0();
	virtual void SetRouteInfo(std::deque<RouteData_004365C0> *route);                    // +0x20
	virtual void SetTripDestinationFilter(TripDestinationFilter_004365C0 filter);        // +0x24
	virtual void vfn_0x28_004365C0(); virtual void vfn_0x2c_004365C0(); virtual void vfn_0x30_004365C0();
	virtual void SetTravelTypeFlag(uint32_t travelTypeFlag, bool allowed);      // +0x34
	virtual void vfn_0x38_004365C0(); virtual void vfn_0x3c_004365C0(); virtual void vfn_0x40_004365C0(); virtual void vfn_0x44_004365C0();
	virtual void SetTrafficDensity(uint32_t density);                           // +0x48
	virtual void SetStartRect(cRZRect rect);                              // +0x4c
	virtual void SetEndRect(cRZRect rect);                                // +0x50
	virtual void SetMaxWorkTime_004365C0(uint32_t time);
	virtual void Reset();
	virtual int FindPath();                                                     // +0x5c
};
typedef std::deque<cISC4PathFinder_004365C0::RouteData_004365C0> Route_004365C0;

class cISC4TrafficAutomaton_004365C0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_004365C0(); virtual void vfn_0x10_004365C0(); virtual void vfn_0x14_004365C0(); virtual void vfn_0x18_004365C0();
	virtual void vfn_0x1C_004365C0(); virtual void vfn_0x20_004365C0(); virtual void vfn_0x24_004365C0(); virtual void vfn_0x28_004365C0();
	virtual void vfn_0x2C_004365C0(); virtual void vfn_0x30_004365C0(); virtual void vfn_0x34_004365C0(); virtual void vfn_0x38_004365C0();
	virtual void vfn_0x3C_004365C0(); virtual void vfn_0x40_004365C0(); virtual void vfn_0x44_004365C0(); virtual void vfn_0x48_004365C0();
	virtual void vfn_0x4C_004365C0(); virtual void vfn_0x50_004365C0(); virtual void vfn_0x54_004365C0(); virtual void vfn_0x58_004365C0();
	virtual void vfn_0x5C_004365C0(); virtual void vfn_0x60_004365C0(); virtual void vfn_0x64_004365C0(); virtual void vfn_0x68_004365C0();
	virtual void vfn_0x6C_004365C0(); virtual void vfn_0x70_004365C0(); virtual void vfn_0x74_004365C0(); virtual void vfn_0x78_004365C0();
	virtual void vfn_0x7C_004365C0(); virtual void vfn_0x80_004365C0(); virtual void vfn_0x84_004365C0(); virtual void vfn_0x88_004365C0();
	virtual void vfn_0x8C_004365C0(); virtual void vfn_0x90_004365C0(); virtual void vfn_0x94_004365C0(); virtual void vfn_0x98_004365C0();
	virtual void vfn_0x9C_004365C0(); virtual void vfn_0xA0_004365C0(); virtual void vfn_0xA4_004365C0(); virtual void vfn_0xA8_004365C0();
	virtual void vfn_0xAC_004365C0(); virtual void vfn_0xB0_004365C0(); virtual void vfn_0xB4_004365C0(); virtual void vfn_0xB8_004365C0();
	virtual void vfn_0xBC_004365C0(); virtual void vfn_0xC0_004365C0(); virtual void vfn_0xC4_004365C0(); virtual void vfn_0xC8_004365C0();
	virtual void vfn_0xCC_004365C0(); virtual void vfn_0xD0_004365C0(); virtual void vfn_0xD4_004365C0(); virtual void vfn_0xD8_004365C0();
	virtual void vfn_0xDC_004365C0(); virtual void vfn_0xE0_004365C0(); virtual void vfn_0xE4_004365C0(); virtual void vfn_0xE8_004365C0();
	virtual void vfn_0xEC_004365C0(); virtual void vfn_0xF0_004365C0(); virtual void vfn_0xF4_004365C0(); virtual void vfn_0xF8_004365C0();
	virtual void vfn_0xFC_004365C0(); virtual void vfn_0x100_004365C0(); virtual void vfn_0x104_004365C0(); virtual void vfn_0x108_004365C0();
	virtual void vfn_0x10C_004365C0(); virtual void vfn_0x110_004365C0(); virtual void vfn_0x114_004365C0(); virtual void vfn_0x118_004365C0();
	virtual void vfn_0x11C_004365C0(); virtual void vfn_0x120_004365C0(); virtual void vfn_0x124_004365C0(); virtual void vfn_0x128_004365C0();
	virtual void vfn_0x12C_004365C0(); virtual void vfn_0x130_004365C0(); virtual void vfn_0x134_004365C0(); virtual void vfn_0x138_004365C0();
	virtual void vfn_0x13C_004365C0(); virtual void vfn_0x140_004365C0(); virtual void vfn_0x144_004365C0(); virtual void vfn_0x148_004365C0();
	virtual void vfn_0x14C_004365C0(); virtual void vfn_0x150_004365C0(); virtual void vfn_0x154_004365C0(); virtual void vfn_0x158_004365C0();
	virtual void vfn_0x15C_004365C0(); virtual void vfn_0x160_004365C0(); virtual void vfn_0x164_004365C0(); virtual void vfn_0x168_004365C0();
	virtual void vfn_0x16C_004365C0(); virtual void vfn_0x170_004365C0(); virtual void vfn_0x174_004365C0(); virtual void vfn_0x178_004365C0();
	virtual void vfn_0x17C_004365C0(); virtual void vfn_0x180_004365C0(); virtual void vfn_0x184_004365C0(); virtual void vfn_0x188_004365C0();
	virtual void vfn_0x18C_004365C0(); virtual void vfn_0x190_004365C0(); virtual void vfn_0x194_004365C0(); virtual void vfn_0x198_004365C0();
	virtual void vfn_0x19C_004365C0(); virtual void vfn_0x1A0_004365C0(); virtual void vfn_0x1A4_004365C0(); virtual void vfn_0x1A8_004365C0();
	virtual void vfn_0x1AC_004365C0(); virtual void vfn_0x1B0_004365C0(); virtual void vfn_0x1B4_004365C0(); virtual void vfn_0x1B8_004365C0();
	virtual void vfn_0x1BC_004365C0(); virtual void vfn_0x1C0_004365C0(); virtual void vfn_0x1C4_004365C0(); virtual void vfn_0x1C8_004365C0();
	virtual void vfn_0x1CC_004365C0(); virtual void vfn_0x1D0_004365C0(); virtual void vfn_0x1D4_004365C0(); virtual void vfn_0x1D8_004365C0();
	virtual void vfn_0x1DC_004365C0(); virtual void vfn_0x1E0_004365C0(); virtual void vfn_0x1E4_004365C0(); virtual void vfn_0x1E8_004365C0();
	virtual void vfn_0x1EC_004365C0(); virtual void vfn_0x1F0_004365C0(); virtual void vfn_0x1F4_004365C0(); virtual void vfn_0x1F8_004365C0();
	virtual void vfn_0x1FC_004365C0(); virtual void vfn_0x200_004365C0(); virtual void vfn_0x204_004365C0(); virtual void vfn_0x208_004365C0();
	virtual void vfn_0x20C_004365C0(); virtual void vfn_0x210_004365C0(); virtual void vfn_0x214_004365C0(); virtual void vfn_0x218_004365C0();
	virtual void vfn_0x21C_004365C0(); virtual void vfn_0x220_004365C0(); virtual void vfn_0x224_004365C0(); virtual void vfn_0x228_004365C0();
	virtual void vfn_0x22C_004365C0(); virtual void vfn_0x230_004365C0(); virtual void vfn_0x234_004365C0(); virtual void vfn_0x238_004365C0();
	virtual void vfn_0x23C_004365C0(); virtual void vfn_0x240_004365C0();
	virtual void SetRouteInfo(const Route_004365C0 &route, bool unknown1, bool unknown2);   // +0x244
};

class cISC4MySimDispatch_004365C0
{
public:
	virtual void vfn_0x00_004365C0();   // +0x00
};
class cIGZSerializable_004365C0 : public cIGZUnknown
{
public:
};
class cIGZMessageTarget2_004365C0 : public cIGZUnknown
{
public:
	virtual bool DoMessage(void *message);   // +0x0C
};

struct cCellPoint_004365C0
{
	cCellPoint_004365C0() : x(-1), z(-1) {}
	int32_t x, z;
};
inline bool operator==(const cCellPoint_004365C0 &a, const cCellPoint_004365C0 &b)   // 0x424EC0
{
	return a.x == b.x && a.z == b.z;
}

class cSC4MySimDispatch_004365C0 : public cISC4MySimDispatch_004365C0, public cIGZSerializable_004365C0, public cIGZMessageTarget2_004365C0
{
public:
	// A place a sim travels to: a cell of this city or a cell of the region (a commute to a neighbour city).
	class cLocation_004365C0
	{
	public:
		cLocation_004365C0() : isInCity(true), isCommute(false), duration(0), endTime(0)
		{
			x = (float)(cell.x << 4);
			z = (float)(cell.z << 4);
		}
		cLocation_004365C0 &operator=(const cLocation_004365C0 &other);         // 0x425F80
		bool operator==(const cLocation_004365C0 &other) const;
		bool operator!=(const cLocation_004365C0 &other) const;        // 0x431690
		bool IsValid();                                       // 0x434F90
		void Invalidate();                                    // 0x4316F0

		cRZAutoRefCount<cISC4Occupant_004365C0> occupant;
		float x, z;                                           // +0x04
		cCellPoint_004365C0 cell;                                      // +0x0c
		cCellPoint_004365C0 regionCell;                                // +0x14
		bool isInCity;                                        // +0x1c
		bool isCommute;                                       // +0x1d
		int32_t duration;                                     // +0x20
		int32_t endTime;                                      // +0x24
	};

	bool updateState();

private:
	void notifyMySim_004365C0(uint32_t messageId, uint32_t data1, uint32_t data2, uint32_t data3);   // 0x431A30
	void setAutomataOccupant_004365C0(cISC4Occupant_004365C0 *occupant);                                      // 0x432030
	cISC4Occupant_004365C0 *getOccupantToTrack_004365C0();                                                    // 0x431780
	bool validateCommuteLocation_004365C0(cLocation_004365C0 &location);                                      // 0x432F50
	bool updateTrackingOccupant_004365C0();                                                          // 0x435780
	bool switchTravel_004365C0();                                                                    // 0x435840
	int32_t basicDispatchOnNewPathLeg_004365C0(int32_t unknown1, int32_t unknown2);                  // 0x435540
	void setStuck_004365C0();                                                                        // 0x4320D0
	void resetPath_004365C0();                                                                       // 0x432EE0
	cRZRect getLocationCellRect_004365C0(const cLocation_004365C0 &location);                           // 0x431880
	bool updateNeighborLocation_004365C0(int32_t attempt, cLocation_004365C0 &location);                      // 0x434C40
	void setNextPathLeg_004365C0();                                                                  // 0x434230
	bool getNextSwitchPathSegment_004365C0(Route_004365C0 &segment, bool append);                             // 0x434E30

	bool setTravelType(int32_t type);                                                       // 0x431270
	bool setFlags(uint32_t mask, bool on);                                                  // 0x431BC0
	bool setState(int32_t newState);                                                        // 0x431C10
	bool getFlag_004365C0(int32_t bit) const { return (flags >> bit) & 1; }

	uint32_t refCount;                                 // +0x0c
	char pad_0x10[0x2c - 0x10];
	int32_t nextPathLeg;                               // +0x2c
	int32_t currentPathLeg;                            // +0x30
	int32_t changeCount;                               // +0x34
	char pad_0x38[0x40 - 0x38];
	int32_t state;                                     // +0x40
	int32_t previousState;                             // +0x44
	uint32_t flags;                                    // +0x48
	int32_t currentTime;                               // +0x4c
	int32_t travelType;                                // +0x50, 0xff: none, 0xfe: no route
	int32_t unknown_0x54;
	int32_t neighborAttempts;                          // +0x58
	cLocation_004365C0 currentLocation;                         // +0x5c
	cLocation_004365C0 currentDefaultDestination;               // +0x84
	cLocation_004365C0 currentDestination;                      // +0xac
	cLocation_004365C0 currentCommuteDestination;               // +0xd4
	char pad_0xfc[0x118 - 0xfc];
	cRZAutoRefCount<cISC4Occupant_004365C0> automaton;          // +0x118
	char pad_0x11c[0x124 - 0x11c];
	cRZAutoRefCount<cISC4PathFinder_004365C0> pathFinder;       // +0x124
	Route_004365C0 route;                                       // +0x128
	char pad_0x150[0x160 - 0x150];
	std::deque<cLocation_004365C0> destinations;                // +0x160
};

// The bodies below are not byte-verified. They are visible because the original expands setFlags, setState and
// setTravelType at some call sites and calls them at others, and keeps ecx and the flags across the calls.
// 0x425F80 (integrated); this body compiles to the same bytes. With it visible cl knows that the calls in between
// cannot change the local locations.
inline cSC4MySimDispatch_004365C0::cLocation_004365C0 &cSC4MySimDispatch_004365C0::cLocation_004365C0::operator=(const cLocation_004365C0 &other)
{
	if (&other.occupant != &occupant)
		occupant = other.occupant.p;
	x = other.x;
	z = other.z;
	cell = other.cell;
	regionCell = other.regionCell;
	isInCity = other.isInCity;
	isCommute = other.isCommute;
	duration = other.duration;
	endTime = other.endTime;
	return *this;
}
inline bool cSC4MySimDispatch_004365C0::cLocation_004365C0::operator==(const cLocation_004365C0 &other) const
{
	return isInCity == other.isInCity && occupant.p == other.occupant.p && isCommute == other.isCommute
		&& cell.x == other.cell.x && cell.z == other.cell.z && regionCell == other.regionCell;
}
inline bool cSC4MySimDispatch_004365C0::cLocation_004365C0::operator!=(const cLocation_004365C0 &other) const
{
	return !(*this == other);
}
bool cSC4MySimDispatch_004365C0::setTravelType(int32_t type)
{
	if (type != travelType)
		++changeCount;
	travelType = type;
	return true;
}
inline bool cSC4MySimDispatch_004365C0::setFlags(uint32_t mask, bool on)
{
	uint32_t old = flags;
	if (on)
		flags |= mask;
	else
		flags &= ~mask;
	if (old != flags)
	{
		notifyMySim_004365C0(0x4bb2d020, old, flags, 0);
		++changeCount;
	}
	return true;
}
inline bool cSC4MySimDispatch_004365C0::setState(int32_t newState)
{
	previousState = state;
	state = newState;
	if (newState == 3)
		setFlags(2, true);
	if (previousState != state)
	{
		notifyMySim_004365C0(0x4bb2cfc0, previousState, state, 0);
		++changeCount;
	}
	return true;
}

#pragma code_seg(".text$004365C0")
bool cSC4MySimDispatch_004365C0::updateState()
{
	switch (state)
	{
	case 3:
	{
		currentDestination.Invalidate();
		if (currentLocation.occupant)
			setAutomataOccupant_004365C0(0);
		if (currentTime > currentLocation.endTime || !currentLocation.IsValid() || !getOccupantToTrack_004365C0())
		{
			if (!currentLocation.IsValid())
			{
				if (currentLocation.isCommute && (currentLocation.IsValid() || validateCommuteLocation_004365C0(currentLocation)))
				{
					currentCommuteDestination = currentLocation;
					notifyMySim_004365C0(0xeba06bf4, 0, 0, 0);
				}
				else if (currentDefaultDestination.IsValid())
				{
					currentLocation = currentDefaultDestination;
					notifyMySim_004365C0(0xeba06c12, 0, 0, 0);
				}
			}
			if (!currentLocation.isInCity)
				setFlags(4, true);
			else
				setFlags(4, false);
			while (!destinations.empty() && !destinations.front().IsValid())
				destinations.pop_front();

			cLocation_004365C0 next;
			if (!destinations.empty())
			{
				next = destinations.front();
				destinations.pop_front();
			}
			else if (getFlag_004365C0(7) && currentLocation != currentDefaultDestination && currentDefaultDestination.IsValid())
				next = currentDefaultDestination;
			neighborAttempts = 0;
			if (next.isCommute && !next.IsValid() && validateCommuteLocation_004365C0(next))
			{
				currentCommuteDestination = next;
				notifyMySim_004365C0(0xeba06bf4, 0, 0, 0);
			}
			if (next.IsValid())
			{
				if (currentLocation != next)
				{
					currentDestination = next;
					currentDestination.endTime = currentDestination.duration + currentTime;
					setState(2);
					setFlags(0x5800, false);
				}
			}
			else if (!getFlag_004365C0(7) || currentLocation != currentDefaultDestination)
				setState(-1);
		}
		break;
	}
	case 2:
	{
		if (getFlag_004365C0(12))
		{
			if (getFlag_004365C0(16))
				return true;
			if (getFlag_004365C0(6))
				setState(-1);
			else if (getFlag_004365C0(10))
				switchTravel_004365C0();
			else if (!getFlag_004365C0(9))
			{
				int32_t type = basicDispatchOnNewPathLeg_004365C0(0, 0);
				if (type == 0xff)
					setStuck_004365C0();
				else
				{
					setFlags(0x200, true);
					setFlags(0x400, false);
					setTravelType(type);
				}
			}
			break;
		}

		bool keepsAutomaton = false;
		cRZRect endRect;
		if (!getFlag_004365C0(11))
		{
			bool usesTravelType = getFlag_004365C0(14);
			keepsAutomaton = usesTravelType && automaton && travelType != 0xff && travelType != 0xfe;
			resetPath_004365C0();
			pathFinder->SetRouteInfo(&route);
			pathFinder->SetFlag(cISC4PathFinder_004365C0::kTripSetting1);
			pathFinder->SetFlag(cISC4PathFinder_004365C0::kTripSetting16);
			pathFinder->SetTrafficDensity(1);
			if (usesTravelType && travelType != 0xff && travelType != 0xfe)
			{
				pathFinder->SetTravelTypeFlag(0x002, travelType == 1);
				pathFinder->SetTravelTypeFlag(0x001, travelType == 0);
				pathFinder->SetTravelTypeFlag(0x004, travelType == 2);
				pathFinder->SetTravelTypeFlag(0x008, travelType == 3);
				pathFinder->SetTravelTypeFlag(0x040, travelType == 6);
				pathFinder->SetTravelTypeFlag(0x080, travelType == 7);
				pathFinder->SetTravelTypeFlag(0x100, travelType == 8);
			}
			else
			{
				bool walksOnly = getFlag_004365C0(17);
				pathFinder->SetTravelTypeFlag(0x002, true);
				pathFinder->SetTravelTypeFlag(0x001, !walksOnly);
				pathFinder->SetTravelTypeFlag(0x004, !currentLocation.isInCity && !walksOnly);
				pathFinder->SetTravelTypeFlag(0x008, !currentLocation.isInCity && !walksOnly);
				pathFinder->SetTravelTypeFlag(0x040, !currentLocation.isInCity && !walksOnly);
				pathFinder->SetTravelTypeFlag(0x080, !currentLocation.isInCity && !walksOnly);
				pathFinder->SetTravelTypeFlag(0x100, !currentLocation.isInCity && !walksOnly);
			}
			pathFinder->SetTripDestinationFilter(cISC4PathFinder_004365C0::kFilterRect);
			if (currentDestination.isCommute)
				currentCommuteDestination = currentDestination;
			pathFinder->SetStartRect(getLocationCellRect_004365C0(currentLocation));
			endRect = getLocationCellRect_004365C0(currentDestination);
			pathFinder->SetEndRect(endRect);
		}
		switch (pathFinder->FindPath())
		{
		default:
			if (!currentDestination.isInCity)
			{
				if (updateNeighborLocation_004365C0(neighborAttempts + 1, currentDestination))
				{
					pathFinder->SetEndRect(getLocationCellRect_004365C0(currentDestination));
					break;
				}
			}
			else if (!currentLocation.isInCity && updateNeighborLocation_004365C0(neighborAttempts + 1, currentLocation))
			{
				pathFinder->SetStartRect(getLocationCellRect_004365C0(currentLocation));
				break;
			}
			setState(-1);
			notifyMySim_004365C0(0xeba06c12, 0, 0, 0);
			break;
		case 1:
		{
			int32_t stepCount = route.size();
			setFlags(0x820, false);
			setFlags(0x1000, true);
			setFlags(0x400, !keepsAutomaton || getFlag_004365C0(0));
			currentPathLeg = 0;
			nextPathLeg = 0;
			const cISC4PathFinder_004365C0::RouteData_004365C0 &last = route[stepCount - 1];
			if (endRect.Width() == 0 && endRect.Height() == 0)
				route.push_back(cISC4PathFinder_004365C0::RouteData_004365C0(endRect.left, endRect.top, last.travelType));
			route.push_back(cISC4PathFinder_004365C0::RouteData_004365C0(last.x, last.z, 0xfe));
			setNextPathLeg_004365C0();
			if (keepsAutomaton)
			{
				cRZAutoRefCount<cISC4TrafficAutomaton_004365C0> trafficAutomaton;
				automaton->QueryInterface(0x8b99ee7c, trafficAutomaton.AsPPVoid());
				Route_004365C0 segment;
				getNextSwitchPathSegment_004365C0(segment, false);
				trafficAutomaton->SetRouteInfo(segment, true, false);
			}
			else
				notifyMySim_004365C0(0x4bb71a7e, 0, 0, 0);
			break;
		}
		case 2:
			break;
		}
		break;
	}
	case -1:
	{
		cLocation_004365C0 destination;
		setFlags(0xfe4d, false);
		bool returnsHome = false;
		if (getFlag_004365C0(7))
		{
			if (currentLocation != currentDefaultDestination)
			{
				setFlags(0x32, false);
				if (getFlag_004365C0(7) && currentLocation != currentDefaultDestination)
				{
					destination = currentDefaultDestination;
					returnsHome = true;
				}
			}
			else
				setState(3);
		}
		if (returnsHome)
		{
			currentLocation = destination;
			setTravelType(0xfe);
			++changeCount;
			currentLocation.endTime = currentLocation.duration + currentTime;
			notifyMySim_004365C0(0xeba06c12, 0, 0, 0);
			if (automaton)
			{
				cRZAutoRefCount<cISC4Automaton_004365C0> oldAutomaton;
				automaton->QueryInterface(0xa9b40f05, (void **)&oldAutomaton.p);
				if (oldAutomaton)
				{
					oldAutomaton->RemoveCallback(this);
					oldAutomaton->Remove(false);
					automaton = 0;
				}
			}
			setState(3);
		}
		else if (!destinations.empty())
			setState(3);
		break;
	}
	}
	updateTrackingOccupant_004365C0();
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
