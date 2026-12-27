#include <list>
#include <stddef.h>
#include <new>
typedef unsigned int uint32_t;
#define VFN4_00495D90(a) virtual void vfn_##a##0(); virtual void vfn_##a##4(); virtual void vfn_##a##8(); virtual void vfn_##a##c();

class cIGZCOM
{
public:
	VFN4_00495D90(0x0)
	virtual void vfn_0x10_00495D90();
	virtual int GetClassObject(uint32_t classID, uint32_t interfaceID, void *object);
};
class cIGZAllocatorService_00495D90
{
public:
	virtual void vfn_0x0_00495D90(); virtual void vfn_0x4_00495D90(); virtual void vfn_0x8_00495D90();
	virtual void *Allocate(int size);
	virtual void Deallocate(void *memory);
};
struct cAllocatorServicePtr_00495D90
{
	cIGZAllocatorService_00495D90 *service;
	~cAllocatorServicePtr_00495D90();                                                  // 0x00411870
};
cIGZCOM *__cdecl GetSrv_8793EC_00495D90();
extern cIGZAllocatorService_00495D90 *DAT_00b207e4_00495D90;
inline cIGZAllocatorService_00495D90 *GetAllocatorService_00495D90()
{
	if (DAT_00b207e4_00495D90 == 0)
	{
		cAllocatorServicePtr_00495D90 holder;
		holder.service = DAT_00b207e4_00495D90;
		cIGZCOM *com = GetSrv_8793EC_00495D90();
		if (com != 0)
			com->GetClassObject(0x3ae4bea3, 0x3ae4beab, &holder);
		DAT_00b207e4_00495D90 = holder.service;
	}
	return DAT_00b207e4_00495D90;
}
template <class T> class cGZAllocator_00495D90
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef cGZAllocator_00495D90<U> other; };
	cGZAllocator_00495D90() {}
	cGZAllocator_00495D90(const cGZAllocator_00495D90 &) {}
	template <class U> cGZAllocator_00495D90(const cGZAllocator_00495D90<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	T *allocate(size_type n, const void * = 0) { return static_cast<T *>(GetAllocatorService_00495D90()->Allocate(n * sizeof(T))); }
	void deallocate(T *p, size_type) { GetAllocatorService_00495D90()->Deallocate(p); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const cGZAllocator_00495D90<T> &, const cGZAllocator_00495D90<U> &) { return true; }
template <class T, class U> inline bool operator!=(const cGZAllocator_00495D90<T> &, const cGZAllocator_00495D90<U> &) { return false; }

class cISC4Occupant_00495D90
{
public:
	virtual bool QueryInterface(uint32_t interfaceID, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
struct OccupantList_00495D90 : std::list<cISC4Occupant_00495D90 *, cGZAllocator_00495D90<cISC4Occupant_00495D90 *> >
{
	~OccupantList_00495D90();                                                          // 0x00413FE0
};
struct cCellPoint_00495D90 { int x, z; };
struct cCellRect_00495D90 { int left, top, right, bottom; };

class cISC4OccupantManager_00495D90
{
public:
	VFN4_00495D90(0x0) VFN4_00495D90(0x1) VFN4_00495D90(0x2) VFN4_00495D90(0x3) VFN4_00495D90(0x4) VFN4_00495D90(0x5) VFN4_00495D90(0x6) VFN4_00495D90(0x7) VFN4_00495D90(0x8)
	virtual void vfn_0x90_00495D90(); virtual void vfn_0x94_00495D90();
	virtual void GetOccupants(OccupantList_00495D90 *occupants, cCellPoint_00495D90 *from, cCellPoint_00495D90 *to, int filter, int flags);
};
class cSC4ModelBackgroundLoader_00495D90
{
public:
	int Start(int rotation, int zoom, cCellRect_00495D90 *cells, cCellPoint_00495D90 *center);  // 0x0048DAE0
};

class cSC4ModelMaker_00495D90
{
public:
	void LoadVisibleModels();
private:
	void RefocusBackgroundLoader_00495D90();                                           // 0x0048EAE0
	void ChangeOccupantModel_00495D90(cISC4Occupant_00495D90 *occupant, int rotation, int zoom);   // 0x00495430

	char pad_0x00[0x54];
	cISC4OccupantManager_00495D90 *occupants;                      // +0x54
	int field_0x58;
	int occupantFilter;                                   // +0x5c
	char pad_0x60[0x2c];
	cCellRect_00495D90 visibleCells;                               // +0x8c
	cCellPoint_00495D90 center;                                    // +0x9c
	bool loading;                                         // +0xa4
	cCellPoint_00495D90 lastCenter;                                // +0xa8
	char pad_0xb0[8];
	bool useBackgroundLoader;                             // +0xb8
	cSC4ModelBackgroundLoader_00495D90 *loader;                    // +0xbc
	bool loaderDisabled;                                  // +0xc0
	bool field_0xc1;
	bool zoomOrRotationChanged;                           // +0xc2
	bool field_0xc3;
	char pad_0xc4[0x48];
	int rotation;                                         // +0x10c
	int zoom;                                             // +0x110
};

#pragma code_seg(".text$00495D90")
void cSC4ModelMaker_00495D90::LoadVisibleModels()
{
	if (field_0xc3)
		return;
	zoomOrRotationChanged = true;
	if (useBackgroundLoader && !loaderDisabled)
	{
		if (loading)
		{
			RefocusBackgroundLoader_00495D90();
			return;
		}
		loader->Start(rotation, zoom, &visibleCells, &center);
		lastCenter = center;
		loading = true;
		return;
	}
	OccupantList_00495D90 visible;
	cCellPoint_00495D90 from;
	from.x = visibleCells.left;
	from.z = visibleCells.top;
	cCellPoint_00495D90 to;
	to.x = visibleCells.right;
	to.z = visibleCells.bottom;
	occupants->GetOccupants(&visible, &from, &to, occupantFilter, -1);
	if (!visible.empty())
	{
		OccupantList_00495D90::iterator end = visible.end();
		for (OccupantList_00495D90::iterator it = visible.begin(); it != end; ++it)
		{
			cISC4Occupant_00495D90 *occupant = *it;
			ChangeOccupantModel_00495D90(occupant, rotation, zoom);
			occupant->Release();
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
