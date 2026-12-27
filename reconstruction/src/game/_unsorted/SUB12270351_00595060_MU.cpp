#include <string>
#include <hash_map>
#include <vector>
#include "gzcom.h"

// smart pointer whose copies share the object
template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : p(0) {}
	cRZAutoRefCount(const cRZAutoRefCount &src) : p(src.p)
	{
		if (p)
			p->AddRef();
	}
	~cRZAutoRefCount()
	{
		if (p)
			p->Release();
	}
	cRZAutoRefCount &operator=(T *q)
	{
		T *old = p;
		if (q != old)
		{
			if (q)
				q->AddRef();
			p = q;
			if (old)
				old->Release();
		}
		return *this;
	}
	cRZAutoRefCount &operator=(const cRZAutoRefCount &src)
	{
		if (this != &src)
			*this = src.p;
		return *this;
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }

	T *p;
};

class cIGZFramework : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00595060() = 0;
	virtual void vfn_0x10_00595060() = 0;
	virtual bool GetSystemService(uint32_t serviceID, uint32_t interfaceID, void **object) = 0;   // 0x14
};
cIGZFramework *RZGetFramework();                    // 0x008793EC

// Smart pointer to a system service: the constructor looks the service up.
template <class T, uint32_t interfaceID, uint32_t serviceID>
class cRZSysServPtrGame
{
public:
	cRZSysServPtrGame() : service(0)
	{
		if (cIGZFramework *framework = RZGetFramework())
			framework->GetSystemService(serviceID, interfaceID, (void **)&service);
	}
	~cRZSysServPtrGame();                           // 0x00424E70
	operator T *() const { return service; }
private:
	T *service;
};
class cIGZLua5_00595060;
typedef cRZSysServPtrGame<cIGZLua5_00595060, 0xe898ed03, 0xebe0e860> cLuaServicePtr_00595060;

class cISC4EffectsManager_00595060 : public cIGZUnknown {};
class cISC4DrawContributor_00595060 : public cIGZUnknown {};
class cIGZMessageTarget_00595060 : public cIGZUnknown {};

