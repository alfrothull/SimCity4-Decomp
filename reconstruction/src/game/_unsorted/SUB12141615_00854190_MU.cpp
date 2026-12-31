#include "sc4_mmx.h"
#include "GZDrawSoftRender.h"
// 8888 -> 4444 through a component struct (unpack, then pack: both mask, as the original does).
// Pack sums into the r field and masks a in place before adding it last: this keeps cl's add order r+g+b+a.
__forceinline void Unpack4444_00854190_00854190(cPixelChannels &p, unsigned c)
{
    p.a = (c >> 16) & 0xf000;
    p.r = (c >> 12) & 0xf00;
    p.g = (c >> 8) & 0xf0;
    p.b = (c >> 4) & 0xf;
}
__forceinline unsigned short Pack4444_00854190_00854190(cPixelChannels &p) { p.r = (p.r & 0xf00) + (p.g & 0xf0); p.r += p.b & 0xf; p.a &= 0xf000; p.r += p.a; return (unsigned short)p.r; }

#pragma code_seg(".text$00854190")
void FUN_00854190_00854190(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss, cSpanImageInfo fl)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned x = a & 0xffff, y = a >> 16;
        unsigned short *d = (unsigned short *)(ds.stride * y + ds.bits) + x;
        unsigned char *s = (unsigned char *)(ss.stride * y + ss.bits) + x;
        for (int k = b - a; k != 0; --k) {
            if (fl.colorKey) {
                cPixelChannels p;
            Unpack4444_00854190_00854190(p, MulColor((*s << 24) + 0xffffff, fl.color));
            *d = Pack4444_00854190_00854190(p);
            }
            ++d; ++s;
        }
    } while (--n);
    SC4_EMMS();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
