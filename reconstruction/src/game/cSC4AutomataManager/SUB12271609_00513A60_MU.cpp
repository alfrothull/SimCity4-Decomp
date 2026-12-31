// cSC4AutomataManager_00513A60::EnumAutomatonExemplar (Mac name), an enumeration callback: loads one exemplar and, if it has the wanted type, adds its data to the
// exemplar data list and files the index under each of its occupant groups.
// The group id is a local: 0x00513B72 stores it to its own slot and hands that address to find (0x00497520).
// Members of tExemplarData_00513A60 as in 0x0050F9C0.
#include <vector>
#include <map>
#include "gzcom.h"
#include "cRZString.h"
#include "cIGZPersistResourceManager.h"
#include "cISCResExemplar.h"

struct cGZPersistResourceKey;
class cISCPropertyHolder;

extern cIGZPersistResourceManager *DAT_00b43ca8_00513A60;

bool GetPropertyValue_00513A60(cISCPropertyHolder *properties, uint32_t property, uint32_t &value);   // 0x005FD480

// std::vector<uint32_t>, under a name of its own because this file calls the game's copy constructor at 0x00462F00
// and not the one the build has at 0x008FEC00
struct cExemplarIndexList_00513A60 : public std::vector<uint32_t>
{
	cExemplarIndexList_00513A60() {}
	// codegen-only: noinline with a visible body (only declared: 495 instead of 478 bytes). The body is not the game's:
	// 19 bytes that call the vector constructor, the game has 71.
	__declspec(noinline) cExemplarIndexList_00513A60(const cExemplarIndexList_00513A60 &other) : std::vector<uint32_t>(other) {}
};

class cISC4AutomataManager_00513A60
{
public:
	struct tExemplarData_00513A60
	{
		tExemplarData_00513A60();              // 0x0050CB40

		uint32_t masks[4];              // +0x00
		int values[3];                  // +0x10
		cRZString name;                 // +0x1c
		cISCResExemplar *exemplar;      // +0x30
		bool flag;                      // +0x34
		uint32_t field_0x38;
		uint32_t groups[10];            // +0x3c
		uint8_t groupCount;             // +0x64
		uint32_t type;                  // +0x68
	};
};

