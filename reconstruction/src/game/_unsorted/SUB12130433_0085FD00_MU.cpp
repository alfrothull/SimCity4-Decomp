#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"
__forceinline unsigned Expand_0085FD00(unsigned v) { unsigned t = (-(int)((v >> 15) & 1) & 0xff000000) + (((v & 0x1f) + ((v & 0x3e0) + (v & 0x7c00) * 8) * 8) * 8); return t + ((t >> 5) & 0x70707); }

__forceinline void Unpack8888_0085FD00_0085FD00(cPixelChannels &p, unsigned c) { p.a = c >> 24; p.r = (c >> 16) & 0xff; p.g = (c >> 8) & 0xff; p.b = c & 0xff; }

#pragma code_seg(".text$0085FD00")
void FUN_0085FD00_0085FD00(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned char *d = (unsigned char *)(ds.stride * y + ds.bits) + x;
        unsigned short *row = (unsigned short *)(((fl.dv * y + fl.v) >> 16) * ss.stride + ss.bits);
        unsigned u = fl.du * x + fl.u;
        for (int k = b - a; k; --k) {
            cPixelChannels p;
            Unpack8888_0085FD00_0085FD00(p, MulColor(Expand_0085FD00(row[u >> 16]), fl.color));
            *d = (unsigned char)p.a;
            ++d;
            u += fl.du;
        }
    } while (--n);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
