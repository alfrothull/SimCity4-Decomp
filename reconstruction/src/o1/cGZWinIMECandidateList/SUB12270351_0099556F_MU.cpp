// flags: o1
// cGZWinIMECandidateList_0099556F::SetupWindow (class tables): fills the two-column grid (number and text) with the
// candidates of the input method, sizes it and keeps the window inside its parent.
#include <algorithm>
#include <string>
#include "cIGZWin.h"
#include "gzcom.h"
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZFont.h"

extern "C" void __cdecl RZStringSprintf_0099556F(cRZString *string, const char *format, ...);   // 0x0090F574
uint32_t RZTextToString_0099556F(const unsigned short *src, uint32_t length, int encoding, cIGZString &dest);   // 0x00911358

typedef std::basic_string<unsigned short> cWideString_0099556F;   // its constructor is 0x0079CA50

struct cRect_0099556F { int l, t, r, b; };
struct cSize_0099556F
{
	int width, height;
	cSize_0099556F(int width_, int height_) : width(width_), height(height_) {}
};
struct cIGZWinChild_0099556F
{
	virtual void vfn_0x00_0099556F();
	virtual void vfn_0x04_0099556F();
	virtual void vfn_0x08_0099556F();
	virtual void vfn_0x0c_0099556F();
	virtual void vfn_0x10_0099556F();
	virtual void vfn_0x14_0099556F();
	virtual void vfn_0x18_0099556F();
	virtual void vfn_0x1c_0099556F();
	virtual void vfn_0x20_0099556F();
	virtual void vfn_0x24_0099556F();
	virtual void vfn_0x28_0099556F();
	virtual void vfn_0x2c_0099556F();
	virtual void vfn_0x30_0099556F();
	virtual void vfn_0x34_0099556F();
	virtual void vfn_0x38_0099556F();
	virtual void vfn_0x3c_0099556F();
	virtual void vfn_0x40_0099556F();
	virtual void vfn_0x44_0099556F();
	virtual void vfn_0x48_0099556F();
	virtual void vfn_0x4c_0099556F();
	virtual void vfn_0x50_0099556F();
	virtual void vfn_0x54_0099556F();
	virtual void vfn_0x58_0099556F();
	virtual void vfn_0x5c_0099556F();
	virtual void vfn_0x60_0099556F();
	virtual void vfn_0x64_0099556F();
	virtual void vfn_0x68_0099556F();
	virtual void vfn_0x6c_0099556F();
	virtual void vfn_0x70_0099556F();
	virtual void vfn_0x74_0099556F();
	virtual void vfn_0x78_0099556F();
	virtual void vfn_0x7c_0099556F();
	virtual void vfn_0x80_0099556F();
	virtual void vfn_0x84_0099556F();
	virtual void vfn_0x88_0099556F();
	virtual void vfn_0x8c_0099556F();
	virtual void vfn_0x90_0099556F();
	virtual void vfn_0x94_0099556F();
	virtual void vfn_0x98_0099556F();
	virtual void vfn_0x9c_0099556F();
	virtual void vfn_0xa0_0099556F();
	virtual void vfn_0xa4_0099556F();
	virtual void vfn_0xa8_0099556F();
	virtual void vfn_0xac_0099556F();
	virtual void vfn_0xb0_0099556F();
	virtual void vfn_0xb4_0099556F();
	virtual void vfn_0xb8_0099556F();
	virtual void vfn_0xbc_0099556F();
	virtual void vfn_0xc0_0099556F();
	virtual void vfn_0xc4_0099556F();
	virtual void vfn_0xc8_0099556F();
	virtual void vfn_0xcc_0099556F();
	virtual void vfn_0xd0_0099556F();
	virtual void SetSize(int w, int h);
	virtual void vfn_0xd8_0099556F();
	virtual void vfn_0xdc_0099556F();
	virtual void SetMinSize(int w, int h);
};
struct cIGZWinGrid_0099556F
{
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_0099556F();
	virtual void vfn_0x10_0099556F();
	virtual cIGZWinChild_0099556F *AsIGZWin();
	virtual void vfn_0x18_0099556F();
	virtual void vfn_0x1c_0099556F();
	virtual void vfn_0x20_0099556F();
	virtual void vfn_0x24_0099556F();
	virtual void vfn_0x28_0099556F();
	virtual void vfn_0x2c_0099556F();
	virtual void vfn_0x30_0099556F();
	virtual void vfn_0x34_0099556F();
	virtual void vfn_0x38_0099556F();
	virtual void vfn_0x3c_0099556F();
	virtual void vfn_0x40_0099556F();
	virtual void vfn_0x44_0099556F();
	virtual void vfn_0x48_0099556F();
	virtual void vfn_0x4c_0099556F();
	virtual void vfn_0x50_0099556F();
	virtual void vfn_0x54_0099556F();
	virtual void vfn_0x58_0099556F();
	virtual void vfn_0x5c_0099556F();
	virtual void vfn_0x60_0099556F();
	virtual void vfn_0x64_0099556F();
	virtual void SetCellGutters(int l, int t, int r, int b);
	virtual void vfn_0x6c_0099556F();
	virtual void vfn_0x70_0099556F();
	virtual void vfn_0x74_0099556F();
	virtual void vfn_0x78_0099556F();
	virtual void vfn_0x7c_0099556F();
	virtual void vfn_0x80_0099556F();
	virtual void vfn_0x84_0099556F();
	virtual void vfn_0x88_0099556F();
	virtual void vfn_0x8c_0099556F();
	virtual void vfn_0x90_0099556F();
	virtual void vfn_0x94_0099556F();
	virtual void vfn_0x98_0099556F();
	virtual void vfn_0x9c_0099556F();
	virtual void vfn_0xa0_0099556F();
	virtual void vfn_0xa4_0099556F();
	virtual void vfn_0xa8_0099556F();
	virtual void SetSelection(int col, uint32_t id);
	virtual void vfn_0xb0_0099556F();
	virtual void vfn_0xb4_0099556F();
	virtual void vfn_0xb8_0099556F();
	virtual void vfn_0xbc_0099556F();
	virtual void vfn_0xc0_0099556F();
	virtual void vfn_0xc4_0099556F();
	virtual void GetCellUsedRange(cRect_0099556F *r);
	virtual void vfn_0xcc_0099556F();
	virtual void vfn_0xd0_0099556F();
	virtual void vfn_0xd4_0099556F();
	virtual void vfn_0xd8_0099556F();
	virtual void vfn_0xdc_0099556F();
	virtual void vfn_0xe0_0099556F();
	virtual void vfn_0xe4_0099556F();
	virtual void vfn_0xe8_0099556F();
	virtual void vfn_0xec_0099556F();
	virtual void vfn_0xf0_0099556F();
	virtual void vfn_0xf4_0099556F();
	virtual void vfn_0xf8_0099556F();
	virtual void vfn_0xfc_0099556F();
	virtual void vfn_0x100_0099556F();
	virtual void SetColumnWidth(int col, int a, int w);
	virtual void SetDefaultRowHeight(int h);
	virtual void vfn_0x10c_0099556F();
	virtual void vfn_0x110_0099556F();
	virtual void vfn_0x114_0099556F();
	virtual void vfn_0x118_0099556F();
	virtual void vfn_0x11c_0099556F();
	virtual void vfn_0x120_0099556F();
	virtual void vfn_0x124_0099556F();
	virtual void vfn_0x128_0099556F();
	virtual void vfn_0x12c_0099556F();
	virtual void vfn_0x130_0099556F();
	virtual void vfn_0x134_0099556F();
	virtual void vfn_0x138_0099556F();
	virtual void vfn_0x13c_0099556F();
	virtual void vfn_0x140_0099556F();
	virtual void vfn_0x144_0099556F();
	virtual void vfn_0x148_0099556F();
	virtual void vfn_0x14c_0099556F();
	virtual void vfn_0x150_0099556F();
	virtual void vfn_0x154_0099556F();
	virtual void vfn_0x158_0099556F();
	virtual void vfn_0x15c_0099556F();
	virtual void vfn_0x160_0099556F();
	virtual void vfn_0x164_0099556F();
	virtual void vfn_0x168_0099556F();
	virtual void vfn_0x16c_0099556F();
	virtual void vfn_0x170_0099556F();
	virtual void vfn_0x174_0099556F();
	virtual void vfn_0x178_0099556F();
	virtual void vfn_0x17c_0099556F();
	virtual void vfn_0x180_0099556F();
	virtual void vfn_0x184_0099556F();
	virtual void vfn_0x188_0099556F();
	virtual void vfn_0x18c_0099556F();
	virtual void vfn_0x190_0099556F();
	virtual void DeleteRows(int at, int n, int f);
	virtual void vfn_0x198_0099556F();
	virtual void vfn_0x19c_0099556F();
	virtual void vfn_0x1a0_0099556F();
	virtual void MakeCellVisible(int col, uint32_t id);
	virtual void vfn_0x1a8_0099556F();
	virtual void vfn_0x1ac_0099556F();
	virtual void vfn_0x1b0_0099556F();
	virtual void vfn_0x1b4_0099556F();
	virtual void vfn_0x1b8_0099556F();
	virtual void vfn_0x1bc_0099556F();
	virtual void SetCellTextValue(int col, int row, const char *text, int len, int a, int b);
};
struct cIGZWinParent_0099556F
{
	virtual void vfn_0x00_0099556F();
	virtual void vfn_0x04_0099556F();
	virtual void vfn_0x08_0099556F();
	virtual void vfn_0x0c_0099556F();
	virtual void vfn_0x10_0099556F();
	virtual void vfn_0x14_0099556F();
	virtual void vfn_0x18_0099556F();
	virtual void vfn_0x1c_0099556F();
	virtual void vfn_0x20_0099556F();
	virtual void vfn_0x24_0099556F();
	virtual void vfn_0x28_0099556F();
	virtual void vfn_0x2c_0099556F();
	virtual void vfn_0x30_0099556F();
	virtual void vfn_0x34_0099556F();
	virtual void vfn_0x38_0099556F();
	virtual void vfn_0x3c_0099556F();
	virtual void vfn_0x40_0099556F();
	virtual void vfn_0x44_0099556F();
	virtual void vfn_0x48_0099556F();
	virtual void vfn_0x4c_0099556F();
	virtual void vfn_0x50_0099556F();
	virtual void vfn_0x54_0099556F();
	virtual void vfn_0x58_0099556F();
	virtual void vfn_0x5c_0099556F();
	virtual void vfn_0x60_0099556F();
	virtual void vfn_0x64_0099556F();
	virtual void vfn_0x68_0099556F();
	virtual void vfn_0x6c_0099556F();
	virtual void vfn_0x70_0099556F();
	virtual void vfn_0x74_0099556F();
	virtual void vfn_0x78_0099556F();
	virtual void vfn_0x7c_0099556F();
	virtual void vfn_0x80_0099556F();
	virtual void vfn_0x84_0099556F();
	virtual void vfn_0x88_0099556F();
	virtual void vfn_0x8c_0099556F();
	virtual void vfn_0x90_0099556F();
	virtual void vfn_0x94_0099556F();
	virtual void vfn_0x98_0099556F();
	virtual void vfn_0x9c_0099556F();
	virtual void vfn_0xa0_0099556F();
	virtual int GetWidth();     // +0xa4
	virtual int GetHeight();    // +0xa8
};
struct cIGZWinSelf_0099556F
{
	virtual void vfn_0x00_0099556F();
	virtual void vfn_0x04_0099556F();
	virtual void vfn_0x08_0099556F();
	virtual void vfn_0x0c_0099556F();
	virtual void vfn_0x10_0099556F();
	virtual void vfn_0x14_0099556F();
	virtual void vfn_0x18_0099556F();
	virtual void vfn_0x1c_0099556F();
	virtual void vfn_0x20_0099556F();
	virtual void vfn_0x24_0099556F();
	virtual void vfn_0x28_0099556F();
	virtual void vfn_0x2c_0099556F();
	virtual void vfn_0x30_0099556F();
	virtual void vfn_0x34_0099556F();
	virtual void vfn_0x38_0099556F();
	virtual void vfn_0x3c_0099556F();
	virtual void vfn_0x40_0099556F();
	virtual void vfn_0x44_0099556F();
	virtual void vfn_0x48_0099556F();
	virtual void vfn_0x4c_0099556F();
	virtual void vfn_0x50_0099556F();
	virtual void vfn_0x54_0099556F();
	virtual void vfn_0x58_0099556F();
	virtual void vfn_0x5c_0099556F();
	virtual void vfn_0x60_0099556F();
	virtual void vfn_0x64_0099556F();
	virtual void vfn_0x68_0099556F();
	virtual void vfn_0x6c_0099556F();
	virtual void vfn_0x70_0099556F();
	virtual void vfn_0x74_0099556F();
	virtual void vfn_0x78_0099556F();
	virtual void vfn_0x7c_0099556F();
	virtual void vfn_0x80_0099556F();
	virtual void vfn_0x84_0099556F();
	virtual void vfn_0x88_0099556F();
	virtual void vfn_0x8c_0099556F();
	virtual void vfn_0x90_0099556F();
	virtual void vfn_0x94_0099556F();
	virtual void vfn_0x98_0099556F();
	virtual void vfn_0x9c_0099556F();
	virtual void vfn_0xa0_0099556F();
	virtual void vfn_0xa4_0099556F();
	virtual void vfn_0xa8_0099556F();
	virtual void vfn_0xac_0099556F();
	virtual void vfn_0xb0_0099556F();
	virtual void vfn_0xb4_0099556F();
	virtual void vfn_0xb8_0099556F();
	virtual void vfn_0xbc_0099556F();
	virtual const cRect_0099556F *GetArea();
	virtual void vfn_0xc4_0099556F();
	virtual void vfn_0xc8_0099556F();
	virtual void vfn_0xcc_0099556F();
	virtual void vfn_0xd0_0099556F();
	virtual void SetSize(int w, int h);
	virtual void vfn_0xd8_0099556F();
	virtual void SetArea(int l, int t, int r, int b);
	virtual void vfn_0xe0_0099556F();
	virtual void vfn_0xe4_0099556F();
	virtual void vfn_0xe8_0099556F();
	virtual void vfn_0xec_0099556F();
	virtual void vfn_0xf0_0099556F();
	virtual void vfn_0xf4_0099556F();
	virtual void vfn_0xf8_0099556F();
	virtual void vfn_0xfc_0099556F();
	virtual void vfn_0x100_0099556F();
	virtual void vfn_0x104_0099556F();
	virtual void vfn_0x108_0099556F();
	virtual void vfn_0x10c_0099556F();
	virtual void vfn_0x110_0099556F();
	virtual void vfn_0x114_0099556F();
	virtual void vfn_0x118_0099556F();
	virtual void vfn_0x11c_0099556F();
	virtual void vfn_0x120_0099556F();
	virtual void vfn_0x124_0099556F();
	virtual void vfn_0x128_0099556F();
	virtual void vfn_0x12c_0099556F();
	virtual void vfn_0x130_0099556F();
	virtual void vfn_0x134_0099556F();
	virtual void vfn_0x138_0099556F();
	virtual void vfn_0x13c_0099556F();
	virtual void vfn_0x140_0099556F();
	virtual void vfn_0x144_0099556F();
	virtual void vfn_0x148_0099556F();
	virtual void vfn_0x14c_0099556F();
	virtual void vfn_0x150_0099556F();
	virtual void vfn_0x154_0099556F();
	virtual void vfn_0x158_0099556F();
	virtual void vfn_0x15c_0099556F();
	virtual void vfn_0x160_0099556F();
	virtual void vfn_0x164_0099556F();
	virtual void vfn_0x168_0099556F();
	virtual void vfn_0x16c_0099556F();
	virtual void Redraw_0099556F();
};
struct cIGZWinBase_0099556F
{
	virtual void vfn_0x00_0099556F();
};
struct cGZIMECandidateListData_0099556F
{
	unsigned short **items;
	uint32_t count;
	uint32_t colID;
};
struct cGZWinIMECandidateList_0099556F : cIGZWinBase_0099556F, cIGZWinSelf_0099556F
{
	char pad_0x08[0x44];
	cIGZWinParent_0099556F *parent;
	char pad_0x50[0xfc];
	cRZAutoRefCount<cIGZWinGrid_0099556F> grid;
	cRZAutoRefCount<cIGZFont> font;
	void SetupWindow(cGZIMECandidateListData_0099556F *data);
};

