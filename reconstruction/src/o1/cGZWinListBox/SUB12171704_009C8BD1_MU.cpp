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

#pragma code_seg(".text$009C8BD1")
bool cGZWinListBox::GZOnKeyDown(uint32_t key, uint32_t modifiers)
{
    int32_t sel = unkF8;
    switch (key)
    {
    case 13:
        SelectItem(unkF8, true);
        if (flag10F) { Ext15(unkF8); return true; }
        return Ext14();
    case 33: PageUp();
        if (unkF8 != sel) SelectItem(unkF8, true);
        break;
    case 34: PageDown(); goto changed;
    case 38: SelectPrev(); goto changed;
    case 40: SelectNext();
    changed:
        if (unkF8 != sel) SelectItem(unkF8, true);
        break;
    default:
        if (!flag10F) return SendMsg(notificationTarget, 5, key, modifiers, 0);
        break;
    case 27:
        if (flag10F) Ext15(-1);
        else return SendMsg(notificationTarget, 5, 0x1B, modifiers, 0);
        break;
    }
    return true;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
