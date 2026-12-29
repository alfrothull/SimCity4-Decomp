#include <vector>
typedef unsigned int uint32_t;

class cRZRandom
{
public:
	uint32_t RandomUint32Uniform(uint32_t range);
};
extern cRZRandom DAT_00b49af0;

class cISC4Lot
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
	virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
	virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88();
	virtual int GetCondition() const;       // +0x8c
	virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9c();
	virtual void vfn_0xa0();
	virtual int GetOccupantWealth() const;  // +0xa4
	virtual void vfn_0xa8(); virtual void vfn_0xac(); virtual void vfn_0xb0(); virtual void vfn_0xb4();
	virtual int GetBuildingType(bool) const;  // +0xb8
};

struct cBuildingProfile
{
	uint32_t field_0x00;
	int wealth;   // 0x04
};

class cISC4BuildingDevelopmentSimulator
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
	virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
	virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
	virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98();
	virtual cBuildingProfile *GetBuildingProfile(int id);   // +0x9c
};

struct cGZPersistResourceKey
{
	uint32_t type, group, instance;
};

class cIGZPersistResourceManager
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual bool TestForKey(const cGZPersistResourceKey &key);   // +0x38
};
extern cIGZPersistResourceManager *DAT_00b43ca8;

class cSC4LotDeveloper
{
public:
	uint32_t PickTexture(cISC4Lot *lot, const std::vector<uint32_t> &ids);

	char pad_0x00[0x18];
	cISC4BuildingDevelopmentSimulator *buildingDevelopmentSimulator;   // 0x18
};

#pragma code_seg(".text$006C60C0")
// Picks one of the texture ids at random and returns its most specific existing variant: the one for the
// wealth and the condition of the building, else only for the wealth, else only for the condition, else the id itself.
uint32_t cSC4LotDeveloper::PickTexture(cISC4Lot *lot, const std::vector<uint32_t> &ids)
{
	if (!ids.empty())
	{
		uint32_t id = ids[DAT_00b49af0.RandomUint32Uniform(ids.size())];
		int wealth = lot->GetOccupantWealth();
		int condition = 0;
		switch (lot->GetCondition())
		{
		case 0: case 1:
			condition = 0;
			break;
		case 2: case 3:
			condition = 1;
			break;
		case 4: case 5: case 6:
			condition = 2;
			break;
		}
		if (!wealth)
		{
			int buildingType = lot->GetBuildingType(false);
			wealth = 1;
			if (buildingType)
				wealth = buildingDevelopmentSimulator->GetBuildingProfile(buildingType)->wealth;
		}

		const uint32_t base = id & 0xffff0000;
		cIGZPersistResourceManager *manager = DAT_00b43ca8;
		cGZPersistResourceKey key;
		key.type = 0x7ab50e44;
		key.group = 0x986135e;
		uint32_t both = ((wealth << 4 | condition) << 8) | base;
		key.instance = both;
		if (manager->TestForKey(key))
			return both;

		uint32_t texture = (wealth << 12) | base;
		key.instance = texture;
		bool found = manager->TestForKey(key);
		if (!found)
		{
			uint32_t conditionOnly = (condition << 8) | base;
			key.instance = conditionOnly;
			found = manager->TestForKey(key);
			if (found)
				return conditionOnly;
		}
		if (found)
			return texture;
		return id;
	}
	return 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 006C60C0