#pragma code_seg(".text$0099556F")
void cGZWinIMECandidateList_0099556F::SetupWindow(cGZIMECandidateListData_0099556F *data)
{
	int lineHeight = font->CharHeight(0, 0);
	cRect_0099556F cell;
	grid->GetCellUsedRange(&cell);
	int rows = cell.b - cell.t;
	if (rows)
		grid->DeleteRows(0, rows, 3);
	grid->SetDefaultRowHeight(lineHeight);
	int numWidth = 12;
	int textWidth = 12;
	for (uint32_t i = 0; i < data->count; i++)
	{
		cRZString str;
		RZStringSprintf_0099556F(&str, "%d", i + 1);
		grid->SetCellTextValue(0, i, str.data(), str.size(), 1, 0);
		int w = font->GetStringWidth(const_cast<char *>(str.data()), str.size()) + 2;
		if (numWidth < w)
			numWidth = w;
		cWideString_0099556F wide(data->items[i]);
		RZTextToString_0099556F(wide.data(), wide.size(), 0x10, str);
		grid->SetCellTextValue(1, i, str.data(), str.size(), 1, 0);
		w = font->GetStringWidth(const_cast<char *>(str.data()), str.size()) + 2;
		if (textWidth < w)
			textWidth = w;
	}
	numWidth += 4;
	textWidth += 4;
	int border = lineHeight / 8;
	int visible = std::min(data->count, 9u);
	int border2 = border * 2;
	int col1 = border2 + textWidth;
	int width = col1 + numWidth;
	int height = (border2 + lineHeight) * visible;
	grid->SetCellGutters(border, border, border, border);
	grid->SetColumnWidth(0, 1, border2 + numWidth);
	grid->SetColumnWidth(1, 1, col1);
	grid->AsIGZWin()->SetSize(width, height);
	grid->AsIGZWin()->SetMinSize(6, 6);
	grid->SetSelection(0, data->colID);
	grid->MakeCellVisible(0, data->colID);
	cSize_0099556F windowSize_0099556F(width + 0xe, height + 0xc);
	SetSize(windowSize_0099556F.width, windowSize_0099556F.height);
	cSize_0099556F parentSize_0099556F(parent->GetWidth(), parent->GetHeight());
	cRect_0099556F r = *GetArea();
	bool changed = false;
	if (r.l <= 0)
	{
		r.l = 1;
		changed = true;
	}
	if (r.t <= 0)
	{
		r.t = 1;
		changed = true;
	}
	if (r.r >= parentSize_0099556F.width)
	{
		int d = parentSize_0099556F.width - r.r - 1;
		r.l += d;
		r.r += d;
		changed = true;
	}
	if (r.b >= parentSize_0099556F.height)
	{
		int d = parentSize_0099556F.height - r.b - 1;
		r.t += d;
		r.b += d;
		changed = true;
	}
	if (changed)
		SetArea(r.l, r.t, r.r, r.b);
	Redraw_0099556F();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
