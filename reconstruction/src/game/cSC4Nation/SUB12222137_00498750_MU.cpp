// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <list>
#include <string>
#include <vector>
#include "gzcom.h"

// Smart pointer that releases a GZCOM interface when it goes out of scope.
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZAllocatorService.h"
#include "cIGZFramework.h"
#include "cIGZLanguageManager.h"
#include "cIGZMessageServer2.h"

cIGZFramework *RZGetFramework();
struct AllocHold_00498750 { cIGZAllocatorService *p; ~AllocHold_00498750(); };   // 0x411870
extern cIGZAllocatorService *gListAllocService_00498750;   // 0xB207E0

template <class T> class ListAlloc_00498750
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef ListAlloc_00498750<U> other; };
	ListAlloc_00498750() {}
	ListAlloc_00498750(const ListAlloc_00498750 &) {}
	template <class U> ListAlloc_00498750(const ListAlloc_00498750<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	static cIGZAllocatorService *Service_00498750()
	{
		if (gListAllocService_00498750 == 0)
		{
			AllocHold_00498750 hold;
			hold.p = 0;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&hold.p);
			gListAllocService_00498750 = hold.p;
		}
		return gListAllocService_00498750;
	}
	T *allocate(size_type n, const void * = 0) { return (T *)Service_00498750()->Allocate(n * sizeof(T)); }
	void deallocate(T *p, size_type) { Service_00498750()->Deallocate(p); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const ListAlloc_00498750<T> &, const ListAlloc_00498750<U> &) { return true; }
template <class T, class U> inline bool operator!=(const ListAlloc_00498750<T> &, const ListAlloc_00498750<U> &) { return false; }

