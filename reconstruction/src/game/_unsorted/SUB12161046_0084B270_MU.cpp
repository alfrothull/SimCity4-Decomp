// span loop: 16-bit 4444 destination = scaled (16.16 u/v stepping) 16-bit 1-5-5-5 texture expanded to 8888 * colour (MMX kernel MulColor, sc4_mmx.h)
#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"

// 8888 -> 4444 through a component struct (unpack, then pack: both mask, as the original does)
__forceinline void Unpack4444_0084B270(cPixelChannels &p, unsigned c)
{ p.a = (c >> 16) & 0xf000; p.r = (c >> 12) & 0xf00; p.g = (c >> 8) & 0xf0; p.b = (c >> 4) & 0xf; }
__forceinline unsigned short Pack4444_0084B270(cPixelChannels &p)
{
    p.r = (p.r & 0xf00) + (p.g & 0xf0);
    p.r += p.b & 0xf;
    p.a &= 0xf000;
    p.r += p.a;
    return (unsigned short)(p.r | 0xffff0000);
}

__forceinline unsigned Expand_0084B270(unsigned v) { unsigned t = (-(int)((v >> 15) & 1) & 0xff000000) + (((v & 0x1f) + ((v & 0x3e0) + (v & 0x7c00) * 8) * 8) * 8); return t + ((t >> 5) & 0x70707); }

#pragma code_seg(".text$0084B270")
void FUN_0084B270_0084B270(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned short *d = (unsigned short *)(ds.stride * y + ds.bits) + x;
        unsigned short *row = (unsigned short *)(((fl.dv * y + fl.v) >> 16) * ss.stride + ss.bits);
        unsigned u = fl.du * x + fl.u;
        for (int k = b - a; k; --k) {
            if ((row[u >> 16] & 0x7fff) != fl.colorKey) {
                cPixelChannels p;
                Unpack4444_0084B270(p, MulColor(Expand_0084B270(row[u >> 16]), fl.color));
                *d = Pack4444_0084B270(p);
            }
            ++d;
            u += fl.du;
        }
    } while (--n);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
