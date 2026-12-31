// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "cGZWinScrollbar.h"
#include "cIGZDrawContext.h"

#pragma warning(disable: 4716)

template <class T>
class cRZAutoRefCountA : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

extern const float gFloatMin;   // 0x00A81054
extern const float gFloatMax;   // 0x00A81228

#pragma code_seg(".text$009C32AC")
int32_t cGZWinSlider::GetMinimumValue() const
{
	return minValue;
}

#pragma code_seg(".text$009C2FF9")
void cGZWinSlider::CalculateThumbPosition()
{
	if (maxValue - minValue == 0)
		thumbPos = thumbStart;
	else if (direction == 1)
		thumbPos = (int32_t)((float)(thumbEnd - thumbStart) * percentage) + thumbStart;
	else
		thumbPos = thumbStart - (int32_t)((float)(thumbStart - thumbEnd) * percentage);
	if (direction == 1)
	{
		thumbLeft = thumbPos;
		thumbRight = GetThumbWidth() + thumbLeft;
		thumbTop = GetH() / 2 - GetThumbHeight() / 2;
		thumbBottom = GetThumbHeight() + thumbTop;
	}
	else
	{
		thumbLeft = GetW() / 2 - GetThumbWidth() / 2;
		thumbRight = GetThumbWidth() + thumbLeft;
		thumbTop = thumbPos;
		thumbBottom = GetThumbHeight() + thumbTop;
	}
}

#pragma code_seg(".text$009C3153")
bool cGZWinSlider::SetValue(int32_t value)
{
	if (busy)
		return false;
	busy = true;
	if (value == GetValue())
	{
		busy = false;
		return false;
	}
	if (value > maxValue)
		value = maxValue;
	if (value < minValue)
		value = minValue;
	percentage = (float)(value - minValue) / (maxValue - minValue);
	CalculateThumbPosition();
	SendMsg(notificationTarget, 3, 0x887113A3, GetID(), 0);
	busy = false;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C31E7")
bool cGZWinSlider::SetPercentage(float value)
{
	if (busy)
		return false;
	busy = true;
	if (value == percentage)
	{
		busy = false;
		return false;
	}
	if (value < gFloatMin)
		value = 0.0f;
	if (value > gFloatMax)
		value = 1.0f;
	percentage = value;
	CalculateThumbPosition();
	SendMsg(notificationTarget, 3, 0x887113A3, GetID(), 0);
	busy = false;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C3381")
bool cGZWinSlider::PaintFlat()
{
	member6C->SetColor(GetFillColorRGB());
	member6C->Fill(rect24);
	member6C->SetColor(~GetFillColorRGB());
	if (direction == 1)
		member6C->Line(thumbExtent + rect24.left, GetH() / 2 + rect24.top, rect24.right - thumbExtent, GetH() / 2 + rect24.top);
	else
		member6C->Line(GetW() / 2 + rect24.left, thumbExtent + rect24.top, rect24.right - GetW() / 2, rect24.bottom - thumbExtent - 1);
	int32_t l = thumbLeft + rect24.left;
	int32_t t = thumbTop + rect24.top;
	int32_t b = GetThumbHeight() + t;
	int32_t r = GetThumbWidth() + l;
	cRZRect rc(l, t, r, b);
	member6C->Fill(rc);
	return true;
}

#pragma code_seg(".text$009C363B")
bool cGZWinSlider::ConvertCursorPositionToPercentage(float *outPercentage, int32_t x, int32_t z)
{
	int32_t range = thumbEnd - thumbStart;
	int32_t v;
	if (direction == 1)
		v = x - GetThumbWidth() / 2;
	else
		v = z - GetThumbHeight() / 2;
	if (range >= 0)
		v = std::min(std::max(thumbStart, v), thumbEnd);
	else
		v = std::min(std::max(thumbEnd, v), thumbStart);
	*outPercentage = (float)(v - thumbStart) / (thumbEnd - thumbExtent * 2 - thumbStart);
	return true;
}

#pragma code_seg(".text$009C36E7")
bool cGZWinSlider::SetImage(cIGZBuffer *newImage, const cRZRect &area)
{
	bool result = false;
	cRZRect r;
	if (newImage)
		newImage->AddRef();
	if (image)
		image->Release();
	image = newImage;
	if (newImage)
		newImage->GetBufferArea(r);
	else
	{
		imageArea.left = 0;
		imageArea.top = 0;
		imageArea.right = 0x10;
		imageArea.bottom = 0x10;
	}
	if (&area)
		r = area;
	switch (direction)
	{
	case 1:
		if (image)
		{
			imageArea.left = r.left;
			imageArea.top = r.top;
			imageArea.right = (r.right - r.left) / 4;
			imageArea.bottom = r.bottom - r.top;
		}
		SetH(imageArea.bottom - imageArea.top);
		result = true;
		break;
	case 2:
		if (image)
		{
			imageArea.left = r.left;
			imageArea.top = r.top;
			imageArea.right = r.right - r.left;
			imageArea.bottom = (r.bottom - r.top) / 4;
		}
		SetW(imageArea.right - imageArea.left);
		result = true;
		break;
	}
	return result;
}


#pragma code_seg()
