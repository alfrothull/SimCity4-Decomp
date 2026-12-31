// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
#include "cGZWinItems.h"

#pragma code_seg()

#include <math.h>
float __cdecl Atan2X_009D4A81(float y, float x);   // 0x0046B4F0

#pragma code_seg(".text$009D4A81")
int32_t cGZWinItems::HitTest(int32_t x, int32_t z)
{
	int32_t count = Items().size();
	if (count == 0)
		return -1;
	int32_t dx = i138 - i128 + x;
	int32_t dy = i13C - i12C + z;
	f160 = sqrt((float)(dx * dx + dy * dy));   // (the float overload, as the call of atan2 below)
	if (f160 < 1.0f)
		return -1;
	float angle = Atan2X_009D4A81((float)dx, (float)-dy);
	f164 = angle;
	for (int32_t i = 0; i < count; i++)
	{
		cItemI &item = Items()[i];
		if (item.enabled && x >= item.f20 && x < item.f20 + item.f28 && z >= item.f24 && z < item.f24 + item.f2C)
			return i;
	}
	if ((float)i15C >= f160)
	{
		f164 = 0.0f;
		return -1;
	}
	if (i170 != 0 && (float)(uint32_t)i170 < f160)
		return -1;
	float segments = (float)i154;
	float v = (angle - i158 * 0.7853982f) * (segments * 0.15915494f) + 0.5;
	while (v >= i154)
		v -= i154;
	while (v < 0.0)
		v += i154;
	int32_t idx = (int32_t)v;
	if (idx >= count)
		idx = -1;
	if (idx != -1 && !Items()[idx].enabled)
		idx = -1;
	return idx;
}

#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
