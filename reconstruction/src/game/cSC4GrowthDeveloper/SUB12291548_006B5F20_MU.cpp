// The visible bodies of 0x68BF80 (IsExpired) and 0x68BF50 (Start) are not byte-exact here, as in the integrated 0x0070F6E0: both read the
// time stamp counter in line. The constructor 0x68CC20, the destructor 0x68B960 and the cursor's Next 0x60C8D0 are byte-exact.
// Found by trying: const_iterator in the loop of case 14 (a plain iterator leaves one operand order different at 0x6B6880).
#include <algorithm>
#include <list>
#include <vector>
#include "cRZAutoRefCount.h"
#include "cIGZVariant.h"
#include "cRZTimer.h"
#include "cRZRandom.h"
#include "cISC4City.h"

struct cS3DVector3_006B5F20 { float fX; float fY; float fZ; };

// one candidate cell with the growth stage picked for it
struct cGrowthCell_006B5F20 { int x; int z; int stage; };

class cSC4ResponseCurve_006B5F20
{
public:
	float GetOutputValue(float input);
private:
	std::vector<float> mPoints;
	int mType;
};

// How many steps are counted per unit of work; adjusted so that one time slice needs 5 to 20 clock checks.
struct cSliceRate_006B5F20
{
	cSliceRate_006B5F20() : step(0x400), adjust(0) {}
	uint32_t step;
	int adjust;
};

__int64 ReadTimeStamp_006B5F20();                                // rdtsc, expanded in the binary
extern float DAT_00b0a83c_006B5F20;                              // processor ticks per millisecond
class cSC4LimitTimer_006B5F20
{
public:
	// 0x68BF80. codegen-only: noinline, the binary calls it at 0x6B6997; plain, cl expands this body (as in the matched 0070F460).
	// Not byte-verified: the original reads the time stamp counter in line.
	__declspec(noinline) bool IsExpired() { return deadline - ReadTimeStamp_006B5F20() < 0; }
	// 0x68BF50, not byte-verified for the same reason
	__declspec(noinline) void Start(int milliseconds) { __int64 now = ReadTimeStamp_006B5F20(); deadline = now + (__int64)(milliseconds * DAT_00b0a83c_006B5F20); }
private:
	__int64 deadline;
};

class cTimeSlice_006B5F20
{
public:
	// 0x68CC20 and 0x68B960, both compared with the binary. codegen-only: the two bodies and that of IsExpired are visible, so cl knows that the
	// slice does not escape; in case 18 the binary then keeps the callback in ebp and the capacity rows in ebx. Declared only, they swap.
	cTimeSlice_006B5F20(int milliseconds, cSliceRate_006B5F20 *sliceRate)
	{
		timer.Start(milliseconds);
		count = 0;
		step = sliceRate->step;
		rate = sliceRate;
		expired = false;
	}
	~cTimeSlice_006B5F20()
	{
		int checks = count >> 10;
		if (checks != 0)
		{
			if (checks > 20)
			{
				if (++rate->adjust >= 16)
				{
					rate->adjust = 0;
					if (rate->step > 1)
						rate->step >>= 1;
				}
			}
			else if (checks < 5)
			{
				if (--rate->adjust <= -4)
				{
					rate->adjust = 0;
					if (rate->step < 0x400)
						rate->step *= 2;
				}
			}
		}
	}
	bool IsExpired()
	{
		count += step;
		if ((count & 0x3ff) == 0 && timer.IsExpired())
			expired = true;
		return expired;
	}
private:
	cSC4LimitTimer_006B5F20 timer;
	uint32_t count;
	uint32_t step;
	bool expired;
	cSliceRate_006B5F20 *rate;
};

