// flags: vc6 /Og /Oi /Ot /Oy /Ob1 /Gs /GF /MT /Zl
extern unsigned DAT_00b50ffc;   // samples written
extern unsigned DAT_00b51000;   // samples played
extern int DAT_00b51010;        // write lead in samples, multiple of 16
extern int DAT_00b51014;        // largest write lead
extern int DAT_00b51020;        // smallest lead seen
extern int DAT_00b51024;        // lead measurements since the last underrun
extern int DAT_00b51034;        // wrap length
#pragma code_seg(".text$0086AFE0")

void G235_0086AFE0()
{
    unsigned now = DAT_00b50ffc;
    if (now > 0x11000000)
    {
        now -= 0x10000000;
        DAT_00b50ffc = now;
        DAT_00b51000 -= 0x10000000;
    }
    int lead = now - DAT_00b51000;
    int wrap = DAT_00b51034;
    if (lead >= wrap)
    {
        now -= wrap;
        lead -= wrap;
        DAT_00b50ffc = now;
    }
    if (lead >= 0)
    {
        ++DAT_00b51024;
        if (lead < DAT_00b51020)
            DAT_00b51020 = lead;
        if (DAT_00b51024 >= 3000 && DAT_00b51024 % 10 == 0)
        {
            int smallest = DAT_00b51020;
            DAT_00b51020 = wrap;
            if (smallest > 16)
            {
                DAT_00b51010 = (DAT_00b51010 - 1) & 0xffff0;
                return;
            }
        }
    }
    else if (now != 0)
    {
        int newLead = (DAT_00b51010 - lead + 15) & 0xffff0;
        int limit = DAT_00b51014;
        DAT_00b51010 = newLead;
        if (newLead > limit)
            DAT_00b51010 = limit;
        DAT_00b51024 = 0;
    }
}
// submitted: alfrothull; model claude-opus-5-6
