// Chance that the police budgetSimulator strike: 1 - product of (1 - chance) over all budgetSimulator (names inferred).
#include <list>
#include "cISC4BudgetSimulator.h"
#include "cISC4Occupant.h"
struct SC4Percentage_006E0F90 { float value; SC4Percentage_006E0F90() : value(0) {} };
struct BudgetItem { unsigned long id; int field_0x04[3]; long funding; int field_0x14[2]; SC4Percentage_006E0F90 strength; };
class cSC4ResponseCurve_006E0F90 { public: float GetOutputValue(float x); };
extern SC4Percentage_006E0F90 gNone_006E0F90;      // 0xB49B64
extern SC4Percentage_006E0F90 gFull_006E0F90;      // 0xB0D3FC
class cSC4PoliceSimulator_006E0F90
{
public:
    char pad_0x00[0x74];
    cISC4BudgetSimulator *budgetSimulator;
    char pad_0x78[0x88 - 0x78];
    std::list<cISC4Occupant *> occupants;
    char pad_0x8c[0xa4 - 0x8c];
    bool strike;
    char pad_0xa5[0xb0 - 0xa5];
    unsigned long type;
    char pad_0xb4[0x134 - 0xb4];
    cSC4ResponseCurve_006E0F90 curve;
    SC4Percentage_006E0F90 GetChanceOfStrike();
};
#pragma code_seg(".text$006E0F90")
SC4Percentage_006E0F90 cSC4PoliceSimulator_006E0F90::GetChanceOfStrike()
{
    SC4Percentage_006E0F90 chance = gNone_006E0F90;
    if (strike)
        chance = gFull_006E0F90;
    else
    {
        for (std::list<cISC4Occupant *>::iterator it = occupants.begin(), end = occupants.end(); it != end; ++it)
        {
            SC4Percentage_006E0F90 strength = gFull_006E0F90;
            BudgetItem info;
            if (budgetSimulator->GetBudgetItemForPurpose((*it)->AsPropertyHolder(), type, reinterpret_cast<cISC4BudgetSimulator::BudgetItem &>(info)))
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
