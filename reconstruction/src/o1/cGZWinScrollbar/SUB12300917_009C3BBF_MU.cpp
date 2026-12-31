// flags: o1
#include "cGZWinScrollbar.h"
// cGZWinSlider (IID 0x21325207 = cIGZWinSlider) and cGZWinScrollbar (IID 0x61325A2D) on the shared window header;
// class text as in GZWinSlider2.cpp and GZWinScrollbar.cpp.

// The line the current value stands on: the value's share of the range, scaled to the last line.
#pragma code_seg(".text$009C3BBF")
int32_t cGZWinScrollbar::GetCurrentLine()
{
	int32_t range = maxValue - minValue;
	if (lineCount == 1)
		return 0;
	// the parentheses round the casts matter: without them cl orders the division differently
	return (int32_t)(((float)(GetValue() - minValue)) * ((float)(lineCount - 1)) / ((float)range));
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
