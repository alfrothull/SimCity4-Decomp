// flags: vc6 /Og /Oi /Ot /Oy /Ob1 /Gs /GF /MT /Zl
// 192-bit generator state at 0xB50B44, most significant word first.
extern unsigned g_random_44, g_random_48, g_random_4c, g_random_50, g_random_54, g_random_58;
#pragma code_seg(".text$00869380")
// Adds the words together with carry, then increments the whole state. Returns the top word.
unsigned FUN_00869380()
{
    unsigned sum = g_random_58 + g_random_54;
    unsigned carry = (sum < g_random_58 || sum < g_random_54) ? 1 : 0;
    g_random_54 = sum;
    sum += g_random_50 + carry;
    carry = sum < g_random_50;
    g_random_50 = sum;
    sum += g_random_4c + carry;
    carry = sum < g_random_4c;
    g_random_4c = sum;
    sum += g_random_48 + carry;
    carry = sum < g_random_48;
    g_random_48 = sum;
    sum += g_random_44 + carry;
    g_random_44 = sum;
    if (++g_random_58 == 0 && ++g_random_54 == 0 && ++g_random_50 == 0 && ++g_random_4c == 0 && ++g_random_48 == 0)
        g_random_44 = ++sum;
    return sum;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// fixes-bug: the function returns the top state word; the old draft was void
// improves: 00869380
