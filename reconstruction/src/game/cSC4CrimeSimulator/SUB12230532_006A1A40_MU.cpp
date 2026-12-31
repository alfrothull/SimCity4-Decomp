#include <string>
namespace std
{
	// codegen-only: declared here, not defined, because the original calls the substring constructor (0x004089B0)
	template <> basic_string<char, char_traits<char>, allocator<char> >::basic_string(const basic_string<char, char_traits<char>, allocator<char> > &src, size_t position, size_t count, const allocator<char> &);
}
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }
#include "cRZString.h"
#include "cRZRandom.h"
//@@block 006A1A40
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include <vector>
#include "cRZAutoRefCount.h"

struct RZUnk_006A1A40_006A1A40 {
    virtual bool QueryInterface(uint32_t riid, void **ppv);
    virtual uint32_t AddRef();
    virtual uint32_t Release();
};

struct CrimeType_006A1A40_006A1A40 {
    uint32_t id;            // 00
    cRZString name;         // 04
    uint32_t mask[4];       // 18
    uint32_t a, b, c;       // 28
    bool result;            // 34
    bool notify;            // 35
    char pad36[2];
    float weight;           // 38
};

struct cISC4Occupant_006A1A40_006A1A40 : RZUnk_006A1A40_006A1A40 {
    virtual uint32_t GetValue();                 // 3
    virtual void v4(); virtual void v5_006A1A40_006A1A40(); virtual void v6_006A1A40_006A1A40(); virtual void v7_006A1A40_006A1A40(); virtual void v8_006A1A40_006A1A40(); virtual void v9_006A1A40_006A1A40(); virtual void v10_006A1A40_006A1A40();
    virtual const int *GetPurpose();             // 11
};

struct cISC4Lot_006A1A40_006A1A40 : RZUnk_006A1A40_006A1A40 {
    virtual void v3(); virtual void v4(); virtual void v5_006A1A40_006A1A40(); virtual void v6_006A1A40_006A1A40(); virtual void v7_006A1A40_006A1A40();
    virtual void v8_006A1A40_006A1A40(); virtual void v9_006A1A40_006A1A40(); virtual void v10_006A1A40_006A1A40(); virtual void v11_006A1A40_006A1A40(); virtual void v12_006A1A40_006A1A40();
    virtual void v13_006A1A40_006A1A40(); virtual void v14_006A1A40_006A1A40(); virtual void v15_006A1A40_006A1A40(); virtual void v16_006A1A40_006A1A40(); virtual void v17_006A1A40_006A1A40();
    virtual void v18_006A1A40_006A1A40(); virtual void v19_006A1A40_006A1A40(); virtual void v20_006A1A40_006A1A40(); virtual void GetLocation(int *x, int *z); virtual void v22_006A1A40_006A1A40();
    virtual void v23_006A1A40_006A1A40(); virtual void v24_006A1A40_006A1A40(); virtual void v25_006A1A40_006A1A40(); virtual void v26_006A1A40_006A1A40(); virtual void v27_006A1A40_006A1A40();
    virtual void v28_006A1A40_006A1A40(); virtual void v29_006A1A40_006A1A40(); virtual void v30_006A1A40_006A1A40(); virtual void v31_006A1A40_006A1A40(); virtual void v32_006A1A40_006A1A40();
    virtual void v33_006A1A40_006A1A40(); virtual void v34_006A1A40_006A1A40(); virtual int GetCondition(); virtual void v36_006A1A40_006A1A40(); virtual void v37_006A1A40_006A1A40();
    virtual void v38_006A1A40_006A1A40(); virtual void v39_006A1A40_006A1A40(); virtual void v40_006A1A40_006A1A40(); virtual void v41_006A1A40_006A1A40(); virtual void v42_006A1A40_006A1A40();
    virtual void v43_006A1A40_006A1A40(); virtual void v44_006A1A40_006A1A40(); virtual void v45_006A1A40_006A1A40(); virtual void v46_006A1A40_006A1A40(); virtual void v47_006A1A40_006A1A40();
    virtual cISC4Occupant_006A1A40_006A1A40 *GetBuilding();        // 48
};

struct CrimeEvent_006A1A40_006A1A40 {
    cRZAutoRefCount<cISC4Lot_006A1A40_006A1A40> lot;   // 00
    uint32_t type;          // 04
    cRZString name;         // 08
    uint32_t a, b, c;       // 1c
    bool done;              // 28
    CrimeEvent_006A1A40_006A1A40() : a(0), b(0), c(0) {}
};

struct cISC4Effect_006A1A40_006A1A40 : RZUnk_006A1A40_006A1A40 {
    virtual void v3();
    virtual void SetTarget(uint32_t v);          // 4
    virtual void v5_006A1A40_006A1A40(); virtual void v6_006A1A40_006A1A40(); virtual void v7_006A1A40_006A1A40(); virtual void v8_006A1A40_006A1A40();
    virtual void Start(int mode);                // 9
};

