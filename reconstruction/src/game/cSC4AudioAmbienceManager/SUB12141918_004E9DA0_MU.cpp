#include <list>
#include <stddef.h>
#include <new>
#include "cRZAutoRefCount.h"
#include "cIGZAllocatorService.h"
#include "cIGZFramework.h"
#include "cISC4Lot.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "gzcom.h"

class cISCPropertyHolder;

cIGZFramework *__cdecl RZGetFramework();

struct cAllocatorServiceHolder_004E9DA0
{
    cIGZAllocatorService *p;
    ~cAllocatorServiceHolder_004E9DA0();
};
extern cIGZAllocatorService *DAT_00b207e4_004E9DA0;

template <class T> class cGZAllocatorServiceSTLAllocator_004E9DA0
{
public:
    typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
    typedef T &reference; typedef const T &const_reference;
    typedef size_t size_type; typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef cGZAllocatorServiceSTLAllocator_004E9DA0<U> other; };
    cGZAllocatorServiceSTLAllocator_004E9DA0() {}
    cGZAllocatorServiceSTLAllocator_004E9DA0(const cGZAllocatorServiceSTLAllocator_004E9DA0 &) {}
    template <class U> cGZAllocatorServiceSTLAllocator_004E9DA0(const cGZAllocatorServiceSTLAllocator_004E9DA0<U> &) {}
    pointer address(reference x) const { return &x; }
    const_pointer address(const_reference x) const { return &x; }
    static void Init()
    {
        if (DAT_00b207e4_004E9DA0 == 0) {
            cAllocatorServiceHolder_004E9DA0 holder;
            holder.p = DAT_00b207e4_004E9DA0;
            cIGZFramework *fw = RZGetFramework();
            if (fw != 0)
                fw->GetSystemService(0x3ae4bea3, 0x3ae4beab, reinterpret_cast<void **>(&holder));
            DAT_00b207e4_004E9DA0 = holder.p;
        }
    }
    T *allocate(size_type n, const void * = 0)
    {
        Init();
        return (T *)DAT_00b207e4_004E9DA0->Allocate(n * sizeof(T));
    }
    void deallocate(T *p, size_type) { Init(); DAT_00b207e4_004E9DA0->Deallocate(p); }
    size_type max_size() const { return 0x0fffffff; }
    void construct(T *p, const T &v) { new (p) T(v); }
    void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const cGZAllocatorServiceSTLAllocator_004E9DA0<T> &, const cGZAllocatorServiceSTLAllocator_004E9DA0<U> &) { return true; }
template <class T, class U> inline bool operator!=(const cGZAllocatorServiceSTLAllocator_004E9DA0<T> &, const cGZAllocatorServiceSTLAllocator_004E9DA0<U> &) { return false; }

typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator_004E9DA0<cISC4Occupant *> > tOccupantList_004E9DA0;

extern cISC4OccupantManager *DAT_00b43d0c_004E9DA0;

class cSCPropertyHelp_004E9DA0
{
public:
    static bool GetPropertyValue(const cISCPropertyHolder *holder, unsigned int id, unsigned int &out);
};

class cSC4AudioAmbienceManager_004E9DA0
{
public:
    bool AddOccupantSndInstance_004E9DA0(cISC4Occupant *occupant, unsigned int sound, bool start);
    bool RemoveOccupantSndInstance_004E9DA0(cISC4Occupant *occupant, unsigned int sound);
    void UpdateLotOccupantsForConditionChange(cISC4Lot *lot, int condition, int state);
};

#pragma code_seg(".text$004E9DA0")
void cSC4AudioAmbienceManager_004E9DA0::UpdateLotOccupantsForConditionChange(cISC4Lot *lot, int condition, int state)
{
    if (lot) {
        if (state < 0)
            state = lot->GetCondition();
        tOccupantList_004E9DA0 occupants;
        lot->GetLotOccupants(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants));
        for (tOccupantList_004E9DA0::iterator it = occupants.begin(), end = occupants.end(); it != end; ++it) {
            cISC4Occupant *occupant = *it;
            cRZAutoRefCount<cIGZUnknown> building;
            cRZAutoRefCount<cIGZUnknown> prop;
            if (occupant->QueryInterface(0x87dda3a9, building.AsPPVoid()) ||
                occupant->QueryInterface(0xe9793a65, prop.AsPPVoid())) {
                cISCPropertyHolder *holder = occupant->AsPropertyHolder();
                if (holder) {
                    unsigned int sound;
                    if (state == 0 || state == 5 || state == 6) {
                        if (cSCPropertyHelp_004E9DA0::GetPropertyValue(holder, 0x0a4c13cb, sound))
                            RemoveOccupantSndInstance_004E9DA0(occupant, sound);
                        if (cSCPropertyHelp_004E9DA0::GetPropertyValue(holder, 0xca19d7ca, sound))
                            AddOccupantSndInstance_004E9DA0(occupant, sound, true);
                    }
                    if (state == 2 || state == 3) {
                        if (cSCPropertyHelp_004E9DA0::GetPropertyValue(holder, 0xca19d7ca, sound))
                            RemoveOccupantSndInstance_004E9DA0(occupant, sound);
                        if (cSCPropertyHelp_004E9DA0::GetPropertyValue(holder, 0x0a4c13cb, sound))
                            AddOccupantSndInstance_004E9DA0(occupant, sound, true);
                    }
                    if (state == 4 || state == 1) {
                        if (cSCPropertyHelp_004E9DA0::GetPropertyValue(holder, 0x0a4c13cb, sound))
                            RemoveOccupantSndInstance_004E9DA0(occupant, sound);
                        if (cSCPropertyHelp_004E9DA0::GetPropertyValue(holder, 0xca19d7ca, sound))
                            RemoveOccupantSndInstance_004E9DA0(occupant, sound);
                    }
                    if (state == 0 && condition == 1) {
                        if (cSCPropertyHelp_004E9DA0::GetPropertyValue(holder, 0x4a4c132e, sound))
                            AddOccupantSndInstance_004E9DA0(occupant, sound, true);
                    }
                }
            }
        }
        DAT_00b43d0c_004E9DA0->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants));
    }
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
