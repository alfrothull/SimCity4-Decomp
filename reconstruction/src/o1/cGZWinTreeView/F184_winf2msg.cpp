// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
#include <math.h>
#include "cGZWinF2.h"

class cIGZWinSlider;

// (the service at 0x00913C72 under a name of its own: slot 17 creates a window by class id)
class cIGZWinFactoryF : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual cIGZWinScrollbar *CreateWin(uint32_t clsid, uint32_t flags, uint32_t a, uint32_t b, uint32_t c) = 0;   // slot 17
};
cIGZWinFactoryF *RZGetWinFactoryF();   // 0x00913C72

// ---- the grid window's surface (slots as used by the paint code)
template <int K, int N> struct FIdx {};
template <class B, int K, int N> struct FPad : FPad<B, K, N - 1> { virtual void fp(FIdx<K, N>) = 0; };
template <class B, int K> struct FPad<B, K, 0> : B {};
struct cF2Pad0 : cIGZUnknown {};
struct cF2SurfA : FPad<cF2Pad0, 1, 3> { virtual bool Lock(uint32_t f) = 0; virtual void Unlock(uint32_t f) = 0; };
struct cF2SurfB : FPad<cF2SurfA, 2, 4> { virtual const cRZRect *GetRect() = 0; };
struct cF2SurfC : FPad<cF2SurfB, 3, 7> { virtual void FillRect(uint32_t color, const cRZRect *r, uint32_t f) = 0; };
typedef cF2SurfC cF2Surf;

#pragma code_seg(".text$009CFD0B")
bool cGZWinF2::DoMessage(cGZMessage &msg)
{
	if (msg.type == 3)
	{
		if (msg.data1 == 0x887113A3)
		{
			if (msg.data2 == 0x1756BAC7)
				f140 = sbA->GetValue();
		}
		if (msg.data1 == 0x887113A3)
		{
			if (msg.data2 == 0x1756BAC6)
			{
				pos158 = sbB->GetValue();
				uint32_t last = pos158 + pad164 - 1;
				pad15C = last;
				if (last > limit160 - 1)
					pad15C = limit160 - 1;
			}
		}
	}
	return cGZWin::DoMessage(msg);
}

#pragma code_seg()
