// cSC4WinText::GZPaint: cGZWinText with several lines and an ellipsis when the text does not fit.
#include <vector>
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZWinCtrlMgr.h"

#define SLOT(n) virtual void vfn_0x##n();
#define SLOT4(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)

class cIGZFont : public cIGZUnknown   // the slots used here
{
public:
	SLOT(0c) SLOT4(1) SLOT4(2) SLOT4(3) SLOT4(4) SLOT4(5) SLOT4(6) SLOT4(7) SLOT(80) SLOT(84) SLOT(88)
	virtual int GetLineHeight();                                                   // +0x8c
	SLOT4(9) SLOT(a0)
	virtual uint32_t CalculateWordsToFitInWidth(const char *text, uint32_t length, int width, uint32_t *, int wrapMode);   // +0xa4
	virtual uint32_t CalculateCharsToFitInWidth(const char *text, uint32_t length, int width, uint32_t *);   // +0xa8
	SLOT(ac) SLOT4(b)
	virtual int GetStringWidth(const char *text, uint32_t length);                 // +0xc0
	SLOT(c4)
	virtual uint32_t FormatForEllipsis(cIGZString &text, const cIGZString &ellipsis, const cRZRect &area, bool);   // +0xc8
	SLOT(cc)
	virtual void DrawTextParagraph(cIGZBuffer *surface, const cRZRect &area, const char *text, uint32_t length,
		uint32_t alignment, uint32_t color, uint32_t background, const cRZRect *, cRZPoint *);        // +0xd0
};
bool DrawRectOutline(cIGZBuffer *surface, const cRZRect *rect, uint32_t color, int width);   // 0x00931180

class cIGZFramework : public cIGZUnknown
{
public:
	SLOT(0c) SLOT(10)
	virtual bool GetSystemService(uint32_t service, uint32_t iid, void **out);     // +0x14
};
cIGZFramework *RZGetFramework();   // 0x008793EC

// cRZSysServPtr<cIGZWinCtrlMgr, 0x22C2EB1F, 0xC2C2EB0F> of the game, with the constructor in place
class cIGZWinCtrlMgrPtr
{
public:
	cIGZWinCtrlMgrPtr() : service(0)
	{
		cIGZFramework *framework = RZGetFramework();
		if (framework)
			framework->GetSystemService(0xc2c2eb0f, 0x22c2eb1f, reinterpret_cast<void **>(&service));
	}
	~cIGZWinCtrlMgrPtr();   // 0x007B24B0
	operator cIGZWinCtrlMgr *() const { return service; }
private:
	cIGZWinCtrlMgr *service;
};

struct TextLine
{
	const char *text;
	uint32_t length;
	TextLine(const char *lineText, uint32_t lineLength) : text(lineText), length(lineLength) {}
};

class cIGZWinText : public cIGZUnknown {};   // its other 26 slots are not used here
class cGZWinText : public cGZWin, public cIGZWinText
{
protected:
	cRZAutoRefCount<cIGZFont> font;   // +0xdc
	uint32_t fontStyle;               // +0xe0
	int8_t gutterX, gutterY;          // +0xe4
	int8_t offsetX, offsetY;          // +0xe6
	cRZRect textPos;                  // +0xe8
	uint32_t textFlags;               // +0xf8: 2 several lines, 4 filled background, 8 outline, 0x10000000 colors not used
	uint32_t outlineColor;            // +0xfc
	uint32_t unknown100;
	uint32_t alignment;               // +0x104
	cRZColor colors[2];               // +0x108
	uint32_t horizontalAlign;         // +0x110
};
class cSC4WinText : public cGZWinText
{
public:
	virtual bool GZPaint();
};

#pragma code_seg(".text$007BE7A0")
bool cSC4WinText::GZPaint()
{
	if (member68) {
		if ((textFlags & 4) && member68->Lock(0x8001)) {
			member68->Fill(GetFillColor(), rect24, 0);
			member68->Unlock(0x8001);
		}
		if (font && caption.size() != 0) {
			// (the holder is released before the pointer is used, as in the original)
			cIGZWinCtrlMgr *ctrlMgr = cIGZWinCtrlMgrPtr();
			const cIGZString *ellipsis = ctrlMgr->DefaultText(0x5377be31);
			uint32_t color = 0x8000000;
			uint32_t background = 0x8000000;
			if (!(textFlags & 0x10000000)) {
				color = ConvertPackedRGBToNative(colors[0]);
				background = ConvertPackedRGBToNative(colors[1]);
			}
			if (textFlags & 2) {
				const char *text = caption.data();
				const char *textEnd = text + caption.size();
				int lineHeight = font->GetLineHeight();
				int linesLeft = area.Height() / lineHeight;
				int width = area.Width() - gutterX * 2;
				std::vector<TextLine> lines;
				bool truncated = false;
				while (text != textEnd && linesLeft > 0) {
					uint32_t remaining = textEnd - text;
					uint32_t length = font->CalculateWordsToFitInWidth(text, remaining, width, 0, 2);
					// codegen-only: length tested twice; known only from the bytes
					if (length != 0)
						lines.push_back(TextLine(text, length));
					if (length == 0 || (length < remaining && linesLeft == 1)) {
						truncated = true;
						break;
					}
					text += length;
					--linesLeft;
				}
				int freeHeight = area.Height() - gutterY * 2 - lines.size() * lineHeight;
				int offset = freeHeight;
				switch (alignment) {   // alignment % 3: top, middle, bottom
					case 0:
					case 3:
					case 6:
						offset = 0;
						break;
					case 1:
					case 4:
					case 7:
						offset = freeHeight >> 1;
						break;
					case 2:   // codegen-only: sets the same value again; the original's jump table has these cases
					case 5:
					case 8:
						offset = freeHeight;
						break;
				}
				cRZRect lineRect;
				lineRect.left = rect24.left + gutterX;
				lineRect.top = rect24.top + gutterY + offset;
				lineRect.right = rect24.right - gutterX;
				lineRect.bottom = lineRect.top + lineHeight;
				for (std::vector<TextLine>::iterator line = lines.begin(); line != lines.end(); ++line) {
					if (truncated && line == lines.end() - 1) {
						int ellipsisWidth = font->GetStringWidth(ellipsis->Data(), ellipsis->Strlen());
						if (ellipsisWidth <= lineRect.Width()) {
							cRZString last(line->text, font->CalculateCharsToFitInWidth(line->text, line->length, lineRect.Width() - ellipsisWidth, 0));
							last.Append(*ellipsis);
							font->DrawTextParagraph(member68, lineRect, last.data(), last.size(), horizontalAlign, color, background, 0, 0);
						}
					} else {
						font->DrawTextParagraph(member68, lineRect, line->text, line->length, horizontalAlign, color, background, 0, 0);
					}
					lineRect.Offset(0, lineHeight);
				}
			} else {
				cRZString text(caption);
				font->FormatForEllipsis(text, *ellipsis, textPos, false);
				font->DrawTextParagraph(member68, textPos.OffsetBy(rect24.TopLeft()), text.data(), text.size(), horizontalAlign, color, background, 0, 0);
			}
		}
		if ((textFlags & 8) && member68->Lock(0x8008)) {
			DrawRectOutline(member68, &rect24, outlineColor, 1);
			member68->Unlock(0x8008);
		}
	}
	return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
