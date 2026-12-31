// flags: o1
#include "cRZTimer.h"
// The timer objects of the framework (cRZTimer) and the
// getters of the calibrated tick conversion factors.

extern float gUnitsA2;   // 0x00B54360
extern float gUnitsA3;   // 0x00B54364
extern float gUnitsA4;   // 0x00B54368
extern float gUnitsA5;   // 0x00B5436C
extern float gUnitsA6;   // 0x00B54370
extern float gCycleUnits;   // 0x00B54398

#pragma code_seg(".text$0088FEDF")
cRZTimer::cRZTimer(int units)
{
	mode = units;
	start = 0;
	elapsed = 0;
}

#pragma code_seg(".text$0088FEF8")
int cRZTimer::GetUnits()
{
	return mode;
}

#pragma code_seg(".text$0088FEFB")
bool cRZTimer::IsTimerRunning()
{
	return start != 0;
}

#pragma code_seg(".text$0088FF0A")
void cRZTimer::Reset()
{
	start = 0;
	elapsed = 0;
}

#pragma code_seg(".text$0088FF24")
float GetUnitsA2() { return gUnitsA2; }

#pragma code_seg(".text$0088FF2B")
float GetUnitsA3() { return gUnitsA3; }

#pragma code_seg(".text$0088FF32")
float GetUnitsA4() { return gUnitsA4; }

#pragma code_seg(".text$0088FF39")
float GetUnitsA5() { return gUnitsA5; }

#pragma code_seg(".text$0088FF40")
float GetUnitsA6() { return gUnitsA6; }

#pragma code_seg(".text$0088FF47")
float GetCycleUnits() { return gCycleUnits; }

#pragma code_seg()
