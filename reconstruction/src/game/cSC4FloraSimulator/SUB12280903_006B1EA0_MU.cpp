#include <list>
#include <map>
#include <new>
#include <stddef.h>
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cIGZAllocatorService.h"
#include "cIGZFramework.h"
#include "cISC4FloraOccupant.h"

struct cCellRect_006B1EA0 { int left; int top; int right; int bottom; };

cIGZFramework *RZGetFramework();
struct AllocHold_006B1EA0 { cIGZAllocatorService *p; ~AllocHold_006B1EA0(); };   // 0x411870
extern cIGZAllocatorService *DAT_00b207e4_006B1EA0;   // 0xB207E4

template <class T> class ListAlloc_006B1EA0
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef ListAlloc_006B1EA0<U> other; };
	ListAlloc_006B1EA0() {}
	ListAlloc_006B1EA0(const ListAlloc_006B1EA0 &) {}
	template <class U> ListAlloc_006B1EA0(const ListAlloc_006B1EA0<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	static cIGZAllocatorService *Service()
	{
		if (DAT_00b207e4_006B1EA0 == 0)
		{
			AllocHold_006B1EA0 hold;
			hold.p = 0;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&hold.p);
			DAT_00b207e4_006B1EA0 = hold.p;
		}
		return DAT_00b207e4_006B1EA0;
	}
	T *allocate(size_type n, const void * = 0) { return (T *)Service()->Allocate(n * sizeof(T)); }
	void deallocate(T *p, size_type) { Service()->Deallocate(p); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const ListAlloc_006B1EA0<T> &, const ListAlloc_006B1EA0<U> &) { return true; }
template <class T, class U> inline bool operator!=(const ListAlloc_006B1EA0<T> &, const ListAlloc_006B1EA0<U> &) { return false; }

struct cSC4StaticFloraData;

class cISC4Occupant
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void SetPosition(const cS3DVector3 *position);
	virtual void GetBoundingBox(cS3DVector3 *low, cS3DVector3 *high);
	virtual void GetBoundingCityCells(cCellRect_006B1EA0 *cells);
};

class cSC4FloraOccupant_006B1EA0 : public cISC4FloraOccupant, public cISC4Occupant
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cISC4Occupant *AsOccupant();
	virtual uint32_t GetFloraType();
	virtual void SetFloraType(uint32_t);
	virtual uint32_t GetBirthDate();
	virtual void SetBirthDate(uint32_t);
	virtual uint32_t GetLastSeedingDate();
	virtual void SetLastSeedingDate(uint32_t);
	virtual int32_t GetState();
	virtual bool SetState(int32_t);
	virtual uint32_t GetOrientation();
	virtual bool SetOrientation(uint32_t);
	virtual bool SetStaticFloraData(cSC4StaticFloraData *);
	static void *operator new(size_t size);	// 0x472960
	cSC4FloraOccupant_006B1EA0();	// 0x472B30
private:
	char pad_0x08[0x5c - 8];
};

typedef std::list<cISC4Occupant *, ListAlloc_006B1EA0<cISC4Occupant *> > OccupantList_006B1EA0;

class cISC4OccupantManager_006B1EA0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void RemoveOccupant(cISC4Occupant *occupant, int flag1, int flag2);
	virtual void vfn_0x58();
	virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual void vfn_0x64();
	virtual void vfn_0x68();
	virtual void vfn_0x6c();
	virtual void vfn_0x70();
	virtual void vfn_0x74();
	virtual void vfn_0x78();
	virtual void vfn_0x7c();
	virtual void vfn_0x80();
	virtual void vfn_0x84();
	virtual void vfn_0x88();
	virtual void vfn_0x8c();
	virtual void vfn_0x90();
	virtual void GetOccupants(OccupantList_006B1EA0 *out, const cS3DVector3 *low, const cS3DVector3 *high, uint32_t type, int flags);
};
class cISC4Simulator_006B1EA0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual uint32_t GetSimDateNumber();
};
class cISTETerrain_006B1EA0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual float GetAltitude(float x, float z);
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual void vfn_0x58();
	virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual void vfn_0x64();
	virtual void vfn_0x68();
	virtual void vfn_0x6c();
	virtual void vfn_0x70();
	virtual float GetSeaLevel();
};
class cISC4SurfaceMap_006B1EA0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual float GetHeight(float x, float z, int flag);
};

class cRZRandom_006B1EA0
{
public:
	int RandomSint32RangeUniform(int low, int high);
private:
	uint32_t seed;
};

struct cSC4StaticFloraData
{
	uint32_t type;
	uint32_t nextType;
	uint32_t field_0x08;
	bool inWater;
	char pad_0x0d[0x48 - 0xd];
	float radius;
	float height;
};
extern std::map<uint32_t, cSC4StaticFloraData *> DAT_00b49050_006B1EA0;	// flora data by type

