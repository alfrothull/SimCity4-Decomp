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

#pragma code_seg(".text$009C98BD")
bool cGZWinListBox::Slot62(cIGZBuffer *img, const cRZRect *rect)
{
	if (img)
		img->AddRef();
	if (obj134)
		obj134->Release();
	obj134 = img;
	rect13C = *rect;
	cIGZWinScrollbar *sb = reinterpret_cast<cIGZWinScrollbar *>(Child92AE());
	cIGZBuffer *image;
	if (sb && (image = obj134) != 0)
	{
		if (rect13C.IsEmpty())
			sb->ImageSetup(*image->GetBufferArea(), image, 0);
		else
			sb->ImageSetup(rect13C, image, 0);
	}
	return true;
}
#pragma code_seg()


#pragma code_seg()
// submitted: noratheexplora
