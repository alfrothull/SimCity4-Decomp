#include "cRZString.h"
#include "cRZRandom.h"
void __cdecl FUN_00662be0(cRZString *a, cRZString *b);
#pragma code_seg(".text$00777700")
void __cdecl random_shuffle(cRZString *first, cRZString *last, cRZRandom *rng)
{
    if (first == last)
        return;
    for (cRZString *i = first + 1; i != last; ++i)
        FUN_00662be0(i, first + rng->RandomUint32Uniform((i - first) + 1));
}
#pragma code_seg()