struct cISC4EffectFactory_006A1A40_006A1A40 {
    virtual bool QueryInterface(uint32_t riid, void **ppv);
};

inline cISC4Effect_006A1A40_006A1A40 *CreateEffect_006A1A40_006A1A40(cISC4EffectFactory_006A1A40_006A1A40 *factory)
{
    cRZAutoRefCount<cISC4Effect_006A1A40_006A1A40> created;
    factory->QueryInterface(0x49b43f57, created.AsPPVoid());
    cISC4Effect_006A1A40_006A1A40 *effect = created;
    if (effect)
        effect->AddRef();
    return effect;
}

struct cISC4EffectMgr_006A1A40_006A1A40 {
    virtual void v0_006A1A40_006A1A40(); virtual void v1_006A1A40_006A1A40(); virtual void v2_006A1A40_006A1A40(); virtual void v3();
    virtual void v4(); virtual void v5_006A1A40_006A1A40(); virtual void v6_006A1A40_006A1A40();
    virtual cISC4EffectFactory_006A1A40_006A1A40 *GetFactory(uint32_t id);   // 7
};

struct cISC4World_006A1A40_006A1A40 {
    virtual void v0_006A1A40_006A1A40(); virtual void v1_006A1A40_006A1A40(); virtual void v2_006A1A40_006A1A40(); virtual void v3(); virtual void v4();
    virtual void v5_006A1A40_006A1A40(); virtual void v6_006A1A40_006A1A40(); virtual void v7_006A1A40_006A1A40(); virtual void v8_006A1A40_006A1A40(); virtual void v9_006A1A40_006A1A40();
    virtual void v10_006A1A40_006A1A40(); virtual void v11_006A1A40_006A1A40(); virtual void v12_006A1A40_006A1A40(); virtual void v13_006A1A40_006A1A40(); virtual void v14_006A1A40_006A1A40();
    virtual void v15_006A1A40_006A1A40(); virtual void v16_006A1A40_006A1A40(); virtual void v17_006A1A40_006A1A40(); virtual void v18_006A1A40_006A1A40(); virtual void v19_006A1A40_006A1A40();
    virtual void v20_006A1A40_006A1A40(); virtual void v21_006A1A40_006A1A40(); virtual void v22_006A1A40_006A1A40(); virtual void v23_006A1A40_006A1A40(); virtual void v24_006A1A40_006A1A40();
    virtual void v25_006A1A40_006A1A40(); virtual void v26_006A1A40_006A1A40(); virtual void v27_006A1A40_006A1A40(); virtual void v28_006A1A40_006A1A40(); virtual void v29_006A1A40_006A1A40();
    virtual void v30_006A1A40_006A1A40(); virtual void v31_006A1A40_006A1A40(); virtual void v32_006A1A40_006A1A40(); virtual void v33_006A1A40_006A1A40(); virtual void v34_006A1A40_006A1A40();
    virtual void v35_006A1A40_006A1A40(); virtual void v36_006A1A40_006A1A40(); virtual void v37_006A1A40_006A1A40(); virtual void v38_006A1A40_006A1A40(); virtual void v39_006A1A40_006A1A40();
    virtual void v40_006A1A40_006A1A40(); virtual void v41_006A1A40_006A1A40(); virtual void v42_006A1A40_006A1A40(); virtual void v43_006A1A40_006A1A40(); virtual void v44_006A1A40_006A1A40();
    virtual void v45_006A1A40_006A1A40(); virtual void v46_006A1A40_006A1A40(); virtual void v47_006A1A40_006A1A40(); virtual void v48_006A1A40_006A1A40(); virtual void v49_006A1A40_006A1A40();
    virtual void v50_006A1A40_006A1A40(); virtual void v51_006A1A40_006A1A40(); virtual void v52_006A1A40_006A1A40(); virtual void v53_006A1A40_006A1A40(); virtual void v54_006A1A40_006A1A40();
    virtual void v55_006A1A40_006A1A40(); virtual void v56_006A1A40_006A1A40(); virtual void v57_006A1A40_006A1A40(); virtual void v58_006A1A40_006A1A40(); virtual void v59_006A1A40_006A1A40();
    virtual void v60_006A1A40_006A1A40(); virtual void v61_006A1A40_006A1A40(); virtual void v62_006A1A40_006A1A40(); virtual void v63_006A1A40_006A1A40(); virtual void v64_006A1A40_006A1A40();
    virtual void v65_006A1A40_006A1A40(); virtual void v66_006A1A40_006A1A40(); virtual void v67_006A1A40_006A1A40(); virtual void v68_006A1A40_006A1A40(); virtual void v69_006A1A40_006A1A40();
    virtual void v70_006A1A40_006A1A40(); virtual void v71_006A1A40_006A1A40();
    virtual cISC4EffectMgr_006A1A40_006A1A40 *GetEffectMgr();      // 72
};
extern cISC4World_006A1A40_006A1A40 *g_World_006A1A40_006A1A40;   // 0xB43CEC

