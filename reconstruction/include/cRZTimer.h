#ifndef SC4_CRZTIMER_H
#define SC4_CRZTIMER_H
// cRZTimer (the name is in Scion): a stop watch over the time stamp counter or the performance counter (RZTimer.cpp). 0x18 bytes.
#include "gzcom.h"

class cRZTimer
{
public:
	cRZTimer(int units);  // 0x0088FEDF
	~cRZTimer();          // 0x00A6D837, empty

	int GetUnits();              // 0x0088FEF8
	bool IsTimerRunning();       // 0x0088FEFB
	void Reset();                // 0x0088FF0A
	void Restart();              // 0x0089058F, from zero
	void Start();                // 0x008905C4, goes on from the time it has
	void Stop();                 // 0x008905F0
	void Delay(uint32_t time);   // 0x0089064D
	void SetUnits(int units);    // 0x00890181
	uint32_t GetElapsedTime();   // 0x00890198
	void GetElapsedTime(unsigned __int64 *time);   // 0x00890279
	void GetElapsedTime(float *seconds);           // 0x00890377
	void SetElapsedTime(unsigned __int64 time);    // 0x0089045A
	void SetElapsedTime(float seconds);            // 0x00890501

private:
	int mode;
	int pad_0x04;
	unsigned __int64 start;
	unsigned __int64 elapsed;
};

#endif