class cISC4City_00498750
{
public:
	virtual void vfn_0x00_00498750(); virtual void vfn_0x04_00498750(); virtual void vfn_0x08_00498750(); virtual void vfn_0x0c_00498750(); virtual void vfn_0x10_00498750(); virtual void vfn_0x14_00498750();
	virtual void vfn_0x18_00498750(); virtual void vfn_0x1c_00498750(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28_00498750(); virtual void vfn_0x2c_00498750();
	virtual void vfn_0x30_00498750(); virtual void vfn_0x34_00498750(); virtual void vfn_0x38_00498750(); virtual void vfn_0x3c_00498750(); virtual void vfn_0x40_00498750(); virtual void vfn_0x44_00498750();
	virtual void vfn_0x48_00498750(); virtual void vfn_0x4c_00498750(); virtual void vfn_0x50_00498750(); virtual void vfn_0x54_00498750(); virtual void vfn_0x58_00498750(); virtual void vfn_0x5c_00498750();
	virtual void vfn_0x60_00498750(); virtual void vfn_0x64_00498750(); virtual void vfn_0x68_00498750(); virtual void vfn_0x6c_00498750(); virtual void vfn_0x70_00498750(); virtual void vfn_0x74_00498750();
	virtual void vfn_0x78_00498750(); virtual void vfn_0x7c_00498750(); virtual void vfn_0x80_00498750(); virtual void vfn_0x84_00498750(); virtual void vfn_0x88_00498750(); virtual void vfn_0x8c_00498750();
	virtual void vfn_0x90_00498750(); virtual void vfn_0x94_00498750(); virtual void vfn_0x98_00498750(); virtual void vfn_0x9c_00498750(); virtual void vfn_0xa0_00498750(); virtual void vfn_0xa4_00498750();
	virtual void vfn_0xa8_00498750(); virtual void vfn_0xac_00498750(); virtual void vfn_0xb0_00498750(); virtual void vfn_0xb4_00498750(); virtual void vfn_0xb8_00498750(); virtual void vfn_0xbc_00498750();
	virtual void vfn_0xc0_00498750(); virtual void vfn_0xc4_00498750(); virtual void vfn_0xc8(); virtual void vfn_0xcc_00498750(); virtual void vfn_0xd0_00498750(); virtual void vfn_0xd4_00498750();
	virtual void vfn_0xd8_00498750(); virtual void vfn_0xdc_00498750(); virtual void vfn_0xe0_00498750(); virtual void vfn_0xe4_00498750(); virtual void vfn_0xe8_00498750(); virtual void vfn_0xec_00498750();
	virtual void vfn_0xf0_00498750(); virtual void vfn_0xf4_00498750(); virtual void vfn_0xf8_00498750(); virtual void vfn_0xfc_00498750(); virtual void vfn_0x100_00498750();
	virtual int GetCityNumber();   // +0x104
};
typedef std::list<cISC4City_00498750 *, ListAlloc_00498750<cISC4City_00498750 *> > tCityList_00498750;
class cISC4Region_00498750 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00498750(); virtual void vfn_0x10_00498750();
	virtual cIGZString *GetDirectoryName();   // +0x14
	virtual void vfn_0x18_00498750(); virtual void vfn_0x1c_00498750();
	virtual bool vfn_0x20();   // +0x20
	virtual void vfn_0x24();   // +0x24
	virtual void vfn_0x28_00498750(); virtual void vfn_0x2c_00498750(); virtual void vfn_0x30_00498750(); virtual void vfn_0x34_00498750(); virtual void vfn_0x38_00498750(); virtual void vfn_0x3c_00498750();
	virtual void vfn_0x40_00498750();
	virtual void GetAllCities(tCityList_00498750 &cities);   // +0x44
};
class cSC4TutorialRegistry_00498750
{
public:
	cRZString GetDefDir(long language);   // 0x004B6F60
};
class cISC4App_00498750
{
public:
	virtual void vfn_0x00_00498750(); virtual void vfn_0x04_00498750(); virtual void vfn_0x08_00498750(); virtual void vfn_0x0c_00498750(); virtual void vfn_0x10_00498750(); virtual void vfn_0x14_00498750();
	virtual void vfn_0x18_00498750(); virtual void vfn_0x1c_00498750(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28_00498750(); virtual void vfn_0x2c_00498750();
	virtual void vfn_0x30_00498750(); virtual void vfn_0x34_00498750(); virtual void vfn_0x38_00498750(); virtual void vfn_0x3c_00498750(); virtual void vfn_0x40_00498750(); virtual void vfn_0x44_00498750();
	virtual void vfn_0x48_00498750(); virtual void vfn_0x4c_00498750(); virtual void vfn_0x50_00498750(); virtual void vfn_0x54_00498750(); virtual void vfn_0x58_00498750(); virtual void vfn_0x5c_00498750();
	virtual void vfn_0x60_00498750(); virtual void vfn_0x64_00498750(); virtual void vfn_0x68_00498750(); virtual void vfn_0x6c_00498750(); virtual void vfn_0x70_00498750(); virtual void vfn_0x74_00498750();
	virtual void vfn_0x78_00498750(); virtual void vfn_0x7c_00498750(); virtual void vfn_0x80_00498750(); virtual void vfn_0x84_00498750(); virtual void vfn_0x88_00498750(); virtual void vfn_0x8c_00498750();
	virtual void vfn_0x90_00498750(); virtual void vfn_0x94_00498750(); virtual void vfn_0x98_00498750(); virtual void vfn_0x9c_00498750(); virtual void vfn_0xa0_00498750(); virtual void vfn_0xa4_00498750();
	virtual void vfn_0xa8_00498750(); virtual void vfn_0xac_00498750(); virtual void vfn_0xb0_00498750(); virtual void vfn_0xb4_00498750(); virtual void vfn_0xb8_00498750(); virtual void vfn_0xbc_00498750();
	virtual void vfn_0xc0_00498750();
	virtual cSC4TutorialRegistry_00498750 *GetTutorialRegistry();   // +0xc4
	virtual bool vfn_0xc8();   // +0xc8
};
class cIGZMessageTarget2
{
public:
	virtual void vfn_0x00_00498750();
};
extern cISC4App_00498750 *DAT_00b43c94_00498750;
extern cIGZLanguageManager *DAT_00b43c98_00498750;
extern cIGZMessageServer2 *DAT_00b43ccc_00498750;

void StaticInit_498160_00498750();
cISC4Region_00498750 *CreateDefaultRegion_00498750();   // 0x004A6AC0

class cISC4Nation_00498750
{
public:
	virtual void vfn_0x00_00498750(); virtual void vfn_0x04_00498750(); virtual void vfn_0x08_00498750();
	virtual bool Init();   // +0x0c
	virtual void vfn_0x10_00498750(); virtual void vfn_0x14_00498750(); virtual void vfn_0x18_00498750(); virtual void vfn_0x1c_00498750(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual bool GetIndexOfCurrentRegionSettingInPreferences_00498750(int *index);   // +0x28
	virtual void vfn_0x2c_00498750(); virtual void vfn_0x30_00498750(); virtual void vfn_0x34_00498750();
	virtual void ResetTutorialCities_00498750();   // +0x38
};
class cIGZSerializable_00498750
{
public:
	virtual void vfn_0x00_00498750();
};

class cSC4Nation_00498750 : public cISC4Nation_00498750, public cIGZMessageTarget2, public cIGZSerializable_00498750
{
public:
	virtual bool Init();
	void ReadRegionTunables_00498750();   // 0x00497B90
	bool LoadRegions_00498750();          // 0x00497CF0
	bool LoadTutorialRegions_00498750();  // 0x004985A0

