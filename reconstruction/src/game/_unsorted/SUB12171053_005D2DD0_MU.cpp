#include <map>
#include "cIGZCOM.h"
#include "gzcom.h"
//@@block 005D2DD0
cIGZCOM *__fastcall GZCOM_005D2DD0_005D2DD0();
struct RefC_005D2DD0_005D2DD0 {
    cIGZUnknown *p;
    RefC_005D2DD0_005D2DD0 &operator=(cIGZUnknown *q);
};
typedef std::map<unsigned, RefC_005D2DD0_005D2DD0> InstanceMap_005D2DD0_005D2DD0;
struct ClassEntry_005D2DD0_005D2DD0 { int x; int count; InstanceMap_005D2DD0_005D2DD0 instances; };
typedef std::map<unsigned, ClassEntry_005D2DD0_005D2DD0> ClassMap_005D2DD0_005D2DD0;
struct C8_005D2DD0 {
    char pad[0x1c];
    ClassMap_005D2DD0_005D2DD0 classes;
    int p28;
    int cnt;
    bool F(cIGZUnknown **out, unsigned id, unsigned clsid);
};
#pragma code_seg(".text$005D2DD0")
bool C8_005D2DD0::F(cIGZUnknown **out, unsigned id, unsigned clsid)
{
    *out = 0;
    ClassMap_005D2DD0_005D2DD0::iterator ci = classes.find(clsid);
    if (ci != classes.end())
    {
        InstanceMap_005D2DD0_005D2DD0 &im = (*ci).second.instances;
        InstanceMap_005D2DD0_005D2DD0::iterator ii = im.find(id);
        if (ii == im.end())
        {
            if (GZCOM_005D2DD0_005D2DD0()->GetClassObject(clsid, 0xe4fda3d4, (void **)out))
            {
                RefC_005D2DD0_005D2DD0 nullRef = { 0 };
                std::pair<InstanceMap_005D2DD0_005D2DD0::iterator, bool> r = im.insert(InstanceMap_005D2DD0_005D2DD0::value_type(id, nullRef));
                ++(*ci).second.count;
                ++cnt;
                (*r.first).second = *out;
                return true;
            }
        }
        else
        {
            *out = (*ii).second.p;
            (*out)->AddRef();
            return true;
        }
    }
    return false;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
