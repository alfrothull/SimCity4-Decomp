// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZRect.h"
#include "cRZString.h"
#include "cIGZBuffer.h"
#include "cIGZFont.h"

class cSC4WinResizableOutline_00794BF0
{
public:
	bool GZPaint();

	uint8_t pad_0x00[0x24];
	cRZRect mArea;            // +0x24
	uint8_t pad_0x34[0x34];
	cIGZBuffer *mBuffer;      // +0x68
	uint8_t pad_0x6C[0x6C];
	bool mIsHighlighted;      // +0xD8
	bool mIsActive;           // +0xD9
	bool mIsDragging;         // +0xDA
	uint8_t pad_0xDB[5];
	uint32_t mActiveColor;    // +0xE0
	uint32_t mDragColor;      // +0xE4
	uint32_t mNormalColor;    // +0xE8
	uint8_t pad_0xEC[0xC];
	cIGZFont *mFont;          // +0xF8
};

#pragma code_seg(".text$00794BF0")
bool cSC4WinResizableOutline_00794BF0::GZPaint()
{
	uint32_t color;
	if (mIsDragging)
		color = mDragColor;
	else if (!mIsActive && !mIsHighlighted)
		color = mNormalColor;
	else
		color = mActiveColor;

	if (mBuffer->Lock(0x8004))
	{
		cRZRect area(mArea.left, mArea.top, mArea.right - 1, mArea.bottom - 1);
		mBuffer->DrawLine(area.left, area.top, area.left, area.bottom, color, 1);
		mBuffer->DrawLine(area.left, area.top, area.right, area.top, color, 1);
		mBuffer->DrawLine(area.right, area.top, area.right, area.bottom, color, 1);
		mBuffer->DrawLine(area.left, area.bottom, area.right, area.bottom, color, 1);
		mBuffer->Unlock(0x8004);
	}
	if (mIsDragging)
	{
		cRZString text;
		text.Sprintf("%u x %u", mArea.Width() - 2, mArea.Height() - 2);
		int oldMode = mFont->GetAntialiasing();
		mFont->SetAntialiasing(1);
		mFont->DrawTextLine(mBuffer, 8, 8, const_cast<char *>(text.data()), text.size(), color, 0x8000000, 0, 0);
		mFont->SetAntialiasing(oldMode);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
