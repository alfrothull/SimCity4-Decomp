struct Span_0084BC70 { unsigned start, end; };
struct Surf_0084BC70 { char* base; int pitch; unsigned w; unsigned h; int a4; int a5; };
struct Par_0084BC70 { unsigned x; unsigned y; int a2; int a3; int k; unsigned alpha; unsigned c; };
struct CH_0084BC70 { unsigned r, g, b; };
unsigned short Blend_84bd40(unsigned d, unsigned s, unsigned a);
inline unsigned Conv_0084BC70(unsigned c) { CH_0084BC70 p; p.r = (c >> 3) & 0xf00; p.g = (c >> 2) & 0xf0; p.b = (c >> 1) & 0xf; return (p.r & 0xf00) + (p.g & 0xf0) + (p.b & 0xf) - 0x1000 | 0xffff0000; }
#pragma code_seg(".text$0084BC70")
void __cdecl FUN_0084BC70(Span_0084BC70* spans, int n, Surf_0084BC70 dst, Surf_0084BC70 src, Par_0084BC70 p)
{
    unsigned a = p.alpha >> 28;
    do {
        Span_0084BC70 span = *spans;
        spans++;
        unsigned x = span.start & 0xffff;
        unsigned y = span.start >> 16;
        char* srcRow = src.base + y * src.pitch;
        char* dstRow = dst.base + y * dst.pitch;
        unsigned short* d = (unsigned short*)dstRow + x;
        unsigned short* sp = (unsigned short*)srcRow + x;
        for (unsigned len = span.end - span.start; len; --len) {
            unsigned v = *sp;
            unsigned dv = *d;
            *d = Blend_84bd40(dv, Conv_0084BC70(v), a);
            d++;
            sp++;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: alfrothull; model Claude Opus 5.6
