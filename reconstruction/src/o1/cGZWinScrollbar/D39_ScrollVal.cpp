// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "cGZWinScrollbar.h"

#pragma warning(disable: 4716)

template <class T>
class cRZAutoRefCountA : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

extern const float gFloatMin;

#pragma code_seg(".text$009C3C20")
int32_t cGZWinScrollbar::GetValueOfGivenLine(uint32_t line)
{
	if (lineCount == 1)
		return minValue;
	float r = (float)(maxValue - minValue);
	float p = (float)line;
	return (int32_t)(r * p / (float)(lineCount - 1)) + minValue;
}

#pragma code_seg(".text$009C3CDE")
int32_t cGZWinScrollbar::GetValueOfGivenPage(uint32_t page)
{
	if (pageCount == 1)
		return minValue;
	float r = (float)(maxValue - minValue);
	float p = (float)page;
	return (int32_t)(r * p / (float)(pageCount - 1)) + minValue;
}


#pragma code_seg()
