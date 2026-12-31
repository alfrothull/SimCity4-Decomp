#include <list>
#include <new>
#include <stddef.h>
#include "cISC4Occupant.h"
#include "cIGZAllocatorService.h"
#include "cIGZFramework.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"
#include "cISC4OccupantManager.h"

cIGZFramework *RZGetFramework();
struct AllocHold_006B2760 { cIGZAllocatorService *p; ~AllocHold_006B2760(); };   // 0x411870
extern cIGZAllocatorService *gOccupantAllocService_006B2760;   // 0xB207E4

template <class T> class OccupantAlloc_006B2760
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef OccupantAlloc_006B2760<U> other; };
	OccupantAlloc_006B2760() {}
	OccupantAlloc_006B2760(const OccupantAlloc_006B2760 &) {}
	template <class U> OccupantAlloc_006B2760(const OccupantAlloc_006B2760<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	static cIGZAllocatorService *Service_006B2760()
	{
		if (gOccupantAllocService_006B2760 == 0)
		{
			AllocHold_006B2760 hold;
			hold.p = 0;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&hold.p);
			gOccupantAllocService_006B2760 = hold.p;
		}
		return gOccupantAllocService_006B2760;
	}
	T *allocate(size_type n, const void * = 0) { return (T *)Service_006B2760()->Allocate(n * sizeof(T)); }
	void deallocate(T *p, size_type) { Service_006B2760()->Deallocate(p); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const OccupantAlloc_006B2760<T> &, const OccupantAlloc_006B2760<U> &) { return true; }
template <class T, class U> inline bool operator!=(const OccupantAlloc_006B2760<T> &, const OccupantAlloc_006B2760<U> &) { return false; }

struct cIGZPersistDBSegment_006B2760;
struct cSaveRecord_006B2760
{
	int segment;
	int record;
	cIGZOStream *stream;
	int state;
	cSaveRecord_006B2760(cIGZPersistDBSegment_006B2760 *segment, uint32_t group, uint32_t type, int instance, int flags);   // 0x5D9F00
	~cSaveRecord_006B2760();   // 0x5D9D50
	bool IsOpen();    // 0x5D9670
};
struct cIFloraBase_006B2760 { virtual void vfn_0x0_006B2760(); };
struct cISC4Occupant_006B2760
{
	virtual void vfn_0x0_006B2760(); virtual void vfn_0x4_006B2760(); virtual unsigned char Release();
	virtual void vfn_0xc_006B2760(); virtual void vfn_0x10_006B2760(); virtual void vfn_0x14_006B2760(); virtual void vfn_0x18_006B2760(); virtual void vfn_0x1c_006B2760(); virtual void vfn_0x20_006B2760(); virtual void vfn_0x24_006B2760(); virtual void vfn_0x28_006B2760(); virtual void vfn_0x2c_006B2760(); virtual void vfn_0x30_006B2760(); virtual void vfn_0x34_006B2760(); virtual void vfn_0x38_006B2760(); virtual void vfn_0x3c_006B2760(); virtual void vfn_0x40_006B2760(); virtual void vfn_0x44_006B2760(); virtual void vfn_0x48_006B2760(); virtual void vfn_0x4c_006B2760(); virtual void vfn_0x50_006B2760(); virtual void vfn_0x54_006B2760(); virtual void vfn_0x58_006B2760(); virtual void vfn_0x5c_006B2760(); virtual void vfn_0x60_006B2760(); virtual void vfn_0x64_006B2760(); virtual void vfn_0x68_006B2760(); virtual void vfn_0x6c_006B2760(); virtual void vfn_0x70_006B2760();
	virtual void vfn_0x74(int value);
	virtual void vfn_0x78_006B2760();
	virtual void vfn_0x7c(int value);
};
struct cSC4FloraOccupant_006B2760 : cIFloraBase_006B2760, cISC4Occupant_006B2760, cIGZSerializable {};
typedef std::list<cISC4Occupant_006B2760 *, OccupantAlloc_006B2760<cISC4Occupant_006B2760 *> > OccupantList_006B2760;
struct cSC4FloraSimulator_006B2760
{
	char pad_0x0[0x14];
	cISC4OccupantManager *occupantManager;
	bool SaveObliterated(cIGZPersistDBSegment_006B2760 *segment);
};

#pragma code_seg(".text$006B2760")
bool cSC4FloraSimulator_006B2760::SaveObliterated(cIGZPersistDBSegment_006B2760 *segment)
{
	OccupantList_006B2760 occupants;
	occupantManager->GetOccupantsByOccupantManagerCells(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), 0, 0, 0x74758926, -1);
	uint32_t count = occupants.size();
	{
		cSaveRecord_006B2760 record(segment, 0xc9bb3fc6, 0xc9bb3fc7, 1, 0);
		if (record.IsOpen())
			record.stream->SetUint32(count);
	}
	OccupantList_006B2760::iterator end = occupants.end();
	OccupantList_006B2760::iterator it = occupants.begin();
	int instance = 0;
	for (; it != end; ++it, ++instance)
	{
		cISC4Occupant_006B2760 *occupant = *it;
		cSC4FloraOccupant_006B2760 *flora = static_cast<cSC4FloraOccupant_006B2760 *>(occupant);
		cSaveRecord_006B2760 record(segment, 0xc9bb3fc6, 0x4a664f83, instance, 0);
		if (record.IsOpen())
		{
			flora->vfn_0x7c(1);
			flora->Write(*record.stream);
			flora->vfn_0x74(1);
		}
		occupant->Release();
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
