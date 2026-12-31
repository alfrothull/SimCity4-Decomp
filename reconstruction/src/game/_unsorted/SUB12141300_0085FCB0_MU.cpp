#include <string.h>
#include "GZDrawSoftRender.h"
#pragma code_seg(".text$0085FCB0")
void FUN_0085fcb0_0085FCB0(unsigned *r, int n, cGZBufferSurfaceDesc ds)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        r += 2;
        unsigned char *d = (unsigned char *)(ds.bits + y * ds.stride) + x;
        unsigned c = b - a;
        while (c) {
            memset(d, 0xff, c);
            c = 0;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
