// Registers the exemplar of a prop type (names inferred).
#include <hash_map>
#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cISCResExemplar.h"
class cISCPropertyHolder;
typedef std::hash_map<uint32_t, cGZPersistResourceKey> ExemplarKeyMap_004A4210;   // operator[] is 0x004A3470
extern ExemplarKeyMap_004A4210 DAT_00b21760_004A4210;   // prop id to exemplar key
extern cIGZPersistResourceManager *DAT_00b43ca8_004A4210;

class cSC4PropManager_004A4210
{
public:
	bool AddPropExemplarData(const cGZPersistResourceKey &key, cISCResExemplar *exemplar);

private:
	void LoadPropProperties_004A4210(cISCPropertyHolder *properties, uint32_t id, bool replace);   // 0x004A3DB0
};

#pragma code_seg(".text$004A4210")
bool cSC4PropManager_004A4210::AddPropExemplarData(const cGZPersistResourceKey &key, cISCResExemplar *exemplar)
{
	if (exemplar)
		exemplar->AddRef();
	else
		DAT_00b43ca8_004A4210->GetResource(key, 0xa52160f5, reinterpret_cast<void **>(&exemplar), 0, 0);
	if (exemplar)
	{
		cISCPropertyHolder *properties = exemplar->AsISCPropertyHolder();
		uint32_t id = key.instance;
		DAT_00b21760_004A4210[id] = key;
		LoadPropProperties_004A4210(properties, id, true);
		if (exemplar)
			exemplar->Release();
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
