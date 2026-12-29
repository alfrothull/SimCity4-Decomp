// flags: vc6pp
// 192-bit generator state at 0xB50B44, most significant word first.
extern unsigned DAT_00b50b44[6];
#pragma code_seg(".text$00869380")
// Adds the words together with carry, then increments the whole state. Returns the top word.
unsigned FUN_00869380()
{
    unsigned carry, sum;
    carry = (sum = DAT_00b50b44[5] + DAT_00b50b44[4]) < DAT_00b50b44[5] || sum < DAT_00b50b44[4];
    DAT_00b50b44[4] = sum;
    sum += DAT_00b50b44[3] + carry;
    carry = sum < DAT_00b50b44[3];
    DAT_00b50b44[3] = sum;
    sum += DAT_00b50b44[2] + carry;
    carry = sum < DAT_00b50b44[2];
    DAT_00b50b44[2] = sum;
    sum += DAT_00b50b44[1] + carry;
    carry = sum < DAT_00b50b44[1];
    DAT_00b50b44[1] = sum;
    sum += DAT_00b50b44[0] + carry;
    DAT_00b50b44[0] = sum;
    if (++DAT_00b50b44[5] == 0 && ++DAT_00b50b44[4] == 0 && ++DAT_00b50b44[3] == 0 && ++DAT_00b50b44[2] == 0 && ++DAT_00b50b44[1] == 0)
        DAT_00b50b44[0] = ++sum;
    return sum;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
