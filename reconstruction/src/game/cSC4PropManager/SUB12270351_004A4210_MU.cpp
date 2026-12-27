// Registers the exemplar of a prop type (names inferred).
#include <hash_map>
typedef unsigned int uint32_t;
struct cGZPersistResourceKey
{
	uint32_t type, group, instance;
	cGZPersistResourceKey() : type(0), group(0), instance(0) {}
	cGZPersistResourceKey &operator=(const cGZPersistResourceKey &other) { type = other.type; group = other.group; instance = other.instance; return *this; }
};
class cISCPropertyHolder_004A4210;
class cISCResExemplar_004A4210
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void vfn_0x0c_004A4210() = 0;
	virtual void vfn_0x10_004A4210() = 0;
	virtual void vfn_0x14_004A4210() = 0;
	virtual void vfn_0x18_004A4210() = 0;
	virtual cISCPropertyHolder_004A4210 *AsISCPropertyHolder() = 0;   // 0x1c
};
class cIGZPersistResourceManager_004A4210
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual bool GetResource(const cGZPersistResourceKey &key, uint32_t iid, void **out, uint32_t unk, void *segment) = 0;   // 0x0c
};
typedef std::hash_map<uint32_t, cGZPersistResourceKey> ExemplarKeyMap_004A4210;   // operator[] is 0x004A3470
extern ExemplarKeyMap_004A4210 DAT_00b21760_004A4210;   // prop id to exemplar key
extern cIGZPersistResourceManager_004A4210 *DAT_00b43ca8_004A4210;

class cSC4PropManager_004A4210
{
public:
	bool AddPropExemplarData(const cGZPersistResourceKey &key, cISCResExemplar_004A4210 *exemplar);

private:
	void LoadPropProperties_004A4210(cISCPropertyHolder_004A4210 *properties, uint32_t id, bool replace);   // 0x004A3DB0
};

#pragma code_seg(".text$004A4210")
bool cSC4PropManager_004A4210::AddPropExemplarData(const cGZPersistResourceKey &key, cISCResExemplar_004A4210 *exemplar)
{
	if (exemplar)
		exemplar->AddRef();
	else
		DAT_00b43ca8_004A4210->GetResource(key, 0xa52160f5, reinterpret_cast<void **>(&exemplar), 0, 0);
	if (exemplar)
	{
		cISCPropertyHolder_004A4210 *properties = exemplar->AsISCPropertyHolder();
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