class cSC4AutomataManager_00513A60 : public cISC4AutomataManager_00513A60
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void vfn_0xc_00513A60() = 0;
	virtual void vfn_0x10_00513A60() = 0; virtual void vfn_0x14_00513A60() = 0; virtual void vfn_0x18_00513A60() = 0; virtual void vfn_0x1c_00513A60() = 0;
	virtual void vfn_0x20_00513A60() = 0; virtual void vfn_0x24_00513A60() = 0; virtual void vfn_0x28_00513A60() = 0; virtual void vfn_0x2c_00513A60() = 0;
	virtual void vfn_0x30_00513A60() = 0; virtual void vfn_0x34_00513A60() = 0; virtual void vfn_0x38_00513A60() = 0; virtual void vfn_0x3c_00513A60() = 0;
	virtual void vfn_0x40_00513A60() = 0; virtual void vfn_0x44_00513A60() = 0; virtual void vfn_0x48_00513A60() = 0; virtual void vfn_0x4c_00513A60() = 0;
	virtual void vfn_0x50_00513A60() = 0; virtual void vfn_0x54_00513A60() = 0; virtual void vfn_0x58_00513A60() = 0; virtual void vfn_0x5c_00513A60() = 0;
	virtual void vfn_0x60_00513A60() = 0; virtual void vfn_0x64_00513A60() = 0; virtual void vfn_0x68_00513A60() = 0; virtual void vfn_0x6c_00513A60() = 0;
	virtual void vfn_0x70_00513A60() = 0; virtual void vfn_0x74_00513A60() = 0; virtual void vfn_0x78_00513A60() = 0; virtual void vfn_0x7c_00513A60() = 0;
	virtual void vfn_0x80_00513A60() = 0; virtual void vfn_0x84_00513A60() = 0; virtual void vfn_0x88_00513A60() = 0; virtual void vfn_0x8c_00513A60() = 0;
	virtual void vfn_0x90_00513A60() = 0; virtual void vfn_0x94_00513A60() = 0; virtual void vfn_0x98_00513A60() = 0; virtual void vfn_0x9c_00513A60() = 0;
	virtual void vfn_0xa0_00513A60() = 0; virtual void vfn_0xa4_00513A60() = 0; virtual void vfn_0xa8_00513A60() = 0; virtual void vfn_0xac_00513A60() = 0;
	virtual void vfn_0xb0_00513A60() = 0; virtual void vfn_0xb4_00513A60() = 0; virtual void vfn_0xb8_00513A60() = 0; virtual void vfn_0xbc_00513A60() = 0;
	virtual void vfn_0xc0_00513A60() = 0; virtual void vfn_0xc4_00513A60() = 0; virtual void vfn_0xc8_00513A60() = 0; virtual void vfn_0xcc_00513A60() = 0;
	virtual void vfn_0xd0_00513A60() = 0; virtual void vfn_0xd4_00513A60() = 0; virtual void vfn_0xd8_00513A60() = 0; virtual void vfn_0xdc_00513A60() = 0;
	virtual void vfn_0xe0_00513A60() = 0; virtual void vfn_0xe4_00513A60() = 0; virtual void vfn_0xe8_00513A60() = 0; virtual void vfn_0xec_00513A60() = 0;
	virtual void vfn_0xf0_00513A60() = 0; virtual void vfn_0xf4_00513A60() = 0; virtual void vfn_0xf8_00513A60() = 0; virtual void vfn_0xfc_00513A60() = 0;
	virtual void vfn_0x100_00513A60() = 0; virtual void vfn_0x104_00513A60() = 0; virtual void vfn_0x108_00513A60() = 0;
	virtual void InitExemplarData(tExemplarData_00513A60 &data, cISCResExemplar *exemplar) = 0;   // +0x10c
	static void EnumAutomatonExemplar(const cGZPersistResourceKey &key, cSC4AutomataManager_00513A60 *manager);

	uint8_t pad_0x0004[0xa18 - 0x4];
	std::vector<tExemplarData_00513A60> exemplarData;                              // +0xa18
	std::map<uint32_t, cExemplarIndexList_00513A60> exemplarDataMap;    // +0xa24
	uint8_t pad_0x0a30[0xa40 - 0xa30];
	uint32_t exemplarType;                                             // +0xa40
};

#pragma code_seg(".text$00513A60")
void cSC4AutomataManager_00513A60::EnumAutomatonExemplar(const cGZPersistResourceKey &key, cSC4AutomataManager_00513A60 *manager)
{
	typedef std::map<uint32_t, cExemplarIndexList_00513A60> GroupMap_00513A60;

	cISCResExemplar *exemplar;
	if (DAT_00b43ca8_00513A60->GetResource(key, 0xa52160f5, reinterpret_cast<void **>(&exemplar), 0, 0))
	{
		cISCPropertyHolder *properties = exemplar->AsISCPropertyHolder();
		uint32_t type = 0;
		if (GetPropertyValue_00513A60(properties, 0x10, type) && type == manager->exemplarType)
		{
			std::vector<tExemplarData_00513A60> &records = manager->exemplarData;
			records.push_back(tExemplarData_00513A60());
			tExemplarData_00513A60 &data = records.back();
			uint32_t index = records.size() - 1;
			data.exemplar = exemplar;
			exemplar->AddRef();
			manager->InitExemplarData(data, exemplar);

			GroupMap_00513A60 &exemplarDataMap = manager->exemplarDataMap;
			for (uint32_t i = 0; i < data.groupCount; i++)
			{
				uint32_t group = data.groups[i];
				GroupMap_00513A60::iterator it = exemplarDataMap.find(group);
				if (it == exemplarDataMap.end())
				{
					std::pair<GroupMap_00513A60::iterator, bool> result = exemplarDataMap.insert(GroupMap_00513A60::value_type(group, cExemplarIndexList_00513A60()));
					if (result.second)
						it = result.first;
				}
				if (it != exemplarDataMap.end())
					it->second.push_back(index);
			}
		}
		exemplar->Release();
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