// walks over the cells of a rectangle, one row after the other
struct cCellRect_006B5F20
{
	int left, top, right, bottom;
	bool Contains(int x, int z) const { return left <= x && top <= z && right >= x && bottom >= z; }
};
class cCellCursor_006B5F20
{
public:
	// codegen-only: noinline copy of 0x60C8D0 (after the integrated GM1522_0060C8D0_MU.cpp, compared with the binary),
	// visible so cl knows that x and z do not escape: DoIdle keeps both in registers over the store into the grid.
	// Declared only, both are reloaded; visible without noinline, the body is expanded.
	__declspec(noinline) bool Next(int &nextX, int &nextZ)
	{
		if (state == 2)
			return false;
		if (state == 0)
		{
			state = 1;
		}
		else
		{
			x += step;
			if (x > bounds.right)
			{
				z += step;
				x = bounds.left;
				if (z > bounds.bottom)
				{
					state = 2;
					return false;
				}
			}
		}
		nextX = x;
		nextZ = z;
		return true;
	}
	void MoveTo(int newX, int newZ)
	{
		x = newX;
		z = newZ;
		state = 0;
		if (!bounds.Contains(newX, newZ))
			state = 2;
	}
private:
	char state;	// 0 at the start, 1 walking, 2 done
	int x;
	int z;
	int step;
	cCellRect_006B5F20 bounds;
};

class cConnectionList_006B5F20
{
public:
	cConnectionList_006B5F20();
	~cConnectionList_006B5F20();
	int size() const;
private:
	void *mHead;
};

template <class T>
class cSimGrid_006B5F20
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual int GetCellSize();
	virtual int GetLevel();
	virtual int GetHeight();
	virtual int GetWidth();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual T Get(int x, int z);
	virtual void vfn_0x5c();
	virtual std::vector<std::vector<T> > *GetData();
};
class cSimFloatGrid_006B5F20;

class cISC4Simulator_006B5F20
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual uint32_t GetSimDateNumber();
};
class cISC4LandValueSimulator_006B5F20
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual cSimGrid_006B5F20<uint8_t> *GetIntrinsicLandValueMap();
	virtual cSimGrid_006B5F20<uint8_t> *GetTotalLandValueMap();
	virtual cSimFloatGrid_006B5F20 *GetSlopeMap();
};
class cISC4ResidentialSimulator_006B5F20
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual cSimGrid_006B5F20<uint8_t> *GetProximityMap(int type);
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual void vfn_0x58();
	virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual void vfn_0x64();
	virtual void vfn_0x68();
	virtual void vfn_0x6c();
	virtual void vfn_0x70();
	virtual void vfn_0x74();
	virtual void vfn_0x78();
	virtual void vfn_0x7c();
	virtual void vfn_0x80();
	virtual void vfn_0x84();
	virtual void vfn_0x88();
	virtual void vfn_0x8c();
	virtual void vfn_0x90();
	virtual void vfn_0x94();
	virtual void vfn_0x98();
	virtual cSimFloatGrid_006B5F20 *GetSchoolAverageGradeMap();
	virtual cSimFloatGrid_006B5F20 *GetHospitalAverageGradeMap();
};
class cISC4CommercialSimulator_006B5F20
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual cSimGrid_006B5F20<uint8_t> *GetProximityMap(int type);
};
class cISC4PollutionSimulator_006B5F20
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual cSimGrid_006B5F20<short> *GetPollutionGrid(int type);
};
class cISC4CrimeSimulator_006B5F20
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual cSimGrid_006B5F20<uint8_t> *GetCrimeGrid();
};
class cISC4AuraSimulator_006B5F20
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual cSimGrid_006B5F20<signed char> *GetTransientAuraGrid();
	virtual cSimGrid_006B5F20<short> *GetParkMap();
	virtual cSimGrid_006B5F20<short> *GetLandmarkMap();
};
class cISC4TripLengthMap_006B5F20
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual uint8_t GetAt(int x, int z);
};
class cISC4TrafficSimulator_006B5F20
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual cSimGrid_006B5F20<uint8_t> *GetCommercialTrafficMap();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual cISC4TripLengthMap_006B5F20 *GetTripLengthMap();
};
class cISC4BuildingDemand_006B5F20
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual float GetValue();
};
class cISC4DemandSimulator_006B5F20
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual cISC4BuildingDemand_006B5F20 *GetDemand(uint32_t type, uint32_t wealth);
};
class cISC4NeighborsSimulator_006B5F20
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void GetConnectedCities(cConnectionList_006B5F20 &connections, bool type);
	virtual void GetAllConnectedCities(cConnectionList_006B5F20 &connections, bool type);
};
class cISCProperty_006B5F20
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual cIGZVariant *GetValue();
};
class cISCPropertyHolder_006B5F20
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual cISCProperty_006B5F20 *GetProperty(uint32_t id);
};
class cISC4Occupant_006B5F20
{
public:
	virtual bool QueryInterface(uint32_t iid, void **result);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual cISCPropertyHolder_006B5F20 *AsPropertyHolder();
	virtual void vfn_0x1c();
	virtual void GetPosition(cS3DVector3_006B5F20 *position);
};

