#include "cISC4Occupant.h"
#include "cISCPropertyHolder.h"
// occupants that count as obstacles (called from 0x584BB0)
class cISC4Flammable_00583B10 { public: virtual void QueryInterface(); virtual void AddRef(); virtual void Release(); };
struct cAutoRef_00583B10
{
	cISC4Flammable_00583B10 *mPtr_00583B10;
	cAutoRef_00583B10() : mPtr_00583B10(0) {}
	cAutoRef_00583B10(const cAutoRef_00583B10 &other);
	~cAutoRef_00583B10() { if (mPtr_00583B10) mPtr_00583B10->Release(); }
	operator cISC4Flammable_00583B10 *() const { return mPtr_00583B10; }
};
cAutoRef_00583B10 __cdecl GetOccupantAs_00583B10(cISC4Occupant *occupant, unsigned long id, int kind);        // 0x48FF50
bool __cdecl GetBoolProperty_00583B10(cISCPropertyHolder *properties, unsigned long id, bool *value); // 0x5FD390
struct cSC4ObstacleFilter_00583B10 { static bool __cdecl IsObstacle(cISC4Occupant *occupant); };
#pragma code_seg(".text$00583B10")
bool __cdecl cSC4ObstacleFilter_00583B10::IsObstacle(cISC4Occupant *occupant)
{
	cISCPropertyHolder *properties = occupant->AsPropertyHolder();
	if (!properties)
		return false;
	if (properties->HasProperty(0x029244db))
		return false;
	if (!properties->HasProperty(0x27812821) && !properties->HasProperty(0x27812820) && !properties->HasProperty(0x27812822)
		&& !properties->HasProperty(0x27812823) && !properties->HasProperty(0x27812824))
		return false;
	bool isFlammable = GetOccupantAs_00583B10(occupant, 0x87dda3a9, 0) != 0;
	if (!isFlammable)
	{
		bool flag;
		if (!GetBoolProperty_00583B10(properties, 0x8a5e5db8, &flag) || !flag)
			return false;
	}
	bool value;
	if (GetBoolProperty_00583B10(properties, 0x029244db, &value) && value)
		return false;
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
