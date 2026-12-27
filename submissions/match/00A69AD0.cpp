// flags: o1
// Source: modelled on huffman_decoder in the ISO MPEG audio reference software
// "dist10" (ISO/IEC 11172-3 / 13818-3 Layer III decoder, file
// lsf/decoder/huffman.c, headed "ISO MPEG Audio Subgroup Software Simulation
// Group (1996)"). The game's MP3 decoder follows that code; names and
// statement structure here follow the dist10 function, adapted to the game's
// binary.
// Licence: unknown. The dist10 source I could read (the cleaned-up mirror
// github.com/joncampbell123/iso-dist10) carries an attribution header and a
// change history in this file but no copyright or licence notice. I did not
// check the original dist10.tar.gz, so I cannot say whether it has a notice,
// and none is reproduced here.
#include <stddef.h>
struct MpegBitReservoir {
    unsigned GetBit();
    unsigned GetBits(unsigned count);
    unsigned writePos;
    unsigned pos;
    unsigned bitsLeft;
    unsigned cache;
    unsigned char buf[0x1000];
};
struct HuffTable {                      // 40 bytes
    char name[4];                      // 0x00
    unsigned xlen;                     // 0x04
    unsigned ylen;                     // 0x08
    unsigned linbits;                  // 0x0c
    char pad_0x10[0x20 - 0x10];
    unsigned char (*val)[2];           // 0x20
    unsigned treelen;                  // 0x24
};
class MpegDecoder {
public:
    int DecodePair(HuffTable *h, int *x, int *y, int *v, int *w);
    char pad_0x0[0x24bc];
    MpegBitReservoir bits;
};
typedef char at_bits[offsetof(MpegDecoder, bits) == 0x24bc ? 1 : -1];
#pragma code_seg(".text$00A69AD0")
int MpegDecoder::DecodePair(HuffTable *h, int *x, int *y, int *v, int *w)
{
    int error = 1;
    unsigned level = 0x80000000;
    int point = 0;
    if (h->val == 0)
        return 2;
    if (h->treelen == 0) {
        *x = *y = 0;
        return 0;
    }
    do {
        if (h->val[point][0] == 0) {
            *x = h->val[point][1] >> 4;
            *y = h->val[point][1] & 0xf;
            error = 0;
            break;
        }
        unsigned bit = bits.GetBit();
        while (h->val[point][bit] >= 250)
            point += h->val[point][bit];
        point += h->val[point][bit];
        level >>= 1;
    } while (level || point < 0);
    if (h->name[0] == '3' && (h->name[1] == '2' || h->name[1] == '3')) {
        *v = (*y >> 3) & 1;
        *w = (*y >> 2) & 1;
        *x = (*y >> 1) & 1;
        *y = *y & 1;
        if (*v && bits.GetBit())
            *v = -*v;
        if (*w && bits.GetBit())
            *w = -*w;
        if (*x && bits.GetBit())
            *x = -*x;
        if (*y && bits.GetBit())
            *y = -*y;
    } else {
        if (h->linbits && h->xlen - 1 == *x)
            *x += bits.GetBits(h->linbits);
        if (*x && bits.GetBit())
            *x = -*x;
        if (h->linbits && h->ylen - 1 == *y)
            *y += bits.GetBits(h->linbits);
        if (*y && bits.GetBit())
            *y = -*y;
    }
    return error;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
