// cSC4WinAdviceList::RebuildHTML: writes the advice list as an HTML table, one
// row per item with a title that opens or closes it, its text and a close link,
// and hands it to the HTML window.
// codegen-only: no vtable store for the two string interfaces, the original stores only
// the table of cRZString; each plain form was tested in this file.
#define GZ_UNKNOWN_NOVTABLE
#include <string>
#include <list>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZWin.h"

struct sAdviceItem_00793810_00793810
{
	uint32_t pad_0x00;
	std::string closeLink;       // +0x04
	uint32_t pad_0x10;
	cRZString expandedTitle;     // +0x14
	cRZString collapsedTitle;    // +0x28
	cRZString details;           // +0x3c
	cRZString body;              // +0x50
	bool expanded;               // +0x64
	uint8_t pad_0x65[7];
	bool fixed;                  // +0x6c, without the links that open and close it
};
class cIGZWinHTML_00793810_00793810 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsGZWin();   // 0x0c
	virtual void vfn_0x10_00793810();
	virtual void vfn_0x14_00793810();
	virtual void GetScrollPosition(long *x, long *y);   // 0x18
	virtual void SetScrollPosition(long x, long y);   // 0x1c
	virtual void vfn_0x20_00793810();
	virtual void vfn_0x24_00793810();
	virtual void vfn_0x28_00793810();
	virtual void vfn_0x2c_00793810();
	virtual void vfn_0x30_00793810();
	virtual void vfn_0x34_00793810();
	virtual void vfn_0x38_00793810();
	virtual void vfn_0x3c_00793810();
	virtual void vfn_0x40_00793810();
	virtual void vfn_0x44_00793810();
	virtual void vfn_0x48_00793810();
	virtual void vfn_0x4c_00793810();
	virtual void vfn_0x50_00793810();
	virtual void vfn_0x54_00793810();
	virtual void SetHTML_00793810(const std::string &html, const cRZString &baseURL);   // 0x58
};
class cSC4WinAdviceList_00793810_00793810
{
public:
	virtual void vfn_0x00_00793810();
	void RebuildHTML(bool keepScrollPosition);

	cRZAutoRefCount<cIGZWinHTML_00793810_00793810> htmlWindow;   // +0x04
	std::list<sAdviceItem_00793810_00793810> items;              // +0x08
	uint32_t backgroundImage;                           // +0x0c
};

#pragma code_seg(".text$00793810")
void cSC4WinAdviceList_00793810_00793810::RebuildHTML(bool keepScrollPosition)
{
	cRZString html;
	long scrollX, scrollY;
	if (keepScrollPosition)
		htmlWindow->GetScrollPosition(&scrollX, &scrollY);
	int width = htmlWindow->AsGZWin()->GetW() - 0x3d;
	cRZString nextCell;
	nextCell.Sprintf("</TD><TD WIDTH=\"%d\">", width);
	cRZString unused;   // allocated and freed in the original, never read
	if (backgroundImage == 0)
		html = "<HTML><HEAD></HEAD><BODY BGCOLOR=\"#dee8e3\"><FONT FACE=\"Arta\" SIZE=3><TABLE BORDER=0>";
	else
		html.Sprintf("<HTML><HEAD></HEAD><BODY BACKGROUND=\"sc4://HTML/46a006b0/%x\"><FONT FACE=\"Arta\" SIZE=3><TABLE BORDER=0>", backgroundImage);

	int index = 0;
	for (std::list<sAdviceItem_00793810_00793810>::iterator it = items.begin(), last = items.end(); it != last; ++it, ++index)
	{
		sAdviceItem_00793810_00793810 &item = *it;
		html += "<TR><TD WIDTH=\"18\">";
		const cRZString &title = item.expanded ? item.expandedTitle : item.collapsedTitle;
		if (!item.fixed)
			html.Append(cRZString().Sprintf("<A NAME=\"item%d\" HREF=\"sc4://action/toggle?item=%d\">", index, index));
		html += title;
		if (!item.fixed)
			html += "</A>";
		html += nextCell;
		if (!item.fixed)
			html.Append(cRZString().Sprintf("<A HREF=\"sc4://action/toggle?item=%d\"><SPAN STYLE=\"text-decoration: none\">", index));
		html += item.body;
		if (!item.fixed)
			html += "</SPAN></A>";
		if (item.expanded)
		{
			html += "<BR>";
			html += item.details;
		}
		html.Append(cRZString().Sprintf("</TD><TD WIDTH=\"18\"><A NAME=\"item%d\" HREF=\"sc4://action/close?item=%d\">", index, index));
		html += item.closeLink;
		html += "</A></TD></TR>";
	}
	html += "</TABLE></FONT></BODY></HTML>";
	htmlWindow->SetHTML_00793810(html, "sc4://");
	if (keepScrollPosition)
		htmlWindow->SetScrollPosition(scrollX, scrollY);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
