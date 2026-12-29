// flags: vc6pp
struct MemBlock { int offset; int size; };
struct MemHeap
{
    int base;               // 0x00
    MemBlock *blocks;       // 0x04  entry 0 of a table that grows downward: indices 0, -1, -2, ...
    int pad_0x08;
    unsigned top;           // 0x0c  end of the space for blocks, shrinks with every table entry
    int minFree;            // 0x10  least room left so far
    int count;              // 0x14  minus the number of blocks
};
extern "C" { extern MemHeap *DAT_00b50b14; }

struct G24Sn_008689C0 { int a, b, c; unsigned lim; };
extern G24Sn_008689C0 *G24Snd_008689C0;
#pragma code_seg(".text$008689C0")
void __cdecl G24Constrain_008689C0(unsigned *a, unsigned *b) { unsigned av = *a; unsigned lim = G24Snd_008689C0->lim; if (*b + av > lim) *b = lim - av; }
#pragma code_seg()

// Allocates a block in the first gap that is large enough, else behind the last block (sizes rounded up to 16);
// returns its address, 0 if there is no room.
#pragma code_seg(".text$00868A60")
void *__cdecl FUN_00868a60(int size)
{
    int i = 0;
    int j, start, avail;
    unsigned offset;
    size = (size + 15) & ~15;
    if (DAT_00b50b14->count == 0)
    {
        offset = 0;
        avail = DAT_00b50b14->top;
    }
    else
    {
        for (i = 0; i > DAT_00b50b14->count; i--)
        {
            if (i == 0)
                offset = 0;
            else
            {
                MemBlock *below = &DAT_00b50b14->blocks[i + 1];
                offset = below->offset + below->size;
            }
            avail = DAT_00b50b14->blocks[i].offset - offset;
            start = offset;
            G24Constrain_008689C0(&offset, (unsigned *)&avail);
            if (size <= avail)
            {
                for (j = DAT_00b50b14->count; j < i; j++)
                    DAT_00b50b14->blocks[j] = DAT_00b50b14->blocks[j + 1];
                goto found;
            }
        }
        MemBlock *below = &DAT_00b50b14->blocks[i + 1];
        offset = below->offset + below->size;
        avail = DAT_00b50b14->top - offset;
    }
    start = offset;
    G24Constrain_008689C0(&offset, (unsigned *)&avail);
    if (size > avail)
        return 0;
found:
    MemBlock *block = &DAT_00b50b14->blocks[i];
    block->offset = start;
    block->size = size;
    DAT_00b50b14->count--;
    DAT_00b50b14->top -= sizeof(MemBlock);
    int address = start + DAT_00b50b14->base;
    int left = DAT_00b50b14->top - start - size;
    if (left < DAT_00b50b14->minFree)
        DAT_00b50b14->minFree = left;
    return (void *)address;
}
#pragma code_seg()
// needs-merge-with: src/vc6pp/_unsorted/GM1721_008689C0_MU.cpp
// submitted: alfrothull; model claude-opus-5-6
// improves: 00868A60
// needs-merge-with: src/vc6pp/_unsorted/GM1721_008689C0_MU.cpp
