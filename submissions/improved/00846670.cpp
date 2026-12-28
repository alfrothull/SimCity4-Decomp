struct Span { unsigned start, end; };
struct Surf { char *base; int pitch; unsigned w, h; int e, f; };
struct Fl { unsigned uo, vo; int c, d, e; unsigned col, key; };
unsigned short __cdecl FUN_00845450(unsigned w, int m, unsigned s);
#pragma code_seg(".text$00846670")
void __cdecl FUN_00846670(Span *spans, int n, Surf dst, Surf src, Fl fl)
{
    unsigned al = fl.col >> 27;
    do {
        Span span = *spans;
        spans++;
        unsigned x = span.start & 0xffff;
        unsigned y = span.start >> 16;
        unsigned short *d = (unsigned short *)(dst.base + y * dst.pitch) + x;
        unsigned len = span.end - span.start;
        for (; len; --len) {
            if (fl.key)
                *d = FUN_00845450(*d, -1, al);
            ++d;
        }
    } while (--n);
}
#pragma code_seg()
// submitted: alfrothull; model Claude Opus 5.6
// improves: 00846670
