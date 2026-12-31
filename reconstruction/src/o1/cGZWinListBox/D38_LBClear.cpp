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

#pragma code_seg(".text$009CA084")
void cGZWinListBox::Slot06()
{
	reinterpret_cast<std::list<cLBItem> *>(&member)->erase(reinterpret_cast<std::list<cLBItem> *>(&member)->begin(), reinterpret_cast<std::list<cLBItem> *>(&member)->end());
	unk164 = 0;
	unkF8 = -1;
	unk100 = 0;
	Ext5();
	RemoveScrollBar(true, true);
	InvalidateSelfAndParents();
}


#pragma code_seg()