class cSC4FloraSimulator_006B1EA0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual cSC4StaticFloraData *GetStaticFloraData(uint32_t type) { std::map<uint32_t, cSC4StaticFloraData *>::iterator it = DAT_00b49050_006B1EA0.find(type); return it != DAT_00b49050_006B1EA0.end() ? it->second : 0; }
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual bool IsFloraTypeValid(uint32_t type);
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual bool LocationIsOKForNewFlora(uint32_t type, float x, float z, cISC4Occupant *replaced);
	virtual uint32_t GetBestFloraTypeForLocation(float x, float z, uint32_t *family);
	virtual cISC4Occupant *AddNewFloraOccupant(uint32_t type, cS3DVector3 *position, bool force);
	virtual bool InsertFloraOccupant(cISC4Occupant *occupant);
	uint32_t GetMergedType(uint32_t type1, uint32_t type2);	// 0x6B0DA0

	char pad_0x04[0x10];
	cISC4OccupantManager_006B1EA0 *mOccupantManager;
	int field_0x18;
	cISC4Simulator_006B1EA0 *mSimulator;
	cISTETerrain_006B1EA0 *mTerrain;
	cISC4SurfaceMap_006B1EA0 *mSurfaceMap;
	char pad_0x28[0x88 - 0x28];
	cRZRandom_006B1EA0 mRandom;
};

#pragma code_seg(".text$006B1EA0")
cISC4Occupant *cSC4FloraSimulator_006B1EA0::AddNewFloraOccupant(uint32_t type, cS3DVector3 *position, bool force)
{
	cISC4Occupant *result = 0;
	cS3DVector3 &location = *position;
	if (!IsFloraTypeValid(type) && type != 0)
		goto done;	// the binary has a single return that reads the result variable
	if (type == 0)
	{
		uint32_t family;	// not used
		type = GetBestFloraTypeForLocation(location.x, location.z, &family);
		if (type == 0)
			goto done;
	}
	if (!force)
	{
		// merges with the flora around the position as long as a larger type comes out of it
		std::map<uint32_t, cSC4StaticFloraData *>::iterator entry;
		while ((entry = DAT_00b49050_006B1EA0.find(type)) != DAT_00b49050_006B1EA0.end())
		{
			cSC4StaticFloraData *data = entry->second;
			OccupantList_006B1EA0 occupants;
			int count = 1;
			float altitude = mTerrain->GetAltitude(location.x, location.z);
			cS3DVector3 low;
			cS3DVector3 high;
			low.x = location.x - data->radius;
			low.y = altitude - data->height;
			low.z = location.z - data->radius;
			high.x = location.x + data->radius;
			high.y = altitude + data->height;
			high.z = location.z + data->radius;
			mOccupantManager->GetOccupants(&occupants, &low, &high, 0x74758926, -1);
			OccupantList_006B1EA0::iterator it = occupants.begin();
			OccupantList_006B1EA0::iterator end = occupants.end();
			// twice the centre, as the sum of the corners below
			location.x *= 2.0f;
			location.y *= 2.0f;
			location.z *= 2.0f;
			for (; it != end; ++it)
			{
				cISC4Occupant *occupant = *it;
				cRZAutoRefCount<cISC4FloraOccupant> flora;
				if (occupant->QueryInterface(0xc83dd057, flora.AsPPVoid()))
				{
					uint32_t neighbourType = flora->GetFloraType();	// called before the first argument is pushed
					uint32_t mergedType = GetMergedType(neighbourType, type);
					if (mergedType != 0)
					{
						occupant->GetBoundingBox(&low, &high);
						float scale = 0.5f / (count + 1);
						float sumX = location.x + (high.x + low.x);
						float sumZ = location.z + (high.z + low.z);
						if (LocationIsOKForNewFlora(mergedType, sumX * scale, sumZ * scale, occupant))
						{
							mOccupantManager->RemoveOccupant(occupant, 1, 0);
							location.x = sumX;
							location.z = sumZ;
							type = mergedType;
							count++;
						}
					}
				}
				occupant->Release();
			}
			float scale = 0.5f / count;
			location.x *= scale;
			location.y = -1.0f;
			location.z *= scale;
			if (count <= 1)
				break;
		}
		if (!LocationIsOKForNewFlora(type, location.x, location.z, 0))
			goto done;
	}
	cSC4FloraOccupant_006B1EA0 *flora;
	flora = new cSC4FloraOccupant_006B1EA0;
	static_cast<cISC4FloraOccupant *>(flora)->AddRef();
	flora->SetFloraType(type);
	flora->SetOrientation(mRandom.RandomSint32RangeUniform(0, 4));
	if (location.y <= 0.0f)
	{
		float seaLevel = mTerrain->GetSeaLevel();
		cSC4StaticFloraData *data = cSC4FloraSimulator_006B1EA0::GetStaticFloraData(type);
		location.y = mSurfaceMap->GetHeight(location.x, location.z, 0);
		if (!data->inWater && location.y < seaLevel)
			location.y = seaLevel;
	}
	if (location.y >= 0.0f)
	{
		std::map<uint32_t, cSC4StaticFloraData *>::iterator entry = DAT_00b49050_006B1EA0.find(type);
		if (entry != DAT_00b49050_006B1EA0.end())
			flora->SetStaticFloraData(entry->second);
		flora->SetPosition(position);
		flora->SetBirthDate(mSimulator->GetSimDateNumber());
		flora->SetLastSeedingDate(flora->GetBirthDate());
		flora->Init();
		if (InsertFloraOccupant(flora))
		{
			result = flora->AsOccupant();
			if (result)
			{
				cCellRect_006B1EA0 cells;
				result->GetBoundingCityCells(&cells);
			}
		}
	}
	static_cast<cISC4FloraOccupant *>(flora)->Release();
done:
	return result;
}
#pragma code_seg()
// submitted: alfrothull; model Claude Opus 5.6
