#ifndef SC4_CIGZPERSISTRESOURCEMANAGER_H
#define SC4_CIGZPERSISTRESOURCEMANAGER_H
// cIGZPersistResourceManager: 44 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 35, 43 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

struct cGZPersistResourceKey;
class cIGZPersistCacheStrategy;
class cIGZPersistDBRecord;
class cIGZPersistDBSegment;
class cIGZPersistResource;
class cIGZPersistResourceFactory;
class cIGZPersistResourceKeyFilter;
class cIGZPersistResourceKeyList;
class cIGZUnknown;

class cIGZPersistResourceManager : public cIGZUnknown
{
public:
	typedef bool(*EnumerateDBSegmentsCallback)(cIGZPersistDBSegment *, void *);

	virtual bool GetResource(const cGZPersistResourceKey &resKey, uint32_t riid, void **ppvObj, uint32_t unknown1, cIGZUnknown *unknown2) = 0;   // slot 3
	virtual bool GetPrivateResource(const cGZPersistResourceKey &resKey, uint32_t riid, void **ppvObj, uint32_t unknown1, cIGZUnknown *unknown2) = 0;
	virtual bool GetNewResource(const cGZPersistResourceKey &resKey, uint32_t riid, void **ppvObj, uint32_t unknown1, cIGZUnknown *unknown2) = 0;   // slot 6
	virtual bool GetNewResource(uint32_t unknown1, uint32_t unknown2, void **unknown3, uint32_t unknown4, cIGZUnknown *unknown5) = 0;   // slot 5
	virtual bool RegisterResource(const cGZPersistResourceKey &key, cIGZPersistResource &resource) = 0;   // slot 8
	virtual bool RegisterResource(cIGZPersistResource *resource) = 0;   // slot 7
	virtual bool UnregisterResource(const cGZPersistResourceKey &key) = 0;
	virtual bool HasRegisteredResource(const cGZPersistResourceKey &key) = 0;   // slot 10
	virtual bool Save(const cGZPersistResourceKey &key, cIGZPersistDBSegment *dbSegment) = 0;   // slot 12
	virtual bool Save(cIGZPersistResourceKeyList *list, cIGZPersistDBSegment *dbSegment) = 0;   // slot 11
	virtual bool SaveResource(cIGZPersistResource *resource, const cGZPersistResourceKey &key, cIGZPersistDBSegment *dbSegment) = 0;
	virtual bool TestForKey(const cGZPersistResourceKey &key) = 0;
	virtual uint32_t GetResourceList(cIGZPersistResourceKeyList **ppResourceList, cIGZPersistResourceKeyFilter *filter) = 0;
	virtual uint32_t GetResourceListForType(cIGZPersistResourceKeyList **ppResourceList, uint32_t unknown1) = 0;
	virtual uint32_t GetAvailableResourceList(cIGZPersistResourceKeyList **ppResourceList, cIGZPersistResourceKeyFilter *filter) = 0;
	virtual uint32_t GetAvailableResourceListForType(cIGZPersistResourceKeyList **ppResourceList, uint32_t unknown1) = 0;
	virtual bool RegisterObjectFactory(uint32_t unknown1, uint32_t unknown2, cIGZPersistResourceFactory *factory) = 0;
	virtual bool UnregisterObjectFactory(cIGZPersistResourceFactory *factory) = 0;   // slot 20
	virtual bool FindObjectFactory(cIGZPersistResource *unknown1, cIGZPersistResourceFactory **unknown2) = 0;   // slot 23
	virtual bool FindObjectFactory(const cGZPersistResourceKey &key, cIGZPersistResourceFactory **unknown2) = 0;   // slot 22
	virtual bool FindObjectFactory(uint32_t unknown1, cIGZPersistResourceFactory **ppFactory) = 0;   // slot 21
	virtual uint32_t GetFactoryCount() = 0;
	virtual cIGZPersistResourceFactory *GetFactoryByIndex(uint32_t index) = 0;
	virtual bool RegisterDBSegment(cIGZPersistDBSegment &segment) = 0;
	virtual bool RegisterDBSegmentFront(cIGZPersistDBSegment &segment) = 0;
	virtual bool RegisterDBSegmentBack(cIGZPersistDBSegment &segment) = 0;
	virtual bool UnregisterDBSegment(cIGZPersistDBSegment &segment) = 0;
	virtual bool TestDBSegment(cIGZPersistDBSegment &segment) = 0;   // slot 30
	virtual bool FindDBSegment(const cGZPersistResourceKey &key, cIGZPersistDBSegment **ppSegment) = 0;   // slot 32
	virtual bool FindDBSegment(uint32_t unknown1, cIGZPersistDBSegment **ppSegment) = 0;   // slot 31
	virtual uint32_t GetSegmentCount() = 0;
	virtual cIGZPersistDBSegment *GetSegmentByIndex(uint32_t unknown1) = 0;
	virtual uint32_t EnumerateDBSegments(cIGZPersistDBSegment **unknown1, uint32_t *unknown2) = 0;   // slot 36
	virtual void EnumerateDBSegments(EnumerateDBSegmentsCallback *pCallback, cIGZPersistDBSegment *unknown2) = 0;   // slot 35
	virtual bool OpenDBRecord(const cGZPersistResourceKey &key, cIGZPersistDBRecord **unknown2, bool unknown3) = 0;
	virtual bool CloseDBRecord(const cGZPersistResourceKey &key, cIGZPersistDBRecord **unknown2) = 0;
	virtual bool AddCacheStrategy(cIGZPersistCacheStrategy *cacheStrategy) = 0;
	virtual bool RemoveCacheStrategy(cIGZPersistCacheStrategy *cacheStrategy) = 0;   // slot 40
	virtual bool IsGarbageCollectionActive() = 0;
	virtual void SetGarbageCollectionActive(bool value) = 0;
	virtual bool ForceGarbageCollection() = 0;
};

#endif
