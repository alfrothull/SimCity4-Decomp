// Registers the exemplar of a building type (names inferred).
#include <hash_map>
#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cISCResExemplar.h"
class cISCPropertyHolder;
typedef std::hash_map<uint32_t, cGZPersistResourceKey> ExemplarKeyMap_0069D0A0;   // operator[] is 0x004A3470
extern ExemplarKeyMap_0069D0A0 DAT_00b48548_0069D0A0;   // building id to exemplar key
extern cIGZPersistResourceManager *DAT_00b43ca8_0069D0A0;
void RegisterBuildingProperties_0069D0A0(cISCPropertyHolder *properties, uint32_t id, bool replace);   // 0x0069B910

#pragma code_seg(".text$0069D0A0")
bool RegisterBuildingExemplar_0069D0A0(const cGZPersistResourceKey &key)
{
	bool result = false;
	cISCResExemplar *exemplar;
	if (DAT_00b43ca8_0069D0A0->GetResource(key, 0xa52160f5, reinterpret_cast<void **>(&exemplar), 0, 0))
	{
		cISCPropertyHolder *properties = exemplar->AsISCPropertyHolder();
		uint32_t id = key.instance;
		DAT_00b48548_0069D0A0[id] = key;
		RegisterBuildingProperties_0069D0A0(properties, id, true);
		exemplar->Release();
		result = true;
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
