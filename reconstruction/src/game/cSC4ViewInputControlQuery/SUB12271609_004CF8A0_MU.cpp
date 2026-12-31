#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cISC4PlumbingSimulator.h"

// A localized string: a cRZString plus its resource key.
class cSLString_004CF8A0 : public cRZString
{
public:
	cSLString_004CF8A0(uint32_t group, uint32_t instance, bool load);   // 0x00603580
	uint32_t key[3];
};

extern cISC4PlumbingSimulator *gPlumbingSimulator_004CF8A0;   // 0x00B43D94

class cSC4ViewInputControlQuery_004CF8A0
{
public:
	char pad_0x00[0x2c];
	cISC4Occupant *hoveredOccupant;   // +0x2c
	bool IsDebugQueryEnabled_004CF8A0();       // 0x004C4700
	void GetNetworkOccupantSummaryInfo(cRZString &title, cRZString &text);
};

// Names the network piece under the cursor (roads, rails, pipes, ...).
#pragma code_seg(".text$004CF8A0")
void cSC4ViewInputControlQuery_004CF8A0::GetNetworkOccupantSummaryInfo(cRZString &title, cRZString &text)
{
	cISC4NetworkOccupant *occupant;
	if (hoveredOccupant->QueryInterface(0xa821ef94, (void **)&occupant))
	{
		if (occupant->IsOfType(2))
			title = cSLString_004CF8A0(0xea5524eb, 0xaa5589fb, true);
		else if (occupant->IsOfType(8))
			title = cSLString_004CF8A0(0xea5524eb, 0x8b8c5cbd, true);
		else if (occupant->IsOfType(12))
			title = cSLString_004CF8A0(0xea5524eb, 0x2be09c9e, true);
		else if (occupant->IsOfType(0))
			title = cSLString_004CF8A0(0xea5524eb, 0x6a5589d4, true);
		else if (occupant->IsOfType(1))
			title = cSLString_004CF8A0(0xea5524eb, 0x4a5589f3, true);
		else if (occupant->IsOfType(10))
			title = cSLString_004CF8A0(0xea5524eb, 0x4bd9fdd8, true);
		else if (occupant->IsOfType(11))
			title = cSLString_004CF8A0(0xea5524eb, 0xcbe09c9b, true);
		else if (occupant->IsOfType(9))
			title = cSLString_004CF8A0(0xea5524eb, 0x0be09ca2, true);
		else if (occupant->IsOfType(3))
			title = cSLString_004CF8A0(0xea5524eb, 0x8a558a04, true);
		else if (occupant->IsOfType(4))
		{
			title = cSLString_004CF8A0(0xea5524eb, 0x0a558a0a, true);
			if (IsDebugQueryEnabled_004CF8A0())
			{
				// The binary loads the simulator into ecx for the first call and copies it to esi for the second
				// (0x004CFA90 to 0x004CFAAA). The matched 0x00423140 and 0x00567DF0 have the same copy
				// and the same text: one call through the global, one through a local that was set from it.
				// (An inline accessor of the global at both calls gives the same bytes here, but not in 0x00567DF0.)
				cISC4PlumbingSimulator *simulator = gPlumbingSimulator_004CF8A0;
				text.Sprintf("Distressed Pipes: %d / %d\n", simulator->GetNumDistressedPipes(), gPlumbingSimulator_004CF8A0->GetNumPipes());
			}
		}
		else if (occupant->IsOfType(7))
			title = cSLString_004CF8A0(0xea5524eb, 0x8a558a10, true);
		else if (occupant->IsOfType(6))
			title = cSLString_004CF8A0(0xea5524eb, 0x8b8c5cd0, true);
		occupant->Release();
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
