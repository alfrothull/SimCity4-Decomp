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

#pragma code_seg(".text$009C2E0E")
bool cGZWinSlider::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x21325207)
		return cGZWin::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZWinSlider *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009C2E47")
bool cGZWinSlider::Init()
{
	if (!IsInitialized())
		CalculateAllMetrics();
	return cGZWin::Init();
}

#pragma code_seg(".text$009C2E65")
bool cGZWinSlider::Shutdown()
{
	if (image)
	{
		image->Release();
		image = NULL;
	}
	return cGZWin::Shutdown();
}

#pragma code_seg(".text$009C2E86")
bool cGZWinSlider::GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags)
{
	if (CaptureMouse())
	{
		float percent;
		if (ConvertCursorPositionToPercentage(&percent, x, z))
		{
			SetPercentage(percent);
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009C2F35")
bool cGZWinSlider::GZOnMouseMove(int32_t x, int32_t z, uint32_t flags)
{
	if (IsMouseCaptured())
	{
		float percent;
		if (ConvertCursorPositionToPercentage(&percent, x, z))
		{
			SetPercentage(percent);
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009C32B0")
void cGZWinSlider::SetMaximumValue(int32_t newMax)
{
	maxValue = newMax;
	CalculateAllMetrics();
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C3286")
void cGZWinSlider::SetMinimumValue(int32_t newMin)
{
	minValue = newMin;
	CalculateAllMetrics();
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C32D6")
bool cGZWinSlider::GetImage(cIGZBuffer *&outImage, cRZRect &area)
{
	outImage = image;
	area = imageArea;
	return true;
}

#pragma code_seg(".text$009C2F78")
void cGZWinSlider::CalculateAllMetrics()
{
	if (direction == 1)
	{
		thumbStart = thumbExtent;
		thumbEnd = GetW() - thumbExtent - GetThumbWidth();
	}
	else
	{
		thumbStart = GetH() - thumbExtent - GetThumbHeight();
		thumbEnd = thumbExtent;
	}
	CalculateThumbPosition();
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C37DA")
int32_t cGZWinSlider::GetThumbWidth() const
{
	if (image)
		return imageArea.Width();
	if (direction == 1)
		return GetH();
	return GetW();
}

#pragma code_seg(".text$009C3809")
int32_t cGZWinSlider::GetThumbHeight() const
{
	if (image)
		return imageArea.bottom - imageArea.top;
	if (direction == 1)
		return GetH();
	return GetW();
}

#pragma code_seg(".text$009C3623")
bool cGZWinSlider::GZPaint()
{
	if (image)
		PaintImage();
	else
		PaintFlat();
	return true;
}

#pragma code_seg(".text$009C2DF9")
cGZWinSlider::~cGZWinSlider()
{
}

#pragma code_seg(".text$009C331A")
void cGZWinSlider::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	if (image)
	{
		if (direction == 2)
			cGZWin::SetArea(left, top, imageArea.Width() + left, bottom);
		else if (direction == 1)
			cGZWin::SetArea(left, top, right, (imageArea.bottom - imageArea.top) + top);
	}
	else
		cGZWin::SetArea(left, top, right, bottom);
	CalculateAllMetrics();
}

#pragma code_seg(".text$009C3836")
cGZWinSlider::cGZWinSlider()
	: direction(2), minValue(0), maxValue(0x20), percentage(0.0f), thumbStart(0), thumbPos(0),
	  thumbEnd(0), thumbExtent(0), busy(false), image(NULL)
{
	flags &= ~0x8000;
	cGZWinSlider::SetArea(0, 0, 0x20, 0x60);
}

#pragma code_seg(".text$009C2EC9")
bool cGZWinSlider::GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags)
{
	if (IsMouseCaptured())
	{
		ReleaseMouse();
		float percent;
		if (ConvertCursorPositionToPercentage(&percent, x, z))
		{
			SetPercentage(percent);
			SendMsg(notificationTarget, 3, 0x887113A4, GetID(), 0);
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009C312D")
int32_t cGZWinSlider::GetValue() const
{
	return (int32_t)((float)(maxValue - minValue) * percentage + 0.5f) + minValue;
}

#pragma code_seg()
