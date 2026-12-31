#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"
__forceinline unsigned Expand_00861EE0(unsigned v) { unsigned g = (v & 0x7e0) << 5; unsigned t = ((g + (g >> 6)) & 0xff00) + (((((v & 0xf800) + 0xff0000) << 5) + (v & 0x1f)) * 8); return t + ((t >> 5) & 0x70007); }

__forceinline void Unpack8888_00861EE0_00861EE0(cPixelChannels &p, unsigned c) { p.a = c >> 24; p.r = (c >> 16) & 0xff; p.g = (c >> 8) & 0xff; p.b = c & 0xff; }

#pragma code_seg(".text$00861EE0")
void FUN_00861EE0_00861EE0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned x = a & 0xffff, y = a >> 16;
        unsigned char *d = (unsigned char *)(ds.stride * y + ds.bits) + x;
        unsigned short *s = (unsigned short *)(ss.stride * y + ss.bits) + x;
        for (int k = b - a; k != 0; --k) {
            unsigned v = *s;
            if ((v & 0xffff) != fl.colorKey) {
                cPixelChannels p;
            Unpack8888_00861EE0_00861EE0(p, MulColor(Expand_00861EE0(v), fl.color));
            *d = (unsigned char)p.a;
            }
            ++d; ++s;
        }
    } while (--n);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
