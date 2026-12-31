#include "GZDrawSoftRender.h"

__forceinline void Unpack_00862850(cPixelChannels &p, unsigned c) { p.a = c >> 24; p.r = (c >> 16) & 0xff; p.g = (c >> 8) & 0xff; p.b = c & 0xff; }
#pragma code_seg(".text$00862850")
void FUN_00862850_00862850(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo t)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned char *d = (unsigned char *)(ds.stride * y + ds.bits) + x;
        unsigned *s = (unsigned *)(((t.dv * y + t.v) >> 16) * ss.stride + ss.bits);
        unsigned u = t.du * x + t.u;
        for (int c = b - a; c; --c) {
            cPixelChannels p; Unpack_00862850(p, s[u >> 16]);
            *d++ = p.a;
            u += t.du;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
