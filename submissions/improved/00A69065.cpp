// flags: o1
#include <stddef.h>
struct GranuleInfo {
    unsigned part2_3_length;
    unsigned big_values;
    unsigned global_gain;
    unsigned scalefac_compress;
    unsigned window_switching_flag;
    unsigned block_type;
    unsigned mixed_block_flag;
    unsigned table_select[3];
    unsigned subblock_gain[3];
    unsigned region0_count;
    unsigned region1_count;
    unsigned preflag;
    unsigned scalefac_scale;
    unsigned count1table_select;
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
struct ScaleFactors {
    int l[23];
    int s[3][13];
};
struct ScaleFactorBands {
    short l[23];
    short s[14];
};
class MpegDecoder {
public:
    void SetIntensityStereo(unsigned position, unsigned scale, unsigned index, float gains[][576]);
    void Stereo(int gr, float (*out)[32][18], float (*in)[32][18], float (*gains)[576]);

    char pad_0x0[0x34cc];
    SideInfo si;                  // +0x34cc
    ScaleFactors scalefac[2];     // +0x3614
    char pad_0x3804[0x4a0e - 0x3804];
    unsigned char lsf;            // +0x4a0e
    unsigned char sfreqIndexLsf;  // +0x4a0f
    char pad_0x4a10[6];
    unsigned char mode;           // +0x4a16
    unsigned char modeExt;        // +0x4a17
    char pad_0x4a18[0x28];
    int channels;                 // +0x4a40
};
#define SC4_AT(m, off) typedef char at_##m[offsetof(MpegDecoder, m) == off ? 1 : -1]
SC4_AT(scalefac, 0x3614);
SC4_AT(modeExt, 0x4a17);
SC4_AT(channels, 0x4a40);

extern ScaleFactorBands DAT_00AF5208[];   // scale factor band edges per sample rate
extern signed char DAT_00AFD608[576];     // line / 18
extern signed char DAT_00AFD848[576];     // line % 18
extern float DAT_00AFD5C8[16];            // intensity ratio per position

enum { kIllegalPosition = 7 };

#pragma code_seg(".text$00A69065")
void MpegDecoder::Stereo(int gr, float (*out)[32][18], float (*in)[32][18], float (*gains)[576])
{
    int isPos[576];
    float isRatio[576];
    int sb, ss, i, sfb, lines, last;
    unsigned window;

    if (channels == 1) {
        for (sb = 0; sb < 32; sb++)
            for (ss = 0; ss < 18; ss += 3) {
                out[0][sb][ss] = in[0][sb][ss];
                out[0][sb][ss + 1] = in[0][sb][ss + 1];
                out[0][sb][ss + 2] = in[0][sb][ss + 2];
            }
        return;
    }

    GranuleInfo *gi = &si.ch[0].gr[gr];
    bool msStereo = mode == 1 && (modeExt & 2);
    bool intensityStereo = mode == 1 && (modeExt & 1);
    int scale = gi->scalefac_compress & 1;

    for (i = 0; i < 576; i++)
        isPos[i] = kIllegalPosition;

    if (intensityStereo) {
        if (gi->window_switching_flag && gi->block_type == 2) {
            if (gi->mixed_block_flag) {
                int maxBand = 0;
                for (window = 0; window < 3; window++) {
                    last = 2;
                    for (sfb = 12; sfb >= 3; sfb--) {
                        int start = DAT_00AF5208[sfreqIndexLsf].s[sfb];
                        lines = DAT_00AF5208[sfreqIndexLsf].s[sfb + 1] - start;
                        i = 3 * start + (window + 1) * lines - 1;
                        while (lines > 0) {
                            if (in[1][DAT_00AFD608[i]][DAT_00AFD848[i]] != 0.0f) {
                                last = sfb;
                                sfb = -10;
                                lines = -10;
                            }
                            lines--;
                            i--;
                        }
                    }
                    sfb = last + 1;
                    if (sfb > maxBand)
                        maxBand = sfb;
                    for (; sfb < 12; sfb++) {
                        int start = DAT_00AF5208[sfreqIndexLsf].s[sfb];
                        lines = DAT_00AF5208[sfreqIndexLsf].s[sfb + 1] - start;
                        i = 3 * start + window * lines;
                        for (; lines > 0; lines--) {
                            isPos[i] = scalefac[1].s[window][sfb];
                            if (isPos[i] != kIllegalPosition) {
                                if (lsf)
                                    SetIntensityStereo(isPos[i], scale, i, gains);
                                else
                                    isRatio[i] = DAT_00AFD5C8[isPos[i]];
                            }
                            i++;
                        }
                    }
                    int from = 3 * DAT_00AF5208[sfreqIndexLsf].s[10] + window * (DAT_00AF5208[sfreqIndexLsf].s[11] - DAT_00AF5208[sfreqIndexLsf].s[10]);
                    i = 3 * DAT_00AF5208[sfreqIndexLsf].s[11] + window * (DAT_00AF5208[sfreqIndexLsf].s[12] - DAT_00AF5208[sfreqIndexLsf].s[11]);
                    for (lines = DAT_00AF5208[sfreqIndexLsf].s[12] - DAT_00AF5208[sfreqIndexLsf].s[11]; lines > 0; lines--) {
                        isPos[i] = isPos[from];
                        if (lsf) {
                            gains[0][i] = gains[0][from];
                            gains[1][i] = gains[1][from];
                        } else
                            isRatio[i] = isRatio[from];
                        i++;
                    }
                }
                if (maxBand <= 3) {
                    sb = 2;
                    ss = 17;
                    last = -1;
                    while (sb >= 0) {
                        if (in[1][sb][ss] != 0.0f) {
                            last = sb * 18 + ss;
                            sb = -1;
                        } else {
                            ss--;
                            if (ss < 0) {
                                sb--;
                                ss = 17;
                            }
                        }
                    }
                    i = 0;
                    while (DAT_00AF5208[sfreqIndexLsf].l[i] <= last)
                        i++;
                    sfb = i;
                    i = DAT_00AF5208[sfreqIndexLsf].l[i];
                    for (; sfb < 8; sfb++) {
                        for (lines = DAT_00AF5208[sfreqIndexLsf].l[sfb + 1] - DAT_00AF5208[sfreqIndexLsf].l[sfb]; lines > 0; lines--) {
                            isPos[i] = scalefac[1].l[sfb];
                            if (isPos[i] != kIllegalPosition) {
                                if (lsf)
                                    SetIntensityStereo(isPos[i], scale, i, gains);
                                else
                                    isRatio[i] = DAT_00AFD5C8[isPos[i]];
                            }
                            i++;
                        }
                    }
                }
            } else {
                for (window = 0; window < 3; window++) {
                    last = -1;
                    for (sfb = 12; sfb >= 0; sfb--) {
                        int start = DAT_00AF5208[sfreqIndexLsf].s[sfb];
                        lines = DAT_00AF5208[sfreqIndexLsf].s[sfb + 1] - start;
                        i = 3 * start + (window + 1) * lines - 1;
                        while (lines > 0) {
                            if (in[1][DAT_00AFD608[i]][DAT_00AFD848[i]] != 0.0f) {
                                last = sfb;
                                sfb = -10;
                                lines = -10;
                            }
                            lines--;
                            i--;
                        }
                    }
                    sfb = last + 1;
                    for (; sfb < 12; sfb++) {
                        int start = DAT_00AF5208[sfreqIndexLsf].s[sfb];
                        lines = DAT_00AF5208[sfreqIndexLsf].s[sfb + 1] - start;
                        i = 3 * start + window * lines;
                        for (; lines > 0; lines--) {
                            isPos[i] = scalefac[1].s[window][sfb];
                            if (isPos[i] != kIllegalPosition) {
                                if (lsf)
                                    SetIntensityStereo(isPos[i], scale, i, gains);
                                else
                                    isRatio[i] = DAT_00AFD5C8[isPos[i]];
                            }
                            i++;
                        }
                    }
                    int from = 3 * DAT_00AF5208[sfreqIndexLsf].s[10] + window * (DAT_00AF5208[sfreqIndexLsf].s[11] - DAT_00AF5208[sfreqIndexLsf].s[10]);
                    i = 3 * DAT_00AF5208[sfreqIndexLsf].s[11] + window * (DAT_00AF5208[sfreqIndexLsf].s[12] - DAT_00AF5208[sfreqIndexLsf].s[11]);
                    for (lines = DAT_00AF5208[sfreqIndexLsf].s[12] - DAT_00AF5208[sfreqIndexLsf].s[11]; lines > 0; lines--) {
                        isPos[i] = isPos[from];
                        if (lsf) {
                            gains[0][i] = gains[0][from];
                            gains[1][i] = gains[1][from];
                        } else
                            isRatio[i] = isRatio[from];
                        i++;
                    }
                }
            }
        } else {
            sb = 31;
            ss = 17;
            last = 0;
            while (sb >= 0) {
                if (in[1][sb][ss] != 0.0f) {
                    last = sb * 18 + ss;
                    sb = -1;
                } else {
                    ss--;
                    if (ss < 0) {
                        sb--;
                        ss = 17;
                    }
                }
            }
            i = 0;
            while (DAT_00AF5208[sfreqIndexLsf].l[i] <= last)
                i++;
            sfb = i;
            i = DAT_00AF5208[sfreqIndexLsf].l[i];
            for (; sfb < 21; sfb++) {
                for (lines = DAT_00AF5208[sfreqIndexLsf].l[sfb + 1] - DAT_00AF5208[sfreqIndexLsf].l[sfb]; lines > 0; lines--) {
                    isPos[i] = scalefac[1].l[sfb];
                    if (isPos[i] != kIllegalPosition) {
                        if (lsf)
                            SetIntensityStereo(isPos[i], scale, i, gains);
                        else
                            isRatio[i] = DAT_00AFD5C8[isPos[i]];
                    }
                    i++;
                }
            }
            int from = DAT_00AF5208[sfreqIndexLsf].l[20];
            for (lines = 576 - DAT_00AF5208[sfreqIndexLsf].l[21]; lines > 0 && i < 576; lines--) {
                isPos[i] = isPos[from];
                if (lsf) {
                    gains[0][i] = gains[0][from];
                    gains[1][i] = gains[1][from];
                } else
                    isRatio[i] = isRatio[from];
                i++;
            }
        }
    }

    int line = 0;
    for (sb = 0; sb < 32; sb++, line += 18)
        for (ss = 0; ss < 18; ss++) {
            i = line + ss;
            if (isPos[i] == kIllegalPosition) {
                if (msStereo) {
                    out[0][sb][ss] = (in[0][sb][ss] + in[1][sb][ss]) * 0.707106781f;
                    out[1][sb][ss] = (in[0][sb][ss] - in[1][sb][ss]) * 0.707106781f;
                } else {
                    out[0][sb][ss] = in[0][sb][ss];
                    out[1][sb][ss] = in[1][sb][ss];
                }
            } else if (intensityStereo) {
                if (lsf) {
                    out[0][sb][ss] = in[0][sb][ss] * gains[0][i];
                    out[1][sb][ss] = in[0][sb][ss] * gains[1][i];
                } else {
                    out[1][sb][ss] = in[0][sb][ss] / (1.0f + isRatio[i]);
                    out[0][sb][ss] = out[1][sb][ss] * isRatio[i];
                }
            }
        }
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00A69065
