// flags: o1
#include <stddef.h>
struct MpegBitReservoir {              // 0x1010 bytes
    unsigned GetBits(unsigned count);  // 0x00A674CA
    unsigned writePos;
    unsigned pos;
    unsigned bitsLeft;
    unsigned cache;
    unsigned char buf[0x1000];
};
struct GranuleInfo {                   // 0x48 bytes
    unsigned part2_3_length;
    unsigned big_values;
    unsigned global_gain;
    unsigned scalefac_compress;        // +0xc
    unsigned window_switching_flag;    // +0x10
    unsigned block_type;               // +0x14
    unsigned mixed_block_flag;         // +0x18
    unsigned table_select[3];
    unsigned subblock_gain[3];
    unsigned region0_count;
    unsigned region1_count;
    unsigned preflag;
    unsigned scalefac_scale;
    unsigned count1table_select;
};
struct ChannelSideInfo {               // 0xa0 bytes
    unsigned scfsi[4];
    GranuleInfo gr[2];
};
struct SideInfo {                      // 0x148 bytes
    unsigned main_data_begin;
    unsigned private_bits;
    ChannelSideInfo ch[2];
};
struct ScaleFactors {                  // 0xf8 bytes
    int l[23];
    int s[3][13];                      // [window][band]
};
class MpegDecoder {
public:
    void ReadScaleFactors(int ch, int gr);
    char pad_0x0[0x24bc];
    MpegBitReservoir bits;             // +0x24bc
    SideInfo si;                       // +0x34cc
    ScaleFactors scalefac[2];          // +0x3614
};
typedef char at_scalefac[offsetof(MpegDecoder, scalefac) == 0x3614 ? 1 : -1];

// Bits per scale factor, for the low [0] and high [1] bands, by scalefac_compress.
extern const char g_scalefacLengths_00AF51E8[2][16];