class cSC4GrowthDeveloper_006B5F20;
struct cGrowthRequest_006B5F20 { cSC4GrowthDeveloper_006B5F20 *developer; cGrowthCell_006B5F20 cell; };

class cIGrowthCallback_006B5F20
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void Process(cGrowthRequest_006B5F20 *request);
};
class cISC4BuildingDevelopmentSimulator_006B5F20
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual void vfn_0x58();
	virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual void vfn_0x64();
	virtual void vfn_0x68();
	virtual void vfn_0x6c();
	virtual void vfn_0x70();
	virtual void vfn_0x74();
	virtual void vfn_0x78();
	virtual void vfn_0x7c();
	virtual void vfn_0x80();
	virtual void vfn_0x84();
	virtual void vfn_0x88();
	virtual cIGrowthCallback_006B5F20 *GetCallback();
	virtual void vfn_0x90();
	virtual void vfn_0x94();
	virtual void vfn_0x98();
	virtual void vfn_0x9c();
	virtual void vfn_0xa0();
	virtual void vfn_0xa4();
	virtual void vfn_0xa8();
	virtual void vfn_0xac();
	virtual std::list<cISC4Occupant_006B5F20 *> &GetOccupants();
	virtual void vfn_0xb4();
	virtual void vfn_0xb8();
	virtual void vfn_0xbc();
	virtual void vfn_0xc0();
	virtual void vfn_0xc4();
	virtual void vfn_0xc8();
	virtual void vfn_0xcc();
	virtual void vfn_0xd0();
	virtual float GetStagePopulationMultiplier();
};
class cISC4Demand_006B5F20
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void AddToDemandValue(float value);
};

extern cISC4Simulator_006B5F20 *DAT_00b43d5c_006B5F20;
extern cISC4LandValueSimulator_006B5F20 *DAT_00b43d88_006B5F20;
extern cISC4ResidentialSimulator_006B5F20 *DAT_00b43da4_006B5F20;
extern cISC4CommercialSimulator_006B5F20 *DAT_00b43d6c_006B5F20;
extern cISC4PollutionSimulator_006B5F20 *DAT_00b43d9c_006B5F20;
extern cISC4CrimeSimulator_006B5F20 *DAT_00b43d70_006B5F20;
extern cISC4AuraSimulator_006B5F20 *DAT_00b43d60_006B5F20;
extern cISC4TrafficSimulator_006B5F20 *DAT_00b43da8_006B5F20;
extern cISC4DemandSimulator_006B5F20 *DAT_00b43d74_006B5F20;
extern cISC4NeighborsSimulator_006B5F20 *DAT_00b43d8c_006B5F20;
extern cRZRandom DAT_00b49080_006B5F20;
static std::vector<std::vector<short> > *DAT_00b49074;	// grid that 0x6B4B50 compares by
static uint32_t DAT_00b49078;	// seed that 0x6B3820 orders by

