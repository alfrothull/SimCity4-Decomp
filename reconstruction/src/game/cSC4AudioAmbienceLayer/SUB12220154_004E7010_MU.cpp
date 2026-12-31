#include <hash_map>
#include <string>
#include <vector>
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZCOM.h"

struct cISC4AudioFilter_004E7010 : cIGZUnknown { virtual bool Init(); };
cIGZCOM *RZGetCOM_004E7010();   // 0x90DDF1

typedef std::hash_map<uint32_t, cISC4AudioFilter_004E7010 *> FilterMap_004E7010;
extern FilterMap_004E7010 gFilters_004E7010;   // 0xB21958

class cSC4AudioAmbienceLayer_004E7010 {
public:
    struct FilterGroup_004E7010 {
        std::vector<cISC4AudioFilter_004E7010 *> filters;
        int count;
        char pad_0x10[0x1c - 0x10];
    };
    char pad_0x0[0x138];
    int filterCount_0x138;     // filters with interface 0xCA400757
    int filterCount_0x13c;     // filters with interface 0xCA400753
    int filterCount_0x140;     // filters with interface 0xEA40074F
    char pad_0x144[0x214 - 0x144];
    FilterGroup_004E7010 type1Filters;  // 0x214
    FilterGroup_004E7010 type2Filters;  // 0x230
    FilterGroup_004E7010 type3Filters;  // 0x24c

    void _AddFilter(uint32_t id, int type);
};
#pragma code_seg(".text$004E7010")
void cSC4AudioAmbienceLayer_004E7010::_AddFilter(uint32_t id, int type)
{
    cRZAutoRefCount<cISC4AudioFilter_004E7010> filter;
    FilterMap_004E7010::iterator it = gFilters_004E7010.find(id);
    if (it == gFilters_004E7010.end())
    {
        if (!RZGetCOM_004E7010()->GetClassObject(id, 0x4a40074c, filter.AsPPVoid()))
        {
            cRZString message;
            message.Sprintf("Error: cSC4AudioAmbienceLayer::_AddFilter : Failed to create class object filter (%08x)\n", id);
            return;
        }
        if (!filter->Init())
        {
            cRZString message;
            message.Sprintf("Error: cSC4AudioAmbienceLayer::_AddFilter : Failed to init filter (%08x)\n", id);
            return;
        }
        filter->AddRef();
        gFilters_004E7010[id] = filter;
    }
    else
    {
        filter = it->second;
    }
    filter->AddRef();
    cRZAutoRefCount<cIGZUnknown> interface1;
    if (filter->QueryInterface(0xca400757, interface1.AsPPVoid()))
        ++filterCount_0x138;
    cRZAutoRefCount<cIGZUnknown> interface2;
    if (filter->QueryInterface(0xca400753, interface2.AsPPVoid()))
        ++filterCount_0x13c;
    cRZAutoRefCount<cIGZUnknown> interface3;
    if (filter->QueryInterface(0xea40074f, interface3.AsPPVoid()))
        ++filterCount_0x140;
    switch (type)
    {
    case 3:
        type3Filters.filters.push_back(filter);
        ++type3Filters.count;
        break;
    case 2:
        type2Filters.filters.push_back(filter);
        ++type2Filters.count;
        break;
    case 1:
        type1Filters.filters.push_back(filter);
        ++type1Filters.count;
        break;
    }
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
