#include "cISC4BudgetSimulator.h"
// Resets the aura effect table to its base values, then adds the effect of every tax rate that differs from the neutral rate (names inferred).
struct sAuraEffect_0068C000 { int id; int field_0x04; int tax; int baseEffect; int effect; };
extern sAuraEffect_0068C000 gAuraEffects_0068C000[];      // 0xB0D150, ends with id 0
extern const float DAT_00a81054_0068C000;
extern cISC4BudgetSimulator *gBudget_0068C000;   // 0xB43D64
class cSC4ResponseCurve_0068C000 { public: float GetOutputValue(float x); };   // 0x5F4250
class cSC4AuraSimulator_0068C000
{
public:
    char pad_0x00[0x94];
    float taxRates[12];
    char pad_0xc4[0xfc - 0xc4];
    cSC4ResponseCurve_0068C000 *taxCurve;
    void ComputeTaxRateChangeEffect();
};
#pragma code_seg(".text$0068C000")
void cSC4AuraSimulator_0068C000::ComputeTaxRateChangeEffect()
{
    for (int j = 0; gAuraEffects_0068C000[j].id != 0; j++)
        gAuraEffects_0068C000[j].effect = gAuraEffects_0068C000[j].baseEffect;
    if (taxCurve)
    {
        cISC4BudgetSimulator *budget = gBudget_0068C000;
        for (int i = 0; i < 12; i++)
        {
            if (taxRates[i] == -1.0f)
                taxRates[i] = budget->GetTaxRate(i);
            else
            {
                float diff = budget->GetTaxRate(i) - taxRates[i];
                if (diff != 0.0f)
                {
                    int change = (int)taxCurve->GetOutputValue(diff);
                    for (int k = 0; gAuraEffects_0068C000[k].id != 0; k++)
                        if (gAuraEffects_0068C000[k].tax == i)
                            gAuraEffects_0068C000[k].effect = gAuraEffects_0068C000[k].baseEffect + change;
                }
            }
        }
    }
}
#pragma code_seg()
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
