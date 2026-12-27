// flags: vc6 /Og /Oi /Ot /Oy /Ob1 /Gs /GF /MT /Zl
struct SndConfig {                  // 0xB50930
    char pad_0x00[0x28];
    unsigned char channels;         // 0x28
    char pad_0x29[0x2f];
    unsigned short azimuth[4][4];   // 0x58  by channel count - 1, 0x10000 = full circle
};
extern "C" {
extern SndConfig DAT_00b50930;
extern unsigned char DAT_00b50be0[256][4];      // pan table: level of each channel per direction
int F869_00869700_00869700(int x);
}
#pragma code_seg(".text$00869730")
// Each direction is panned between the two channels next to it.
extern "C" void FUN_00869730(void)
{
    int direction, k, toFirst, toLast;
    unsigned short *speakers;
    for (direction = 0; direction < 256; direction++)
    {
        int angle = direction << 8;
        if (DAT_00b50930.channels == 1)
        {
            DAT_00b50be0[direction][0] = 0x7f;
            continue;
        }
        for (k = 0; k < DAT_00b50930.channels; k++)
            DAT_00b50be0[direction][k] = 0;
        speakers = DAT_00b50930.azimuth[DAT_00b50930.channels - 1];
        if (angle <= speakers[0])
        {
            toFirst = speakers[0] - angle;
            toLast = angle - speakers[DAT_00b50930.channels - 1] + 0x10000;
        }
        else if (angle >= speakers[DAT_00b50930.channels - 1])
        {
            toFirst = speakers[0] - angle + 0x10000;
            toLast = angle - speakers[DAT_00b50930.channels - 1];
        }
        else
        {
            int count = DAT_00b50930.channels;
            for (k = 0; k < count; k++)
            {
                unsigned short *row = DAT_00b50930.azimuth[DAT_00b50930.channels - 1];
                if (angle >= row[k] && angle <= row[k + 1])
                {
                    int toNext = row[k + 1] - angle;
                    int toThis = angle - row[k];
                    DAT_00b50be0[direction][k] = F869_00869700_00869700(toNext * 127 / (toNext + toThis));
                    DAT_00b50be0[direction][k + 1] = F869_00869700_00869700(toThis * 127 / (toNext + toThis));
                }
            }
            continue;
        }
        DAT_00b50be0[direction][0] = F869_00869700_00869700(toLast * 127 / (toLast + toFirst));
        DAT_00b50be0[direction][DAT_00b50930.channels - 1] = F869_00869700_00869700(toFirst * 127 / (toLast + toFirst));
    }
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00869730
