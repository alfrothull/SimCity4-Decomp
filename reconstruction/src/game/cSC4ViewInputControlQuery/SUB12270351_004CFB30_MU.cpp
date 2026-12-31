#include <string.h>
#include <list>
#include <string>
#include "cRZString.h"
#include "cISC4Lot.h"

// A string from the localized text resources.
class cSLString_004CFB30 : public cRZString
{
public:
	cSLString_004CFB30(uint32_t group, uint32_t instance, int flag);   // 0x00603580

private:
	uint32_t type, group, instance;
};

struct cTrafficTrip_004CFB30
{
	int pad_0x00[6];
	int volume;           // +0x18
	uint16_t field_0x1c;
	uint8_t flags;        // +0x1e
	uint8_t field_0x1f;
	int pad_0x20[2];
	uint32_t travelTypes; // +0x28, one bit per travel type
};

class cISC4TrafficSource : public cIGZUnknown
{
public:
	virtual const std::list<cTrafficTrip_004CFB30> &GetTripDataList() = 0;   // +0x0c
};

const int kTravelTypeCount = 9;
extern const uint32_t kTravelTypeNames_004CFB30[kTravelTypeCount];   // 0x00B09604, text instance IDs

//@@block 004CFB30
#pragma code_seg(".text$004CFB30")
void __stdcall GetTravelVolumeText_004CFB30(cISC4Lot *occupant, cRZString &text)
{
	if (occupant)
	{
		cISC4TrafficSource *trafficSource = occupant->AsTrafficSource();
		if (trafficSource)
		{
			const std::list<cTrafficTrip_004CFB30> &trips = trafficSource->GetTripDataList();
			uint32_t volumes[kTravelTypeCount];
			memset(volumes, 0, sizeof(volumes));
			for (std::list<cTrafficTrip_004CFB30>::const_iterator it = trips.begin(); it != trips.end(); ++it)
			{
				if ((it->flags & 8) && !(it->flags & 2))
				{
					uint32_t travelTypes = it->travelTypes;
					if (travelTypes & 0x1cc)
						travelTypes &= ~1;

					for (int i = 0; i < kTravelTypeCount; ++i)
					{
						if (travelTypes & (1 << i))
							volumes[i] += it->volume;
					}
				}
			}

			for (int i = 0; i < kTravelTypeCount; ++i)
			{
				if (volumes[i] > 0)
				{
					cRZString line;
					if (!text.empty())
						text += "\n";
					line.Sprintf("%s: %d", cSLString_004CFB30(0xea5524eb, kTravelTypeNames_004CFB30[i], 1).Data(), volumes[i]);
					text += line;
				}
			}

			if (text.empty())
				text = cSLString_004CFB30(0xea5524eb, 0x2baab5c0, 1);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
