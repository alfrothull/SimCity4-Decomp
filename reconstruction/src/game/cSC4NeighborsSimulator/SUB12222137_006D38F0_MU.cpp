#include <stddef.h>
#include <new>
#include <list>
#include "cRZString.h"
#include "cGZPersistResourceKey.h"
#include "cRZDate.h"
#include "cRZAutoRefCount.h"
#include "cIGZAllocatorService.h"
#include "cIGZFramework.h"
#include "cIGZMessageServer2.h"
#include "cIGZMessageTarget2.h"
#include "cIGZPersistResourceManager.h"
#include "cISC4App.h"
#include "cISC4City.h"
#include "cISC4NeighborConnection.h"
#include "cISC4NeighborDeal.h"
#include "cISC4NeighborsSimulator.h"
#include "cISC4Region.h"
#include "cISC4RegionalCity.h"
#include "cISC4Simulator.h"
#include "cISCPropertyHolder.h"
#include "cISCResExemplar.h"

// Same class as the shared cRZAutoRefCount.h, with the copy constructor that list nodes need.

cIGZFramework *RZGetFramework();
struct AllocatorServiceHold_006D38F0
{
	cIGZAllocatorService *p;
	~AllocatorServiceHold_006D38F0();   // 0x411870
};

// List allocator on the GZ allocator service; every node type has its own cached service pointer.
template <class T> class ListAlloc_006D38F0
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef ListAlloc_006D38F0<U> other; };
	ListAlloc_006D38F0() {}
	ListAlloc_006D38F0(const ListAlloc_006D38F0 &) {}
	template <class U> ListAlloc_006D38F0(const ListAlloc_006D38F0<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	static cIGZAllocatorService *Service_006D38F0()
	{
		if (sService == 0)
		{
			AllocatorServiceHold_006D38F0 hold;
			hold.p = 0;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&hold.p);
			sService = hold.p;
		}
		return sService;
	}
	T *allocate(size_type n, const void * = 0) { return (T *)Service_006D38F0()->Allocate(n * sizeof(T)); }
	void deallocate(T *p, size_type) { Service_006D38F0()->Deallocate(p); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }

	static cIGZAllocatorService *sService;
};
template <class T, class U> inline bool operator==(const ListAlloc_006D38F0<T> &, const ListAlloc_006D38F0<U> &) { return true; }
template <class T, class U> inline bool operator!=(const ListAlloc_006D38F0<T> &, const ListAlloc_006D38F0<U> &) { return false; }

class cIGZDate : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_006D38F0(); virtual void vfn_0x10_006D38F0(); virtual void vfn_0x14_006D38F0(); virtual void vfn_0x18_006D38F0();
	virtual void vfn_0x1C_006D38F0(); virtual void vfn_0x20_006D38F0(); virtual void vfn_0x24_006D38F0(); virtual void vfn_0x28_006D38F0();
	virtual void vfn_0x2C_006D38F0(); virtual void vfn_0x30_006D38F0(); virtual void vfn_0x34_006D38F0(); virtual void vfn_0x38_006D38F0();
	virtual void vfn_0x3C_006D38F0(); virtual void vfn_0x40_006D38F0(); virtual void vfn_0x44_006D38F0(); virtual void vfn_0x48_006D38F0();
	virtual void vfn_0x4C_006D38F0(); virtual void vfn_0x50_006D38F0(); virtual void vfn_0x54_006D38F0(); virtual void vfn_0x58_006D38F0();
	virtual void vfn_0x5C_006D38F0(); virtual void vfn_0x60_006D38F0(); virtual void vfn_0x64_006D38F0(); virtual void vfn_0x68_006D38F0();
	virtual void vfn_0x6C_006D38F0(); virtual void vfn_0x70_006D38F0(); virtual void vfn_0x74_006D38F0(); virtual void vfn_0x78_006D38F0();
	virtual void vfn_0x7C_006D38F0(); virtual void vfn_0x80_006D38F0(); virtual void vfn_0x84_006D38F0();
	virtual int32_t operator-(const cIGZDate &other) const;   // +0x88
	virtual int32_t operator+(int32_t days) const;   // +0x8C
};
class cGZDate_006D38F0 : public cRZDate, public cIGZDate
{
public:
	cGZDate_006D38F0();                        // 0x913177
	cGZDate_006D38F0(const cIGZDate &date);    // 0x912DFA
	cGZDate_006D38F0(uint32_t dateCode);       // 0x912E7B
	virtual ~cGZDate_006D38F0();               // 0x9128BF
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	uint32_t refCount;
};

