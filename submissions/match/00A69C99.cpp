// flags: o1
// Source: modelled on III_hufman_decode in the ISO MPEG audio reference
// software "dist10" (ISO/IEC 11172-3 / 13818-3 Layer III decoder, file
// lsf/decoder/decode.c, headed "ISO MPEG Audio Subgroup Software Simulation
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
    unsigned GetBits(unsigned count);
    void RewindBits(unsigned bits);
    int Tell() { return pos * 8 - bitsLeft; }
    unsigned writePos;
    unsigned pos;
    unsigned bitsLeft;
    unsigned cache;
    unsigned char buf[0x1000];
};
struct GranuleInfo {
    unsigned part2_3_length;         // 0x00
    unsigned big_values;             // 0x04
    unsigned global_gain;
    unsigned scalefac_compress;
    unsigned window_switching_flag;  // 0x10
    unsigned block_type;             // 0x14
    unsigned mixed_block_flag;       // 0x18
    unsigned table_select[3];        // 0x1c
    unsigned subblock_gain[3];       // 0x28
    unsigned region0_count;          // 0x34
    unsigned region1_count;          // 0x38
    unsigned preflag;                // 0x3c
    unsigned scalefac_scale;         // 0x40
    unsigned count1table_select;     // 0x44
};
struct ChannelSideInfo {
    unsigned scfsi[4];
    GranuleInfo gr[2];
};
struct SideInfo {
    unsigned main_data_begin;
    unsigned private_bits;
    ChannelSideInfo ch[2];
};
struct ScaleFactorBands {
    short l[23];
    short s[14];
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
extern ScaleFactorBands g_sfBandIndex[];   // 0x00AF5208
extern HuffTable g_huffTables[];             // 0x00AF4C80
class MpegDecoder {
public:
    void HuffmanDecode(int ch, int gr, int *is, int part2Start);
    int DecodePair(HuffTable *h, int *x, int *y, int *v, int *w);
    char pad_0x0[0x24bc];
    MpegBitReservoir bits;
    SideInfo si;
    char pad_0x3614[0x4a04 - 0x3614];
    short nonZero[2];
    char pad_0x4a08[0x4a0f - 0x4a08];
    unsigned char sfreqIndexLsf;
};
typedef char at_sfreqIndexLsf[offsetof(MpegDecoder, sfreqIndexLsf) == 0x4a0f ? 1 : -1];
#pragma code_seg(".text$00A69C99")
void MpegDecoder::HuffmanDecode(int ch, int gr, int *is, int part2Start)
{
    int x, y, v, w;
    unsigned region1Start, region2Start;
    HuffTable *h;
    int part2_3End = part2Start + si.ch[ch].gr[gr].part2_3_length;
    if (si.ch[ch].gr[gr].window_switching_flag && si.ch[ch].gr[gr].block_type == 2) {
        region1Start = 36;
        region2Start = 576;
    } else {
        region1Start = g_sfBandIndex[sfreqIndexLsf].l[si.ch[ch].gr[gr].region0_count + 1];
        region2Start = g_sfBandIndex[sfreqIndexLsf].l[si.ch[ch].gr[gr].region0_count + si.ch[ch].gr[gr].region1_count + 2];
    }
    int pos = 0;
    unsigned i;
    for (i = 0; i < (si.ch[ch].gr[gr].big_values << 1); i += 2) {
        if (i < region1Start)
            h = &g_huffTables[si.ch[ch].gr[gr].table_select[0]];
        else if (i < region2Start)
            h = &g_huffTables[si.ch[ch].gr[gr].table_select[1]];
        else
            h = &g_huffTables[si.ch[ch].gr[gr].table_select[2]];
        DecodePair(h, &x, &y, &v, &w);
        is[pos++] = x;
        is[pos++] = y;
    }
    h = &g_huffTables[si.ch[ch].gr[gr].count1table_select + 32];
    int bitPos = bits.Tell();
    while (bitPos < part2_3End) {
        if (pos >= 576)
            break;
        DecodePair(h, &x, &y, &v, &w);
        is[pos++] = v;
        is[pos++] = w;
        is[pos++] = x;
        is[pos++] = y;
        bitPos = bits.Tell();
    }
    if (bitPos > part2_3End) {
        bits.RewindBits(bitPos - part2_3End);
        pos -= 4;
    }
    bitPos = bits.Tell();
    if (bitPos < part2_3End)
        bits.GetBits(part2_3End - bitPos);
    if (pos < 576)
        nonZero[ch] = pos;
    else
        nonZero[ch] = 576;
    for (; pos < 576; pos++)
        is[pos] = 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
