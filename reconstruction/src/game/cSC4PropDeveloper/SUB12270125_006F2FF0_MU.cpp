//@@block 006F2FF0
// cSC4PropDeveloper_006F2FF0::HandleRemoveOccupant: takes a removed prop out of the developer's lists (counterpart of 0x006F3B70).
#include <algorithm>
#include <hash_map>
#include <list>
#include <vector>
#include "gzcom.h"

class cISCPropertyHolder_006F2FF0 : public cIGZUnknown
{
public:
	virtual bool HasProperty(uint32_t id) = 0;   // +0x0c
};

class cISC4Occupant_006F2FF0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_006F2FF0() = 0;
	virtual void vfn_0x10_006F2FF0() = 0;
	virtual void vfn_0x14_006F2FF0() = 0;
	virtual cISCPropertyHolder_006F2FF0 *AsPropertyHolder() = 0;   // +0x18
};

class cISC4PropOccupant_006F2FF0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_006F2FF0() = 0;
	virtual void vfn_0x10_006F2FF0() = 0;
	virtual void vfn_0x14_006F2FF0() = 0;
	virtual void vfn_0x18_006F2FF0() = 0;
	virtual uint32_t GetPropType() = 0;          // +0x1c
};

// (city situation tests, id 0xfa47b3f9; name as in the matched 0x006F3B70)
class cISC4View3DWin_006F2FF0 : public cIGZUnknown
{
};

class cIGZWin : public cIGZUnknown
{
};
extern cIGZWin *DAT_00b43dc8_006F2FF0;

bool GetPropertyValue_006F2FF0(cISCPropertyHolder_006F2FF0 *properties, uint32_t id, uint8_t &value);         // 0x005FD3C0
bool GetPropertyValue_006F2FF0(cISCPropertyHolder_006F2FF0 *properties, uint32_t id, unsigned long &value);   // 0x005FD480

typedef std::list<cISC4PropOccupant_006F2FF0 *> PropList_006F2FF0;
typedef std::hash_map<unsigned long, PropList_006F2FF0> PropMap_006F2FF0;

class cSC4PropDeveloper_006F2FF0
{
public:
	void HandleRemoveOccupant(cISC4Occupant_006F2FF0 *occupant);

private:
	uint8_t pad_0x000[0xa20];
	std::vector<cISC4PropOccupant_006F2FF0 *> switchedProps;   // +0xa20
	uint8_t pad_0xa2c[0xa48 - 0xa2c];
	PropMap_006F2FF0 conditionalProps;                         // +0xa48
	PropList_006F2FF0 datedProps;                              // +0xa5c
	PropList_006F2FF0 timedProps;                              // +0xa60
	PropList_006F2FF0 gridProps;                               // +0xa64
	bool field_0xa68;
	PropList_006F2FF0 otherProps;                              // +0xa6c
};

#pragma code_seg(".text$006F2FF0")
void cSC4PropDeveloper_006F2FF0::HandleRemoveOccupant(cISC4Occupant_006F2FF0 *occupant)
{
	if (occupant->AsPropertyHolder()->HasProperty(0x29244db))
		return;

	uint8_t switched;
	if (GetPropertyValue_006F2FF0(occupant->AsPropertyHolder(), 0x49c9c93c, switched) && switched == 1)
	{
		cISC4PropOccupant_006F2FF0 *switchedProp;
		if (occupant->QueryInterface(0xe9793a65, reinterpret_cast<void **>(&switchedProp)))
		{
			for (std::vector<cISC4PropOccupant_006F2FF0 *>::iterator it = switchedProps.begin(); it != switchedProps.end(); ++it)
			{
				if (*it == switchedProp)
				{
					switchedProps.erase(it);
					switchedProp->Release();
					break;
				}
			}
			switchedProp->Release();
		}
	}

	cISC4PropOccupant_006F2FF0 *prop = 0;
	if (occupant->QueryInterface(0xe9793a65, reinterpret_cast<void **>(&prop)))
	{

		unsigned long conditionID;
		if (GetPropertyValue_006F2FF0(occupant->AsPropertyHolder(), 0x6a3fcc37, conditionID) && conditionID != 0)
		{
			cISC4View3DWin_006F2FF0 *conditions = 0;
			if (DAT_00b43dc8_006F2FF0 && DAT_00b43dc8_006F2FF0->QueryInterface(0xfa47b3f9, reinterpret_cast<void **>(&conditions)))
			{
				PropMap_006F2FF0::iterator entry = conditionalProps.find(conditionID);
				if (entry != conditionalProps.end())
				{
					PropList_006F2FF0 &props = entry->second;
					PropList_006F2FF0::iterator it = std::find(props.begin(), props.end(), prop);
					if (it != props.end())
					{
						props.erase(it);
						prop->Release();
						if (props.empty())
							conditionalProps.erase(entry);
					}
				}
				conditions->Release();
			}
		}

		cISCPropertyHolder_006F2FF0 *properties = occupant->AsPropertyHolder();
		if (properties->HasProperty(0x4a149631))
		{
			PropList_006F2FF0::iterator it = std::find(timedProps.begin(), timedProps.end(), prop);
			if (it != timedProps.end())
			{
				PropList_006F2FF0::iterator next = it;
				if (++next != timedProps.end())
					*it = timedProps.back();   // the last entry takes its place
				timedProps.pop_back();
				prop->Release();
			}
		}
		if (properties->HasProperty(0xa751675))
		{
			PropList_006F2FF0::iterator it = std::find(datedProps.begin(), datedProps.end(), prop);
			if (it != datedProps.end())
			{
				PropList_006F2FF0::iterator next = it;
				if (++next != datedProps.end())
					*it = datedProps.back();   // the last entry takes its place
				datedProps.pop_back();
				prop->Release();
			}
		}
		if (properties->HasProperty(0x6a959e71))
		{
			PropList_006F2FF0::iterator it = std::find(gridProps.begin(), gridProps.end(), prop);
			if (it != gridProps.end())
			{
				PropList_006F2FF0::iterator next = it;
				if (++next != gridProps.end())
					*it = gridProps.back();   // the last entry takes its place
				gridProps.pop_back();
				prop->Release();
			}
		}

		uint32_t type = prop->GetPropType();
		if (type == 0xab72fbb3 || type == 0xcb79919b)
			otherProps.remove(prop);
		prop->Release();
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
