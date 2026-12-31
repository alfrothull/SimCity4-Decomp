// flags: o1
// cGZWinTextEdit_009BE111::ResizeWindowForExactLineHeights (class tables): makes the window as high as a
// whole number of text lines. It runs with `this` adjusted to the subobject at +0xD8.
#include "models/GZWinCore.h"
#include "cIGZWinTextEdit.h"

class cGZWinTextEdit_009BE111 : public cGZWin, public cIGZWinTextEdit
{
public:
	virtual bool ResizeWindowForExactLineHeights();

private:
	void UpdateLines_009BE111();                   // 0x009BCE3D (name inferred)
	void UpdateScrollbars_009BE111(bool redraw);   // 0x009BDCD1 (name inferred)

	char pad_0xdc[0x15c - 0xdc];
	uint32_t gutter;       // +0x15c
	char pad_0x160[0x1cc - 0x160];
	uint32_t lineHeight;   // +0x1cc
};

#pragma code_seg(".text$009BE111")
bool cGZWinTextEdit_009BE111::ResizeWindowForExactLineHeights()
{
	uint32_t textHeight = GetH() - gutter * 2;
	int32_t lines = textHeight / lineHeight;
	if (lines <= 0)
		lines = 1;
	uint32_t newHeight = lines * lineHeight;
	if (newHeight != textHeight)
		SetH(newHeight + gutter * 2);
	UpdateLines_009BE111();
	UpdateScrollbars_009BE111(true);
	InvalidateSelfAndParents();
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
