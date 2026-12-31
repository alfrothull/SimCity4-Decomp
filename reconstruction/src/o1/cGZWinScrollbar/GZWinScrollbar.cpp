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

#pragma code_seg(".text$009C38CD")
cGZWinScrollbar::~cGZWinScrollbar()
{
}

#pragma code_seg(".text$009C38FD")
bool cGZWinScrollbar::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x61325A2D)
		return cGZWinSlider::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZWinScrollbar *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009C392A")
bool cGZWinScrollbar::GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags)
{
	if (DoCursorPositionHitTest(&hitPart, x, z))
	{
		pressed = true;
		if (CaptureMouse())
		{
			timer.Restart();
			InvalidateSelfAndParents();
			int32_t part = hitPart;
			if (part == 1)
				MoveLinePrevious();
			else if (part == 2)
				MoveLineNext();
			else if (part == 3)
				MovePagePrevious();
			else if (part == 4)
				MovePageNext();
		}
	}
	return true;
}

#pragma code_seg(".text$009C39BB")
bool cGZWinScrollbar::GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags)
{
	float percent;
	if (IsMouseCaptured())
	{
		ReleaseMouse();
		if (hitPart == 5)
		{
			if (ConvertCursorPositionToPercentage(&percent, x, z))
				SetPercentage(percent);
		}
		hitPart = 0;
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009C3A1C")
bool cGZWinScrollbar::GZOnMouseMove(int32_t x, int32_t z, uint32_t flags)
{
	float percent;
	int32_t part;
	if (IsMouseCaptured())
	{
		if (hitPart == 5)
		{
			if (ConvertCursorPositionToPercentage(&percent, x, z))
				SetPercentage(percent);
		}
		else
		{
			if (!DoCursorPositionHitTest(&part, x, z))
				pressed = false;
			else
				pressed = (part == hitPart);
		}
	}
	return true;
}

#pragma code_seg(".text$009C3A92")
void cGZWinScrollbar::MoveLinePrevious()
{
	if (lineCount)
	{
		uint32_t step = (uint32_t)(maxValue - minValue) / lineCount;
		SetValue(GetValue() - step);
	}
}

#pragma code_seg(".text$009C3ACA")
void cGZWinScrollbar::MoveLineNext()
{
	if (lineCount)
	{
		uint32_t step = (uint32_t)(maxValue - minValue) / lineCount;
		SetValue(GetValue() + step);
	}
}

#pragma code_seg(".text$009C3B02")
void cGZWinScrollbar::MovePagePrevious()
{
	if (pageCount)
	{
		uint32_t step = (uint32_t)(maxValue - minValue + 1) / pageCount;
		SetValue(GetValue() - step);
	}
}

#pragma code_seg(".text$009C3B3B")
void cGZWinScrollbar::MovePageNext()
{
	if (pageCount)
	{
		uint32_t step = (uint32_t)(maxValue - minValue + 1) / pageCount;
		SetValue(GetValue() + step);
	}
}

#pragma code_seg(".text$009C3B74")
void cGZWinScrollbar::SetLineAndPageCount(uint32_t lines, uint32_t pages)
{
	lineCount = lines ? lines : (maxValue - minValue);
	if (!pages)
		pageCount = 1;
	else
		pageCount = pages;
	CalculateAllMetrics();
}

#pragma code_seg(".text$009C3BAA")
void cGZWinScrollbar::GetLineAndPageCount(uint32_t &lines, uint32_t &pages) const
{
	lines = lineCount;
	pages = pageCount;
}

#pragma code_seg(".text$009C3E16")
void cGZWinScrollbar::CalculateAllMetrics()
{
	if (direction == 1)
	{
		thumbStart = GetPrevNextButtonWidth();
		thumbEnd = GetW() - GetPrevNextButtonWidth() - GetThumbWidth();
	}
	else
	{
		thumbStart = GetPrevNextButtonHeight();
		thumbEnd = GetH() - GetPrevNextButtonHeight() - GetThumbHeight();
	}
	CalculateThumbPosition();
}

#pragma code_seg(".text$009C3E9D")
int32_t cGZWinScrollbar::GetPrevNextButtonWidth() const
{
	return GetThumbWidth();
}

#pragma code_seg(".text$009C3EA5")
int32_t cGZWinScrollbar::GetPrevNextButtonHeight() const
{
	return GetThumbHeight();
}

#pragma code_seg(".text$009C3EAD")
bool cGZWinScrollbar::SetValue(int32_t value)
{
	return cGZWinSlider::SetValue(value);
}

#pragma code_seg(".text$009C3EB2")
int32_t cGZWinScrollbar::GetValue() const
{
	return cGZWinSlider::GetValue();
}

#pragma code_seg(".text$009C3EB7")
cIGZWinSlider *cGZWinScrollbar::AsIGZWinSlider()
{
	return this;
}

#pragma code_seg(".text$009C3EC7")
bool cGZWinScrollbar::SetOrientation(int32_t o)
{
	switch (o)
	{
	case 1:
		direction = 1;
		break;
	case 2:
		direction = 2;
		break;
	default:
		direction = 0;
		break;
	}
	return true;
}

#pragma code_seg(".text$009C3EEC")
int32_t cGZWinScrollbar::GetOrientation() const
{
	switch (direction)
	{
	case 1:
		return 1;
	case 2:
		return 2;
	}
	return 0;
}

#pragma code_seg(".text$009C3F00")
bool cGZWinScrollbar::SetPageSize(int32_t size)
{
	if (size == 0)
		return false;
	pageCount = (maxValue - minValue) / size;
	CalculateAllMetrics();
	return true;
}

#pragma code_seg(".text$009C3F2F")
int32_t cGZWinScrollbar::GetPageSize() const
{
	if (pageCount == 0)
		return 0;
	return (uint32_t)(maxValue - minValue + 1) / pageCount;
}

#pragma code_seg(".text$009C3F48")
bool cGZWinScrollbar::SetLineSize(int32_t size)
{
	if (size == 0)
		return false;
	lineCount = (maxValue - minValue) / size;
	CalculateAllMetrics();
	return true;
}

#pragma code_seg(".text$009C3F77")
int32_t cGZWinScrollbar::GetLineSize() const
{
	if (lineCount == 0)
		return 0;
	return (uint32_t)(maxValue - minValue) / lineCount;
}

#pragma code_seg(".text$009C3F8F")
bool cGZWinScrollbar::SetMinMax(int32_t min, int32_t max)
{
	SetMinimumValue(min);
	SetMaximumValue(max);
	return true;
}

#pragma code_seg(".text$009C3FAF")
bool cGZWinScrollbar::GetMinMax(int32_t &min, int32_t &max) const
{
	min = minValue;
	max = maxValue;
	return true;
}

#pragma code_seg(".text$009C3FD9")
bool cGZWinScrollbar::GetImage(cRZRect &area, cIGZBuffer *&outImage, int32_t &extra) const
{
	area = imageArea;
	outImage = image;
	extra = 0;
	return outImage != NULL;
}

#pragma code_seg(".text$009C4004")
bool cGZWinScrollbar::GetMinMaxInfo(cRZRect &rect) const
{
	if (direction == 1)
	{
		rect.left = GetThumbWidth() * 3;
		rect.top = GetThumbHeight();
		rect.right = 0xFFFF;
		rect.bottom = GetThumbHeight();
	}
	else if (direction == 2)
	{
		rect.left = GetThumbWidth();
		rect.top = GetThumbHeight() * 3;
		rect.right = GetThumbWidth();
		rect.bottom = 0xFFFF;
	}
	else
		return false;
	return true;
}

#pragma code_seg(".text$009C453D")
bool cGZWinScrollbar::GZPaint()
{
	if (IsMouseCaptured() && pressed && hitPart >= 1 && hitPart <= 4)
	{
		if (timer.GetElapsedTime() > 200)
		{
			if (hitPart == 1)
				MoveLinePrevious();
			else if (hitPart == 2)
				MoveLineNext();
			else if (hitPart == 3)
				MovePagePrevious();
			else if (hitPart == 4)
				MovePageNext();
			timer.Restart();
		}
		InvalidateSelfAndParents();
	}
	if (image)
		PaintImageSB();
	else
		PaintFlatSB();
	return true;
}

#pragma code_seg(".text$009C46AF")
cGZWinScrollbar::cGZWinScrollbar()
	: timer(4)
{
	hitPart = 0;
	flags &= ~0x8000;
	thumbExtent = 0;
	lineCount = pageCount = maxValue - minValue;
	pressed = true;
}

#pragma code_seg(".text$009C471E")
static cIGZUnknown *CreateClass61325A2E()
{
	return static_cast<cIGZWinScrollbar *>(new cGZWinScrollbar);
}

#pragma code_seg()
