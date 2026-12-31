// flags: o1
// cGZPersistCacheStrategyBasic_0097C48F: the resource manager's default cache (vtable
// 0x00AD9428), a hash_map of resources by key with garbage collection of
// resources nobody else references. Layout and method set follow Scion;
// methods Scion's sources reproduce exactly are linked from Scion and only
// declared here.
#include <hash_map>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cGZPersistResourceKey.h"
#include "cRZCriticalSection.h"
#include "cIGZPersistResource.h"
#include "cIGZPersistResourceKeyFilter.h"
#include "cIGZPersistResourceKeyList.h"

// (buckets by instance)
struct ResourceKeyHash_0097C48F
{
	size_t operator()(cGZPersistResourceKey const key) const { return key.instance; }
};

class cGZPersistResourceKeyFilter_0097C48F : public cIGZPersistResourceKeyFilter
{
public:
	cGZPersistResourceKeyFilter_0097C48F() : refCount(0) {}
	virtual ~cGZPersistResourceKeyFilter_0097C48F() {}

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool IsKeyIncluded(const cGZPersistResourceKey &key);

protected:
	uint32_t refCount;
};

class cGZPersistResourceKeyFilterByType_0097C48F : public cGZPersistResourceKeyFilter_0097C48F
{
public:
	cGZPersistResourceKeyFilterByType_0097C48F(uint32_t type) : type(type) {}
	virtual ~cGZPersistResourceKeyFilterByType_0097C48F() {}

	virtual bool IsKeyIncluded_0097C48F(cGZPersistResourceKey const &key);

protected:
	uint32_t type;
};

class cIGZPersistCacheStrategy_0097C48F : public cIGZUnknown
{
public:
	virtual void Init() = 0;
	virtual void Shutdown() = 0;
	virtual void SetKeyFilter_0097C48F(cIGZPersistResourceKeyFilter *filter) = 0;
	virtual cIGZPersistResourceKeyFilter *GetKeyFilter_0097C48F() = 0;
	virtual bool GetResource_0097C48F(cGZPersistResourceKey const &key, cIGZPersistResource **outPtr) = 0;
	virtual bool CacheResource_0097C48F(cGZPersistResourceKey const &key, cIGZPersistResource &resource) = 0;
	virtual bool UncacheResource_0097C48F(cGZPersistResourceKey const &key) = 0;
	virtual bool HasCachedResource_0097C48F(cGZPersistResourceKey const &key) = 0;
	virtual bool CanCacheResource_0097C48F(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t GetCachedResourceList_0097C48F(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter) = 0;
	virtual uint32_t GetCachedResourceListForType_0097C48F(cIGZPersistResourceKeyList *list, uint32_t type) = 0;
	virtual bool OnIdle_0097C48F(uint32_t elapsed) = 0;
	virtual bool IsGarbageCollectionActive_0097C48F() = 0;
	virtual void SetGarbageCollectionActive_0097C48F(bool active) = 0;
	virtual bool ForceGarbageCollection_0097C48F() = 0;
	virtual void FlushCache_0097C48F() = 0;
};

class cGZPersistCacheStrategyBasic_0097C48F : public cIGZPersistCacheStrategy_0097C48F
{
public:
	virtual ~cGZPersistCacheStrategyBasic_0097C48F();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void Init();
	virtual void Shutdown();
	virtual void SetKeyFilter_0097C48F(cIGZPersistResourceKeyFilter *filter);
	virtual cIGZPersistResourceKeyFilter *GetKeyFilter_0097C48F();
	virtual bool GetResource_0097C48F(cGZPersistResourceKey const &key, cIGZPersistResource **outPtr);
	virtual bool CacheResource_0097C48F(cGZPersistResourceKey const &key, cIGZPersistResource &resource);
	virtual bool UncacheResource_0097C48F(cGZPersistResourceKey const &key);
	virtual bool HasCachedResource_0097C48F(cGZPersistResourceKey const &key);
	virtual bool CanCacheResource_0097C48F(cGZPersistResourceKey const &key);
	virtual uint32_t GetCachedResourceList_0097C48F(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);
	virtual uint32_t GetCachedResourceListForType_0097C48F(cIGZPersistResourceKeyList *list, uint32_t type);
	virtual bool OnIdle_0097C48F(uint32_t elapsed);
	virtual bool IsGarbageCollectionActive_0097C48F();
	virtual void SetGarbageCollectionActive_0097C48F(bool active);
	virtual bool ForceGarbageCollection_0097C48F();
	virtual void FlushCache_0097C48F();

protected:
	virtual bool GarbageCollect();

	typedef std::hash_map<cGZPersistResourceKey, cIGZPersistResource *, ResourceKeyHash_0097C48F> ResourceCacheMap_0097C48F;

	cRZCriticalSection mainLock;                            // +0x04
	ResourceCacheMap_0097C48F cacheMap;                              // +0x0C
	cRZCriticalSection gcLock;                              // +0x20 (also guards refCount)
	int32_t ticksSinceLastGC;                               // +0x28
	bool isGCActive;                                        // +0x2C
	cRZAutoRefCount<cIGZPersistResourceKeyFilter> keyFilter;   // +0x30
	uint32_t refCount;                                      // +0x34
};

#pragma code_seg(".text$0097C48F")
bool cGZPersistCacheStrategyBasic_0097C48F::GarbageCollect()
{
	cRZCriticalSectionHolder lock(mainLock);
	uint32_t releasedCount = 0;
	for (ResourceCacheMap_0097C48F::iterator it = cacheMap.begin(); it != cacheMap.end();)
	{
		cIGZPersistResource *resource = it->second;
		if (resource)
		{
			if (resource->GetRefCount() <= 1)
			{
				++releasedCount;
				resource->Release();
				it->second = NULL;
				ResourceCacheMap_0097C48F::iterator current = it;
				++it;
				cacheMap.erase(current);
			}
			else
				++it;
		}
		else
		{
			ResourceCacheMap_0097C48F::iterator current = it;
			++it;
			cacheMap.erase(current);
		}
	}
	return releasedCount != 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
