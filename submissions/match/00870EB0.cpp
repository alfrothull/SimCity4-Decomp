// flags: vc6pp
struct MssPatch
{
    char pad_0x00[3];
    char channels;          // 0x03
    char pad_0x04[0x14];
    unsigned short flags;   // 0x18  wanted capabilities, by group
};
extern "C" {
extern unsigned char DAT_00b5095d;     // number of entries in DAT_00b50960
extern unsigned short DAT_00b50960[];  // capability flags of each entry
}
#pragma code_seg(".text$00870EB0")
// Searches from entry *iter for one that supports the flags the patch asks for, moves *iter behind it and returns
// the shared flags, 0 at the end. A group of flags the patch leaves empty accepts everything the entry has. The
// lowest group counts only for entries with 0x10; entries that share 0x80 are for patches with one channel.
int __cdecl MssNextMatch(int *iter, MssPatch *patch)
{
    int matched = 0;
    for (; *iter < DAT_00b5095d; (*iter)++)
    {
        int available = DAT_00b50960[*iter];
        unsigned short wanted = patch->flags;
        int formats = available & 0x71c;
        int group, common;
        if ((wanted & 0x71c) == 0)
            matched = formats;
        else
        {
            common = wanted & formats;
            if (common == 0)
            {
                matched = 0;
                continue;
            }
            matched = common;
        }
        group = available & 0xe0;
        if ((wanted & 0xe0) == 0)
            matched |= group;
        else
        {
            common = wanted & group;
            matched |= common;
            if (common == 0)
            {
                matched = 0;
                continue;
            }
        }
        if (formats & 0x10)
        {
            int modes = available & 3;
            if ((wanted & 3) == 0)
                matched |= modes;
            else
            {
                common = wanted & modes;
                matched |= common;
                if (common == 0)
                {
                    matched = 0;
                    continue;
                }
            }
        }
        if (patch->channels != 1 && (matched & 0x80))
        {
            matched = 0;
            continue;
        }
        if (matched != 0)
        {
            (*iter)++;
            return matched;
        }
    }
    return matched;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