class cISC4WeatherSimulator_00595060 : public cIGZUnknown {};
class cISC4DeviceEffects_00595060 : public cIGZUnknown {};
class cISC4Renderer_00595060 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00595060() = 0;
	virtual void vfn_0x10_00595060() = 0;
	virtual void vfn_0x14_00595060() = 0;
	virtual void vfn_0x18_00595060() = 0;
	virtual void vfn_0x1c_00595060() = 0;
	virtual void vfn_0x20_00595060() = 0;
	virtual void vfn_0x24_00595060() = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2c_00595060() = 0;
	virtual void vfn_0x30_00595060() = 0;
	virtual void vfn_0x34_00595060() = 0;
	virtual void vfn_0x38_00595060() = 0;
	virtual void vfn_0x3c_00595060() = 0;
	virtual void vfn_0x40_00595060() = 0;
	virtual void vfn_0x44_00595060() = 0;
	virtual void vfn_0x48_00595060() = 0;
	virtual void vfn_0x4c_00595060() = 0;
	virtual void vfn_0x50_00595060() = 0;
	virtual void vfn_0x54_00595060() = 0;
	virtual void vfn_0x58_00595060() = 0;
	virtual void vfn_0x5c_00595060() = 0;
	virtual void vfn_0x60_00595060() = 0;
	virtual void vfn_0x64_00595060() = 0;
	virtual void vfn_0x68_00595060() = 0;
	virtual void vfn_0x6c_00595060() = 0;
	virtual void vfn_0x70_00595060() = 0;
	virtual void vfn_0x74_00595060() = 0;
	virtual void vfn_0x78_00595060() = 0;
	virtual void vfn_0x7c_00595060() = 0;
	virtual void AddDrawContributor_00595060(cISC4DrawContributor_00595060 *contributor, int pass, int priority) = 0;   // 0x80
	virtual void RemoveDrawContributor(cISC4DrawContributor_00595060 *contributor) = 0;                        // 0x84
};
class cIGZMessageServer_00595060 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00595060() = 0;
	virtual void vfn_0x10_00595060() = 0;
	virtual void AddNotification_00595060(cIGZMessageTarget_00595060 *target, uint32_t messageID) = 0;      // 0x14
	virtual void RemoveNotification(cIGZMessageTarget_00595060 *target, uint32_t messageID) = 0;   // 0x18
};
class cIGZCheatCodeManager_00595060 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00595060() = 0;
	virtual void UnregisterCheatCode(uint32_t cheatID) = 0;                               // 0x10
	virtual void vfn_0x14_00595060() = 0;
	virtual void vfn_0x18_00595060() = 0;
	virtual void AddNotification2_00595060(cIGZMessageTarget_00595060 *target, uint32_t messageID) = 0;      // 0x1c
	virtual void RemoveNotification2(cIGZMessageTarget_00595060 *target, uint32_t messageID) = 0;   // 0x20
};
class cISC4App_00595060 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00595060() = 0;
	virtual void vfn_0x10_00595060() = 0;
	virtual void vfn_0x14_00595060() = 0;
	virtual void vfn_0x18_00595060() = 0;
	virtual void vfn_0x1c_00595060() = 0;
	virtual void vfn_0x20_00595060() = 0;
	virtual void vfn_0x24_00595060() = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2c_00595060() = 0;
	virtual void vfn_0x30_00595060() = 0;
	virtual void vfn_0x34_00595060() = 0;
	virtual void vfn_0x38_00595060() = 0;
	virtual void vfn_0x3c_00595060() = 0;
	virtual void vfn_0x40_00595060() = 0;
	virtual void vfn_0x44_00595060() = 0;
	virtual void vfn_0x48_00595060() = 0;
	virtual void vfn_0x4c_00595060() = 0;
	virtual void vfn_0x50_00595060() = 0;
	virtual bool GetDebugFunctionalityEnabled() = 0;   // 0x54
};
class cISC4HotKeyManager_00595060 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00595060() = 0;
	virtual void vfn_0x10_00595060() = 0;
	virtual void AddTarget_00595060(cIGZMessageTarget_00595060 *target, uint32_t messageID) = 0;      // 0x14
	virtual void RemoveTarget(cIGZMessageTarget_00595060 *target, uint32_t messageID) = 0;   // 0x18
};
class cISC4ModelCache_00595060 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;       // 0x0c
	virtual bool Shutdown() = 0;   // 0x10
};
// (the release goes through a virtual cIGZUnknown base, whose table pointer sits at +4 behind the own virtuals)
class cISC4SoundSystem_00595060 : public virtual cIGZUnknown
{
public:
	virtual void vfn_own_0x00_00595060() = 0;
};
class cSC4EffectMap_00595060 : public cIGZUnknown
{
public:
	bool Shutdown();               // 0x00586990
};
class cISC4VisualEffect_00595060 : public cIGZUnknown
{
public:
	virtual void Start(int transition) = 0;   // 0x0c
	virtual void Stop(int transition) = 0;    // 0x10
};
class cIGZGrid_00595060 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00595060();
	virtual void vfn_0x10_00595060();
	virtual void vfn_0x14_00595060();
	virtual void vfn_0x18_00595060();
	virtual void Clear();   // 0x1c
};
class cSC4EffectGrid_00595060 : public cIGZGrid_00595060
{
public:
	virtual bool QueryInterface(uint32_t interfaceID, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
private:
	char pad_0x04[0x28 - 4];
};

// effects in the manager's pools
class cSC4PooledEffect_00595060 : public cIGZUnknown
{
public:
	void Reset();   // 0x005BE8F0
};
class cEffectComponent_00595060
{
public:
	virtual void vfn_0x00_00595060();
	virtual void vfn_0x04_00595060();
	virtual void vfn_0x08_00595060();
	virtual void vfn_0x0c_00595060();
	virtual void vfn_0x10_00595060();
	virtual void vfn_0x14_00595060();
	virtual void vfn_0x18_00595060();
	virtual void AddRef();       // 0x1c
	virtual void Release();      // 0x20
	virtual void vfn_0x24_00595060();
	virtual void vfn_0x28();
};
class cEffectController_00595060
{
public:
	virtual void controller_0x00_00595060();
	virtual void controller_0x04_00595060();
	virtual void controller_0x08_00595060();
	virtual void controller_0x0c_00595060();
	virtual void controller_0x10_00595060();
	virtual void Stop();
};
class cSC4ComponentEffect_00595060 : public cEffectComponent_00595060, public cEffectController_00595060
{
public:
	void Reset();   // 0x00581F10
};

// descriptions
class cSC4ParticlesDescription_00595060
{
public:
	void AddRef();    // 0x005AF940
	void Release();   // 0x005B1C80
};
class cSC4SharedDescription_00595060
{
public:
	virtual void AddRef();
	virtual void Release();
};
class cSC4SharedResource_00595060
{
public:
	virtual void vfn_0x00_00595060();
	virtual void vfn_0x04_00595060();
	virtual void vfn_0x08_00595060();
	virtual void vfn_0x0c_00595060();
	virtual void AddRef();    // 0x10
	virtual void Release();   // 0x14
};
struct cEffectPart_00595060
{
	std::vector<uint32_t> field_0x00;
	uint32_t field_0x0c[0x18];
};
struct cEffectSubset_00595060
{
	uint32_t field_0x00;
	std::vector<uint32_t> field_0x04;
	uint32_t field_0x10[2];
};
struct cEffectDescription_00595060   // 0x38 bytes, destroyed by 0x0058BE50
{
	uint32_t field_0x00, field_0x04;
	std::vector<cEffectPart_00595060> parts;          // 0x08
	std::vector<cEffectSubset_00595060> subsets;      // 0x14
	uint32_t field_0x20, field_0x24, field_0x28;
	std::vector<uint32_t> field_0x2c;
};
struct cSC4DecalDescription_00595060   // 0x64 bytes, destroyed by 0x00588760
{
	cSC4DecalDescription_00595060 &operator=(const cSC4DecalDescription_00595060 &src);   // 0x005833F0
	uint32_t field_0x00[4];
	std::vector<float> field_0x10;
	std::vector<float> field_0x1c;
	std::vector<float> field_0x28;
	std::vector<float> field_0x34;
	std::vector<float> field_0x40;
	uint32_t field_0x4c[6];
};
struct cSequenceDescription_00595060   // 0x28 bytes, copied by 0x00588560
{
	uint32_t field_0x00, field_0x04;
	std::vector<float> field_0x08;
	std::vector<float> field_0x14;
	uint32_t field_0x20, field_0x24;
};
// descriptions of one kind with the index of each name
template <class T> struct cNamedCollection_00595060
{
	std::hash_map<std::string, int> names;   // 0x00
	std::vector<T> items;                    // 0x14
};
typedef cNamedCollection_00595060<cRZAutoRefCount<cSC4SharedResource_00595060> > cResourceGroup_00595060;

struct cMessageKey_00595060 { uint32_t type, id; };
struct cMessageKeyHash_00595060 { size_t operator()(const cMessageKey_00595060 &key) const { return key.type ^ key.id; } };
struct cMessageKeyEqual_00595060 { bool operator()(const cMessageKey_00595060 &a, const cMessageKey_00595060 &b) const { return a.type == b.type && a.id == b.id; } };
struct cTriggerEntry_00595060 { uint32_t messageID; uint32_t field_0x04[3]; };
struct cIndexPair_00595060 { int first, second; };

class cSC4EffectsManager_00595060 : public cISC4EffectsManager_00595060, public cISC4DrawContributor_00595060, public cIGZMessageTarget_00595060
{
public:
	bool Shutdown();
private:
	char pad_0x0c[0x98 - 0xc];
	cNamedCollection_00595060<cEffectDescription_00595060> effects;                                  // 0x098
	cNamedCollection_00595060<cRZAutoRefCount<cSC4ParticlesDescription_00595060> > particles;        // 0x0b8
	cNamedCollection_00595060<cRZAutoRefCount<cSC4SharedDescription_00595060> > sharedDescriptions;  // 0x0d8
	cNamedCollection_00595060<cSC4DecalDescription_00595060> decals;                                 // 0x0f8
	cNamedCollection_00595060<cSequenceDescription_00595060> sequences;                              // 0x118
	char pad_0x138[0x158 - 0x138];
	std::vector<cResourceGroup_00595060> resourceGroups;                  // 0x158
	char pad_0x164[0x190 - 0x164];
	std::vector<cTriggerEntry_00595060> triggers;                         // 0x190
	char pad_0x19c[0x1ac - 0x19c];
	bool initialized;                                            // 0x1ac
	bool shutDown;                                               // 0x1ad
	char pad_0x1ae[0xb88 - 0x1ae];
	cRZAutoRefCount<cISC4WeatherSimulator_00595060> weather;              // 0xb88
	char pad_0xb8c[0xb94 - 0xb8c];
	std::vector<cRZAutoRefCount<cSC4PooledEffect_00595060> > effectPool;  // 0xb94
	char pad_0xba0[0xbc4 - 0xba0];
	std::vector<cRZAutoRefCount<cSC4ComponentEffect_00595060> > decalPool;   // 0xbc4
	char pad_0xbd0[0xbe8 - 0xbd0];
	std::vector<cRZAutoRefCount<cSC4ComponentEffect_00595060> > pool_0xbe8;
	char pad_0xbf4[0xc0c - 0xbf4];
	std::vector<cRZAutoRefCount<cSC4ComponentEffect_00595060> > pool_0xc0c;
	char pad_0xc18[0xc30 - 0xc18];
	std::vector<cRZAutoRefCount<cSC4ComponentEffect_00595060> > pool_0xc30;
	char pad_0xc3c[0xc54 - 0xc3c];
	std::vector<cRZAutoRefCount<cSC4ComponentEffect_00595060> > pool_0xc54;
	char pad_0xc60[0xc78 - 0xc60];
	cRZAutoRefCount<cISC4ModelCache_00595060> modelCache;                 // 0xc78
	cRZAutoRefCount<cISC4SoundSystem_00595060> soundSystem;               // 0xc7c
	char pad_0xc80[0xcd8 - 0xc80];
	cSC4EffectGrid_00595060 grid;                                               // 0xcd8
	std::hash_map<cMessageKey_00595060, int, cMessageKeyHash_00595060, cMessageKeyEqual_00595060> messageMap;   // 0xd00
	std::hash_map<uint32_t, uint32_t> triggerIndex;              // 0xd14
	char pad_0xd28[0xd90 - 0xd28];
	cRZAutoRefCount<cISC4VisualEffect_00595060> effect_0xd90;
	cRZAutoRefCount<cISC4VisualEffect_00595060> effect_0xd94;
	cRZAutoRefCount<cSC4EffectMap_00595060> effectMap;                    // 0xd98
	char pad_0xd9c[0xda4 - 0xd9c];
	std::vector<cIndexPair_00595060> list_0xda4;
	std::vector<uint32_t> list_0xdb0;
	char pad_0xdbc[0xde0 - 0xdbc];
	cRZAutoRefCount<cISC4Renderer_00595060> renderer;                     // 0xde0
	float cityCenterX;                                           // 0xde4
	float cityCenterZ;                                           // 0xde8
	cRZAutoRefCount<cISC4DeviceEffects_00595060> deviceEffects;           // 0xdec
};
typedef std::vector<cRZAutoRefCount<cSC4PooledEffect_00595060> > cEffectPool_00595060;
typedef std::vector<cRZAutoRefCount<cSC4ComponentEffect_00595060> > cComponentPool_00595060;

extern cISC4App_00595060 *DAT_00b43c94_00595060;
extern cIGZCheatCodeManager_00595060 *DAT_00b43cac_00595060;
extern cIGZMessageServer_00595060 *DAT_00b43ccc_00595060;

cISC4HotKeyManager_00595060 *GetHotKeyManager_00595060();                                        // 0x00602600
bool UnregisterLuaClass_00595060(cSC4EffectsManager_00595060 *object, cIGZLua5_00595060 *lua);            // 0x0058DF10

#pragma code_seg(".text$00595060")
bool cSC4EffectsManager_00595060::Shutdown()
{
	if (initialized)
	{
		initialized = false;
		UnregisterLuaClass_00595060(this, cLuaServicePtr_00595060());
		if (effect_0xd90)
		{
			effect_0xd90->Stop(1);
			effect_0xd90 = 0;
		}
		if (effect_0xd94)
		{
			effect_0xd94->Stop(1);
			effect_0xd94 = 0;
		}
		if (cISC4HotKeyManager_00595060 *hotKeys = GetHotKeyManager_00595060())
			hotKeys->RemoveTarget(this, 0xc0);
		static_cast<cIGZGrid_00595060 &>(grid).Clear();
		if (cIGZCheatCodeManager_00595060 *cheats = DAT_00b43cac_00595060)
		{
			cheats->RemoveNotification2(this, 0);
			cheats->UnregisterCheatCode(0x4921ff8e);
			if (DAT_00b43c94_00595060->GetDebugFunctionalityEnabled())
			{
				cheats->UnregisterCheatCode(0x4921ff8d);
				cheats->UnregisterCheatCode(0x4921ff8f);
			}
		}
		if (cIGZMessageServer_00595060 *server = DAT_00b43ccc_00595060)
		{
			server->RemoveNotification(this, 0xa6b79620);
			server->RemoveNotification(this, 0xa6b79602);
			server->RemoveNotification(this, 0x697d01ed);
			server->RemoveNotification(this, 0x2acd2cf3);
			server->RemoveNotification(this, 0x66956814);
			server->RemoveNotification(this, 0x26d31ec1);
			server->RemoveNotification(this, 0xab96b05f);
			server->RemoveNotification(this, 0x26d31ec2);
			server->RemoveNotification(this, 0xc9f775bb);
			server->RemoveNotification(this, 0x99ef1142);
			server->RemoveNotification(this, 0x99ef1143);
			for (uint32_t i = 0; i < triggers.size(); i++)
				server->RemoveNotification(this, triggers[i].messageID);
		}
		messageMap.clear();
		triggerIndex.clear();
		if (effectMap)
		{
			effectMap->Shutdown();
			effectMap = 0;
		}
		list_0xda4.clear();
		list_0xdb0.clear();
		soundSystem = 0;
		modelCache->Shutdown();
		modelCache = 0;

		for (cEffectPool_00595060::iterator it = effectPool.begin(); it != effectPool.end(); ++it)
		{
			if (*it)
				(*it)->Reset();
		}
		effectPool.clear();
		cComponentPool_00595060::iterator component;
		for (component = decalPool.begin(); component != decalPool.end(); ++component)
		{
			if (*component)
				(*component)->Reset();
		}
		decalPool.clear();
		for (component = pool_0xbe8.begin(); component != pool_0xbe8.end(); ++component)
		{
			if (*component)
				(*component)->Stop();
		}
		pool_0xbe8.clear();
		for (component = pool_0xc30.begin(); component != pool_0xc30.end(); ++component)
		{
			if (*component)
				(*component)->Stop();
		}
		pool_0xc30.clear();
		for (component = pool_0xc54.begin(); component != pool_0xc54.end(); ++component)
		{
			if (*component)
				(*component)->Stop();
		}
		pool_0xc54.clear();
		for (component = pool_0xc0c.begin(); component != pool_0xc0c.end(); ++component)
		{
			if (*component)
				(*component)->vfn_0x28();
		}
		pool_0xc0c.clear();

		resourceGroups.clear();
		effects.items.clear();
		effects.names.clear();
		particles.items.clear();
		particles.names.clear();
		sharedDescriptions.items.clear();
		sharedDescriptions.names.clear();
		decals.items.clear();
		decals.names.clear();
		sequences.items.clear();
		sequences.names.clear();

		deviceEffects = 0;
		if (renderer)
		{
			renderer->RemoveDrawContributor(this);
			renderer = 0;
		}
		weather = 0;
		shutDown = false;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