// The value goes through the curve and is added to the cell.
void ApplyCurve_006B5F20(short *value, uint8_t source, cSC4ResponseCurve_006B5F20 *curve);       // 0x006B3AB0
void ApplyCurve_006B5F20(short *value, float source, cSC4ResponseCurve_006B5F20 *curve);         // 0x006B3AE0
void ApplyCurve_006B5F20(short *value, short source, cSC4ResponseCurve_006B5F20 *curve);         // 0x006B3B00
void ApplyCurve_006B5F20(short *value, signed char source, cSC4ResponseCurve_006B5F20 *curve);   // 0x006B3B30
bool CompareByGridValue_006B5F20(const cGrowthCell_006B5F20 &a, const cGrowthCell_006B5F20 &b);         // 0x006B4B50
bool CompareRandomize_006B5F20(const cGrowthCell_006B5F20 &a, const cGrowthCell_006B5F20 &b);           // 0x006B3820
// Four instances for the four kinds of source grid; the original name is known for 0x0068C270.
void ProcessTwoGridsWithCallback_006B5F20(cSimGrid_006B5F20<short> *dst, cSimGrid_006B5F20<uint8_t> *src, void (*apply)(short *, uint8_t, cSC4ResponseCurve_006B5F20 *), cSC4ResponseCurve_006B5F20 *curve);   // 0x006B3E40
void ProcessTwoGridsWithCallback_006B5F20(cSimGrid_006B5F20<short> *dst, cSimFloatGrid_006B5F20 *src, void (*apply)(short *, float, cSC4ResponseCurve_006B5F20 *), cSC4ResponseCurve_006B5F20 *curve);         // 0x006B4120
void ProcessTwoGridsWithCallback_006B5F20(cSimGrid_006B5F20<short> *dst, cSimGrid_006B5F20<short> *src, void (*apply)(short *, short, cSC4ResponseCurve_006B5F20 *), cSC4ResponseCurve_006B5F20 *curve);         // 0x0068C270
void ProcessTwoGridsWithCallback_006B5F20(cSimGrid_006B5F20<short> *dst, cSimGrid_006B5F20<signed char> *src, void (*apply)(short *, signed char, cSC4ResponseCurve_006B5F20 *), cSC4ResponseCurve_006B5F20 *curve);   // 0x006B4430
void AddRadiusEffect_006B5F20(std::vector<std::vector<short> > *grid, int height, int width, int x, int z, float radius, float inner, float outer);   // 0x005E4500

class cSC4GrowthDeveloper_006B5F20
{
public:
	void DoIdle(int milliseconds);

	char pad_0x00[0xc];
	bool mActive;
	char pad_0x0d[7];
	cISC4City *mCity;
	char pad_0x18[4];
	cISC4BuildingDevelopmentSimulator_006B5F20 *mSimulator;
	char pad_0x20[0x14];
	cISC4Demand_006B5F20 *mDemand;
	int mZoneType;
	char pad_0x3c[0xb];
	bool mUseIntrinsicLandValue;
	cSC4ResponseCurve_006B5F20 *mLandValueCurve;
	cSC4ResponseCurve_006B5F20 *mSlopeCurve;
	std::vector<cSC4ResponseCurve_006B5F20 *> mPollutionCurves;
	cSC4ResponseCurve_006B5F20 *mParkCurve;
	cSC4ResponseCurve_006B5F20 *mProximityCurve1;
	cSC4ResponseCurve_006B5F20 *mProximityCurve2;
	cSC4ResponseCurve_006B5F20 *mProximityCurve3;
	cSC4ResponseCurve_006B5F20 *mCommercialProximityCurve1;
	cSC4ResponseCurve_006B5F20 *mCommercialProximityCurve2;
	cSC4ResponseCurve_006B5F20 *mSchoolGradeCurve;
	cSC4ResponseCurve_006B5F20 *mHospitalGradeCurve;
	cSC4ResponseCurve_006B5F20 *mCrimeCurve;
	cSC4ResponseCurve_006B5F20 *mTripLengthCurve;
	cSC4ResponseCurve_006B5F20 *mCommercialTrafficCurve;
	cSC4ResponseCurve_006B5F20 *mLandmarkCurve;
	cSC4ResponseCurve_006B5F20 *mAuraCurve;
	short mBaseValue;
	int mMinimumValue;
	int mPreferredValue;
	bool mCountSupply;
	std::vector<cSC4ResponseCurve_006B5F20> mStageCurves;
	char pad_0xac[0x20];
	uint32_t mOccupantType;
	int mDemandType;
	int mState;
	uint32_t mStartDate;
	cCellCursor_006B5F20 *mCursor;
	int field_0xe0;
	std::list<cRZAutoRefCount<cISC4Occupant_006B5F20> > mOccupants;
	std::list<cRZAutoRefCount<cISC4Occupant_006B5F20> >::iterator mNextOccupant;
	std::vector<cGrowthCell_006B5F20> mCells;
	std::vector<cGrowthCell_006B5F20> mPoorCells;
	int mSupply;
	int field_0x108;
	cRZAutoRefCount<cSimGrid_006B5F20<uint8_t> > mZoneGrid;
	cRZAutoRefCount<cSimGrid_006B5F20<short> > mWorkGrid;
	cRZAutoRefCount<cSimGrid_006B5F20<short> > mResultGrid;
	cRZAutoRefCount<cSimGrid_006B5F20<short> > mScaledGrid;
	cRZAutoRefCount<cSimGrid_006B5F20<uint16_t> > mCapacityGrid;
};

