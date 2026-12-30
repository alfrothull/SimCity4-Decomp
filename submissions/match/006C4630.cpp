#include <stddef.h>
#include "cIGZVariant.h"

#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V8 V4 V4
#define V16 V4 V4 V4 V4
struct SC4Percentage
{
	float value;
	SC4Percentage() : value(0) {}
	operator float() const { return value; }
};
class cISCProperty { public: V4 V1 virtual cIGZVariant *GetPropertyValue(); };
class cISCPropertyHolder { public: V8 V1 virtual cISCProperty *GetProperty(uint32_t id); };
struct cBuildingProfile { int purpose; int wealth; };
class cISC4BuildingDevelopmentSimulator { public: V16 V16 V4 V1 V1 V1 virtual cBuildingProfile *GetBuildingProfile(uint32_t buildingType); };
class cISC4Lot
{
public:
	V1 V1 V1
	virtual cISCPropertyHolder *AsPropertyHolder();              // +0x0c
	V16 V8 V4 V1
	virtual int GetState() const;                                // +0x84
	V1
	virtual uint32_t GetCondition() const;                       // +0x8c
	V4
	virtual uint32_t GetDaysSinceLastStateChange() const;        // +0xa0
	virtual uint32_t GetOccupantWealth() const;                  // +0xa4
	V4
	virtual uint32_t GetBuildingType(bool unknown) const;        // +0xb8
	V8 V4 V1 V1
	virtual SC4Percentage GetOccupancy() const;                  // +0xf4
};
class cSC4LotDeveloper
{
public:
	int TestCondition(cISC4Lot *lot, int, int);
private:
	// codegen-only: the two helpers, the first one with references; known only from the bytes
	bool IsAbove(const int &current, const int &level) const { return current > level; }
	// one level more while the lot is not occupied well enough
	int RaiseLevel(int level, float occupancy, bool above) const
	{
		if (occupancy < field_0xc8 || (above && occupancy < field_0xc4))
			return level + 1;
		return level;
	}

	char pad_0x00[0x18];
	cISC4BuildingDevelopmentSimulator *buildingDevelopmentSimulator;   // +0x18
	char pad_0x1c[0xc0 - 0x1c];
	uint16_t field_0xc0;         // days
	SC4Percentage field_0xc4;    // 0.6 unless the tuning exemplar has another value
	SC4Percentage field_0xc8;    // 0.4, likewise
};

// Condition a lot changes to, by its state and the days since its last change. The conditions stand one above the levels:
// level 1 is condition 2. Level 0 is condition 0 or 1, by a property of the lot.
#pragma code_seg(".text$006C4630")
int cSC4LotDeveloper::TestCondition(cISC4Lot *lot, int, int)
{
	int state = lot->GetState();
	int condition = lot->GetCondition();
	int level = -1;   // stays negative when the condition is kept
	switch (state)
	{
	case 3:   // occupied: the level is how far the occupants' wealth lies below the building's
	{
		level = buildingDevelopmentSimulator->GetBuildingProfile(lot->GetBuildingType(false))->wealth - lot->GetOccupantWealth();
		bool above = IsAbove(condition - 1, level);
		if (above || lot->GetDaysSinceLastStateChange() > field_0xc0)
		{
			SC4Percentage occupancy = lot->GetOccupancy();
			level = RaiseLevel(level, occupancy, above);
		}
		if (level > 2)
			level = 2;
		else if (level == 0)
		{
			cISCProperty *property = lot->AsPropertyHolder()->GetProperty(0xe999b11f);
			if (property && property->GetPropertyValue()->AsUint32() != 0)
				return 1;
			return 0;
		}
		break;
	}
	case 4:   // vacated: one condition further, from 1 up to 4
		if (condition == 0)
			condition = 1;
		if (lot->GetDaysSinceLastStateChange() > field_0xc0)
		{
			switch (condition)
			{
			case 0:   // never reached, but the original's jump table has it
			case 1: level = 1; break;
			case 2: level = 2; break;
			case 3: level = 3; break;
			}
		}
		break;
	}
	if (level >= 0)
		condition = level + 1;
	return condition;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
