// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
#include <algorithm>
#include "cGZWinListBox.h"

#pragma warning(disable: 4716)

#pragma code_seg(".text$009C93D7")
bool cGZWinListBox::Slot04(int32_t a)
{
	int32_t last = GetCount() - 1;
	if (a > last)
		return false;
	Ext7(a);
	int32_t top = unk100;
	if (top > a)
		SetTop(top - 1);
	else
		SetTop(top);
	int32_t sel = unkF8;
	if (a == sel)
	{
		if (a == last)
			SelectItem(sel - 1, true);
	}
	else if (a < sel)
		SelectItem(sel - 1, true);
	if (flag10F)
	{
		if (b110)
			Slot47();
		if (b111)
			Slot48();
	}
	if (Child92AE() && GetCount() <= unkFC)
	{
		RemoveScrollBar(true, false);
		SetTop(0);
	}
	else
	{
		Ext10();
		Ext9();
	}
	InvalidateSelfAndParents();
	return true;
}


#pragma code_seg()
// submitted: e3-b; model claude-fable-5-2
