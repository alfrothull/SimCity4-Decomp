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

#pragma code_seg(".text$009C8CEE")
bool cGZWinListBox::SelectItem(int32_t index, bool notify)
{
	if (index != -1)
	{
		if (index < 0 || index >= GetCount())
		{
			if (index < 0)
				index = 0;
			if (index >= GetCount())
				index = GetCount() - 1;
		}
	}
	if (index != unkF8)
	{
		unkF8 = index;
		if (index >= 0)
		{
			if (!IsIndexVisible(index))
				ScrollIntoView(index);
		}
	}
	if (notify && !flag10F)
		Ext13();
	InvalidateSelfAndParents();
	return true;
}
#pragma code_seg()
