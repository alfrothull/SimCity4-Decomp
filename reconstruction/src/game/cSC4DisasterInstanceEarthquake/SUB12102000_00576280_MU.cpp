// @place 00576280 ?ReleaseAll@cSC4ItemOwner_00576280@@QAEXXZ
#include <vector>
#include "cISC4App.h"
struct cISC4Item_00576280 { virtual int QueryInterface(unsigned int, void**); virtual int AddRef(); virtual int Release(); };
struct cISCLua { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void Remove(cISC4Item_00576280* e); };
extern cISC4App* gApp_00576280;
struct cSC4ItemOwner_00576280 {
    char pad_0xad[0x114];
    std::vector<cISC4Item_00576280*> items;
    void ReleaseAll();
};

void cSC4ItemOwner_00576280::ReleaseAll()
{
    cISCLua* r = gApp_00576280->GetLuaInterpreter();
    std::vector<cISC4Item_00576280*>::iterator it = items.begin(), end = items.end();
    for (; it != end; ++it) {
        if (r) r->Remove(*it);
        (*it)->Release();
    }
    items.clear();
}
// submitted: noratheexplora
