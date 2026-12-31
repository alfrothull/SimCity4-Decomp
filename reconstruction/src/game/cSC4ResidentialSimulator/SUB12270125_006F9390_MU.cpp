#include <list>
#include "cISC4Occupant.h"
struct cS3DFloat_006F9390 { float v; cS3DFloat_006F9390() {} cS3DFloat_006F9390(float f) : v(f) {}
  cS3DFloat_006F9390 operator+(const cS3DFloat_006F9390 &o) const { return cS3DFloat_006F9390(v + o.v); }
  cS3DFloat_006F9390 operator-(const cS3DFloat_006F9390 &o) const { return cS3DFloat_006F9390(v - o.v); }
  cS3DFloat_006F9390 operator*(const cS3DFloat_006F9390 &o) const { return cS3DFloat_006F9390(v * o.v); } };
extern cS3DFloat_006F9390 g_b4af90_006F9390;
extern cS3DFloat_006F9390 g_b0d440_006F9390;
class cISCPropertyHolder;
struct cSC4ResponseCurve_006F9390 { char data[0x20]; float GetValue(float x); };
struct DepartmentBudgetTuning_006F9390 {
    char pad_0x00[0x24];
    cSC4ResponseCurve_006F9390 strikeCurve; // +0x24
    bool strikesDisabled;          // +0x44
};
bool __cdecl GetPropertyValue_006F9390(cISCPropertyHolder *holder, unsigned int id, cS3DFloat_006F9390 &value); // 0x5FD4F0
struct cSC4ResidentialSimulator_006F9390 {
    cS3DFloat_006F9390 GetChanceOfStrike(DepartmentBudgetTuning_006F9390 &tuning, std::list<cISC4Occupant *> &buildings, unsigned int fundingProperty, unsigned int type);
};
#pragma code_seg(".text$006F9390")
cS3DFloat_006F9390 cSC4ResidentialSimulator_006F9390::GetChanceOfStrike(DepartmentBudgetTuning_006F9390 &tuning, std::list<cISC4Occupant *> &buildings, unsigned int fundingProperty, unsigned int type)
{
    cS3DFloat_006F9390 chance = g_b4af90_006F9390;
    if (tuning.strikesDisabled)
        chance = g_b0d440_006F9390;
    else
    {
        cS3DFloat_006F9390 buildingChance = g_b4af90_006F9390;
        cS3DFloat_006F9390 funding = g_b4af90_006F9390;
        for (std::list<cISC4Occupant *>::iterator it = buildings.begin(), end = buildings.end(); it != end; ++it)
        {
            cISC4Occupant *building = *it;
            if (building->IsOccupantGroup(type))
            {
                cS3DFloat_006F9390 value;
                if (GetPropertyValue_006F9390(building->AsPropertyHolder(), fundingProperty, value))
                    funding = value;
                buildingChance = tuning.strikeCurve.GetValue(funding.v * 100.0f) * 0.01f;
            }
            chance = buildingChance + chance - buildingChance * chance;
        }
    }
    return chance;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
