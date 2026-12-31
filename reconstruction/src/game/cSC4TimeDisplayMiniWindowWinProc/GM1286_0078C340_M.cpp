#include "cRZTimer.h"
//@@block 0078C340
#include "cRZDate.h"
class cRZTime_0078C340 {
public:
	cRZTime_0078C340(const cRZDate& d, int h, int m, int s);
	unsigned long t;
};
class __declspec(novtable) cIGZWinProc_0078C340 {
public:
	virtual void v0() = 0;
};
struct Z_0078C340 { int v; Z_0078C340() : v(0) {} };
class cSC4TimeDisplayMiniWindowWinProc_0078C340 : public cIGZWinProc_0078C340 {
public:
	cSC4TimeDisplayMiniWindowWinProc_0078C340();
	virtual void v0();
	int f4;
	int f8;
	Z_0078C340 fc;
	Z_0078C340 f10;
	Z_0078C340 f14;
	cRZTimer timer;
	unsigned long f30;
};
#pragma code_seg(".text$0078C340")
cSC4TimeDisplayMiniWindowWinProc_0078C340::cSC4TimeDisplayMiniWindowWinProc_0078C340()
	: f4(0), timer(5)
{
	f30 = cRZTime_0078C340(cRZDate(), 0, 0, 0).t;
	timer.Start();
}
#pragma code_seg()



