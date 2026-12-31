#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"
__forceinline void Unpack4444_00850FC0(cPixelChannels &p, unsigned c) { p.a = (c >> 16) & 0xf000; p.r = (c >> 12) & 0xf00; p.g = (c >> 8) & 0xf0; p.b = (c >> 4) & 0xf; }
__forceinline unsigned Pack4444_00850FC0(cPixelChannels &p)
{ p.r &= 0xf00; p.r += p.a & 0xfffff000; p.r += p.b & 0xf; p.r += p.g & 0xf0; return p.r | 0xffff0000; }
__forceinline unsigned short Blend4444_00850FC0(unsigned d, unsigned s, unsigned a)
{
    unsigned g = (((s & 0xf0) - (d & 0xf0)) * a + (((d & ~0xf) + 8) << 4)) & 0xf00;
    unsigned rb = (((s & 0xf0f) - (d & 0xf0f)) * a + ((d & ~0xf0) << 4) + 0x808) & 0xf0f0;
    return (unsigned short)(((g + rb) >> 4) | 0xf000);
}

#pragma code_seg(".text$00850FC0")
void FUN_00850FC0_00850FC0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned short *d = (unsigned short *)(ds.stride * y + ds.bits) + x;
        unsigned *row = (unsigned *)(((fl.dv * y + fl.v) >> 16) * ss.stride + ss.bits);
        unsigned u = fl.du * x + fl.u;
        for (int k = b - a; k; --k) {
            if ((row[u >> 16] & 0xffffff) != fl.colorKey) {
                unsigned c = MulColor(row[u >> 16], fl.color); int al = c >> 28;
                cPixelChannels p;
            Unpack4444_00850FC0(p, c);
            unsigned pk = Pack4444_00850FC0(p) | ~0xffff;
            *d = Blend4444_00850FC0(*d, pk, al);
            }
            ++d;
            u += fl.du;
        }
    } while (--n);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
