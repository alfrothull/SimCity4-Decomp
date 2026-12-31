#include "cS3DVector3.h"
#include "cIGZAllocatorService.h"
#include "cIGZFramework.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISCPropertyHolder.h"
#include "gzcom.h"

template <class T> struct cRZAutoRefCount {
    T* p;
    ~cRZAutoRefCount() { if (p) p->Release(); }
};
cRZAutoRefCount<cIGZUnknown>* GetInterface_0058E260(cRZAutoRefCount<cIGZUnknown>* out, cISC4Occupant* occ, unsigned iid, int);
bool GetPropertyBool_0058E260(cISCPropertyHolder* p, unsigned id, bool* out);

#pragma code_seg(".text$0058E260")
static bool IsTrackedOccupant_0058E260(cISC4Occupant* occ)
{
    cISCPropertyHolder* props = occ->AsPropertyHolder();
    if (!props)
        return false;
    if (props->HasProperty(0x29244db))
        return false;
    if (!props->HasProperty(0x27812821) && !props->HasProperty(0x27812820) && !props->HasProperty(0x27812822)
        && !props->HasProperty(0x27812823) && !props->HasProperty(0x27812824))
        return false;
    bool has;
    {
        cRZAutoRefCount<cIGZUnknown> tmp;
        has = GetInterface_0058E260(&tmp, occ, 0x87dda3a9, 0)->p != 0;
    }
    bool flag;
    if (has || (GetPropertyBool_0058E260(props, 0x8a5e5db8, &flag) && flag))
        return true;
    return false;
}
#pragma code_seg()

struct cISC4OccupantGrid_0058E260 { virtual void vfn_0x0(); virtual void v04_0058E260(); virtual void v08_0058E260(); virtual void v0c_0058E260(); virtual void v10_0058E260();
    virtual void v14_0058E260(); virtual void v18_0058E260(); virtual void v1c_0058E260(); virtual void v20_0058E260(); virtual void v24_0058E260();
    virtual void Mark(int a, int* rect, float h, int b); };
struct BBox_0058E260 { cS3DVector3 mn, mx; BBox_0058E260() : mn(1.0f, 1.0f, 1.0f), mx(0.0f, 0.0f, 0.0f) {} };
struct cSC4View_0058E260 {
    char pad_0xad0[0x1ae];
    bool m1ae;
    char pad_0x1af[0xd98 - 0x1af];
    cISC4OccupantGrid_0058E260* md98;
    int md9c;
    float mda0;
    void AddOccupant(cISC4Occupant* occ);
};
#pragma code_seg(".text$0058E720")
void cSC4View_0058E260::AddOccupant(cISC4Occupant* occ)
{
    if (!md98 || m1ae)
        return;
    if (!IsTrackedOccupant_0058E260(occ))
        return;
    BBox_0058E260 b;
    occ->GetBoundingBox(&b.mn, &b.mx);
    float h = b.mx.y - b.mn.y;
    int r[4];
    occ->GetBoundingCityCells(reinterpret_cast<SC4Rect<int32_t> &>(*r));
    r[2]++;
    r[3]++;
    md98->Mark(1, r, h, 2);
    if (b.mx.y > mda0)
        mda0 = b.mx.y;
}
#pragma code_seg()
// submitted: noratheexplora; model claude

#pragma code_seg()
#pragma code_seg()
cIGZFramework* __cdecl RZGetFramework();
// 00590380 cSC4View::DoOccupantInserted
struct cRZAllocatorRef_00590380 {
    cIGZAllocatorService* mpService;
    ~cRZAllocatorRef_00590380();                                 // 00411870
};
extern cIGZAllocatorService* DAT_00b207e4;
__forceinline cIGZAllocatorService* GetAllocatorService_00590380()
{
    if (!DAT_00b207e4) {
        cRZAllocatorRef_00590380 ref;
        ref.mpService = 0;
        cIGZFramework* fw = RZGetFramework();
        if (fw)
            fw->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void**)&ref.mpService);
        DAT_00b207e4 = ref.mpService;
    }
    return DAT_00b207e4;
}
struct OccupantNode_00590380 {
    OccupantNode_00590380* next;
    OccupantNode_00590380* prev;
    cISC4Occupant* occupant;
};
struct OccupantList_00590380 {
    OccupantNode_00590380* head;
    ~OccupantList_00590380();                           // 00413FE0
};
struct CellPoint_00590380 { int x, z; };
extern cISC4OccupantManager* DAT_00b43d0c;
struct cISC4OccupantGrid_00590380 {
    virtual void vfn_0x0(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28();
    virtual void Invalidate(int a, int* rect);  // 0x2c
};
struct cSC4View_00590380 {
    char pad_0x0[0x1ae];
    bool m1ae;
    char pad_0x1af[0xd98 - 0x1af];
    cISC4OccupantGrid_00590380* md98;
    void DoOccupantInserted(cISC4Occupant* occ);
    void AddOccupant(cISC4Occupant* occ);   // 0058E720
};
#pragma code_seg(".text$00590380")
void cSC4View_00590380::DoOccupantInserted(cISC4Occupant* occ)
{
    if (!md98 || m1ae)
        return;
    if (!IsTrackedOccupant_0058E260(occ))
        return;
    BBox_0058E260 b;
    occ->GetBoundingBox(&b.mn, &b.mx);
    int r[4];
    occ->GetBoundingCityCells(reinterpret_cast<SC4Rect<int32_t> &>(*r));
    r[2]++; r[3]++;
    r[0] -= 2; r[1] -= 2; r[2] += 2; r[3] += 2;
    md98->Invalidate(1, r);
    r[0] -= 2; r[1] -= 2; r[2] += 2; r[3] += 2;
    CellPoint_00590380 maxCell;
    CellPoint_00590380 minCell;
    minCell.x = r[0];
    minCell.z = r[1];
    maxCell.x = r[2];
    maxCell.z = r[3];
    OccupantList_00590380 occupants;
    occupants.head = 0;
    OccupantNode_00590380* h = (OccupantNode_00590380*)GetAllocatorService_00590380()->Allocate(sizeof(OccupantNode_00590380));
    h->next = h;
    h->prev = h;
    occupants.head = h;
    DAT_00b43d0c->GetOccupantsByStandardCityCells(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), reinterpret_cast<const SC4Point<int32_t> *>(&minCell), reinterpret_cast<SC4Point<int32_t> *>(&maxCell), 0x278128a0, -1);
    for (OccupantNode_00590380* node = occupants.head->next; node != occupants.head; node = node->next) {
        AddOccupant(node->occupant);
        node->occupant->Release();
    }
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// merge-into: src/game/cSC4EffectsManager/SUB12121206_0058E260_MU.cpp
// merge-vas: 00590380