#pragma code_seg(".text$006B5F20")
void cSC4GrowthDeveloper_006B5F20::DoIdle(int milliseconds)
{
	typedef std::vector<std::vector<short> > cShortRows_006B5F20;

	cRZTimer timer(4);
	timer.Start();
	switch (mState)
	{
	case 1:
		if (mActive)
		{
			mStartDate = DAT_00b43d5c_006B5F20->GetSimDateNumber();
			mState = 2;
		}
		break;
	case 2:
	{
		cShortRows_006B5F20 &rows = *mWorkGrid->GetData();
		int height = mWorkGrid->GetHeight();
		int width = mWorkGrid->GetWidth();
		for (int x = 0; x < height; x++)
			for (int z = 0; z < width; z++)
				rows[x][z] = mBaseValue;
		mState = 3;
		break;
	}
	// The source grid is fetched before the first argument is pushed in every call below.
	case 3:
		if (mLandValueCurve)
		{
			cISC4LandValueSimulator_006B5F20 *landValue = DAT_00b43d88_006B5F20;
			cSimGrid_006B5F20<uint8_t> *source = mUseIntrinsicLandValue ? landValue->GetIntrinsicLandValueMap() : landValue->GetTotalLandValueMap();
			ProcessTwoGridsWithCallback_006B5F20(mWorkGrid, source, ApplyCurve_006B5F20, mLandValueCurve);
		}
		mState = 4;
		break;
	case 4:
		if (mSlopeCurve)
		{
			cSimFloatGrid_006B5F20 *source = DAT_00b43d88_006B5F20->GetSlopeMap();
			ProcessTwoGridsWithCallback_006B5F20(mWorkGrid, source, ApplyCurve_006B5F20, mSlopeCurve);
		}
		mState = 5;
		break;
	case 5:
	{
		cISC4ResidentialSimulator_006B5F20 *residential = DAT_00b43da4_006B5F20;
		if (mProximityCurve1)
		{
			cSimGrid_006B5F20<uint8_t> *source = residential->GetProximityMap(1);
			ProcessTwoGridsWithCallback_006B5F20(mWorkGrid, source, ApplyCurve_006B5F20, mProximityCurve1);
		}
		if (mProximityCurve2)
		{
			cSimGrid_006B5F20<uint8_t> *source = residential->GetProximityMap(2);
			ProcessTwoGridsWithCallback_006B5F20(mWorkGrid, source, ApplyCurve_006B5F20, mProximityCurve2);
		}
		if (mProximityCurve3)
		{
			cSimGrid_006B5F20<uint8_t> *source = residential->GetProximityMap(3);
			ProcessTwoGridsWithCallback_006B5F20(mWorkGrid, source, ApplyCurve_006B5F20, mProximityCurve3);
		}
		mState = 6;
		break;
	}
	case 6:
	{
		cISC4CommercialSimulator_006B5F20 *commercial = DAT_00b43d6c_006B5F20;
		if (mCommercialProximityCurve1)
		{
			cSimGrid_006B5F20<uint8_t> *source = commercial->GetProximityMap(0x3320);
			ProcessTwoGridsWithCallback_006B5F20(mWorkGrid, source, ApplyCurve_006B5F20, mCommercialProximityCurve1);
		}
		if (mCommercialProximityCurve2)
		{
			cSimGrid_006B5F20<uint8_t> *source = commercial->GetProximityMap(0x3330);
			ProcessTwoGridsWithCallback_006B5F20(mWorkGrid, source, ApplyCurve_006B5F20, mCommercialProximityCurve2);
		}
		mState = 7;
		break;
	}
	case 7:
		if (mParkCurve)
		{
			cSimGrid_006B5F20<short> *source = DAT_00b43d60_006B5F20->GetParkMap();
			ProcessTwoGridsWithCallback_006B5F20(mWorkGrid, source, ApplyCurve_006B5F20, mParkCurve);
		}
		mState = 8;
		break;
	case 8:
	{
		cISC4PollutionSimulator_006B5F20 *pollution = DAT_00b43d9c_006B5F20;
		for (int i = 0; i < 4; i++)
		{
			if (mPollutionCurves[i])
			{
				cSimGrid_006B5F20<short> *source = pollution->GetPollutionGrid(i);
				ProcessTwoGridsWithCallback_006B5F20(mWorkGrid, source, ApplyCurve_006B5F20, mPollutionCurves[i]);
			}
		}
		mState = 9;
		break;
	}
	case 9:
		if (mSchoolGradeCurve)
		{
			cSimFloatGrid_006B5F20 *source = DAT_00b43da4_006B5F20->GetSchoolAverageGradeMap();
			ProcessTwoGridsWithCallback_006B5F20(mWorkGrid, source, ApplyCurve_006B5F20, mSchoolGradeCurve);
		}
		mState = 10;
		break;
	case 10:
		if (mHospitalGradeCurve)
		{
			cSimFloatGrid_006B5F20 *source = DAT_00b43da4_006B5F20->GetHospitalAverageGradeMap();
			ProcessTwoGridsWithCallback_006B5F20(mWorkGrid, source, ApplyCurve_006B5F20, mHospitalGradeCurve);
		}
		mState = 11;
		break;
	case 11:
		if (mCrimeCurve)
		{
			cSimGrid_006B5F20<uint8_t> *source = DAT_00b43d70_006B5F20->GetCrimeGrid();
			ProcessTwoGridsWithCallback_006B5F20(mWorkGrid, source, ApplyCurve_006B5F20, mCrimeCurve);
		}
		mState = 12;
		break;
	case 12:
		if (mTripLengthCurve)
		{
			cShortRows_006B5F20 &rows = *mWorkGrid->GetData();
			int height = mWorkGrid->GetHeight();
			int width = mWorkGrid->GetWidth();
			int cellSize = mWorkGrid->GetCellSize();
			cISC4TripLengthMap_006B5F20 *map = DAT_00b43da8_006B5F20->GetTripLengthMap();
			for (int x = 0; x < height; x++)
			{
				for (int z = 0; z < width; z++)
				{
					int lowest = 0xff;
					for (int i = 0; i < cellSize; i++)
					{
						for (int j = 0; j < cellSize; j++)
						{
							uint8_t value = map->GetAt(x * cellSize + i, z * cellSize + j);
							if (value && value < lowest)
								lowest = value;
						}
					}
					float change = mTripLengthCurve->GetOutputValue((float)lowest);
					short &cell = rows[x][z];
					cell = (short)(cell + change);
				}
			}
		}
		mState = 13;
		break;
	case 13:
		if (mCommercialTrafficCurve)
		{
			cSimGrid_006B5F20<uint8_t> *source = DAT_00b43da8_006B5F20->GetCommercialTrafficMap();
			ProcessTwoGridsWithCallback_006B5F20(mWorkGrid, source, ApplyCurve_006B5F20, mCommercialTrafficCurve);
		}
		mState = 14;
		break;
	case 14:
	{
		if (mLandmarkCurve)
		{
			cSimGrid_006B5F20<short> *source = DAT_00b43d60_006B5F20->GetLandmarkMap();
			ProcessTwoGridsWithCallback_006B5F20(mWorkGrid, source, ApplyCurve_006B5F20, mLandmarkCurve);
		}
		mState = 15;
		std::list<cISC4Occupant_006B5F20 *> &occupants = mSimulator->GetOccupants();
		mOccupants.clear();
		for (std::list<cISC4Occupant_006B5F20 *>::const_iterator it = occupants.begin(); it != occupants.end(); ++it)
			mOccupants.push_back(*it);
		mNextOccupant = mOccupants.begin();
		break;
	}
	case 15:
	{
		bool applied = false;
		while (!applied && mNextOccupant != mOccupants.end())
		{
			cISC4Occupant_006B5F20 *occupant = *mNextOccupant;
			cISCProperty_006B5F20 *types = occupant->AsPropertyHolder()->GetProperty(0x4a5f7c4b);
			if (types)
			{
				cIGZVariant *value = types->GetValue();
				uint32_t *ids = value->RefUint32();
				uint32_t count = value->GetCount();
				for (uint32_t i = 0; i < count; i++)
				{
					if (ids[i] == mOccupantType)
					{
						cISCProperty_006B5F20 *effects = occupant->AsPropertyHolder()->GetProperty(0x4a5f7315);
						if (effects)
						{
							cIGZVariant *effectValue = effects->GetValue();
							float *effect = effectValue->RefFloat32();
							effectValue->GetCount();
							uint32_t next = i * 3;
							float radius = effect[next++] / (float)mWorkGrid->GetCellSize();
							float inner = effect[next++];
							float outer = effect[next];
							cS3DVector3_006B5F20 position;
							occupant->GetPosition(&position);
							int cellX;
							int cellZ;
							mCity->PositionToCell(position.fX, position.fZ, cellX, cellZ);
							int level = mWorkGrid->GetLevel();
							cellX >>= level;
							cellZ >>= level;
							cSimGrid_006B5F20<short> *grid = mWorkGrid;	// read once for the three calls
							AddRadiusEffect_006B5F20(grid->GetData(), grid->GetHeight(), grid->GetWidth(), cellX, cellZ, radius, inner, outer);
							applied = true;
						}
						break;
					}
				}
			}
			++mNextOccupant;
		}
		if (mNextOccupant == mOccupants.end())
		{
			mState = 16;
		}
		break;
	}
	case 16:
		if (mAuraCurve)
		{
			cSimGrid_006B5F20<signed char> *source = DAT_00b43d60_006B5F20->GetTransientAuraGrid();
			ProcessTwoGridsWithCallback_006B5F20(mWorkGrid, source, ApplyCurve_006B5F20, mAuraCurve);
		}
		mState = 17;
		break;
	case 17:
	{
		std::vector<std::vector<uint8_t> > &zoned = *mZoneGrid->GetData();
		cShortRows_006B5F20 &result = *mResultGrid->GetData();
		cShortRows_006B5F20 &work = *mWorkGrid->GetData();
		int height = mWorkGrid->GetHeight();
		int width = mWorkGrid->GetWidth();
		mCells.clear();
		for (int x = 0; x < height; x++)
		{
			for (int z = 0; z < width; z++)
			{
				result[x][z] = work[x][z];
				if (zoned[x][z] > 0)
				{
					cGrowthCell_006B5F20 cell;
					cell.x = x;
					cell.z = z;
					cell.stage = 1;
					mCells.push_back(cell);
				}
			}
		}
		mState = 18;
		mCursor->MoveTo(0, 0);
		break;
	}
	case 18:
	{
		static cSliceRate_006B5F20 rate;
		cTimeSlice_006B5F20 slice(milliseconds, &rate);
		cGrowthRequest_006B5F20 request;
		request.developer = this;
		cIGrowthCallback_006B5F20 *callback = mSimulator->GetCallback();
		std::vector<std::vector<uint16_t> > &capacity = *mCapacityGrid->GetData();
		cShortRows_006B5F20 &scaled = *mScaledGrid->GetData();
		cShortRows_006B5F20 &work = *mWorkGrid->GetData();
		while (!slice.IsExpired())
		{
			int x;
			int z;
			if (!mCursor->Next(x, z))
			{
				mState = 19;
				break;
			}
			float fraction = work[x][z] * 0.01f;
			if (fraction < 0.0f)
				fraction = 0.0f;
			else if (fraction > 1.0f)
				fraction = 1.0f;
			// adding 1.5 * 2^23 leaves the rounded integer in the low bits of the float
			float rounded = capacity[x][z] * fraction + 12582912.0f;
			scaled[x][z] = static_cast<short>(*reinterpret_cast<int *>(&rounded));
			request.cell.x = x;
			request.cell.z = z;
			callback->Process(&request);
		}
		return;
	}
	case 19:
	{
		int total = 0;
		if (mCountSupply)
		{
			cShortRows_006B5F20 &work = *mWorkGrid->GetData();
			cShortRows_006B5F20 &scaled = *mScaledGrid->GetData();
			for (std::vector<cGrowthCell_006B5F20>::iterator it = mCells.begin(); it != mCells.end(); ++it)
			{
				int x = it->x;
				int z = it->z;
				int missing = mMinimumValue - work[x][z];
				if (missing > 0)
				{
					float fraction = missing * 0.01f;
					if (fraction > 1.0f)
						fraction = 1.0f;
					total += (int)(scaled[x][z] * fraction);
				}
			}
		}
		int change = total - mSupply;
		if (change)
		{
			mDemand->AddToDemandValue((float)change);
			mSupply = total;
		}
		mState = 20;
		break;
	}
	case 20:
	{
		DAT_00b49074 = mWorkGrid->GetData();
		std::sort(mCells.begin(), mCells.end(), CompareByGridValue_006B5F20);
		mPoorCells.clear();
		for (std::vector<cGrowthCell_006B5F20>::reverse_iterator last = mCells.rbegin(); last != mCells.rend(); ++last)
		{
			const cGrowthCell_006B5F20 &cell = *last;
			int x = cell.x;
			int z = cell.z;
			if (mWorkGrid->Get(x, z) < mPreferredValue)
				mPoorCells.push_back(cell);
		}
		if (mZoneType >= 5 && mZoneType <= 8)
		{
			DAT_00b49078 = DAT_00b49080_006B5F20.RandomUint32Uniform();
			std::sort(mPoorCells.begin(), mPoorCells.end(), CompareRandomize_006B5F20);
		}
		std::vector<cGrowthCell_006B5F20>::iterator it = mCells.begin();
		while (it != mCells.end())
		{
			int x = it->x;
			int z = it->z;
			if (mWorkGrid->Get(x, z) < mMinimumValue)
				mCells.erase(it);
			else
				++it;
		}
		cISC4DemandSimulator_006B5F20 *demand = DAT_00b43d74_006B5F20;
		float growth = 0.0f;
		switch (mDemandType)
		{
		case 1:
		{
			cConnectionList_006B5F20 connected;
			DAT_00b43d8c_006B5F20->GetConnectedCities(connected, false);
			int connectedCount = connected.size();
			cConnectionList_006B5F20 all;
			DAT_00b43d8c_006B5F20->GetAllConnectedCities(all, false);
			int allCount = all.size();
			float base = demand->GetDemand(0x3001, 0)->GetValue();
			float extra = 0.0f;
			if (allCount > 0)
				extra = demand->GetDemand(0x3301, 0x10000)->GetValue() * ((float)connectedCount / allCount);
			float minimum = demand->GetDemand(0x1001, 0)->GetValue();
			growth = std::max(minimum, extra * 0.5f + base);
			break;
		}
		case 2:
		{
			cConnectionList_006B5F20 connected;
			DAT_00b43d8c_006B5F20->GetConnectedCities(connected, false);
			int connectedCount = connected.size();
			cConnectionList_006B5F20 all;
			DAT_00b43d8c_006B5F20->GetAllConnectedCities(all, false);
			int allCount = all.size();
			float base = demand->GetDemand(0x3001, 0)->GetValue();
			float extra = 0.0f;
			if (allCount > 0)
				extra = demand->GetDemand(0x3301, 0x10000)->GetValue() * ((float)connectedCount / allCount);
			growth = extra * 0.5f + base;
			break;
		}
		case 3:
			growth = demand->GetDemand(0x4001, 0x20000)->GetValue();
			break;
		}
		growth = mSimulator->GetStagePopulationMultiplier() * growth;
		float cellCount = (float)mCells.size();
		int stage = mStageCurves.size();
		if (stage > 0)
		{
			float limit = mStageCurves[stage - 1].GetOutputValue(growth);
			std::vector<cGrowthCell_006B5F20>::iterator cell = mCells.begin();
			if (cell != mCells.end())
			{
				float share = 1.0f / cellCount;
				int percent = 0;
				do
				{
					float position = percent * share;
					while (position >= limit && stage > 1)
					{
						--stage;
						limit += mStageCurves[stage - 1].GetOutputValue(growth);
					}
					cell->stage = stage;
					percent += 100;
					++cell;
				}
				while (cell != mCells.end());
			}
		}
		mState = 0;
		break;
	}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
