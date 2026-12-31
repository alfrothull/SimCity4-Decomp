// flags: o1
#include "cGZWinItems.h"
#include "cIGZDrawContext.h"
// cGZWinItems::DrawLabelFrame (slot 151): a filled box with rounded corners (two one-pixel rows on each side, each shorter).


#pragma code_seg(".text$009D4720")
void cGZWinItems::DrawLabelFrame(uint32_t color, int32_t x, int32_t y, int32_t w, int32_t h)
{
	cRZRect frame;
	frame.left = x + 2;
	frame.top = y + 2;
	frame.right = frame.left + w - 4;
	frame.bottom = frame.top + h - 4;
	member6C->SetColor(color);
	member6C->Fill(frame.OffsetBy(rect24.TopLeft()));
	for (int32_t i = 1; i <= 2; i++)
	{
		int32_t a;
		switch (i)
		{
		case 1:
			a = 1;
			break;
		case 2:
			a = 3;
			break;
		}
		cRZRect rc;
		rc.left = frame.left + a;
		rc.right = frame.right - a;
		rc.top = frame.top - i;
		rc.bottom = rc.top + 1;
		member6C->Fill(rc.OffsetBy(rect24.TopLeft()));
		rc.top = frame.bottom + i - 1;
		rc.bottom = rc.top + 1;
		member6C->Fill(rc.OffsetBy(rect24.TopLeft()));
		rc.top = frame.top + a;
		rc.bottom = frame.bottom - a;
		rc.left = frame.left - i;
		rc.right = rc.left + 1;
		member6C->Fill(rc.OffsetBy(rect24.TopLeft()));
		rc.left = frame.right + i - 1;
		rc.right = rc.left + 1;
		member6C->Fill(rc.OffsetBy(rect24.TopLeft()));
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