struct cIGZMessage2Standard_006A1A40_006A1A40 : RZUnk_006A1A40_006A1A40 {
    virtual void v3(); virtual void v4();
    virtual void SetType(uint32_t t);            // 5
    virtual void v6_006A1A40_006A1A40(); virtual void v7_006A1A40_006A1A40(); virtual void v8_006A1A40_006A1A40(); virtual void v9_006A1A40_006A1A40(); virtual void v10_006A1A40_006A1A40();
    virtual void SetData1(uint32_t v);           // 11
    virtual void v12_006A1A40_006A1A40(); virtual void v13_006A1A40_006A1A40(); virtual void v14_006A1A40_006A1A40(); virtual void v15_006A1A40_006A1A40(); virtual void v16_006A1A40_006A1A40();
    virtual void v17_006A1A40_006A1A40(); virtual void v18_006A1A40_006A1A40(); virtual void v19_006A1A40_006A1A40(); virtual void v20_006A1A40_006A1A40(); virtual void v21_006A1A40_006A1A40();
    virtual void v22_006A1A40_006A1A40(); virtual void v23_006A1A40_006A1A40(); virtual void v24_006A1A40_006A1A40(); virtual void v25_006A1A40_006A1A40(); virtual void v26_006A1A40_006A1A40();
    virtual void v27_006A1A40_006A1A40(); virtual void v28_006A1A40_006A1A40(); virtual void v29_006A1A40_006A1A40();
    virtual void SetString(void *p);              // 30
    virtual void v31_006A1A40_006A1A40(); virtual void v32_006A1A40_006A1A40();
    virtual void SetIGZUnknown(void *p);              // 33
};

struct cRZMessage2Standard_006A1A40_006A1A40 : cIGZMessage2Standard_006A1A40_006A1A40 {
    static void *operator new(size_t n);
    cRZMessage2Standard_006A1A40_006A1A40();
    char body[0x28];
};

struct cIGZMessageServer2_006A1A40_006A1A40 {
    virtual void v0_006A1A40_006A1A40(); virtual void v1_006A1A40_006A1A40(); virtual void v2_006A1A40_006A1A40(); virtual void v3();
    virtual void MessagePost(cIGZMessage2Standard_006A1A40_006A1A40 *msg, bool sync);   // 4
};

struct cISC4ZoneManager_006A1A40_006A1A40 {
    virtual void v0_006A1A40_006A1A40(); virtual void v1_006A1A40_006A1A40(); virtual void v2_006A1A40_006A1A40(); virtual void v3(); virtual void v4(); virtual void v5_006A1A40_006A1A40();
    virtual void v6_006A1A40_006A1A40(); virtual void v7_006A1A40_006A1A40(); virtual void v8_006A1A40_006A1A40(); virtual void v9_006A1A40_006A1A40(); virtual void v10_006A1A40_006A1A40(); virtual void v11_006A1A40_006A1A40();
    virtual int GetZoneType(int x, int z);       // 12
};
extern cISC4ZoneManager_006A1A40_006A1A40 *g_ZoneManager_006A1A40_006A1A40;           // 0xB43D14

extern cRZRandomSuper g_CrimeRandom_006A1A40_006A1A40;                  // 0xB48630
extern std::vector<CrimeType_006A1A40_006A1A40 *> g_CrimeTypes_006A1A40_006A1A40;    // 0xB48620

namespace std
{
	// codegen-only: the grow path (0x0051CA60) with its body visible but not inlined, as in the original
	template <> __declspec(noinline) void vector<CrimeEvent_006A1A40_006A1A40 *>::_M_insert_overflow(CrimeEvent_006A1A40_006A1A40 **position, CrimeEvent_006A1A40_006A1A40 *const &value, const __true_type &, size_type count, bool atEnd)
	{
		const size_type oldSize = size();
		const size_type length = oldSize + (max)(oldSize, count);
		pointer newStart = _M_end_of_storage.allocate(length);
		pointer newFinish = (pointer)__copy_trivial(_M_start, position, newStart);
		newFinish = fill_n(newFinish, count, value);
		if (!atEnd)
			newFinish = (pointer)__copy_trivial(position, _M_finish, newFinish);
		_M_clear();
		_M_set(newStart, newFinish, newStart + length);
	}
}

struct cSC4CrimeSimulator_006A1A40_006A1A40 {
    char pad0[0x4c];
    cIGZMessageServer2_006A1A40_006A1A40 *msgServer;               // 4c
    char pad50[0x70 - 0x50];
    std::vector<CrimeEvent_006A1A40_006A1A40 *> events;            // 70

