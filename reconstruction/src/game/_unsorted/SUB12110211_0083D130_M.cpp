// @place 0083D130 ?Blit_0083D130@@YAXPAIHUcGZBufferSurfaceDesc@@1UcSpanImageInfo@@@Z
#include "GZDrawSoftRender.h"

unsigned __cdecl XB83c490_0083D130(unsigned d, unsigned s, int a);
inline unsigned Conv_0083D130(unsigned char c) { cPixelChannels p; p.a = (c & 0x80) << 8; return (p.a & 0x8000) + 0x7fff | 0xffff0000; }
void __cdecl Blit_0083D130(unsigned* spans, int n, cGZBufferSurfaceDesc dst, cGZBufferSurfaceDesc src, cSpanImageInfo p)
{
    int a = p.color >> 27;
    do {
        unsigned s = spans[0];
        unsigned e = spans[1];
        spans += 2;
        unsigned x = s & 0xffff;
        unsigned y = s >> 16;
        unsigned short* d = (unsigned short*)(dst.bits + y * dst.stride) + x;
        unsigned char* sp = (unsigned char*)(src.bits + y * src.stride) + x;
        for (unsigned len = e - s; len; --len) {
            if (p.colorKey) {
                unsigned dv = *d;
                *d = (unsigned short)XB83c490_0083D130(dv, Conv_0083D130(*sp), a);
            }
            d++;
            sp++;
        }
    } while (--n);
}
// submitted: g5-a; model opus
