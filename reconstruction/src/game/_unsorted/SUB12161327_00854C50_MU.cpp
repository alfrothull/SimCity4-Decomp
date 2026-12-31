#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"
__forceinline void Unpack4444_00854C50(cPixelChannels &p, unsigned c)
{ p.a = (c >> 16) & 0xf000; p.r = (c >> 12) & 0xf00; p.g = (c >> 8) & 0xf0; p.b = (c >> 4) & 0xf; }
__forceinline unsigned Pack4444_00854C50(cPixelChannels &p)
{
    p.r &= 0xf00;
    p.r += p.a & 0xfffff000;
    p.r += p.b & 0xf;
    p.r += p.g & 0xf0;
    return p.r | 0xffff0000;
}
__forceinline unsigned short Blend4444_00854C50(unsigned d, unsigned s, unsigned a)
{
    unsigned g = (((s & 0xf0) - (d & 0xf0)) * a + (((d & ~0xf) + 8) << 4)) & 0xf00;
    unsigned rb = (((s & 0xf0f) - (d & 0xf0f)) * a + ((d & ~0xf0) << 4) + 0x808) & 0xf0f0;
    return (unsigned short)(((g + rb) >> 4) | 0xf000);
}

#pragma code_seg(".text$00854C50")
void FUN_00854C50_00854C50(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned y = a >> 16;
        unsigned x = a & 0xffff;
        unsigned short *d = (unsigned short *)(ds.stride * y + ds.bits) + x;
        unsigned u = (x + fl.u) % ss.width;
        unsigned v = (y + fl.v) % ss.height;
        unsigned char *row = (unsigned char *)(v * ss.stride + ss.bits);
        unsigned char *s = row + u;
        for (int k = b - a; k; --k) {
            if (fl.colorKey) {
                unsigned c = MulColor((*s << 24) + 0xffffff, fl.color);
                cPixelChannels p;
            Unpack4444_00854C50(p, c);
            unsigned pk = Pack4444_00854C50(p) | ~0xffff;
            *d = Blend4444_00854C50(*d, pk, c >> 28);
            }
            ++d; ++s;
            if (++u >= ss.width) { u = 0; s = row; }
        }
    } while (--n);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
