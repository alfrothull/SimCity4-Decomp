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

#pragma code_seg(".text$009C8415")
bool cGZWinListBox::Init()
{
	if (IsInitialized())
		return true;
	cIGZLineInputService *svc = RZGetLineInputService();
	if (svc)
	{
		if (!obj10)
			SetObj10(svc->GetFont(0x68963C4C));
		if (color124 == 0xDEADBEEF)
			color124 = ConvertNativeToPackedRGB(svc->GetColorValue(0xA8963FAD));
		if (color128 == 0xDEADBEEF)
			color128 = ConvertNativeToPackedRGB(svc->GetColorValue(0x08963FAF));
		if (colors[1] == 0xDEADBEEF)
			SetColorIdx(1, svc->GetColorValue(0x08963FB9));
		if (colors[2] == 0xDEADBEEF)
			SetColorIdx(2, svc->GetColorValue(0x28963FBC));
		if (colorC == 0xDEADBEEF)
			SetColorC(svc->GetColorValue(0x88963FB4));
	}
	if (flag10F)
	{
		Ext5();
		if (b110)
			Slot47();
		if (b111)
			Slot48();
		SetTop(0);
		ScrollIntoView(unkF8);
		CaptureMouse();
		if (!obj114 && svc)
			Ext2(svc->GetObj(0xE8963EE5));
	}
	Ext10();
	Ext9();
	Ext5();
	return cGZWin::Init();
}

#pragma code_seg()
