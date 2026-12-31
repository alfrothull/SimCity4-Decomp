#include "cIGZUnknownList.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cISCResExemplar.h"
struct PropEntry_005FECA0_005FECA0 { unsigned id; cISCProperty* prop; };
// cSCExemplarPropertyHolder::GetPropertyList(cIGZUnknownList**) const (Mac name):
// the holder's own list, plus every parent property whose ID the holder does not override.
struct PropLess_005FECA0_005FECA0 {};
PropEntry_005FECA0_005FECA0* __lower_bound_005FE940(PropEntry_005FECA0_005FECA0* first, PropEntry_005FECA0_005FECA0* last,
    const PropEntry_005FECA0_005FECA0& key, PropLess_005FECA0_005FECA0 comp, int* dist);
struct cSCExemplarPropertyHolder_005FECA0_005FECA0 {
    void* vtbl;                              // +0x0
    int pad_0x4;
    PropEntry_005FECA0_005FECA0* begin;               // +0x8
    PropEntry_005FECA0_005FECA0* end;                 // +0xc
    int pad_0x10[2];
    cISCResExemplar* parent;        // +0x18
    bool GetOwnPropertyList_005FECA0(cIGZUnknownList** out) const;   // 005FD9F0
    bool GetPropertyList(cIGZUnknownList** out) const;
};
#pragma code_seg(".text$005FECA0")
bool cSCExemplarPropertyHolder_005FECA0_005FECA0::GetPropertyList(cIGZUnknownList** out) const
{
    if (out)
    {
        cIGZUnknownList* list;
        if (GetOwnPropertyList_005FECA0(&list))
        {
            cISCResExemplar* p = parent;
            if (p)
            {
                cIGZUnknownList* parentList;
                if (p->AsISCPropertyHolder()->GetPropertyList(&parentList))
                {
                    cISCProperty* prop;
                    if (parentList->Pop_Front(0x452160ec, (void**)&prop))
                    {
                        PropEntry_005FECA0_005FECA0 key;
                        key.prop = 0;
                        PropLess_005FECA0_005FECA0 comp;
                        do
                        {
                            unsigned id = prop->GetPropertyID();
                            key.id = id;
                            PropEntry_005FECA0_005FECA0* last = end;
                            PropEntry_005FECA0_005FECA0* it = __lower_bound_005FE940(begin, last, key, comp, 0);
                            if (it == last || it->id != id)
                                list->Push_Back(prop);
                            prop->Release();
                        }
                        while (parentList->Pop_Front(0x452160ec, (void**)&prop));
                    }
                    parentList->Release();
                }
            }
            *out = list;
            return true;
        }
    }
    return false;
}
#pragma code_seg()
// submitted: noratheexplora
