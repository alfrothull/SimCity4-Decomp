#include <list>
#include <stddef.h>
#include <new>
#include "cIGZAllocatorService.h"
#include "cIGZFramework.h"
#include "cISC4City.h"

cIGZFramework *__cdecl RZGetFramework();
struct cAllocatorRef_006EDB40 { cIGZAllocatorService *p; ~cAllocatorRef_006EDB40(); };   // dtor 0x411870
extern cIGZAllocatorService *DAT_00b207dc_006EDB40;
__forceinline cIGZAllocatorService *GetAllocator_006EDB40()
{
    if (DAT_00b207dc_006EDB40 == 0) {
        cAllocatorRef_006EDB40 ref;
        ref.p = DAT_00b207dc_006EDB40;
        cIGZFramework *fw = RZGetFramework();
        if (fw != 0)
            fw->GetSystemService(0x3ae4bea3, 0x3ae4beab, reinterpret_cast<void **>(&ref));
        DAT_00b207dc_006EDB40 = ref.p;
    }
    return DAT_00b207dc_006EDB40;
}
template <class T> class cGZAllocator_006EDB40
{
public:
    typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
    typedef T &reference; typedef const T &const_reference;
    typedef size_t size_type; typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef cGZAllocator_006EDB40<U> other; };
    cGZAllocator_006EDB40() {}
    cGZAllocator_006EDB40(const cGZAllocator_006EDB40 &) {}
    template <class U> cGZAllocator_006EDB40(const cGZAllocator_006EDB40<U> &) {}
    pointer address(reference x) const { return &x; }
    const_pointer address(const_reference x) const { return &x; }
    T *allocate(size_type n, const void * = 0) { return (T *)GetAllocator_006EDB40()->Allocate(n * sizeof(T)); }
    void deallocate(T *p, size_type) { GetAllocator_006EDB40()->Deallocate(p); }
    size_type max_size() const { return 0x0fffffff; }
    void construct(T *p, const T &v) { new (p) T(v); }
    void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const cGZAllocator_006EDB40<T> &, const cGZAllocator_006EDB40<U> &) { return true; }
template <class T, class U> inline bool operator!=(const cGZAllocator_006EDB40<T> &, const cGZAllocator_006EDB40<U> &) { return false; }

class cISC4Occupant
{
public:
    virtual bool QueryInterface(unsigned riid, void **obj);
    virtual unsigned AddRef();
    virtual unsigned Release();
    virtual void vfn_0x0c_006EDB40(); virtual void vfn_0x10_006EDB40(); virtual void vfn_0x14_006EDB40();
    virtual bool GetCellPosition(int *x, int *z);   // +0x18
    virtual void vfn_0x1c_006EDB40(); virtual void vfn_0x20_006EDB40(); virtual void vfn_0x24_006EDB40(); virtual void vfn_0x28_006EDB40(); virtual void vfn_0x2c_006EDB40();
    virtual void SetPowered(bool on);              // +0x30
};
typedef std::list<cISC4Occupant *, cGZAllocator_006EDB40<cISC4Occupant *> > OccupantList_006EDB40;

class cISC4OccupantManager
{
public:
    virtual void vfn_0x00_006EDB40(); virtual void vfn_0x04_006EDB40(); virtual void vfn_0x08_006EDB40(); virtual void vfn_0x0c_006EDB40();
    virtual void vfn_0x10_006EDB40(); virtual void vfn_0x14_006EDB40(); virtual void vfn_0x18_006EDB40(); virtual void vfn_0x1c_006EDB40();
    virtual void vfn_0x20_006EDB40(); virtual void vfn_0x24_006EDB40(); virtual void vfn_0x28_006EDB40(); virtual void vfn_0x2c_006EDB40();
    virtual void vfn_0x30_006EDB40(); virtual void vfn_0x34_006EDB40(); virtual void vfn_0x38_006EDB40(); virtual void vfn_0x3c_006EDB40();
    virtual void vfn_0x40_006EDB40(); virtual void vfn_0x44_006EDB40();
    virtual bool GetOccupants(int kind, int type, OccupantList_006EDB40 *out);   // +0x48
};
extern cISC4City *DAT_00b43cec_006EDB40;
void __cdecl MarkConnected_006EDB40(void *grid, int width, int x, int z);   // 0x603DA0

class cSC4PowerSimulator_006EDB40
{
public:
    bool IsNeighborConnectedToCurrentGrid(int type, bool notify, bool mark);

    char pad_0x00[0x18];
    cISC4City *city;                    // +0x18
    char pad_0x1c[0x30 - 0x1c];
    cISC4OccupantManager *occupants;    // +0x30
    char pad_0x34[0x2c4 - 0x34];
    unsigned *powered;                  // +0x2c4
    char pad_0x2c8[0x2d0 - 0x2c8];
    void *connected;                    // +0x2d0
    __forceinline bool IsCellPowered_006EDB40(int x, int z)
    {
        int index = (city->CellCountX() / 32) * z + ((unsigned)x >> 5);
        return (powered[index] & (1 << (x & 31))) != 0;
    }
};

#pragma code_seg(".text$006EDB40")
bool cSC4PowerSimulator_006EDB40::IsNeighborConnectedToCurrentGrid(int type, bool notify, bool mark)
{
    OccupantList_006EDB40 list;
    occupants->GetOccupants(4, type, &list);
    int x;
    for (OccupantList_006EDB40::iterator it = list.begin(); it != list.end(); ++it) {
        cISC4Occupant *occupant = *it;
        int z;
        if (occupant) {
            int xMax = DAT_00b43cec_006EDB40->CellCountX() - 1;
            int zMax = DAT_00b43cec_006EDB40->CellCountZ() - 1;
            occupant->GetCellPosition(&x, &z);
            if (x < 0) x = 0;
            if (z < 0) z = 0;
            if (x > xMax) x = xMax;
            if (z > zMax) z = zMax;
        }
        if (IsCellPowered_006EDB40(x, z)) {
            if (notify)
                (*it)->SetPowered(true);
            if (mark)
                MarkConnected_006EDB40(connected, city->CellCountX(), x, z);
            return true;
        }
    }
    return false;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
