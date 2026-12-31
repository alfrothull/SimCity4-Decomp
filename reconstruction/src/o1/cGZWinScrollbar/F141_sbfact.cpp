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

#pragma code_seg(".text$009C38B4")
cIGZUnknown *CreateClass21325208()
{
	return static_cast<cGZWin *>(new cGZWinSlider);
}

#pragma code_seg(".text$009C3FC6")
bool cGZWinScrollbar::ImageSetup(const cRZRect &area, cIGZBuffer *newImage, int32_t extra)
{
	return SetImage(newImage, area);
}

#pragma code_seg(".text$009C471E")
cIGZUnknown *CreateClass61325A2E()
{
	return static_cast<cIGZWinScrollbar *>(new cGZWinScrollbar);
}
#pragma code_seg()
