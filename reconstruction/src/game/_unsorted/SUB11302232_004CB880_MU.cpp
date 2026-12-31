#include "cISC4Occupant.h"
class cISCPropertyHolder;
bool EvaluateAuraProperty_004CB880(int x, int z, char flag, cISCPropertyHolder *holder, unsigned int propertyID);
#pragma code_seg(".text$004CB880")
bool EvaluateOccupantAura_004CB880(int x, int z, char flag, cISC4Occupant *occupant)
{
    return EvaluateAuraProperty_004CB880(x, z, flag, occupant->AsPropertyHolder(), 0xAA60E745);
}
#pragma code_seg()
// submitted: wave6-d; model claude-opus-5-5