typedef std::list<cRZAutoRefCount<cISC4NeighborDeal>, ListAlloc_006D38F0<cRZAutoRefCount<cISC4NeighborDeal> > > DealList_006D38F0;
typedef std::list<cRZAutoRefCount<cISC4RegionalCity>, ListAlloc_006D38F0<cRZAutoRefCount<cISC4RegionalCity> > > CityList_006D38F0;

class cISCProperty;
class cSC4DealCurve_006D38F0
{
public:
	void Load(cISCProperty *property);   // 0x5F4620
	int data[4];
};

extern cIGZPersistResourceManager *gResourceManager_006D38F0;   // 0xB43CA8
extern cISC4Simulator *gSimulator_006D38F0;                     // 0xB43D5C
extern cIGZMessageServer2 *gMessageServer_006D38F0;             // 0xB43CCC
extern cISC4City *gCity_006D38F0;                               // 0xB43CEC
extern cISC4App *gApp_006D38F0;                                 // 0xB43C94
extern bool gWasInitialized_006D38F0;                 // 0xB49B14

class cSC4NeighborsSimulator_006D38F0 : public cISC4NeighborsSimulator, public cIGZMessageTarget2
{
public:
	virtual bool Init();

	uint32_t refCount;                              // +0x08
	bool unknown_0x0c;
	bool isInitialized;                             // +0x0d
	uint32_t unknown_0x10;
	cISC4City *city;                                // +0x14
	cIGZMessageServer2 *messageServer;              // +0x18
	std::list<cISC4NeighborConnection *> connections;   // +0x1c
	DealList_006D38F0 deals;                                 // +0x20
	uint32_t unknown_0x24;
	cRZAutoRefCount<cISCResExemplar> tuning;        // +0x28
	cSC4DealCurve_006D38F0 dealCurve;                        // +0x2c
	bool unknown_0x3c;                              // +0x3c
	bool unknown_0x3d;                              // +0x3d
};

