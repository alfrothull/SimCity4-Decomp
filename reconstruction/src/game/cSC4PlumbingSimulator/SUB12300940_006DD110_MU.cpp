#include <vector>
#include <list>
#include <algorithm>
#include "gzcom.h"
#include "cRZRandom.h"
#include "cISC4City.h"
#include "cISC4DisasterLayer.h"
#include "cISC4DisasterManager.h"
#include "cISC4NetworkOccupant.h"

// Network flags of a pipe; the names follow the game's own counts of distressed and burst pipes.
enum { kPipeDistressed = 0x10000, kPipeBurst = 0x20000 };

// The game's vector takes the fill value of resize() by reference, the build's by value.
template <class T> class cGameVector_006DD110 : public std::vector<T>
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

class cSC4DisasterManagerBase_006DD110
{
public:
	virtual void vfn_0x00();
	int field_0x04;
};
class cSC4DisasterManagerPipeBurst_006DD110 : public cSC4DisasterManagerBase_006DD110, public cISC4DisasterManager {};
class cSC4ResponseCurve_006DD110
{
public:
	float GetOutputValue(float input);					// 0x005F4250
};

class cSC4PlumbingSimulator_006DD110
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
	cSC4ResponseCurve_006DD110 maintenanceCurve;					// +0x1b0
};

#pragma code_seg(".text$006DD110")
// Changes the share of distressed pipes by the funding (1 = 100 %; by the default curve little funding raises it, full funding
// lowers it), sets or clears the distressed flag of randomly chosen pipes until their number fits, then starts a pipe burst at a
// random number of the distressed ones (burstRate is the mean share), taken from the end of the shuffled list.
void cSC4PlumbingSimulator_006DD110::ApplyPipeFunding(const float *funding)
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
		cGameVector_006DD110<cISC4NetworkOccupant *> shuffled;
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
					cSC4DisasterManagerPipeBurst_006DD110 *pipeBurst = static_cast<cSC4DisasterManagerPipeBurst_006DD110 *>(
						city->GetDisasterLayer()->GetDisasterManager(0x4a1332e8));
					if (pipeBurst)
					{
						int x, z;
						current->GetOccupiedCell(reinterpret_cast<uint32_t &>(x), reinterpret_cast<uint32_t &>(z));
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
