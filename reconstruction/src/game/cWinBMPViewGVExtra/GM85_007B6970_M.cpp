#include "cRZTimer.h"
struct cWinBMPViewGVExtra_007B6970 {
	char pad_0xad[0x141]; char f141; char pad_0xad2[0x26]; cRZTimer s;
	void T_007B63D0(bool b);
	bool Base_007BFB30(int a, int b, int c);
	bool GZOnMouseDownL(int a, int b, int c);
};
#pragma code_seg(".text$007B6970")
bool cWinBMPViewGVExtra_007B6970::GZOnMouseDownL(int a, int b, int c)
{
	if (s.IsTimerRunning() && s.GetElapsedTime() < 500) {
		s.Reset();
		T_007B63D0(f141 == 0);
		return 1;
	}
	s.Restart();
	return Base_007BFB30(a, b, c);
}
#pragma code_seg()
