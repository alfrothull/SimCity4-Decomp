// flags: vc6 /Og /Oi /Ot /Oy /Ob1 /Gs /GF /MT /Zl
#include <string.h>
struct ModuleBank
{
    int pad_0x00;
    unsigned int size;                  // 0x04
    int pad_0x08[5];
    unsigned int firstBank;               // 0x1c  offset of the first sound bank, 0 if none
    unsigned int firstBankSize;           // 0x20
    unsigned int secondBank;                 // 0x24  offset of the second sound bank, 0 if none
    unsigned int secondBankSize;             // 0x28
    int pad_0x2c;
    int *handles;                       // 0x30
};
typedef ModuleBank *(__cdecl *BankRealloc)(ModuleBank *bank, unsigned int newSize, unsigned int oldSize);
extern char DAT_00b50a78;
extern ModuleBank **DAT_00b508a4;
int __cdecl FUN_0086b340(int *handle, void *data);
int __cdecl FUN_0086b2a0(int handle);
int __cdecl FUN_0086b240(void *dst, int handle);
void __cdecl FUN_00864f60(ModuleBank *bank, int a, int b);
#pragma code_seg(".text$00867800")
int __cdecl FUN_00867800(ModuleBank *bank, int a, int b, BankRealloc reallocBank)
{
    int sampleHandle = -1;
    int extraHandle = -1;
    int sampleKind = 0;
    int extraKind = 0;
    if (!DAT_00b50a78)
        return -10;
    unsigned int size = bank->size;
    unsigned int header = size - bank->secondBankSize - bank->firstBankSize;
    int slot;
    for (slot = 0; slot < 16; slot++)
    {
        if (DAT_00b508a4[slot] == 0)
            break;
    }
    if (bank->firstBank > 0)
    {
        sampleKind = FUN_0086b340(&sampleHandle, (char *)bank + bank->firstBank);
        if (sampleKind < 0)
            return sampleKind;
    }
    if (bank->secondBank > 0)
    {
        extraKind = FUN_0086b340(&extraHandle, (char *)bank + bank->secondBank);
        if (extraKind < 0)
            return extraKind;
    }
    unsigned int newSize;
    if (sampleKind == 0 || extraKind == 0)
    {
        if (sampleKind == 7)
            newSize = FUN_0086b2a0(sampleHandle) + header;
        else if (extraKind == 7)
            newSize = FUN_0086b2a0(extraHandle) + header;
        else
            newSize = size;
    }
    else
        newSize = size;
    char *dst = (char *)reallocBank(bank, newSize, size);
    if (dst != (char *)bank)
    {
        memcpy(dst, bank, header);
        bank = (ModuleBank *)dst;
        dst += header;
        if (bank->firstBank > 0)
            FUN_0086b240(dst, sampleHandle);
        if (bank->secondBank > 0 && extraKind >= 0)
        {
            dst += FUN_0086b2a0(extraHandle);
            FUN_0086b240(dst, extraHandle);
        }
    }
    FUN_00864f60(bank, a, b);
    bank->handles[0] = sampleHandle;
    bank->handles[1] = extraHandle;
    DAT_00b508a4[slot] = bank;
    return slot;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00867800