	bool mInitialized;                                    // +0x0c
	char pad_0x10[4];
	std::vector<cRZAutoRefCount<cISC4Region_00498750> > mRegions;  // +0x14
	int mActiveRegion;                                    // +0x20
};

#pragma code_seg(".text$00498750")
bool cSC4Nation_00498750::Init()
{
	if (!mInitialized)
	{
		mInitialized = true;
		StaticInit_498160_00498750();
		ReadRegionTunables_00498750();
		mRegions.clear();
		if (!LoadRegions_00498750() && !LoadTutorialRegions_00498750())
			mRegions.push_back(cRZAutoRefCount<cISC4Region_00498750>(CreateDefaultRegion_00498750()));
		int count = mRegions.size();
		cSC4TutorialRegistry_00498750 *registry = DAT_00b43c94_00498750->GetTutorialRegistry();
		cRZString defaultName_00498750(registry->GetDefDir(DAT_00b43c98_00498750->GetCurrentLanguage()));
		mActiveRegion = -1;
		int index;
		if (GetIndexOfCurrentRegionSettingInPreferences_00498750(&index))
			mActiveRegion = index;
		else
		{
			// regions with at least one established city
			std::list<int> candidates;
			for (int i = 0; i < count; ++i)
			{
				if (mActiveRegion < 0)
					mActiveRegion = i;
				if (mRegions[i]->vfn_0x20())
				{
					tCityList_00498750 cities;
					mRegions[i]->GetAllCities(cities);
					// the end iterator has its own slot (esp+0x30) and is not read again in the loop
					for (tCityList_00498750::iterator it = cities.begin(), last = cities.end(); it != last; ++it)
					{
						if ((*it)->GetCityNumber() != -1)
						{
							candidates.push_back(i);
							break;
						}
					}
					mRegions[i]->vfn_0x24();
				}
			}
			while (!candidates.empty())
			{
				int region = candidates.front();
				candidates.pop_front();
				cIGZString *regionName = mRegions[region]->GetDirectoryName();
				cRZString name(regionName->Data(), regionName->Strlen());
				name.MakeLower();
				if (defaultName_00498750 == name)
				{
					mActiveRegion = region;
					break;
				}
			}
		}
		bool noActiveRegion = mActiveRegion < 0 || !mRegions[mActiveRegion]->vfn_0x20();
		cIGZMessageServer2 *messageServer = DAT_00b43ccc_00498750;
		if (messageServer)
		{
			messageServer->AddNotification(this, 0x26d31ec1);
			messageServer->AddNotification(this, 0x26d31ec2);
			messageServer->AddNotification(this, 0xac3b3fa6);
		}
		bool found = false;
		if (!noActiveRegion)
		{
			for (int i = 0, regionCount = mRegions.size(); i < regionCount && !found; ++i)
			{
				cIGZString *regionName = mRegions[i]->GetDirectoryName();
				cRZString name(regionName->Data(), regionName->Strlen());
				name.MakeLower();
				found = defaultName_00498750 == name;
			}
		}
		if (noActiveRegion || (!found && DAT_00b43c94_00498750->vfn_0xc8()))
			ResetTutorialCities_00498750();
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
