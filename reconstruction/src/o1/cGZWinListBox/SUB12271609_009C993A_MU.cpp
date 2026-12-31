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
#include "cIGZWinCtrlMgr.h"

#pragma warning(disable: 4716)

cIGZWinCtrlMgr *RZGetWinCtrlMgr_009C993A();   // 0x00913C72

#pragma code_seg(".text$009C993A")
bool cGZWinListBox::AddScrollBar(bool vertical, bool horizontal)
{
	if (vertical && b130)
	{
		if (!ChildExists(0x4377EA2C))
		{
			cIGZWinScrollbar *scrollBar = RZGetWinCtrlMgr_009C993A()->CreateScrollbar(0x4377EA2C, 2, 0, 0, 0);
			if (scrollBar && obj134)
			{
				if (rect13C.IsEmpty())
					scrollBar->ImageSetup(*obj134->GetBufferArea(), obj134, 0);
				else
					scrollBar->ImageSetup(rect13C, obj134, 0);
			}
			// (the original goes on without a test of scrollBar here: 0x009C9982 jumps to 0x009C99C5)
			scrollBar->AsIGZWin()->SetW(0x10);
			ChildAdd(scrollBar->AsIGZWin());
			ChildToFront(scrollBar->AsIGZWin());
			Ext10();
			Ext9();
			scrollBar->Release();
		}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
