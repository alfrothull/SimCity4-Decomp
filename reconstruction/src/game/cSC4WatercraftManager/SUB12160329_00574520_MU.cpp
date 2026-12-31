#include <vector>
#include <hash_map>
#include "cRZAutoRefCount.h"
#include "cISC4Automaton.h"
#include "cISC4Occupant.h"
#include "cISCPropertyHolder.h"
template <class T> struct AutoRef_00574520 {
    T *p;
    AutoRef_00574520(T *q) : p(q) { if (p) p->AddRef(); }
    AutoRef_00574520(const AutoRef_00574520 &o) : p(o.p) { if (p) p->AddRef(); }
    ~AutoRef_00574520() { if (p) p->Release(); }
    AutoRef_00574520 &operator=(const AutoRef_00574520 &o) { if (o.p) o.p->AddRef(); if (p) p->Release(); p = o.p; return *this; }
    T *operator->() const { return p; }
    operator T *() const { return p; }
};
template <class T> struct AutoRefHash_00574520 { size_t operator()(const AutoRef_00574520<T> &k) const { return (size_t)k.p; } };
template <class T> struct AutoRefEq_00574520 { bool operator()(const AutoRef_00574520<T> &a, const AutoRef_00574520<T> &b) const { return a.p == b.p; } };
struct ElemState_00574520 {
    cRZAutoRefCount<cISC4Automaton> a, b;
    int pad_0xc[5];
    std::vector<int> v1_00574520;
    std::vector<int> v2_00574520;
    ElemState_00574520 &operator=(const ElemState_00574520 &o);
};
struct Elem_00574520 { cRZAutoRefCount<cISC4Automaton> v; ElemState_00574520 state; char flag; };
struct Group_00574520 { int a, b; std::vector<Elem_00574520> elems; cISC4Occupant *occ; ~Group_00574520(); };
typedef std::hash_map<AutoRef_00574520<cISC4Occupant>, Group_00574520, AutoRefHash_00574520<cISC4Occupant>, AutoRefEq_00574520<cISC4Occupant> > Map1_00574520;
typedef std::hash_map<AutoRef_00574520<cISC4Occupant>, AutoRef_00574520<cISC4Automaton>, AutoRefHash_00574520<cISC4Occupant>, AutoRefEq_00574520<cISC4Occupant> > Map2_00574520;
struct cSC4WatercraftManager_00574520 {
    char pad_0x0[0xa8c];
    Map1_00574520 groups;     // 0xa8c
    Map2_00574520 map2;   // 0xaa0
    Map2_00574520 boats;     // 0xab4
    void HandleOccupantRemoved(cISC4Occupant *occ);
};
#pragma code_seg(".text$00574520")
void cSC4WatercraftManager_00574520::HandleOccupantRemoved(cISC4Occupant *occ)
{
    if (!occ)
        return;
    for (Map1_00574520::iterator it = groups.begin(); it != groups.end(); ++it) {
        if ((*it).second.occ == occ) {
            for (std::vector<Elem_00574520>::iterator e = (*it).second.elems.begin(); e != (*it).second.elems.end(); ++e)
                if (e->v)
                    e->v->PushState(0x49, 0, -1.0f, 0, 0, 0, 0);
            (*it).second.elems.clear();
            groups.erase(it);
            return;
        }
    }
    if (occ->AsPropertyHolder()->HasProperty(0x4c18336d) || occ->AsPropertyHolder()->HasProperty(0xac183320) || occ->AsPropertyHolder()->HasProperty(0x6c183ffb)
        || occ->AsPropertyHolder()->HasProperty(0x8c184040) || occ->AsPropertyHolder()->HasProperty(0xac18330c) || occ->AsPropertyHolder()->HasProperty(0x4c1832f5)
        || occ->AsPropertyHolder()->HasProperty(0xec1832e7) || occ->AsPropertyHolder()->HasProperty(0x6c1832d1) || occ->AsPropertyHolder()->HasProperty(0xcc3a1723)
        || occ->AsPropertyHolder()->HasProperty(0x6c36283c)) {
        Map2_00574520::iterator it = boats.find(occ);
        if (it != boats.end()) {
            if ((*it).second)
                (*it).second->PushState(0x49, 0, -1.0f, 0, 0, 0, 0);
            boats.erase(it);
        }
    }
    if (occ->AsPropertyHolder()->HasProperty(0x8c392d39)) {
        for (Map2_00574520::iterator it = map2.begin(); it != map2.end(); ++it) {
            if ((void *)(*it).second.p == occ) {
                map2.erase(it);
                return;
            }
        }
    }
}
// submitted: ploppable-llama; model claude-opus-5-5
