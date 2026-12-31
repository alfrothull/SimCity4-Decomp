#include <map>
#include "cISC4Demand.h"
#include "cISCPropertyHolder.h"

typedef unsigned int uint32_006A5350;

// cIGZVariant: GetCount at +0x10, RefUint32 at +0x19c
struct cIGZVariant_006A5350_006A5350 {
    virtual void vfn_0x00_006A5350(); virtual void vfn_0x04_006A5350(); virtual void vfn_0x08_006A5350(); virtual void vfn_0x0c_006A5350();
    virtual uint32_006A5350 GetCount();

#define VFN_006A5350(n) virtual void vfn_0x##n();
    VFN_006A5350(14) VFN_006A5350(18) VFN_006A5350(1c) VFN_006A5350(20) VFN_006A5350(24) VFN_006A5350(28) VFN_006A5350(2c) VFN_006A5350(30) VFN_006A5350(34) VFN_006A5350(38) VFN_006A5350(3c)
    VFN_006A5350(40) VFN_006A5350(44) VFN_006A5350(48) VFN_006A5350(4c) VFN_006A5350(50) VFN_006A5350(54) VFN_006A5350(58) VFN_006A5350(5c) VFN_006A5350(60) VFN_006A5350(64) VFN_006A5350(68) VFN_006A5350(6c)
    VFN_006A5350(70) VFN_006A5350(74) VFN_006A5350(78) VFN_006A5350(7c) VFN_006A5350(80) VFN_006A5350(84) VFN_006A5350(88) VFN_006A5350(8c) VFN_006A5350(90) VFN_006A5350(94) VFN_006A5350(98) VFN_006A5350(9c)
    VFN_006A5350(a0) VFN_006A5350(a4) VFN_006A5350(a8) VFN_006A5350(ac) VFN_006A5350(b0) VFN_006A5350(b4) VFN_006A5350(b8) VFN_006A5350(bc) VFN_006A5350(c0) VFN_006A5350(c4) VFN_006A5350(c8) VFN_006A5350(cc)
    VFN_006A5350(d0) VFN_006A5350(d4) VFN_006A5350(d8) VFN_006A5350(dc) VFN_006A5350(e0) VFN_006A5350(e4) VFN_006A5350(e8) VFN_006A5350(ec) VFN_006A5350(f0) VFN_006A5350(f4) VFN_006A5350(f8) VFN_006A5350(fc)
    VFN_006A5350(100) VFN_006A5350(104) VFN_006A5350(108) VFN_006A5350(10c) VFN_006A5350(110) VFN_006A5350(114) VFN_006A5350(118) VFN_006A5350(11c) VFN_006A5350(120) VFN_006A5350(124) VFN_006A5350(128) VFN_006A5350(12c)
    VFN_006A5350(130) VFN_006A5350(134) VFN_006A5350(138) VFN_006A5350(13c) VFN_006A5350(140) VFN_006A5350(144) VFN_006A5350(148) VFN_006A5350(14c) VFN_006A5350(150) VFN_006A5350(154) VFN_006A5350(158) VFN_006A5350(15c)
    VFN_006A5350(160) VFN_006A5350(164) VFN_006A5350(168) VFN_006A5350(16c) VFN_006A5350(170) VFN_006A5350(174) VFN_006A5350(178) VFN_006A5350(17c) VFN_006A5350(180) VFN_006A5350(184) VFN_006A5350(188) VFN_006A5350(18c)
    VFN_006A5350(190) VFN_006A5350(194) VFN_006A5350(198)
    virtual uint32_006A5350 *RefUint32();
};
struct cISCProperty {
    virtual void vfn_0x00_006A5350(); virtual void vfn_0x04_006A5350(); virtual void vfn_0x08_006A5350(); virtual void vfn_0x0c_006A5350(); virtual void vfn_0x10_006A5350();
    virtual cIGZVariant_006A5350_006A5350 *GetPropertyValue();
};

bool __cdecl FUN_005fd480_006A5350(cISCPropertyHolder *, uint32_006A5350, uint32_006A5350 *);
bool __cdecl FUN_005fd450_006A5350(cISCPropertyHolder *, uint32_006A5350, int *);
bool __cdecl FUN_005fd3c0_006A5350(cISCPropertyHolder *, uint32_006A5350, bool *);
extern uint32_006A5350 DAT_00b49020_006A5350;

