// Chance that the fire budgetSimulator strike: 1 - product of (1 - chance) over all budgetSimulator (names inferred).
#include <list>
class cISCPropertyHolder_006AD950;
struct SC4Percentage_006AD950 { float value; SC4Percentage_006AD950() : value(0) {} };
struct sStationInfo_006AD950 { unsigned long id; int field_0x04[3]; long funding; int field_0x14[2]; SC4Percentage_006AD950 strength; };
#define V_006AD950(n) virtual void vfn_##n();
#define V4_006AD950(n) V_006AD950(n##0) V_006AD950(n##1) V_006AD950(n##2) V_006AD950(n##3)
#define V16_006AD950(n) V4_006AD950(n##0) V4_006AD950(n##1) V4_006AD950(n##2) V4_006AD950(n##3)
class cISC4Occupant_006AD950 { public: V4_006AD950(a) V_006AD950(b) V_006AD950(c) virtual cISCPropertyHolder_006AD950 *AsPropertyHolder(); };
class cISC4BudgetSimulator_006AD950 { public: V16_006AD950(a) V16_006AD950(b) V16_006AD950(c) V_006AD950(d) V_006AD950(e) V_006AD950(f) virtual bool GetBudgetItemForPurpose(cISCPropertyHolder_006AD950 *holder, unsigned long type, sStationInfo_006AD950 *info); };
class cSC4ResponseCurve_006AD950 { public: float GetOutputValue(float x); };
extern SC4Percentage_006AD950 gNone_006AD950;      // 0xB49034
extern SC4Percentage_006AD950 gFull_006AD950;      // 0xB0D28C
class cSC4FireProtectionSimulator_006AD950
{
public:
    char pad_0x00[0x74];
    cISC4BudgetSimulator_006AD950 *budgetSimulator;
    char pad_0x78[0x88 - 0x78];
    std::list<cISC4Occupant_006AD950 *> occupants;
    char pad_0x8c[0xa4 - 0x8c];
    bool strike;
    char pad_0xa5[0xb0 - 0xa5];
    unsigned long type;
    char pad_0xb4[0xf0 - 0xb4];
    cSC4ResponseCurve_006AD950 curve;
    SC4Percentage_006AD950 GetChanceOfStrike();
};
#pragma code_seg(".text$006AD950")
SC4Percentage_006AD950 cSC4FireProtectionSimulator_006AD950::GetChanceOfStrike()
{
    SC4Percentage_006AD950 chance = gNone_006AD950;
    if (strike)
        chance = gFull_006AD950;
    else
    {
        for (std::list<cISC4Occupant_006AD950 *>::iterator it = occupants.begin(), end = occupants.end(); it != end; ++it)
        {
            SC4Percentage_006AD950 strength = gFull_006AD950;
            sStationInfo_006AD950 info;
            if (budgetSimulator->GetBudgetItemForPurpose((*it)->AsPropertyHolder(), type, &info))
                strength = info.strength;
            float response = curve.GetOutputValue(strength.value * 100.0f);
            strength.value = response * 0.01f;
            chance.value = chance.value + strength.value - chance.value * strength.value;
        }
    }
    return chance;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