    char AddCrimeEvent(cISC4Lot_006A1A40_006A1A40 *lot);
    bool GetLotBits(cISC4Lot_006A1A40_006A1A40 *lot, uint32_t *zoneMask, uint32_t *wealthMask, uint32_t *purposeMask, uint32_t *densityMask);   // 0x0069F850
};

// codegen-only: the integrated body of 0x0069F850, visible but not inlined, so cl can reuse the mask slots afterwards
inline __declspec(noinline) bool cSC4CrimeSimulator_006A1A40_006A1A40::GetLotBits(cISC4Lot_006A1A40_006A1A40 *lot, uint32_t *zoneMask, uint32_t *wealthMask, uint32_t *purposeMask, uint32_t *densityMask)
{
    *zoneMask = 0x80000000;
    *wealthMask = 0x80000000;
    *purposeMask = 0x80000000;
    *densityMask = 0x80000000;
    int x, z;
    lot->GetLocation(&x, &z);
    switch (g_ZoneManager_006A1A40_006A1A40->GetZoneType(x, z))
    {
    case 1: case 2: case 3:
        *zoneMask = 1;
        break;
    case 4: case 5: case 6:
        *zoneMask = 2;
        break;
    case 7: case 8: case 9:
        *zoneMask = 4;
        break;
    }
    switch (lot->GetCondition())
    {
    case 0: case 1:
        *densityMask = 1;
        break;
    case 2: case 3: case 5: case 6:
        *densityMask = 2;
        break;
    case 4:
        *densityMask = 4;
        break;
    }
    cISC4Occupant_006A1A40_006A1A40 *building = lot->GetBuilding();
    if (building)
    {
        const int *purpose = building->GetPurpose();
        *wealthMask = 1 << (purpose[1] - 1);
        if (purpose[0] == 0)
        {
            *purposeMask = 0x100;
            return true;
        }
        *purposeMask = 1 << (purpose[0] - 1);
        return true;
    }
    *purposeMask = 0x100;
    return true;
}

#pragma code_seg(".text$006A1A40")
char cSC4CrimeSimulator_006A1A40_006A1A40::AddCrimeEvent(cISC4Lot_006A1A40_006A1A40 *lot)
{
    uint32_t m0, m1, m2, m3;
    GetLotBits(lot, &m0, &m1, &m2, &m3);
    std::vector<unsigned long> matches;
    float total = 0.0f;
    CrimeType_006A1A40_006A1A40 *type;
    for (uint32_t i = 0; i < g_CrimeTypes_006A1A40_006A1A40.size(); ++i)
    {
        type = g_CrimeTypes_006A1A40_006A1A40[i];
        if ((type->mask[0] & m0) && (type->mask[1] & m1) &&
            (type->mask[2] & m2) && (type->mask[3] & m3))
        {
            total += type->weight;
            matches.push_back(i);
        }
    }
    if (matches.empty())
        return 0;

    float r = (float)g_CrimeRandom_006A1A40_006A1A40.RandomDoubleRangeUniform(0.0, total);
    for (uint32_t j = 0; r >= 0.0f && j < matches.size(); ++j)
    {
        type = g_CrimeTypes_006A1A40_006A1A40[matches[j]];
        r -= type->weight;
    }

    CrimeEvent_006A1A40_006A1A40 *ev = new CrimeEvent_006A1A40_006A1A40;
    ev->lot = lot;
    ev->type = type->id;
    ev->name = type->name;
    ev->a = type->a;
    ev->b = type->b;
    ev->c = type->c;
    ev->done = false;
    events.push_back(ev);

    if (type->notify)
    {
        cISC4Occupant_006A1A40_006A1A40 *bld = lot->GetBuilding();
        if (bld)
        {
            cISC4EffectMgr_006A1A40_006A1A40 *mgr = g_World_006A1A40_006A1A40->GetEffectMgr();
            if (mgr)
            {
                cISC4Effect_006A1A40_006A1A40 *eff = CreateEffect_006A1A40_006A1A40(mgr->GetFactory(0x621cda33));
                eff->SetTarget(bld->GetValue());
                eff->Start(2);
                eff->Release();
            }
        }
    }

    cRZMessage2Standard_006A1A40_006A1A40 *msg = new cRZMessage2Standard_006A1A40_006A1A40;
    msg->AddRef();
    msg->SetType(0x0a159d95);
    msg->SetData1(ev->type);
    msg->SetIGZUnknown(ev->lot.p);
    msg->SetString(new cRZString(ev->name));
    msgServer->MessagePost(msg, false);
    msg->Release();
    return type->result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// submitted: ploppable-llama; model claude-opus-5-5