struct EconomyLink_006A2840_006A5350 { uint32_006A5350 counter; uint32_006A5350 id; uint32_006A5350 key; uint32_006A5350 prop; float weight; };
typedef std::multimap<unsigned long, EconomyLink_006A2840_006A5350> LinkMap_006A5350_006A5350;

struct cSC4DemandSimulator_006A5350_006A5350 {
    char pad_0x00[0xc];
    bool initialized;
    char pad_0x0d[0x50 - 0x0d];
    std::map<uint32_006A5350, cISC4Demand *> demands;
    LinkMap_006A5350_006A5350 links;
    bool AddDemand_006A5350(uint32_006A5350 id, uint32_006A5350 type, cISC4Demand **out);
    void CreateDemandFromExemplar(uint32_006A5350 id, cISCPropertyHolder *props);
};

#pragma code_seg(".text$006A5350")
void cSC4DemandSimulator_006A5350_006A5350::CreateDemandFromExemplar(uint32_006A5350 arg, cISCPropertyHolder *props)
{
    uint32_006A5350 type;
    if (!FUN_005fd480_006A5350(props, 0x11, &type))
        type = 0x797a4e8;
    uint32_006A5350 id = arg;
    FUN_005fd480_006A5350(props, 0x21, &id);
    cISC4Demand *demand = 0;
    std::map<uint32_006A5350, cISC4Demand *>::iterator it = demands.find(id);
    bool existing = initialized;
    if (it != demands.end()) {
        demand = (*it).second;
        demand->Init();
    } else {
        AddDemand_006A5350(id, type, &demand);
        demand->Release();
        existing = false;
    }
    if (demand) {
    if (!existing) {
        int v;
        if (FUN_005fd450_006A5350(props, 0x47bb3f20, &v))
            demand->SetSupplyValue((float)v);
        int w;
        if (FUN_005fd450_006A5350(props, 0x47bb3f21, &w))
            demand->SetDemandValue((float)w);
    }
    int c;
    if (FUN_005fd450_006A5350(props, 0x47bb3f10, &c))
        demand->SetActiveDemandMin((float)c);
    int d;
    if (FUN_005fd450_006A5350(props, 0x47bb3f11, &d))
        demand->SetActiveDemandMax((float)d);

#define PCT_LOOP_006A5350(PROP, BASE) \
    if (cISCProperty *prop = props->GetProperty(PROP)) { \
        cIGZVariant_006A5350_006A5350 *var = prop->GetPropertyValue(); \
        uint32_006A5350 *data = var->RefUint32(); \
        uint32_006A5350 count = var->GetCount(); \
        for (uint32_006A5350 i = 0; i < count; ++i) { \
            EconomyLink_006A2840_006A5350 link; \
            link.id = id; \
            link.counter = DAT_00b49020_006A5350 + BASE; \
            link.key = data[i++]; \
            link.weight = (float)data[i] * 0.01f; \
            link.prop = PROP; \
            links.insert(LinkMap_006A5350_006A5350::value_type(id, link)); \
            ++DAT_00b49020_006A5350; \
        } \
    }
#define ONE_LOOP_006A5350(PROP, BASE) \
    if (cISCProperty *prop = props->GetProperty(PROP)) { \
        cIGZVariant_006A5350_006A5350 *var = prop->GetPropertyValue(); \
        uint32_006A5350 *data = var->RefUint32(); \
        uint32_006A5350 count = var->GetCount(); \
        for (uint32_006A5350 i = 0; i < count; ++i) { \
            EconomyLink_006A2840_006A5350 link; \
            link.counter = DAT_00b49020_006A5350 + BASE; \
            link.key = data[i]; \
            link.id = id; \
            link.prop = PROP; \
            link.weight = 1.0f; \
            links.insert(LinkMap_006A5350_006A5350::value_type(id, link)); \
        } \
    }
    PCT_LOOP_006A5350(0x47bb3f31, 10000)
    PCT_LOOP_006A5350(0x47bb3f30, 20000)
    PCT_LOOP_006A5350(0x47bb3f32, 30000)
    ONE_LOOP_006A5350(0x47bb3f41, 40000)
    ONE_LOOP_006A5350(0x47bb3f50, 50000)
    bool flag = false;
    FUN_005fd3c0_006A5350(props, 0x47bb3f60, &flag);
    demand->SetRegionUse(flag);
    }
}
#pragma code_seg()




// submitted: ploppable-llama; model claude-opus-5-5
