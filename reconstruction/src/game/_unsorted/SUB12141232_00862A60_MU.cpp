#include "GZDrawSoftRender.h"

__forceinline void Unpack_00862A60(cPixelChannels &p, unsigned c) { p.a = c >> 24; p.r = (c >> 16) & 0xff; p.g = (c >> 8) & 0xff; p.b = c & 0xff; }
#pragma code_seg(".text$00862A60")
void FUN_00862A60_00862A60(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, unsigned uo, unsigned vo)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned y = a >> 16;
        unsigned x = a & 0xffff;
        unsigned char *d = (unsigned char *)(ds.stride * y + ds.bits) + x;
        unsigned u = (x + uo) % ss.width;
        unsigned v = (y + vo) % ss.height;
        unsigned *row = (unsigned *)(v * ss.stride + ss.bits);
        unsigned *s = row + u;
        for (int c = b - a; c; --c) {
            cPixelChannels p; Unpack_00862A60(p, *s); *d = (unsigned char)p.a;
            ++d; ++s;
            if (++u >= ss.width) { u = 0; s = row; }
        }
    } while (--n);
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
