// cSC4TrafficSimulator_007184E0: every few seconds picks a random accident site inside the visible part of the city, creates an
// accident there and announces it. Class, member and method names are inferred unless an address is given.
#include <vector>
#include "cRZAutoRefCount.h"
#include "cRZRandom.h"
#include "cRZTimer.h"
#include "cIGZMessageServer2.h"
#include "cISC4City.h"
#include "cISC4NetworkOccupant.h"

#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1

struct cFloatRect_007184E0 { float left, top, right, bottom; };
struct cCellRect_007184E0
{
	int left, top, right, bottom;
	bool Contains(int x, int z) const { return x >= left && z >= top && x <= right && z <= bottom; }
};
class SC4ViewUtilities_007184E0
{
public:
	char pad_0x000[0x3ec];
	cFloatRect_007184E0 mViewRect;                                   // +0x3ec
};
extern SC4ViewUtilities_007184E0 *DAT_00b43dd8_007184E0;

class cISC4Occupant;
struct tNetworkTile_007184E0
{
	cISC4NetworkOccupant *occupant;
};
class cISC4TrafficNetwork_007184E0
{
public:
	V4 V4 V4 V1 V1
	virtual tNetworkTile_007184E0 *SafeGetTileInfoAtCell(int x, int z);   // +0x38
};
class cISC4AutomataManager
{
public:
	bool CreateAccident(cISC4Occupant *occupant, int kind, int duration);   // 0x00554400
};
extern cISC4City *DAT_00b43cec_007184E0;

class cIGZMessage2
{
public:
	static void *operator new(size_t size);                 // 0x009133DA
	cIGZMessage2();                                  // 0x009134D6
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	V1 V1
	virtual void SetType(uint32_t type);                    // +0x14
	V4 V1
	virtual void SetData1(uint32_t value);                  // +0x2c
	V4
	virtual void SetData2(uint32_t value);                  // +0x40
private:
	char pad_0x04[0x2c - 4];
};
extern cIGZMessageServer2 *DAT_00b43ccc_007184E0;

// Hands out the numbers 0 .. count - 1 in random order, from a shuffled list or by steps of a prime.
class cRandomSequence_007184E0
{
public:
	// initialiser list here, assignments in the body in 0x005CF790: no single form tested is exact in both
	cRandomSequence_007184E0(int n, bool prime) : state(1), usePrime_007184E0(prime), index(0), value(0), step(1)
	{
		count = n;
		needsFill = true;
		Reset(true);
	}
	void Reset(bool shuffle);                               // 0x005CF610
	bool Next(int &result);                                 // 0x005CBD90
private:
	char state;                                             // +0x00
	bool usePrime_007184E0;                                          // +0x01
	bool needsFill;                                         // +0x02
	std::vector<int> order;                                 // +0x04
	int count;                                              // +0x10
	int index;                                              // +0x14
	int value;                                              // +0x18
	int step;                                               // +0x1c
};

inline int FloorToInt_007184E0(float value)
{
	float biased = (value - 0.5f) + 12582912.0f;
	int result = reinterpret_cast<int &>(biased) - 0x4b400000;
	if (value == static_cast<float>(result + 1))
		result = result + 1;
	return result;
}
inline int CeilToInt_007184E0(float value)
{
	float biased = (value + 0.5f) + 12582912.0f;
	int result = reinterpret_cast<int &>(biased) - 0x4b400000;
	if (value == static_cast<float>(result - 1))
		result = result - 1;
	return result;
}
struct tAccidentSite_007184E0
{
	int x, z;
	float probability;
};
class cSC4TrafficSimulator_007184E0
{
public:
	void CheckForAccident();
private:
	char pad_0x000[0x1c];
	cISC4TrafficNetwork_007184E0 *mTrafficNetwork;                   // +0x01c
	char pad_0x020[0x13c - 0x20];
	std::vector<tAccidentSite_007184E0> mAccidentSites;              // +0x13c
	cRZTimer mAccidentTimer;                                // +0x148
	
	uint32_t mNextAccidentTime;                             // +0x160
	char pad_0x164[0x6fc - 0x164];
	cRZRandomSuper *mRandom;                                     // +0x6fc
	char pad_0x700[0xd50 - 0x700];
	float mAccidentDuration;                                // +0xd50, seconds
	float mAccidentInterval;                                // +0xd54, milliseconds
};

#pragma code_seg(".text$007184E0")
void cSC4TrafficSimulator_007184E0::CheckForAccident()
{
	uint32_t time = mAccidentTimer.GetElapsedTime();
	if (time > mNextAccidentTime)
	{
		mNextAccidentTime = time + (int)mAccidentInterval;
		cFloatRect_007184E0 view = DAT_00b43dd8_007184E0->mViewRect;
		cCellRect_007184E0 cells;
		cells.left = FloorToInt_007184E0(view.left * 0.0625f);
		cells.right = CeilToInt_007184E0(view.right * 0.0625f);
		cells.top = FloorToInt_007184E0(view.top * 0.0625f);
		cells.bottom = CeilToInt_007184E0(view.bottom * 0.0625f);
		// The view rectangle is still in scope here; the sequence and the index need a block of their own: without it cl loads
		// the second rectangle field later (4 instructions change places).
		{
			cRandomSequence_007184E0 sequence(mAccidentSites.size(), true);
			int index;
			while (sequence.Next(index))
			{
				float chance = mRandom->RandomDoubleRangeUniform(0.0, 1.0);
				const tAccidentSite_007184E0 &site = mAccidentSites[index];
				if (chance < site.probability)
				{
					if (cells.Contains(site.x, site.z))
					{
						cISC4AutomataManager *vehicleManager = DAT_00b43cec_007184E0->GetVehicleManager();
						tNetworkTile_007184E0 *tile = mTrafficNetwork->SafeGetTileInfoAtCell(site.x, site.z);
						if (tile)
						{
							cISC4NetworkOccupant *occupant = tile->occupant;
							if (occupant)
							{
								vehicleManager->CreateAccident(occupant->AsOccupant(), 2, (int)(mAccidentDuration * 1000.0f));
								cIGZMessageServer2 *server = DAT_00b43ccc_007184E0;
								if (server)
								{
									cRZAutoRefCount<cIGZMessage2> message(new cIGZMessage2());
									message->SetType(0x0c05e4c3);
									message->SetData1(site.x);
									message->SetData2(site.z);
									server->MessagePost(message, false);
								}
								break;
							}
						}
					}
				}
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
