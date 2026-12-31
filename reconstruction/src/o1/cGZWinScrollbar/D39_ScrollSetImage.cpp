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

__forceinline void SetXYWH(cRZRect &d, int32_t x, int32_t y, int32_t w, int32_t hh) { d.left = x; d.top = y; d.right = x + w; d.bottom = y + hh; }
#pragma code_seg(".text$009C45F0")
bool cGZWinScrollbar::SetImage(cIGZBuffer *newImage, const cRZRect &area)
{
	if (newImage)
		newImage->AddRef();
	if (image)
		image->Release();
	image = newImage;
	if (!newImage)
		return true;
	bool result = false;
	cRZRect r = *newImage->GetBufferArea();
	if (&area)
		r = area;
	int32_t third = (r.right - r.left) / 12;
	int32_t h = r.bottom - r.top;
	SetXYWH(imageArea, r.left, r.top, third, h);
	switch (direction)
	{
	case 1:
		SetH(h);
		result = true;
		break;
	case 2:
		SetW(third);
		imageArea.left += third * 6;
		imageArea.right += third * 6;
		result = true;
		break;
	}
	return result;
}


#pragma code_seg()
