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
#include "cIGZWinMgr.h"

#pragma code_seg()

#pragma code_seg(".text$009D4C69")
void cGZWinItems::S51(int32_t x, int32_t z, int32_t flag, int32_t param)
{
	i128 = x;
	i12C = z;
	b14A = flag != 0;
	i178 = param;
	b151 = flag != 0;
	b148 = true;
	b149 = true;
	b150 = false;
	Layout();
	SetFlag(1, true);
	cIGZWin *parentWin = GetParentWin();
	int32_t width = parentWin->GetW();
	int32_t height = parentWin->GetH();
	int32_t left = i128 - i130;
	int32_t top = i12C - i134;
	i138 = left;
	i13C = top;
	if (left < 0)
	{
		i138 = 0;
		b150 = true;
	}
	else if (left + i140 >= width)
	{
		i138 = width - i140;
		b150 = true;
	}
	if (top < 0)
	{
		i13C = 0;
		b150 = true;
	}
	else if (top + i144 >= height)
	{
		i13C = height - i144;
		b150 = true;
	}
	if (b150)
	{
		i128 = i138 + i130;
		i12C = i13C + i134;
	}
	SetArea(i138, i13C, i140 + i138, i144 + i13C);
	for (uint32_t i = 0; i < Items().size(); i++)
	{
		cItemI &item = Items()[i];
		cIGZIcon *icon = item.icon.p;
		if (icon)
		{
			int32_t itemLeft = item.f20 + i138;
			int32_t itemTop = item.f24 + i13C;
			int32_t itemRight = icon->GetWin()->GetW() + itemLeft;
			int32_t itemBottom = icon->GetWin()->GetH() + itemTop;
			icon->GetWin()->SetArea(itemLeft, itemTop, itemRight, itemBottom);
			icon->GetWin()->SetFlag(2, item.enabled);
			parentWin->ChildAdd(icon->GetWin());
		}
	}
	sel = -1;
	int32_t mouseX = 0;
	int32_t mouseZ = 0;
	winMgr->GetCursorScreenPosition(mouseX, mouseZ);
	mouseX -= i138;
	mouseZ -= i13C;
	GZOnMouseMove(mouseX, mouseZ, 0);
}

#pragma code_seg()
// submitted: noratheexplora
