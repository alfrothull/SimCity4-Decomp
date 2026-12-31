// flags:
#include <list>
#include "cISC4Lot.h"
#include "cISC4TrafficSource.h"

struct cSC4LimitTimer_0071E1B0 { int64_t deadline; };
int64_t ReadTimeStamp_0071E1B0();
// Time slice, budget_0071E1B0 and the two visible bodies as in the integrated 0x0071DC90 (same class of loop).
struct cTimeSlice_0071E1B0
{
	uint32_t step;
	int balance;
	cTimeSlice_0071E1B0() { step = 0x400; balance = 0; }
};
struct cTimeBudget_0071E1B0
{
	int64_t deadline;
	uint32_t count;
	uint32_t step;
	bool expired_0071E1B0;
	cTimeSlice_0071E1B0 *slice;
	cTimeBudget_0071E1B0(const cSC4LimitTimer_0071E1B0 &timer, cTimeSlice_0071E1B0 *s) : deadline(timer.deadline), count(0), step(s->step), expired_0071E1B0(false), slice(s) {}
	// copy of 0x0068B960 (not byte-verified here), visible so cl knows that the budget_0071E1B0 does not escape
	~cTimeBudget_0071E1B0()
	{
		int chunks = count >> 10;
		if (chunks != 0)
		{
			if (chunks > 20)
			{
				slice->balance++;
				if (slice->balance >= 16)
				{
					slice->balance = 0;
					if (slice->step > 1)
						slice->step = slice->step / 2;
				}
			}
			else if (chunks < 5)
			{
				slice->balance--;
				if (slice->balance <= -4)
				{
					slice->balance = 0;
					if (slice->step < 0x400)
						slice->step = slice->step * 2;
				}
			}
		}
	}
	// codegen-only: noinline copy of 0x0068BF80 (not byte-verified: the original reads the time stamp counter in line)
	__declspec(noinline) bool OutOfTime_0071E1B0() { return deadline - ReadTimeStamp_0071E1B0() < 0; }
	// one step of the loop, inline as in the matched 0x006CD770
	bool IsExpired()
	{
		count += step;
		if ((count & 0x3ff) == 0 && OutOfTime_0071E1B0())
		{
			expired_0071E1B0 = true;
			return true;
		}
		return false;
	}
};

template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : mpObject_0071E1B0(0) {}
	~cRZAutoRefCount() { if (mpObject_0071E1B0) mpObject_0071E1B0->Release(); }
	T *operator->() const { return mpObject_0071E1B0; }
	operator T *() const { return mpObject_0071E1B0; }
	T **AsPPObj()
	{
		if (mpObject_0071E1B0)
		{
			T *old = mpObject_0071E1B0;
			mpObject_0071E1B0 = 0;
			old->Release();
		}
		return &mpObject_0071E1B0;
	}
private:
	T *mpObject_0071E1B0;
};
// The two lists that the queue walks hold different object types; only the used slots are known.
#define SLOT_0071E1B0(n) virtual void vfn_0x##n();
class cISC4TransitObject_0071E1B0
{
public:
	SLOT_0071E1B0(00)
	virtual uint32_t AddRef();
	SLOT_0071E1B0(08) SLOT_0071E1B0(0c)
	virtual cISC4TrafficSource *vfn_0x10();                // +0x10
	SLOT_0071E1B0(14)
	virtual void GetCell(int &x, int &z);               // +0x18
};
struct cLotRange_0071E1B0 { std::list<cISC4Lot *>::iterator current; std::list<cISC4Lot *> *lots; };
class cOccupantQueue_0071E1B0
{
public:
	// In-class copy of 0x007107F0 (integrated, not byte-verified here): the occupant pointer stays in a register over
	// unrelated calls in the binary although its address is passed, so the body was visible.
	bool GetNext(cISC4TrafficSource **occupant, short &x, short &z)
	{
		int cellX, cellZ;
		if (!mLotsDone)
		{
			if (mLots->lots && mLots->current != mLots->lots->end())
			{
				cISC4Lot *lot = *mLots->current++;
				lot->GetLocation(cellX, cellZ);
				x = cellX;
				z = cellZ;
				*occupant = lot->AsTrafficSource();
				lot->AddRef();
				return true;
			}
			mLotsDone = 1;
		}
		if (mCurrent != mEnd)
		{
			cISC4TransitObject_0071E1B0 *object = *mCurrent;
			object->GetCell(cellX, cellZ);
			x = cellX;
			z = cellZ;
			*occupant = object->vfn_0x10();
			object->AddRef();
			++mCurrent;
			return true;
		}
		return false;
	}
private:
	cLotRange_0071E1B0 *mLots;
	std::list<cISC4TransitObject_0071E1B0 *>::iterator mEnd;
	std::list<cISC4TransitObject_0071E1B0 *>::iterator mCurrent;
	int mLotsDone;
};

class cSC4TrafficSimulator_0071E1B0
{
public:
	bool WorkOnConfirmTrips(const cSC4LimitTimer_0071E1B0 &timer);
private:
	void ConfirmTrips_0071E1B0(cISC4TrafficSource *occupant);         // 0x0071D920
	char pad_0x000[0x83c];
	int mConfirmX;                                      // +0x83c
	int mConfirmZ;                                      // +0x840
	char pad_0x844[0x908 - 0x844];
	cOccupantQueue_0071E1B0 *mOccupantQueue;                     // +0x908
	short mCellX;                                       // +0x90c
	short mCellZ;                                       // +0x90e
};
#pragma code_seg(".text$0071E1B0")
bool cSC4TrafficSimulator_0071E1B0::WorkOnConfirmTrips(const cSC4LimitTimer_0071E1B0 &timer)
{
	static cTimeSlice_0071E1B0 slice;
	cTimeBudget_0071E1B0 budget_0071E1B0(timer, &slice);
	cRZAutoRefCount<cISC4TrafficSource> occupant;

	while (!budget_0071E1B0.IsExpired())
	{
		short x, z;
		if (!mOccupantQueue->GetNext(occupant.AsPPObj(), x, z))
			return true;
		mCellX = mConfirmX = x;
		mCellZ = mConfirmZ = z;
		occupant->UpdateTrafficVolume();
		ConfirmTrips_0071E1B0(occupant);
	}
	return false;
}

#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