#pragma code_seg(".text$00A6832D")
void MpegDecoder::ReadScaleFactors(int ch, int gr)
{
    int sfb;
    int window;
    GranuleInfo *gi = &si.ch[ch].gr[gr];
    int slen0 = g_scalefacLengths_00AF51E8[0][gi->scalefac_compress];
    int slen1 = g_scalefacLengths_00AF51E8[1][gi->scalefac_compress];

    if (gi->window_switching_flag && gi->block_type == 2) {
        if (gi->mixed_block_flag) {
            for (sfb = 0; sfb < 8; sfb++)
                scalefac[ch].l[sfb] = bits.GetBits(g_scalefacLengths_00AF51E8[0][gi->scalefac_compress]);
            for (sfb = 3; sfb < 6; sfb++)
                for (window = 0; window < 3; window++)
                    scalefac[ch].s[window][sfb] = bits.GetBits(g_scalefacLengths_00AF51E8[0][gi->scalefac_compress]);
            for (sfb = 6; sfb < 12; sfb++)
                for (window = 0; window < 3; window++)
                    scalefac[ch].s[window][sfb] = bits.GetBits(g_scalefacLengths_00AF51E8[1][gi->scalefac_compress]);
            for (window = 0; window < 3; window++)
                scalefac[ch].s[window][12] = 0;
        } else {
            scalefac[ch].s[0][0] = bits.GetBits(slen0);
            scalefac[ch].s[1][0] = bits.GetBits(slen0);
            scalefac[ch].s[2][0] = bits.GetBits(slen0);
            scalefac[ch].s[0][1] = bits.GetBits(slen0);
            scalefac[ch].s[1][1] = bits.GetBits(slen0);
            scalefac[ch].s[2][1] = bits.GetBits(slen0);
            scalefac[ch].s[0][2] = bits.GetBits(slen0);
            scalefac[ch].s[1][2] = bits.GetBits(slen0);
            scalefac[ch].s[2][2] = bits.GetBits(slen0);
            scalefac[ch].s[0][3] = bits.GetBits(slen0);
            scalefac[ch].s[1][3] = bits.GetBits(slen0);
            scalefac[ch].s[2][3] = bits.GetBits(slen0);
            scalefac[ch].s[0][4] = bits.GetBits(slen0);
            scalefac[ch].s[1][4] = bits.GetBits(slen0);
            scalefac[ch].s[2][4] = bits.GetBits(slen0);
            scalefac[ch].s[0][5] = bits.GetBits(slen0);
            scalefac[ch].s[1][5] = bits.GetBits(slen0);
            scalefac[ch].s[2][5] = bits.GetBits(slen0);
            scalefac[ch].s[0][6] = bits.GetBits(slen1);
            scalefac[ch].s[1][6] = bits.GetBits(slen1);
            scalefac[ch].s[2][6] = bits.GetBits(slen1);
            scalefac[ch].s[0][7] = bits.GetBits(slen1);
            scalefac[ch].s[1][7] = bits.GetBits(slen1);
            scalefac[ch].s[2][7] = bits.GetBits(slen1);
            scalefac[ch].s[0][8] = bits.GetBits(slen1);
            scalefac[ch].s[1][8] = bits.GetBits(slen1);
            scalefac[ch].s[2][8] = bits.GetBits(slen1);
            scalefac[ch].s[0][9] = bits.GetBits(slen1);
            scalefac[ch].s[1][9] = bits.GetBits(slen1);
            scalefac[ch].s[2][9] = bits.GetBits(slen1);
            scalefac[ch].s[0][10] = bits.GetBits(slen1);
            scalefac[ch].s[1][10] = bits.GetBits(slen1);
            scalefac[ch].s[2][10] = bits.GetBits(slen1);
            scalefac[ch].s[0][11] = bits.GetBits(slen1);
            scalefac[ch].s[1][11] = bits.GetBits(slen1);
            scalefac[ch].s[2][11] = bits.GetBits(slen1);
            scalefac[ch].s[0][12] = 0;
            scalefac[ch].s[1][12] = 0;
            scalefac[ch].s[2][12] = 0;
        }
    } else {
        if (si.ch[ch].scfsi[0] == 0 || gr == 0) {
            scalefac[ch].l[0] = bits.GetBits(slen0);
            scalefac[ch].l[1] = bits.GetBits(slen0);
            scalefac[ch].l[2] = bits.GetBits(slen0);
            scalefac[ch].l[3] = bits.GetBits(slen0);
            scalefac[ch].l[4] = bits.GetBits(slen0);
            scalefac[ch].l[5] = bits.GetBits(slen0);
        }
        if (si.ch[ch].scfsi[1] == 0 || gr == 0) {
            scalefac[ch].l[6] = bits.GetBits(slen0);
            scalefac[ch].l[7] = bits.GetBits(slen0);
            scalefac[ch].l[8] = bits.GetBits(slen0);
            scalefac[ch].l[9] = bits.GetBits(slen0);
            scalefac[ch].l[10] = bits.GetBits(slen0);
        }
        if (si.ch[ch].scfsi[2] == 0 || gr == 0) {
            scalefac[ch].l[11] = bits.GetBits(slen1);
            scalefac[ch].l[12] = bits.GetBits(slen1);
            scalefac[ch].l[13] = bits.GetBits(slen1);
            scalefac[ch].l[14] = bits.GetBits(slen1);
            scalefac[ch].l[15] = bits.GetBits(slen1);
        }
        if (si.ch[ch].scfsi[3] == 0 || gr == 0) {
            scalefac[ch].l[16] = bits.GetBits(slen1);
            scalefac[ch].l[17] = bits.GetBits(slen1);
            scalefac[ch].l[18] = bits.GetBits(slen1);
            scalefac[ch].l[19] = bits.GetBits(slen1);
            scalefac[ch].l[20] = bits.GetBits(slen1);
        }
        scalefac[ch].l[21] = 0;
        scalefac[ch].l[22] = 0;
    }
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
