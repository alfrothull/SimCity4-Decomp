#include <list>
#include <vector>
#include <stddef.h>
#include <new>
#include <algorithm>
#include "cRZCriticalSection.h"
#include "cIGZAllocatorService.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantFilter.h"

struct cIGZFramework_0049FCD0_0049FCD0 {
    virtual void vfn_0x00_0049FCD0(); virtual void vfn_0x04_0049FCD0(); virtual void vfn_0x08_0049FCD0(); virtual void vfn_0x0c_0049FCD0(); virtual void vfn_0x10();
    virtual int GetSystemService(unsigned clsid, unsigned iid, void *out);
};
struct AllocHold_0049FCD0_0049FCD0 { cIGZAllocatorService *p; ~AllocHold_0049FCD0_0049FCD0(); };   // 0x411870
cIGZFramework_0049FCD0_0049FCD0 *__cdecl RZGetFramework();
extern cIGZAllocatorService *DAT_00b207e4_0049FCD0;
extern cIGZAllocatorService *DAT_00b21750_0049FCD0;

#define GZALLOC_0049FCD0(NAME, GLOBAL) \
template <class T> class NAME \
{ \
public: \
    typedef T value_type; typedef T *pointer; typedef const T *const_pointer; \
    typedef T &reference; typedef const T &const_reference; \
    typedef size_t size_type; typedef ptrdiff_t difference_type; \
    template <class U> struct rebind { typedef NAME<U> other; }; \
    NAME() {} \
    NAME(const NAME &) {} \
    template <class U> NAME(const NAME<U> &) {} \
    pointer address(reference x) const { return &x; } \
    const_pointer address(const_reference x) const { return &x; } \
    static cIGZAllocatorService *Service_0049FCD0() { \
        if (GLOBAL == 0) { \
            AllocHold_0049FCD0_0049FCD0 loc; \
            loc.p = GLOBAL; \
            cIGZFramework_0049FCD0_0049FCD0 *fw = RZGetFramework(); \
            if (fw != 0) \
                fw->GetSystemService(0x3ae4bea3, 0x3ae4beab, &loc); \
            GLOBAL = loc.p; \
        } \
        return GLOBAL; \
    } \
    T *allocate(size_type n, const void * = 0) { return (T *)Service_0049FCD0()->Allocate(n * sizeof(T)); } \
    void deallocate(T *p, size_type) { Service_0049FCD0()->Deallocate(p); } \
    size_type max_size() const { return 0x0fffffff; } \
    void construct(T *p, const T &v) { new (p) T(v); } \
    void destroy(T *p) { p->~T(); } \
}; \
template <class T, class U> inline bool operator==(const NAME<T> &, const NAME<U> &) { return true; } \
template <class T, class U> inline bool operator!=(const NAME<T> &, const NAME<U> &) { return false; }

GZALLOC_0049FCD0(ListAlloc_0049FCD0, DAT_00b207e4_0049FCD0)
GZALLOC_0049FCD0(VecAlloc_0049FCD0, DAT_00b21750_0049FCD0)

struct LockHold_0049FCD0_0049FCD0 {
    cRZCriticalSection *section;
    LockHold_0049FCD0_0049FCD0(cRZCriticalSection *s) : section(s) { section->Lock(); }
    ~LockHold_0049FCD0_0049FCD0() { section->Unlock(); }
};
struct SameOccupant_0049FCD0_0049FCD0 {
    unsigned occupant_0049FCD0;
    SameOccupant_0049FCD0_0049FCD0(unsigned o) : occupant_0049FCD0(o) {}
    bool operator()(unsigned entry) const { return occupant_0049FCD0 == (entry & ~1u); }
};

typedef std::list<unsigned> Cell_0049FCD0_0049FCD0;
typedef std::vector<Cell_0049FCD0_0049FCD0 *> CellRow_0049FCD0_0049FCD0;

struct cSC4OccupantManager_0049FCD0_0049FCD0 {
    char pad_0x00[0x14];
    cRZCriticalSection lock;
    char pad_0x1c[0x38 - 0x1c];
    std::vector<CellRow_0049FCD0_0049FCD0> cells;
    bool RemoveAllOccupants(cISC4OccupantFilter *filter, bool notify, void *data);
};

#pragma code_seg(".text$0049FCD0")
bool cSC4OccupantManager_0049FCD0_0049FCD0::RemoveAllOccupants(cISC4OccupantFilter *filter, bool notify, void *data)
{
    std::list<cISC4Occupant *, ListAlloc_0049FCD0<cISC4Occupant *> > removed;
    std::vector<cISC4Occupant *, VecAlloc_0049FCD0<cISC4Occupant *> > found;
    {
    LockHold_0049FCD0_0049FCD0 hold(&lock);
    for (int x = 0; x < 0xc0; ++x) {
        for (int z = 0; z < 0xc0; ++z) {
            Cell_0049FCD0_0049FCD0 *cell = cells[x][z];
            if (!cell)
                continue;
            Cell_0049FCD0_0049FCD0::iterator end = cell->end();
            for (Cell_0049FCD0_0049FCD0::iterator it = cell->begin(); it != end; ++it) {
                cISC4Occupant *o = (cISC4Occupant *)(*it & ~1u);
                if (filter && !filter->IsOccupantIncluded(o))
                    continue;
                found.push_back(o);
            }
            for (cISC4Occupant **f = found.begin(); f != found.end(); ++f) {
                cISC4Occupant *o = *f;
                unsigned char r[4];
                if (o->AsPropertyHolder() && o->GetOccupantManagerBBox(r)) {
                    for (int cx = r[0]; cx <= r[2]; ++cx) {
                        for (int cz = r[1]; cz <= r[3]; ++cz) {
                            Cell_0049FCD0_0049FCD0 *c = cells[cx][cz];
                            if (!c)
                                continue;
                            Cell_0049FCD0_0049FCD0::iterator e = std::find_if(c->begin(), c->end(), SameOccupant_0049FCD0_0049FCD0((unsigned)o));
                            if (e == c->end())
                                continue;
                            c->erase(e);
                            if (c->empty()) {
                                delete c;
                                cells[cx][cz] = 0;
                            }
                        }
                    }
                    removed.push_back(o);
                    o->ClearFlag(true);
                }
            }
            found.clear();
        }
    }
    }
    for (std::list<cISC4Occupant *, ListAlloc_0049FCD0<cISC4Occupant *> >::iterator ri = removed.begin(); ri != removed.end(); ++ri) {
        cISC4Occupant *o = *ri;
        o->PostOccupantMessage(0x99ef1143, reinterpret_cast<uint32_t>(data));
        if (notify)
            o->Shutdown();
        o->Release();
    }
    return true;
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
