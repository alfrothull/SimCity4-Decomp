#include "cRZAutoRefCount.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
extern cISC4City* DAT_00b43cec_00764BE0;
struct tBondEntry_00764BE0 {
    int field_0x00, field_0x04;
    unsigned long amount;                                                 // +0x08
    char pad_0x0c[0x14];
};
class cBondList_00764BE0_00764BE0 {
public:
    char pad_0x00[0x14];
    cRZAutoRefCount<cISC4BudgetSimulator> budgetSimulator;                // +0x14
    int field_0x18;
    tBondEntry_00764BE0* bonds;                                                    // +0x1c
    char pad_0x20[0x164];
    unsigned int bondCount;                                               // +0x184
    unsigned int firstNewBond;                                               // +0x188
    void IssueNewBonds();
};
#pragma code_seg(".text$00764BE0")
void cBondList_00764BE0_00764BE0::IssueNewBonds()
{
    if (bondCount > firstNewBond) {
        if (!budgetSimulator)
            budgetSimulator = DAT_00b43cec_00764BE0->GetBudgetSimulator();
        for (unsigned int i = firstNewBond; i < bondCount; i++)
            budgetSimulator->IssueBond(bonds[i].amount);
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
