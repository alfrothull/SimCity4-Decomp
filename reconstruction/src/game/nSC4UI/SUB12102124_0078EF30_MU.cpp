#include "cIGZPersistResourceKeyList.h"
#include "cIGZPersistResourceManager.h"
#include "cISCPropertyHolder.h"
#include "gzcom.h"

struct Ex_0078EF30 : cIGZUnknown {
    virtual void v0c_0078EF30(); virtual void v10_0078EF30(); virtual void v14_0078EF30(); virtual void v18_0078EF30();
    virtual cISCPropertyHolder* AsPropertyHolder();    // 0x1c
};
struct Ar_0078EF30;
struct ArSource_0078EF30 : cIGZUnknown {
    virtual Ar_0078EF30* Get();                                 // 0x0c
};
void* G20NewArray_0078EF30(unsigned int n);
struct Reg_0078EF30 : cIGZUnknown {
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
    Reg_0078EF30();
    char pad_0xad[0x90];
    void* operator new(unsigned int n) { return G20NewArray_0078EF30(n); }
};
struct Item_0078EF30;
struct cIGZPersistResourceKeyFilter { void* vt; uint32_t a; uint32_t type; uint32_t group; };
struct OrderPair_0078EF30 { uint32_t order; Item_0078EF30* item; };
struct OrderNode_0078EF30;
struct OrderMap_0078EF30 {
    OrderNode_0078EF30** insert_equal(OrderNode_0078EF30** out, const OrderPair_0078EF30* v);
};

extern cIGZPersistResourceManager* gResMan_0078EF30;   // 0xb43ca8
extern char PTR_FUN_00a8d440_0078EF30[];
void* G20NewArray_0078EF30(unsigned int n);
bool ReadUint32Prop_0078EF30(cIGZUnknown* holder, uint32_t id, uint32_t* out);
Item_0078EF30* CreateCatalogItem_0078EF30(Ex_0078EF30* ex, Ar_0078EF30* ar, int a, Reg_0078EF30* reg);

template<class T> struct AutoRef_0078EF30 { T* p; AutoRef_0078EF30() : p(0) {} ~AutoRef_0078EF30() { if (p) p->Release(); } T* operator->() { return p; } operator T*() { return p; } void** AsPPVoid() { return (void**)&p; } };
#pragma code_seg(".text$0078EF30")
void CreateCatalogItemList_0078EF30(OrderMap_0078EF30* out, ArSource_0078EF30* src, uint32_t group, int arg4, uint32_t wantType, cIGZUnknown* filterProp)
{
    cIGZPersistResourceManager* rm = gResMan_0078EF30;
    Reg_0078EF30* reg = new Reg_0078EF30;
    reg->AddRef();
    if (rm) {
        cIGZPersistResourceKeyList* list;
        cIGZPersistResourceKeyFilter f;
        f.group = group;
        f.a = 0;
        f.vt = PTR_FUN_00a8d440_0078EF30;
        f.type = 0x6534284a;
        if (rm->GetAvailableResourceList(&list, &f)) {
            uint32_t n = list->Size();
            for (uint32_t i = 0; i < n; i++) {
                AutoRef_0078EF30<Ex_0078EF30> ex;
                if (rm->GetResource(list->GetKey(i), 0xa52160f5, ex.AsPPVoid(), 0, 0)) {
                    cISCPropertyHolder* props = ex->AsPropertyHolder();
                    uint32_t t = 0;
                    ReadUint32Prop_0078EF30(props, 0x8a2602ba, &t);
                    if (t == wantType) {
                        if (filterProp && !props->HasProperty(reinterpret_cast<uint32_t>(filterProp)))
                            continue;
                        Item_0078EF30* item = CreateCatalogItem_0078EF30(ex, src->Get(), arg4, reg);
                        if (item) {
                            uint32_t order = 1000;
                            ReadUint32Prop_0078EF30(props, 0x8a2602b9, &order);
                            OrderPair_0078EF30 p;
                            p.order = order;
                            p.item = item;
                            OrderNode_0078EF30* it;
                            out->insert_equal(&it, &p);
                        }
                    }
                }
            }
            list->Release();
        }
    }
    reg->Release();
}
#pragma code_seg()

// submitted: noratheexplora; model claude-opus-5-5
