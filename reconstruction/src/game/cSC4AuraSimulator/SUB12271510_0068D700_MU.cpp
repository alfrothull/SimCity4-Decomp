#include <vector>
#include "cISCProperty.h"
#include "cIGZPersistResourceManager.h"
#include "cISCPropertyHolder.h"
struct cISCProperty;
struct cISC4Resource_0068D700 {
    virtual void QI_0068D700(); virtual void AddRef(); virtual void Release();
    virtual void v0c_0068D700(); virtual void v10_0068D700(); virtual void v14_0068D700(); virtual void v18_0068D700();
    virtual cISCPropertyHolder* AsPropertyHolder();
};
struct cGZPersistResourceKey { unsigned type, group, instance; };
extern cIGZPersistResourceManager* gResourceManager_0068D700;
struct ResourceHolder_0068D700 { cISC4Resource_0068D700* p; ResourceHolder_0068D700() : p(0) {} ~ResourceHolder_0068D700() { if (p) p->Release(); } cISC4Resource_0068D700* operator->() { return p; } };
struct cSC4ResponseCurve_0068D700 {
    std::vector<float> points;
    int pointCount;
    cSC4ResponseCurve_0068D700();
    bool Init(cISCProperty* p);
    bool Load(cGZPersistResourceKey* key, unsigned id);
};
bool GetPropertyFloat_0068D700(cISCPropertyHolder* p, unsigned id, float* out);
bool GetPropertyInt_0068D700(cISCPropertyHolder* p, unsigned id, int* out);
bool GetPropertyInts_0068D700(cISCPropertyHolder* p, unsigned id, std::vector<int>& out);
bool GetPropertyUints_0068D700(cISCPropertyHolder* p, unsigned id, std::vector<int>& out);
struct AuraEntry_0068D700 { int key, kind, pad_0x08, value, pad_0x10; };
extern AuraEntry_0068D700 gAuraTable_0068D700[];
struct cSC4AuraSimulator_0068D700 {
    char pad_0x00[0xd8];
    cSC4ResponseCurve_0068D700* auraCurve;
    cSC4ResponseCurve_0068D700** wealthCurves;
    char pad_0xe0[8];
    cSC4ResponseCurve_0068D700 *curve_0xe8, *curve_0xec, *curve_0xf0, *curve_0xf4, *curve_0xf8, *curve_0xfc, *curve_0x100;
    float factor_0x104, factor_0x108;
    int amountKind0, amountKind1, amountKind2;
    int pairFirst[4], pairSecond[4];
    int limit_0x138, limit_0x13c, limit_0x140;
    cSC4ResponseCurve_0068D700* extraCurve;
    void ReadSimulatorTunableValues();
};
#pragma code_seg(".text$0068D700")
static void LoadCurve_0068D700(cISCPropertyHolder* p, unsigned id, cSC4ResponseCurve_0068D700** out)
{
    cISCProperty* prop = p->GetProperty(id);
    if (prop) {
        if (!*out)
            *out = new cSC4ResponseCurve_0068D700;
        (*out)->Init(prop);
    } else if (*out) {
        delete *out;
        *out = 0;
    }
}
#pragma code_seg()
#pragma code_seg(".text$0068D770")
void cSC4AuraSimulator_0068D700::ReadSimulatorTunableValues()
{
    ResourceHolder_0068D700 resource;
    cISCPropertyHolder* holder = 0;
    cGZPersistResourceKey key;
    key.type = 0x6534284a;
    key.group = 0xe7e2c2db;
    key.instance = 0xaa023079;
    if (gResourceManager_0068D700->GetResource(key, 0xa52160f5, reinterpret_cast<void **>(&resource.p), 0, 0))
        holder = resource->AsPropertyHolder();
    if (!holder)
        return;
    LoadCurve_0068D700(holder, 0xea023270, &auraCurve);
    LoadCurve_0068D700(holder, 0xea023275, &curve_0xe8);
    LoadCurve_0068D700(holder, 0xea023276, &curve_0xec);
    LoadCurve_0068D700(holder, 0xea023277, &curve_0xf0);
    LoadCurve_0068D700(holder, 0xea023278, &curve_0xf4);
    LoadCurve_0068D700(holder, 0xea023279, &curve_0xf8);
    LoadCurve_0068D700(holder, 0xea02327f, &curve_0xfc);
    LoadCurve_0068D700(holder, 0xea023280, &curve_0x100);
    int i;
    for (i = 0; i < 4; i++)
        LoadCurve_0068D700(holder, 0xea023271 + i, &wealthCurves[i]);
    factor_0x104 = 0.6f;
    factor_0x108 = 0.4f;
    GetPropertyFloat_0068D700(holder, 0xea02327a, &factor_0x104);
    GetPropertyFloat_0068D700(holder, 0xea02327b, &factor_0x108);
    GetPropertyInt_0068D700(holder, 0xea02327c, &amountKind0);
    GetPropertyInt_0068D700(holder, 0xea02327d, &amountKind1);
    GetPropertyInt_0068D700(holder, 0xea02327e, &amountKind2);
    for (AuraEntry_0068D700* e = gAuraTable_0068D700; e->key != 0; e++) {
        switch (e->kind) {
        case 0: e->value = amountKind0; break;
        case 1: e->value = amountKind1; break;
        case 2: e->value = amountKind2; break;
        }
    }
    for (i = 0; i < 4; i++) {
        pairFirst[i] = 0;
        pairSecond[i] = 0;
        std::vector<int> pair;
        if (GetPropertyInts_0068D700(holder, 0xea023290 + i, pair)) {
            pairFirst[i] = pair[0];
            pairSecond[i] = pair[1];
        }
    }
    limit_0x138 = 8;
    limit_0x13c = 0xc4;
    limit_0x140 = 0x10;
    std::vector<int> limits;
    GetPropertyUints_0068D700(holder, 0xea0232a0, limits);
    if (limits.size() == 3) {
        limit_0x13c = limits[0];
        limit_0x138 = limits[1];
        limit_0x140 = limits[2];
    }
    if (extraCurve) {
        delete extraCurve;
        extraCurve = 0;
    }
    if (holder->HasProperty(0xea0232a1)) {
        extraCurve = new cSC4ResponseCurve_0068D700;
        extraCurve->Load(&key, 0xea0232a1);
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
