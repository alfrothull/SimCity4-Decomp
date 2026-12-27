// Sample-rate converting stage: selects the resampler for the CPU and clears the filter history.
struct MssRateReader;
typedef int (__cdecl *StageProc)(MssRateReader *reader, int count, float *scratch, float *dst, int flag);
typedef void (__cdecl *ResampleProc)(int count, float *src, float *dst, int *pos, unsigned int *frac, int step, unsigned int rate);

struct MssRateReader
{
    StageProc proc;             // 0x00
    int f04;                    // 0x04
    char pad_0x08[0x18];
    int position;               // 0x20  16.16
    ResampleProc resample;      // 0x24
    short started;              // 0x28
    short lead;                 // 0x2a
    float history[4];            // 0x2c  last four input samples
};

int __cdecl MssRateRead_00873580(MssRateReader *reader, int count, float *scratch, float *dst, int flag);
void __cdecl FUN_00873db0(int, float *, float *, int *, unsigned int *, int, unsigned int);
void __cdecl FUN_00873ea0(int, float *, float *, int *, unsigned int *, int, unsigned int);
void __cdecl FUN_008740a0(int, float *, float *, int *, unsigned int *, int, unsigned int);
void __cdecl FUN_00874340(int, float *, float *, int *, unsigned int *, int, unsigned int);
void __cdecl FUN_00874410(int, float *, float *, int *, unsigned int *, int, unsigned int);
void __cdecl FUN_00874510(int, float *, float *, int *, unsigned int *, int, unsigned int);

#pragma code_seg(".text$00873790")
void __cdecl MssRateInit(MssRateReader *reader, unsigned char cpuCaps, int highQuality)
{
    reader->f04 = 0;
    reader->position = 0;
    reader->started = 0;
    reader->lead = 0;
    reader->proc = MssRateRead_00873580;
    if (highQuality == 0)
    {
        if (cpuCaps & 2)
            reader->resample = FUN_00874510;
        else if (cpuCaps & 4)
            reader->resample = FUN_00874410;
        else
            reader->resample = FUN_00874340;
    }
    else
    {
        reader->lead = 1;
        if (cpuCaps & 2)
            reader->resample = FUN_008740a0;
        else if (cpuCaps & 4)
            reader->resample = FUN_00873ea0;
        else
            reader->resample = FUN_00873db0;
    }
    float *sample = reader->history;
    for (int left = 4; left != 0; left--)
        *sample++ = 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
