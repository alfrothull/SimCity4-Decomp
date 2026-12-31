// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
#include "cGZWinItems.h"

// cIGZFont by the class table of DrawFramedLabel; the slots used here
class cIGZFont : public cIGZUnknown
{
public:
	virtual void S3() = 0;
	virtual void S4() = 0;
	virtual void S5() = 0;
	virtual void S6() = 0;
	virtual void S7() = 0;
	virtual void S8() = 0;
	virtual void S9() = 0;
	virtual void S10() = 0;
	virtual void S11() = 0;
	virtual uint32_t GetColor() = 0;   // 12
	virtual void S13() = 0;
	virtual void SetColor(uint32_t a, uint32_t mask) = 0;   // 14
	virtual void S15() = 0;
	virtual void S16() = 0;
	virtual void S17() = 0;
	virtual void S18() = 0;
	virtual void S19() = 0;
	virtual void S20() = 0;
	virtual void S21() = 0;
	virtual void S22() = 0;
	virtual void S23() = 0;
	virtual void S24() = 0;
	virtual void S25() = 0;
	virtual void S26() = 0;
	virtual void S27() = 0;
	virtual void S28() = 0;
	virtual void S29() = 0;
	virtual void S30() = 0;
	virtual void S31() = 0;
	virtual void S32() = 0;
	virtual void S33() = 0;
	virtual void S34() = 0;
	virtual void S35() = 0;
	virtual void S36() = 0;
	virtual void S37() = 0;
	virtual void S38() = 0;
	virtual void S39() = 0;
	virtual void S40() = 0;
	virtual void S41() = 0;
	virtual void S42() = 0;
	virtual void S43() = 0;
	virtual void S44() = 0;
	virtual void S45() = 0;
	virtual void S46() = 0;
	virtual void S47() = 0;
	virtual void S48() = 0;
	virtual void S49() = 0;
	virtual void S50() = 0;
	virtual void Draw(cIGZBuffer *buf, int32_t x, int32_t y, const char *text, int32_t length, uint32_t m1, uint32_t m2, uint32_t z0, uint32_t z1) = 0;   // 51
};
class cIMeasureI : public cIGZUnknown
{
public:
	virtual void S3() = 0;
	virtual void S4() = 0;
	virtual void S5() = 0;
	virtual void S6(void *items, int32_t idx, const void *item, int32_t *w, int32_t *h) = 0;
	virtual void S7() = 0; virtual void S8() = 0;
	virtual void S9(void *items, const void *item, int32_t *w, int32_t *h) = 0;
};

#pragma code_seg(".text$009D4899")
void cGZWinItems::DrawFramedLabel(const char *text, int32_t item, int32_t length, cIGZFont *font, uint32_t textColor, uint32_t frameColor, int32_t x, int32_t y, int32_t w, int32_t h)
{
	DrawLabelFrame(frameColor, x, y, w, h);
	uint32_t old = font->GetColor();
	font->SetColor(textColor, 0x8000000);
	int32_t ow = 3;
	int32_t oh = 3;
	if (obj188)
	{
		if (item >= 0)
			((cIMeasureI *)obj188)->S6((cIGZItemsI *)this, item, &Items()[item], &ow, &oh);
		else
			((cIMeasureI *)obj188)->S9((cIGZItemsI *)this, &Items()[item], &ow, &oh);
	}
	font->Draw(GetBufferToDrawTo(), rect24.left + ow + x, rect24.top + oh + y, text, length, 0x8000000, 0x8000000, 0, 0);
	font->SetColor(old, 0x8000000);
}
#pragma code_seg()
