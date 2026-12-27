// Resets the aura effect table to its base values, then adds the effect of every tax rate that differs from the neutral rate (names inferred).
struct sAuraEffect_0068C000 { int id; int field_0x04; int tax; int baseEffect; int effect; };
extern sAuraEffect_0068C000 gAuraEffects_0068C000[];      // 0xB0D150, ends with id 0
extern const float DAT_00a81054_0068C000;
class cISC4BudgetSimulator_0068C000 { public: virtual void vfn_0x00_0068C000(); virtual void vfn_0x04_0068C000(); virtual void vfn_0x08_0068C000(); virtual void vfn_0x0c_0068C000(); virtual void vfn_0x10_0068C000(); virtual void vfn_0x14_0068C000(); virtual void vfn_0x18_0068C000(); virtual void vfn_0x1c_0068C000(); virtual void vfn_0x20_0068C000(); virtual void vfn_0x24_0068C000(); virtual void vfn_0x28_0068C000(); virtual void vfn_0x2c_0068C000(); virtual void vfn_0x30_0068C000(); virtual void vfn_0x34_0068C000(); virtual void vfn_0x38_0068C000(); virtual void vfn_0x3c_0068C000(); virtual void vfn_0x40_0068C000(); virtual void vfn_0x44_0068C000(); virtual void vfn_0x48_0068C000(); virtual void vfn_0x4c_0068C000(); virtual void vfn_0x50_0068C000(); virtual void vfn_0x54_0068C000(); virtual void vfn_0x58_0068C000(); virtual void vfn_0x5c_0068C000(); virtual void vfn_0x60_0068C000(); virtual void vfn_0x64_0068C000(); virtual void vfn_0x68_0068C000(); virtual void vfn_0x6c_0068C000(); virtual void vfn_0x70_0068C000(); virtual void vfn_0x74_0068C000(); virtual void vfn_0x78_0068C000(); virtual void vfn_0x7c_0068C000(); virtual void vfn_0x80_0068C000(); virtual void vfn_0x84_0068C000(); virtual void vfn_0x88_0068C000(); virtual void vfn_0x8c_0068C000(); virtual float GetTaxRate(int tax); };
extern cISC4BudgetSimulator_0068C000 *gBudget_0068C000;   // 0xB43D64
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
        cISC4BudgetSimulator_0068C000 *budget = gBudget_0068C000;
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