#pragma code_seg(".text$006D38F0")
bool cSC4NeighborsSimulator_006D38F0::Init()
{
	if (!isInitialized)
	{
		isInitialized = true;
		if (!tuning)
		{
			cIGZPersistResourceManager *resourceManager = gResourceManager_006D38F0;
			cGZPersistResourceKey key(0x6534284a, 0x7a4a8458, 0x6a469021);
			resourceManager->GetResource(key, 0xa52160f5, tuning.AsPPVoid(), 0, 0);
			if (tuning)
			{
				cISCProperty *curve = tuning->AsISCPropertyHolder()->GetProperty(0x0a469353);
				if (curve)
					dealCurve.Load(curve);
			}
		}
		if (!gWasInitialized_006D38F0)
			gWasInitialized_006D38F0 = true;
		cISC4Simulator *simulator = gSimulator_006D38F0;
		if (simulator)
		{
			cRZString name("cSC4NeighborsSimulator");
			simulator->AddAgent(this, 6, name, 2);
			simulator->AddAgent(this, 4, name, 2);
			simulator->AddAgent(this, 10, name, 2);
		}
		if (!messageServer)
		{
			messageServer = gMessageServer_006D38F0;
			messageServer->AddRef();
			messageServer->AddNotification(this, 0xaa7a014d);
			messageServer->AddNotification(this, 0x278e6003);
			messageServer->AddNotification(this, 0xea418d8f);
			messageServer->AddNotification(this, 0x6ac284f3);
			messageServer->AddNotification(this, 0x99ef1143);
			messageServer->AddNotification(this, 0x26d31ec5);
			messageServer->AddNotification(this, 0x26d31ec4);
		}
		if (!city)
		{
			city = gCity_006D38F0;
			city->AddRef();
		}

		cISC4RegionalCity *ownCity = gApp_006D38F0->GetRegionalCity();
		for (std::list<cISC4NeighborConnection *>::iterator it = connections.begin(); it != connections.end(); ++it)
			(*it)->Repair(ownCity);

		CityList_006D38F0 cities;
		GetAdjacentCities(reinterpret_cast<std::list<cRZAutoRefCount<cISC4RegionalCity> > &>(cities), false);
		while (!cities.empty())
		{
			cRZAutoRefCount<cISC4RegionalCity> neighbor = cities.back();
			int32_t x, z;
			neighbor->GetPosition(x, z);
			cRZAutoRefCount<cISC4RegionalCity> *regionCity = gApp_006D38F0->GetRegion()->GetCity(x, z);
			if (regionCity && *regionCity)
				gApp_006D38F0->GetRegion()->ReloadCity(regionCity);
			cities.pop_back();
		}
		cities.clear();
		GetAdjacentCities(reinterpret_cast<std::list<cRZAutoRefCount<cISC4RegionalCity> > &>(cities), false);
		cISC4RegionalCity *currentCity = gApp_006D38F0->GetRegionalCity();
		currentCity->UpdateLocalDeals();
		deals.clear();
		while (!cities.empty())
		{
			cISC4RegionalCity *neighbor = cities.back();
			if (neighbor && neighbor != currentCity)
			{
				DealList_006D38F0 neighborDeals;
				neighbor->UpdateLocalDeals();
				neighbor->GetLocalDeals(reinterpret_cast<std::list<cISC4NeighborDeal *> &>(neighborDeals));
				while (!neighborDeals.empty())
				{
					cISC4NeighborDeal *source = neighborDeals.back();
					cRZAutoRefCount<cISC4NeighborDeal> deal;
					if (source->Clone(deal.AsPPObj(), false) && deal && deal->GetCityOnOtherSideOfConnection())
					{
						deal->SetFlags(0x80, false);
						deals.push_back(deal);
						cGZDate_006D38F0 startDate;
						cGZDate_006D38F0 currentDate;
						cGZDate_006D38F0 expirationDate;
						cGZDate_006D38F0 suspensionDate;
						cGZDate_006D38F0 today_006D38F0(*gSimulator_006D38F0->GetSimDate());
						deal->GetCurrentDate(currentDate);
						deal->GetStartDate(startDate);
						deal->GetExpirationDate(expirationDate);
						deal->GetSuspensionDate(suspensionDate);
						int32_t days = today_006D38F0 - currentDate;
						deal->SetCurrentDate(cGZDate_006D38F0(currentDate + days));
						deal->SetStartDate(cGZDate_006D38F0(startDate + days));
						deal->SetExpirationDate(cGZDate_006D38F0(expirationDate + days));
						deal->SetSuspensionDate(cGZDate_006D38F0(suspensionDate + days));
					}
					neighborDeals.pop_back();
				}
			}
			cities.pop_back();
		}

		{
			CityList_006D38F0 neighbors;
			GetAdjacentCities(reinterpret_cast<std::list<cRZAutoRefCount<cISC4RegionalCity> > &>(neighbors), false);
			cISC4RegionalCity *regionalCity = gApp_006D38F0->GetRegionalCity();
			while (!neighbors.empty())
			{
				cISC4RegionalCity *neighbor = neighbors.back();
				if (neighbor)
				{
					neighbor->SetLocalDeals(reinterpret_cast<std::list<cISC4NeighborDeal *> &>(deals));
					neighbor->UpdateImportExport();
				}
				neighbors.pop_back();
			}
			regionalCity->SetLocalDeals(reinterpret_cast<std::list<cISC4NeighborDeal *> &>(deals));
			regionalCity->UpdateImportExport();
			unknown_0x3c = false;
			unknown_0x3d = false;
		}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
