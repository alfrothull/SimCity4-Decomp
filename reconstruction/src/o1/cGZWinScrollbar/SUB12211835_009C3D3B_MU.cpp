// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "cGZWinScrollbar.h"

template <class T> struct W_prmw_009C3D3B { T v; W_prmw_009C3D3B() {} W_prmw_009C3D3B(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_009C3D3B &operator=(T x) { v = x; return *this; } };

#pragma warning(disable: 4716)

template <class T>
class cRZAutoRefCountA_009C3D3B : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA_009C3D3B &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

extern const float gFloatMin_009C3D3B;

#pragma code_seg(".text$009C3D3B")
bool cGZWinScrollbar::DoCursorPositionHitTest(int32_t *part, int32_t x, int32_t z)
{
    if (!IsPointInWindowWindowCoordinates(x, z))
    {
        *part = 0;
        return false;
    }
    if (direction == 1)
    {
        int32_t buttonWidth = GetPrevNextButtonWidth();
        if (x < buttonWidth)
            *part = 1;
        else if (x < thumbPos)
            *part = 3;
        else if (x < GetThumbWidth() + thumbPos)
            *part = 5;
        else
        {
            if (x < GetW() - buttonWidth)
                *part = 4;
            else
                *part = 2;
        }
    }
    else
    {
        int32_t buttonHeight = GetPrevNextButtonHeight();
        if (z < buttonHeight)
            *part = 1;
        else if (z < thumbPos)
            *part = 3;
        else if (z < GetThumbHeight() + thumbPos)
            *part = 5;
        else
        {
            if (z < GetH() - buttonHeight)
                *part = 4;
            else
                *part = 2;
        }
    }
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.5
