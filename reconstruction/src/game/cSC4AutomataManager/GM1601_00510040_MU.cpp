//@@block 00510040
// rewrite of cSC4AutomataManager::GetInstancesOfGroup (00510040)
#include <hash_map>
#include <hash_set>
#include <list>
#include "cISC4Automaton.h"
#include "cISC4Occupant.h"
struct tAutomatonPtrHash_510040_00510040 {
    size_t operator()(cISC4Automaton *p) const { return (size_t)p; }
};
typedef std::hash_set<cISC4Automaton *, tAutomatonPtrHash_510040_00510040> ASet_510040_00510040;
typedef std::hash_map<unsigned long, ASet_510040_00510040> GMap_510040_00510040;
struct cSC4AutomataManager_510040_00510040 {
    char pad_u1[0x44];
    std::list<cISC4Automaton *> all;
    char pad_0x48[0xa50 - 0x48];
    GMap_510040_00510040 groups;
    bool GetInstancesOfGroup(unsigned long group, ASet_510040_00510040 &out);
};
#pragma code_seg(".text$00510040")
bool cSC4AutomataManager_510040_00510040::GetInstancesOfGroup(unsigned long group, ASet_510040_00510040 &out)
{
    GMap_510040_00510040::iterator it = groups.find(group);
    if (it != groups.end())
    {
        ASet_510040_00510040 &s = (*it).second;
        ASet_510040_00510040::iterator j;
        for (j = s.begin(); j != s.end(); ++j)
        {
            cISC4Automaton *a = *j;
            if (a && !a->CheckAutomataFlag(true) && a->AsOccupant()->IsOccupantGroup(group) && out.count(a) == 0)
            {
                a->AddRef();
                out.insert(a);
            }
        }
    }
    else
    {
        for (std::list<cISC4Automaton *>::iterator i = all.begin(); i != all.end(); ++i)
        {
            cISC4Automaton *a = *i;
            if (a && !a->CheckAutomataFlag(true) && a->AsOccupant()->IsOccupantGroup(group) && out.count(a) == 0)
            {
                a->AddRef();
                out.insert(a);
            }
        }
    }
    return out.size() > 0;
}
#pragma code_seg()




