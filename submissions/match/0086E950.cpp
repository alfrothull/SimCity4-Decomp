// flags: vc6 /Og /Oi /Ot /Oy /Ob1 /Gs /GF /MT /Zl
// Pipeline stage that reads PCM samples from memory.
struct PcmStage
{
    char pad_0x00[0x1c];
    char *data;             // 0x1c
    unsigned pos;           // 0x20  in samples
    unsigned end;           // 0x24
    int wide;               // 0x28  nonzero: 16-bit samples, zero: 8-bit
};
extern void (*g_b52a80)(int count, void *src, int *dst);
void MssLookup8to32(int count, void *src, int *dst);
void Clear_8688b0(void *dst, int bytes);
#pragma code_seg(".text$0086E950")
int FUN_0086e950(PcmStage *stage, int n, int unused, int *dst)
{
    unsigned pos = stage->pos;
    if (pos >= stage->end)
        return -1;
    stage->pos = pos + n;
    if (stage->pos < stage->end)
    {
        if (stage->wide)
            g_b52a80(n, (short *)stage->data + pos, dst);
        else
            MssLookup8to32(n, stage->data + pos, dst);
    }
    else
    {
        int avail = stage->end - pos;
        if (stage->wide)
            g_b52a80(avail, (short *)stage->data + pos, dst);
        else
            MssLookup8to32(avail, stage->data + pos, dst);
        Clear_8688b0(dst + avail, (n - avail) * 4);
    }
    return 1;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
