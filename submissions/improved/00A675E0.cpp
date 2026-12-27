// flags: o1
#include <stddef.h>
#include <stdlib.h>
#pragma intrinsic(_byteswap_ulong)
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
extern const unsigned g_bitMask_00AF3560[24];  // [n] = (1 << n) - 1
class MpegDecoder {
public:
    virtual ~MpegDecoder();
    bool ReadSideInfo();
    unsigned ReadBits(int count);

    char pad_0x4[0x24a4 - 0x4];
    const unsigned char *data;
    int bitPos;
    char pad_0x24ac[0x34cc - 0x24ac];
    SideInfo si;
    char pad_0x3614[0x4a0e - 0x3614];
    unsigned char lsf;
    char pad_0x4a0f[0x4a40 - 0x4a0f];
    int channels;
};
typedef char CheckSideInfo[offsetof(MpegDecoder, si) == 0x34cc ? 1 : -1];
typedef char CheckChannels[offsetof(MpegDecoder, channels) == 0x4a40 ? 1 : -1];
// Reads 1 to 16 bits. The shift count is taken modulo 32 by the processor, so it means 32 - count - (bitPos & 7).
__forceinline unsigned MpegDecoder::ReadBits(int count)
{
    unsigned long word = *reinterpret_cast<const unsigned long *>(data + (bitPos >> 3));
    word = _byteswap_ulong(word);
    int shift = -count - (bitPos & 7);
    bitPos += count;
    return (word >> shift) & g_bitMask_00AF3560[count];
}
#pragma code_seg(".text$00A675E0")
bool MpegDecoder::ReadSideInfo()
{
    if (lsf == 0) {
        si.main_data_begin = ReadBits(9);
        if (channels == 1)
            si.private_bits = ReadBits(5);
        else
            si.private_bits = ReadBits(3);
        int ch;
        for (ch = 0; ch < channels; ch++) {
            si.ch[ch].scfsi[0] = ReadBits(1);
            si.ch[ch].scfsi[1] = ReadBits(1);
            si.ch[ch].scfsi[2] = ReadBits(1);
            si.ch[ch].scfsi[3] = ReadBits(1);
        }
        for (int gr = 0; gr < 2; gr++) {
            for (ch = 0; ch < channels; ch++) {
                si.ch[ch].gr[gr].part2_3_length = ReadBits(12);
                si.ch[ch].gr[gr].big_values = ReadBits(9);
                si.ch[ch].gr[gr].global_gain = ReadBits(8);
                si.ch[ch].gr[gr].scalefac_compress = ReadBits(4);
                si.ch[ch].gr[gr].window_switching_flag = ReadBits(1);
                if (si.ch[ch].gr[gr].window_switching_flag) {
                    si.ch[ch].gr[gr].block_type = ReadBits(2);
                    si.ch[ch].gr[gr].mixed_block_flag = ReadBits(1);
                    si.ch[ch].gr[gr].table_select[0] = ReadBits(5);
                    si.ch[ch].gr[gr].table_select[1] = ReadBits(5);
                    si.ch[ch].gr[gr].subblock_gain[0] = ReadBits(3);
                    si.ch[ch].gr[gr].subblock_gain[1] = ReadBits(3);
                    si.ch[ch].gr[gr].subblock_gain[2] = ReadBits(3);
                    if (si.ch[ch].gr[gr].block_type == 0)
                        return false;
                    if (si.ch[ch].gr[gr].block_type == 2 && si.ch[ch].gr[gr].mixed_block_flag == 0)
                        si.ch[ch].gr[gr].region0_count = 8;
                    else
                        si.ch[ch].gr[gr].region0_count = 7;
                    si.ch[ch].gr[gr].region1_count = 20 - si.ch[ch].gr[gr].region0_count;
                } else {
                    si.ch[ch].gr[gr].table_select[0] = ReadBits(5);
                    si.ch[ch].gr[gr].table_select[1] = ReadBits(5);
                    si.ch[ch].gr[gr].table_select[2] = ReadBits(5);
                    si.ch[ch].gr[gr].region0_count = ReadBits(4);
                    si.ch[ch].gr[gr].region1_count = ReadBits(3);
                    si.ch[ch].gr[gr].block_type = 0;
                }
                si.ch[ch].gr[gr].preflag = ReadBits(1);
                si.ch[ch].gr[gr].scalefac_scale = ReadBits(1);
                si.ch[ch].gr[gr].count1table_select = ReadBits(1);
            }
        }
    } else {
        si.main_data_begin = ReadBits(8);
        if (channels == 1)
            si.private_bits = ReadBits(1);
        else
            si.private_bits = ReadBits(2);
        for (int ch = 0; ch < channels; ch++) {
            si.ch[ch].gr[0].part2_3_length = ReadBits(12);
            si.ch[ch].gr[0].big_values = ReadBits(9);
            si.ch[ch].gr[0].global_gain = ReadBits(8);
            si.ch[ch].gr[0].scalefac_compress = ReadBits(9);
            si.ch[ch].gr[0].window_switching_flag = ReadBits(1);
            if (si.ch[ch].gr[0].window_switching_flag) {
                si.ch[ch].gr[0].block_type = ReadBits(2);
                si.ch[ch].gr[0].mixed_block_flag = ReadBits(1);
                si.ch[ch].gr[0].table_select[0] = ReadBits(5);
                si.ch[ch].gr[0].table_select[1] = ReadBits(5);
                si.ch[ch].gr[0].subblock_gain[0] = ReadBits(3);
                si.ch[ch].gr[0].subblock_gain[1] = ReadBits(3);
                si.ch[ch].gr[0].subblock_gain[2] = ReadBits(3);
                if (si.ch[ch].gr[0].block_type == 0)
                    return false;
                if (si.ch[ch].gr[0].block_type == 2 && si.ch[ch].gr[0].mixed_block_flag == 0) {
                    si.ch[ch].gr[0].region0_count = 8;
                } else {
                    si.ch[ch].gr[0].region0_count = 7;
                    si.ch[ch].gr[0].region1_count = 13;
                }
            } else {
                si.ch[ch].gr[0].table_select[0] = ReadBits(5);
                si.ch[ch].gr[0].table_select[1] = ReadBits(5);
                si.ch[ch].gr[0].table_select[2] = ReadBits(5);
                si.ch[ch].gr[0].region0_count = ReadBits(4);
                si.ch[ch].gr[0].region1_count = ReadBits(3);
                si.ch[ch].gr[0].block_type = 0;
            }
            si.ch[ch].gr[0].scalefac_scale = ReadBits(1);
            si.ch[ch].gr[0].count1table_select = ReadBits(1);
        }
    }
    return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00A675E0
