#include "GZDrawSoftRender.h"

// 8888 -> 4444 through a component struct (unpack, then pack: both mask, as the original does).
// Pack sums r+g+b into the r field and masks a in place before adding it last (keeps cl's add order).
__forceinline void Unpack_0084F9E0_0084F9E0(cPixelChannels &p, unsigned c) { p.a = (c >> 16) & 0xf000; p.r = (c >> 12) & 0xf00; p.g = (c >> 8) & 0xf0; p.b = (c >> 4) & 0xf; }
__forceinline unsigned short Pack_0084F9E0_0084F9E0(cPixelChannels &p) { p.r = (p.r & 0xf00) + (p.g & 0xf0) + (p.b & 0xf); p.a &= 0xf000; p.r += p.a; return (unsigned short)p.r; }
inline unsigned Conv_0084F9E0_0084F9E0(unsigned c) { cPixelChannels p; Unpack_0084F9E0_0084F9E0(p, c); return Pack_0084F9E0_0084F9E0(p); }
#pragma code_seg(".text$0084F9E0")
void FUN_0084F9E0_0084F9E0(unsigned *r, int n, cGZBufferSurfaceDesc ds, cGZBufferSurfaceDesc ss)
{
    do {
        unsigned a = r[0];
        unsigned b = r[1];
        r += 2;
        unsigned x = a & 0xffff;
        unsigned y = a >> 16;
        unsigned short *d = (unsigned short *)(ds.stride * y + ds.bits) + x;
        unsigned *s = (unsigned *)(ss.stride * y + ss.bits) + x;
        for (int c = b - a; c; --c) {
            *d = (unsigned short)Conv_0084F9E0_0084F9E0(*s);
            ++d; ++s;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
