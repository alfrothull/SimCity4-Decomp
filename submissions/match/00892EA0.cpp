// flags: od
// RZMeasureCpuSpeedEx (name from the integrated caller 00891552): the catch(...) funclet is 0089300C
// (integrated on its own as L_0089300C.cpp), the continuation is 00893021.
#include <windows.h>
#include <string.h>
struct cCpuSample { unsigned cycles; unsigned elapsed; unsigned mhzRaw; unsigned mhz; };
unsigned short RZGetCpuClass();        // 0x892B50 (bit 15: not a genuine Intel CPU, low bits: class)
unsigned RZGetCpuFeatures();           // 0x892C50 (inferred name)
cCpuSample RZMeasureCpuSpeedRdtsc();   // 0x893060 (inferred name)
cCpuSample RZMeasureCpuSpeedLoop(int cycles); // 0x893280 (inferred name)
extern int g_bsfClocksByCpuClass[12];  // 0xAC53CC clocks of one BSF instruction (inferred name)
#pragma intrinsic(memset)
#pragma code_seg(".text$00892EA0")
cCpuSample RZMeasureCpuSpeedEx(int bsfClocks)
{
    cCpuSample result;
    try {
        int loopCycles = 0;
        unsigned short level = RZGetCpuClass();
        unsigned features = RZGetCpuFeatures();
        bool nonIntel = (level & 0x8000) != 0;
        bool fromCaller = false;
        level &= ~0x8000;
        if (level >= 0xcu) level = 0xb;
        memset(&result, 0, sizeof result);
        if (bsfClocks <= 0) {
            loopCycles = g_bsfClocksByCpuClass[level] * 4000;
        } else {
            if (bsfClocks > 0x96) bsfClocks = 0x96;
            loopCycles = bsfClocks * 4000;
            fromCaller = true;
        }
        if ((features & 0x10) && !fromCaller)
            return RZMeasureCpuSpeedRdtsc();
        if (level >= 3 || nonIntel)
            return RZMeasureCpuSpeedLoop(loopCycles);
    } catch (...) {
        SetThreadPriority(GetCurrentThread(), 0);
    }
    return result;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
