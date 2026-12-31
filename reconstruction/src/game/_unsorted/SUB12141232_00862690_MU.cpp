#include "GZDrawSoftRender.h"

__forceinline void Unpack_00862690(cPixelChannels &p, unsigned c) { p.a = c >> 24; p.r = (c >> 16) & 0xff; p.g = (c >> 8) & 0xff; p.b = c & 0xff; }
#pragma code_seg(".text$00862690")
void FUN_00862690_00862690(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned char *d = (unsigned char *)(ds.stride * y + ds.bits);
        unsigned *s = (unsigned *)(ss.stride * y + ss.bits);
        r += 2;
        d += x; s += x;
        for (int c = b - a; c; --c) {
            cPixelChannels p; Unpack_00862690(p, *s);
            *d++ = p.a;
            ++s;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
