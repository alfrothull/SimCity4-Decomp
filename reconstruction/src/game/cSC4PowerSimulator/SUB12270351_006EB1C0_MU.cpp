#include "cISC4Occupant.h"
struct cISCPropertyHolder;
struct SC4Percentage_006EB1C0 {
    float value;
    SC4Percentage_006EB1C0(float v) : value(v) {}
    operator float() const { return value; }
};
#define V4_006EB1C0(n) virtual void v##n##0(); virtual void v##n##4(); virtual void v##n##8(); virtual void v##n##c();
class cSC4PowerSimulator_006EB1C0 {
public:
    V4_006EB1C0(0) V4_006EB1C0(1) V4_006EB1C0(2) V4_006EB1C0(3) V4_006EB1C0(4) V4_006EB1C0(5) V4_006EB1C0(6) V4_006EB1C0(7) V4_006EB1C0(8) V4_006EB1C0(9) V4_006EB1C0(a)
    virtual void vb0_006EB1C0();
    virtual SC4Percentage_006EB1C0 GetCurrentPlantEfficiencyPercent_006EB1C0(cISC4Occupant* occupant);   // +0xb4
    unsigned long GetCurrentPowerProduced(cISC4Occupant* occupant);
};
bool __cdecl GetPropertyValue_006EB1C0(cISCPropertyHolder* holder, unsigned long id, unsigned long& value);   // 0x5FD480
#pragma code_seg(".text$006EB1C0")
unsigned long cSC4PowerSimulator_006EB1C0::GetCurrentPowerProduced(cISC4Occupant* occupant)
{
    unsigned long power = 0;
    if (occupant) {
        cISCPropertyHolder* holder = occupant->AsPropertyHolder();
        if (GetPropertyValue_006EB1C0(holder, 0x27812852, power))
            power = (unsigned long)(power * (float)GetCurrentPlantEfficiencyPercent_006EB1C0(occupant));
    }
    return power;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
