#include <vector>
#include <list>
#include <algorithm>
#include "gzcom.h"

// Network flags of a pipe; the names follow the game's own counts of distressed and burst pipes.
enum { kPipeDistressed = 0x10000, kPipeBurst = 0x20000 };

class cISC4NetworkOccupant
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void SetNetworkFlag(uint32_t flag);			// +0x28
	virtual void ClearNetworkFlag(uint32_t flag);		// +0x2c
	virtual uint32_t GetNetworkFlag();					// +0x30
	virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
	virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
	virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
	virtual void vfn_0x7c(); virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c(); virtual void vfn_0x90();
	virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9c(); virtual void vfn_0xa0(); virtual void vfn_0xa4(); virtual void vfn_0xa8();
	virtual void vfn_0xac(); virtual void vfn_0xb0(); virtual void vfn_0xb4(); virtual void vfn_0xb8(); virtual void vfn_0xbc(); virtual void vfn_0xc0();
	virtual void vfn_0xc4(); virtual void vfn_0xc8(); virtual void vfn_0xcc(); virtual void vfn_0xd0(); virtual void vfn_0xd4(); virtual void vfn_0xd8();
	virtual void vfn_0xdc(); virtual void vfn_0xe0(); virtual void vfn_0xe4(); virtual void vfn_0xe8();
	virtual void GetOccupiedCell(int *x, int *z);		// +0xec
};

// The game's vector takes the fill value of resize() by reference, the build's by value.
template <class T> class cGameVector : public std::vector<T>
{
public:
	void resize(size_type count, const T &value)
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), value);
	}
};

class cSC4DisasterManagerBase
{
public:
	virtual void vfn_0x00();
	int field_0x04;
};
class cISC4DisasterManager
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual bool AttemptDisasterStart(int x, int z);	// +0x18
};
class cSC4DisasterManagerPipeBurst : public cSC4DisasterManagerBase, public cISC4DisasterManager {};
class cISC4DisasterLayer
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual cISC4DisasterManager *GetDisasterManager(uint32_t id);	// +0x1c
};
class cISC4City
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
	virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
	virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
	virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9c(); virtual void vfn_0xa0(); virtual void vfn_0xa4();
	virtual void vfn_0xa8(); virtual void vfn_0xac(); virtual void vfn_0xb0(); virtual void vfn_0xb4(); virtual void vfn_0xb8(); virtual void vfn_0xbc();
	virtual void vfn_0xc0(); virtual void vfn_0xc4(); virtual void vfn_0xc8(); virtual void vfn_0xcc(); virtual void vfn_0xd0(); virtual void vfn_0xd4();
	virtual void vfn_0xd8(); virtual void vfn_0xdc(); virtual void vfn_0xe0(); virtual void vfn_0xe4(); virtual void vfn_0xe8(); virtual void vfn_0xec();
	virtual void vfn_0xf0(); virtual void vfn_0xf4(); virtual void vfn_0xf8(); virtual void vfn_0xfc(); virtual void vfn_0x100(); virtual void vfn_0x104();
	virtual void vfn_0x108(); virtual void vfn_0x10c(); virtual void vfn_0x110(); virtual void vfn_0x114(); virtual void vfn_0x118(); virtual void vfn_0x11c();
	virtual cISC4DisasterLayer *GetDisasterLayer();		// +0x120
};
class cSC4ResponseCurve
{
public:
	float GetOutputValue(float input);					// 0x005F4250
};
class cRZRandom
{
public:
	int32_t RandomSint32RangeGaussianFast(int32_t lower, int32_t upper);	// 0x009136DF
};

class cSC4PlumbingSimulator
{
public:
	void ApplyPipeFunding(const float *funding);
private:
	char pad_0x00[0x18];
	cISC4City *city;									// +0x18
	char pad_0x1c[0x2c - 0x1c];
	cRZRandom *random;									// +0x2c
	char pad_0x30[0x170 - 0x30];
	std::list<cISC4NetworkOccupant *> pipes;			// +0x170
	uint32_t pipeCount;									// +0x174
	uint32_t distressedPipeCount;						// +0x178
	uint32_t burstPipeCount;							// +0x17c
	float distressedFraction;							// +0x180
	float burstRate;									// +0x184
	char pad_0x188[0x1b0 - 0x188];
	cSC4ResponseCurve maintenanceCurve;					// +0x1b0
};

#pragma code_seg(".text$006DD110")
// Changes the share of distressed pipes by the funding (1 = 100 %; by the default curve little funding raises it, full funding
// lowers it), sets or clears the distressed flag of randomly chosen pipes until their number fits, then starts a pipe burst at a
// random number of the distressed ones (burstRate is the mean share), taken from the end of the shuffled list.
void cSC4PlumbingSimulator::ApplyPipeFunding(const float *funding)
{
	float repaired = maintenanceCurve.GetOutputValue(*funding * 100.0f);
	float fraction = distressedFraction - repaired;
	distressedFraction = fraction;
	if (fraction > 1.0f)
		distressedFraction = 1.0f;
	else if (fraction < 0.0f || pipeCount == 0)
		distressedFraction = 0.0f;

	uint32_t wantedCount = (uint32_t)(pipeCount * distressedFraction);
	uint32_t burstCount = random->RandomSint32RangeGaussianFast(0, (uint32_t)((int)wantedCount * burstRate * 2.0f));
	if (wantedCount != distressedPipeCount || burstCount > 0)
	{
		cGameVector<cISC4NetworkOccupant *> shuffled;
		shuffled.resize(pipeCount, 0);
		std::copy(pipes.begin(), pipes.end(), shuffled.begin());
		std::random_shuffle(shuffled.begin(), shuffled.end());

		// codegen-only: one iterator for both loops; known only from the bytes
		std::vector<cISC4NetworkOccupant *>::iterator pipe = shuffled.begin();
		if (wantedCount > distressedPipeCount)
		{
			for (; pipe != shuffled.end() && wantedCount > distressedPipeCount; ++pipe)
			{
				cISC4NetworkOccupant *current = *pipe;
				if (!(current->GetNetworkFlag() & kPipeDistressed))
				{
					current->SetNetworkFlag(kPipeDistressed);
					++distressedPipeCount;
				}
			}
		}
		else if (wantedCount < distressedPipeCount)
		{
			for (; pipe != shuffled.end() && wantedCount < distressedPipeCount; ++pipe)
			{
				cISC4NetworkOccupant *current = *pipe;
				if (current->GetNetworkFlag() & kPipeDistressed)
				{
					current->ClearNetworkFlag(kPipeDistressed);
					--distressedPipeCount;
				}
			}
		}

		// codegen-only: this test in front of the loop, which tests the same; known only from the bytes
		if (burstCount > 0)
		{
			for (std::vector<cISC4NetworkOccupant *>::iterator pipeToBurst = shuffled.end(); pipeToBurst != shuffled.begin() && burstCount > 0; )
			{
				--pipeToBurst;
				cISC4NetworkOccupant *current = *pipeToBurst;
				if ((current->GetNetworkFlag() & kPipeDistressed) && !(current->GetNetworkFlag() & kPipeBurst))
				{
					cSC4DisasterManagerPipeBurst *pipeBurst = static_cast<cSC4DisasterManagerPipeBurst *>(
						city->GetDisasterLayer()->GetDisasterManager(0x4a1332e8));
					if (pipeBurst)
					{
						int x, z;
						current->GetOccupiedCell(&x, &z);
						pipeBurst->AttemptDisasterStart(x, z);
					}
					current->SetNetworkFlag(kPipeBurst);
					++burstPipeCount;
					--burstCount;
				}
			}
		}
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
