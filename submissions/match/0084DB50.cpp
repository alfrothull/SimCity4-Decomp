struct Span_0084DB50 { unsigned start, end; };
struct Surf_0084DB50 { char* base; int pitch; unsigned w; unsigned h; int a4; int a5; };
struct Par_0084DB50 { unsigned x; unsigned y; int a2; int a3; int k; unsigned alpha; unsigned c; };
struct CH_0084DB50 { unsigned r, g, b; };
unsigned short Blend_84bd40(unsigned d, unsigned s, unsigned a);
inline unsigned Conv_0084DB50(unsigned c) { CH_0084DB50 p; p.r = (c >> 4) & 0xf00; p.g = (c >> 3) & 0xf0; p.b = (c >> 1) & 0xf; return (p.r & 0xf00) + (p.g & 0xf0) + (p.b & 0xf) - 0x1000 | 0xffff0000; }
#pragma code_seg(".text$0084DB50")
void __cdecl FUN_0084DB50(Span_0084DB50* spans, int n, Surf_0084DB50 dst, Surf_0084DB50 src, Par_0084DB50 p)
{
    unsigned a = p.alpha >> 28;
    do {
        Span_0084DB50 span = *spans;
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
            *d = Blend_84bd40(dv, Conv_0084DB50(v), a);
            d++;
            sp++;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: alfrothull; model Claude Opus 5.6
