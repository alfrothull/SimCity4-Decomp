//@@block 0070F6E0
// cSC4TrafficSimulator_0070F6E0: marks for every cell of the map which trip purposes the lot on it has capacity for, and counts the
// lots for each purpose. Works in time slices. Class, member and method names are inferred.
#include <vector>
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4

__int64 ReadTimeStamp_0070F6E0();                                // rdtsc, expanded in the binary
// work done per time slice, remembered between calls
struct cSliceHistory_0070F6E0
{
	unsigned int step;
	int balance;                                        // slices that did too much minus slices that did too little
	cSliceHistory_0070F6E0() : step(0x400), balance(0) {}
};
class cTimeSlice_0070F6E0
{
public:
	cTimeSlice_0070F6E0(const __int64 &deadline_, cSliceHistory_0070F6E0 &history_) : deadline_0070F6E0(deadline_), work(0), step(history_.step), expired_0070F6E0(false), history_0070F6E0(&history_) {}
	// Class text of the matched neighbour 0x0070F460. The body is visible because the binary still has the work count in
	// esi after the call (0x70F8F2), although the call gets the address of the slice.
	// codegen-only: noinline copy of 0x68BF80 (called at 0x70F764). Not byte-verified: the original reads the
	// time stamp counter in line.
	__declspec(noinline) bool IsPastDeadline_0070F6E0() { return deadline_0070F6E0 - ReadTimeStamp_0070F6E0() < 0; }
	// 0x68B960, expanded here at both returns: adapts the step so that a slice makes 5 to 20 clock checks
	~cTimeSlice_0070F6E0()
	{
		int checks = work >> 10;
		if (checks != 0)
		{
			if (checks > 20)
			{
				history_0070F6E0->balance++;
				if (history_0070F6E0->balance >= 16)
				{
					history_0070F6E0->balance = 0;
					if (history_0070F6E0->step > 1)
						history_0070F6E0->step = history_0070F6E0->step / 2;
				}
			}
			else if (checks < 5)
			{
				history_0070F6E0->balance--;
				if (history_0070F6E0->balance <= -4)
				{
					history_0070F6E0->balance = 0;
					if (history_0070F6E0->step < 0x400)
						history_0070F6E0->step = history_0070F6E0->step * 2;
				}
			}
		}
	}
	bool Step()
	{
		work += step;
		if ((work & 0x3ff) == 0 && IsPastDeadline_0070F6E0())
		{
			expired_0070F6E0 = true;
			return false;
		}
		return true;
	}
	__int64 deadline_0070F6E0;
	unsigned int work, step;
	bool expired_0070F6E0;
	cSliceHistory_0070F6E0 *history_0070F6E0;
};
// walks the cells of an area row by row
class cScanningIterator_0070F6E0
{
public:
	bool GetNext(int &cellX, int &cellZ)
	{
		if (state == 2)
			return false;
		if (state == 0)
			state = 1;
		else
		{
			x += step;
			if (x > right)
			{
				x = left;
				z += step;
				if (z > bottom)
				{
					state = 2;
					return false;
				}
			}
		}
		cellX = x;
		cellZ = z;
		return true;
	}
	char state;                                         // 0 not started, 1 running, 2 done
	int x, z, step;
	int left, top, right, bottom;
};

class cISCPropertyHolder;
extern cISC4LotManager *DAT_00b43d08_0070F6E0;

class cSC4TrafficSimulator_0070F6E0
{
public:
	V16 V4
	virtual int GetMaxTripCapacity_0070F6E0(cISCPropertyHolder *lot, uint32_t purpose);   // +0x50
	bool UpdateTripSources(const __int64 &deadline_0070F6E0);
private:
	char pad_0x04[0x4c - 4];
	std::vector<std::vector<uint8_t> > cellFlags;       // +0x4c, one cell of border on each side
	char pad_0x58[0x1b0 - 0x58];
	int lotCounts[4];                                   // +0x1b0, by purpose
	char pad_0x1c0[0x818 - 0x1c0];
	cScanningIterator_0070F6E0 *cellIterator;                    // +0x818
};

#pragma code_seg(".text$0070F6E0")
// returns false when the time slice ran out before every cell was visited
bool cSC4TrafficSimulator_0070F6E0::UpdateTripSources(const __int64 &deadline_0070F6E0)
{
	static cSliceHistory_0070F6E0 history_0070F6E0;
	cTimeSlice_0070F6E0 slice(deadline_0070F6E0, history_0070F6E0);
	cISC4LotManager *lotManager = DAT_00b43d08_0070F6E0;
	while (slice.Step())
	{
		int x, z;
		if (!cellIterator->GetNext(x, z))
			return true;
		uint8_t &flags = cellFlags[x + 1][z + 1];
		flags &= 0xf8;
		cISC4Lot *lot = lotManager->GetLot(x, z, true);
		if (lot)
		{
			cISCPropertyHolder *properties = lot->AsPropertyHolder();
			for (int purpose = 0; purpose < 4; ++purpose)
			{
				if (GetMaxTripCapacity_0070F6E0(properties, purpose))
				{
					flags |= 1 << purpose;
					++lotCounts[purpose];
				}
			}
		}
		else
		{
			lot = lotManager->GetLot(x, z, false);
			if (lot)
			{
				cISCPropertyHolder *properties = lot->AsPropertyHolder();
				for (int purpose = 0; purpose < 4; ++purpose)
				{
					if (GetMaxTripCapacity_0070F6E0(properties, purpose))
						flags |= 1 << purpose;
				}
			}
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
