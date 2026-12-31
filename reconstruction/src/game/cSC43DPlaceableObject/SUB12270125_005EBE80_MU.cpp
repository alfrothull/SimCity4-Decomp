// flags:
#include "cIS3DModelInstance.h"
#include "cISC43DRender.h"
extern cISC43DRender *DAT_00b43dd0_005EBE80;
struct cSC43DPlaceableObject_5EBE80_005EBE80 {
    char pad_0x0[6];
    short count;
    cIS3DModelInstance *single;
    cIS3DModelInstance **arr;
    char pad_0x10[0x1c];
    unsigned char flags;
    bool RemoveModel(cIS3DModelInstance *m);
};
#pragma code_seg(".text$005EBE80")
bool cSC43DPlaceableObject_5EBE80_005EBE80::RemoveModel(cIS3DModelInstance *m)
{
    if (flags & 2)
        DAT_00b43dd0_005EBE80->RemoveModel(m);
    if (single == m)
    {
        single->Release();
        if (count > 1)
        {
            single = arr[count - 2];
            arr[count - 2] = 0;
            if (count == 2)
            {
                delete[] arr;
                arr = 0;
            }
        }
        else
            single = 0;
        count--;
        return true;
    }
    if (arr)
    {
        int i = 0;
        int n = count - 1;
        for (; i < n; i++)
        {
            if (arr[i] == m)
            {
                arr[i]->Release();
                for (; i < n - 1; i++)
                    arr[i] = arr[i + 1];
                arr[i] = 0;
                if (i == 0)
                {
                    delete[] arr;
                    arr = 0;
                }
                count--;
                return true;
            }
        }
    }
    return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
