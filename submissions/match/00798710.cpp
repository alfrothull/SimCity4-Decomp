// cSC4WinCalloutBox::GZPaint: lays out and draws the callout box (title, text, meter, icon and the tail that points at the
// point of interest).
#include "cGZWin.h"
#include "cIGZDrawContext.h"

#define SLOT(n) virtual void vfn_0x##n();
#define SLOT4(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)

// A copy of the type in cIGZBuffer.h with the constructor of both values, which the original expands here.
struct cGZBufferColorType
{
	int32_t type;
	uint32_t bitsPerPixel;
	cGZBufferColorType(int32_t colorType, uint32_t bits) : type(colorType), bitsPerPixel(bits) {}
	cGZBufferColorType(const cGZBufferColorType &other) : type(other.type), bitsPerPixel(other.bitsPerPixel) {}
};
// The slots used here. Width and Height are unsigned, unlike in cIGZBuffer.h: the original divides them as unsigned.
class cIGZBuffer : public cIGZUnknown
{
public:
	virtual bool Init(int32_t width, int32_t height, cGZBufferColorType colorType);   // +0x0c
	SLOT(10) SLOT(14)
	virtual bool Lock(uint32_t flags);                              // +0x18
	virtual bool Unlock(uint32_t flags);                            // +0x1c
	SLOT(20)
	virtual uint32_t Width() const;                                 // +0x24
	virtual uint32_t Height() const;                                // +0x28
	SLOT(2c)
	virtual cRZRect *GetBufferArea() const;                         // +0x30
	SLOT(34) SLOT(38) SLOT(3c) SLOT(40) SLOT(44)
	virtual bool Fill(uint32_t color, cRZRect *filledArea);         // +0x48
	SLOT(4c) SLOT4(5) SLOT4(6) SLOT(70)
	virtual bool Blt(cIGZBuffer *source, const cRZRect &sourceArea, const cRZRect &targetArea, const cRZRect *clip);   // +0x74
	virtual uint32_t ConvertRGBValueToNative(uint8_t red, uint8_t green, uint8_t blue);   // +0x78
};
class cIGZGraphicSystem : public cIGZUnknown
{
public:
	virtual bool CreateBuffer(cIGZBuffer **buffer);                 // +0x0c
};
cIGZGraphicSystem *RZGetGraphicSystem();   // 0x00913C1A
bool RZDrawBltTiled(cIGZBuffer *target, cIGZBuffer *image, const cRZRect *sourceArea, const cRZRect *targetArea,
	int32_t offsetX, int32_t offsetY, const cRZRect *clip);   // 0x008D8BC0

class cIGZFont : public cIGZUnknown   // the slots used here
{
public:
	SLOT(0c) SLOT4(1) SLOT4(2) SLOT4(3) SLOT4(4) SLOT4(5) SLOT4(6) SLOT4(7) SLOT4(8) SLOT4(9) SLOT4(a) SLOT(b0)
	virtual bool CalculateTextArea(const char *text, uint32_t length, cRZRect &area, int, int, int width);   // +0xb4
	SLOT(b8) SLOT(bc) SLOT4(c)
	virtual void DrawTextParagraph(cIGZBuffer *surface, const cRZRect &area, const char *text, uint32_t length,
		int alignment, uint32_t color, uint32_t background, const cRZRect *, cRZPoint *);   // +0xd0
	SLOT(d4) SLOT(d8)
	virtual bool LockSurfaceForFontUse(cIGZBuffer *surface);        // +0xdc
	virtual bool UnlockSurfaceForFontUse(cIGZBuffer *surface);      // +0xe0
};

// codegen-only: low by value, the other two by reference; known only from the bytes
inline int Clamp(const int &value, int low, const int &high)
{
	if (value < low)
		return low;
	if (value > high)
		return high;
	return value;
}

class cISC4WinCalloutBox : public cIGZUnknown {};   // its other 18 slots are not used here

// The window is the second base, so this override gets the address of that base
// in ecx; the offsets below count from the window base (+4 in the whole object).
// Names after the Mac build's SetConstraintRect, SetPointOfInterest, SetAvoidanceRect, SetBackgroundImage, SetIcon and SetIconMeter.
class cSC4WinCalloutBox : public cISC4WinCalloutBox, public cGZWin
{
public:
	virtual bool GZPaint();

private:
	enum { kContentChanged = 1, kPlacementChanged = 2, kBoxChanged = 4 };   // flags
	// Where the box lies, seen from the point of interest
	enum { kSideLeft = 0, kSideAbove = 1, kSideRight = 2, kSideBelow = 3 };

	cRZRect constraintRect;                          // +0xd8, the box stays inside
	cRZPoint pointOfInterest;                        // +0xe8
	cRZString title;                                 // +0xf0
	cRZString text;                                  // +0x104
	cRZRect avoidanceRect;                           // +0x118, around the point of interest, relative to it
	uint32_t flags;                                  // +0x128
	cRZAutoRefCount<cIGZBuffer> backgroundImage;     // +0x12c, 5 by 5 tiles: frame in the first 4, tails in the last column and row
	cRZAutoRefCount<cIGZBuffer> icon;                // +0x130
	cRZAutoRefCount<cIGZFont> titleFont;             // +0x134
	cRZAutoRefCount<cIGZFont> textFont;              // +0x138
	cRZAutoRefCount<cIGZBuffer> meterImage;          // +0x13c, upper half full, lower half empty
	cRZAutoRefCount<cIGZBuffer> textBuffer;          // +0x140
	cRZAutoRefCount<cIGZBuffer> boxBuffer;           // +0x144
	int marginX;                                     // +0x148
	int marginY;                                     // +0x14c
	int textWidth;                                   // +0x150
	int textHeight;                                  // +0x154
	int boxWidth;                                    // +0x158
	int boxHeight;                                   // +0x15c
	uint8_t side;                                    // +0x160, 4 before the first layout
	cRZRect totalArea;                               // +0x164, box and tail
	cRZRect boxArea;                                 // +0x174
	cRZRect tailArea;                                // +0x184
	cRZRect meterArea;                               // +0x194
	int meterCount;                                  // +0x1a4, images side by side
	int titleBottom;                                 // +0x1a8
	float meterLevel;                                // +0x1ac, 0 to 1
};

#pragma code_seg(".text$00798710")
bool cSC4WinCalloutBox::GZPaint()
{
	// codegen-only: the casts to cIGZString & keep the calls on title and text virtual; known only from the bytes
	cRZPoint tile(16, 16);
	int iconWidth = 0;
	int iconHeight = 0;
	cIGZGraphicSystem *graphicSystem = RZGetGraphicSystem();
	if (backgroundImage)
	{
		tile.x = backgroundImage->Width() / 5;
		tile.y = backgroundImage->Height() / 5;
	}
	if (icon)
	{
		iconWidth = icon->Width() + 4;
		iconHeight = icon->Height();
	}
	if (flags & kContentChanged)
	{
		cRZRect titleArea(0, 0, 0, 0);
		cRZRect textArea(0, 0, 0, 0);
		int width = constraintRect.Height() - marginX * 2;   // (Height, as in the original)
		textWidth = 0;
		textHeight = 0;
		if (static_cast<cIGZString &>(title).Strlen() > 0)
		{
			if (titleFont->CalculateTextArea(static_cast<cIGZString &>(title).ToChar(), static_cast<cIGZString &>(title).Strlen(), titleArea, 0, 250, width))
			{
				textWidth = titleArea.Width() + 4;
				textHeight = titleArea.Height();
			}
		}
		titleBottom = textHeight + marginY + 3;
		if (static_cast<cIGZString &>(text).Strlen() > 0)
		{
			if (textFont->CalculateTextArea(static_cast<cIGZString &>(text).ToChar(), static_cast<cIGZString &>(text).Strlen(), textArea, 0, 250, width))
			{
				if (textWidth < textArea.Width())
					textWidth = textArea.Width();
				if (textHeight > 0)
					textHeight += 4;
				textHeight += textArea.Height();
			}
		}
		if (meterImage)
		{
			uint32_t meterWidth = meterImage->Width() * meterCount;
			uint32_t meterHeight = meterImage->Height() / 2;
			if (textWidth < meterWidth)
				textWidth = meterWidth;
			textHeight += meterHeight + 8;
			meterArea.left = (textWidth - meterWidth) / 2;
			meterArea.right = meterArea.left + meterWidth;
			meterArea.top = titleArea.Height() + 4;
			meterArea.bottom = meterArea.top + meterHeight;
		}
		else
			meterArea.Set(0, 0, 0, 0);
		boxWidth = textWidth + marginX * 2 + iconWidth;
		if (textHeight < iconHeight)
			boxHeight = iconHeight + marginY * 2;
		else
			boxHeight = textHeight + marginY * 2;
		textHeight += 2;
		// (compared with the size of the box but made in that of the text, as in the original)
		if (!textBuffer || textBuffer->Width() != boxWidth || textBuffer->Height() != boxHeight)
		{
			if (graphicSystem)
				graphicSystem->CreateBuffer(reinterpret_cast<cIGZBuffer **>(textBuffer.AsPPVoid()));
			if (textBuffer)
				textBuffer->Init(textWidth, textHeight, cGZBufferColorType(1, 0));
		}
		if (textBuffer)
		{
			if (textBuffer->Lock(0x8010) && backgroundImage)
			{
				int offset = (boxHeight - textHeight) / 2;
				int upper = titleBottom - offset;
				int lower = textHeight - upper;
				if (upper > 0)
				{
					// codegen-only: source set field by field, here and below; known only from the bytes
					cRZRect area(0, 0, textWidth, upper);
					cRZRect source;
					source.left = tile.x;
					source.top = tile.y;
					source.right = tile.x * 2;
					source.bottom = tile.y * 2;
					RZDrawBltTiled(textBuffer, backgroundImage, &source, &area, 0, 0, 0);
				}
				if (lower > 0)
				{
					cRZRect area(0, textHeight - lower, textWidth, textHeight);
					cRZRect source;
					source.left = tile.x;
					source.top = tile.y * 2;
					source.right = tile.x * 2;
					source.bottom = tile.y * 3;
					RZDrawBltTiled(textBuffer, backgroundImage, &source, &area, 0, 0, 0);
				}
			}
			if (titleFont->LockSurfaceForFontUse(textBuffer))
			{
				uint32_t color = textBuffer->ConvertRGBValueToNative(0, 0, 0);
				if (static_cast<cIGZString &>(title).Strlen() > 0)
				{
					titleArea.MoveTo(0, 0);
					titleFont->DrawTextParagraph(textBuffer, titleArea, static_cast<cIGZString &>(title).ToChar(), static_cast<cIGZString &>(title).Strlen(), 0, color, 0x8000000, 0, 0);
				}
				if (static_cast<cIGZString &>(text).Strlen() > 0)
				{
					textArea.MoveTo(0, 0);
					if (static_cast<cIGZString &>(title).Strlen() > 0)
						textArea.Offset(0, titleArea.Height() + 4);
					if (meterImage)
						textArea.Offset(0, meterArea.Height() + 4);
					textFont->DrawTextParagraph(textBuffer, textArea, static_cast<cIGZString &>(text).ToChar(), static_cast<cIGZString &>(text).Strlen(), 0, color, 0x8000000, 0, 0);
				}
				titleFont->UnlockSurfaceForFontUse(textBuffer);
			}
		}
		flags |= kPlacementChanged | kBoxChanged;
	}
	if (flags & kPlacementChanged)
	{
		cRZRect tail;
		cRZPoint tip = pointOfInterest;
		int above = tip.y - constraintRect.top;
		int below = constraintRect.bottom - tip.y;
		int before = tip.x - constraintRect.left;
		int after = constraintRect.right - tip.x;
		int newSide;
		if (before < tile.x && above > tile.x && below > tile.x)
			newSide = kSideRight;
		else if (after < tile.x && above > tile.x && below > tile.x)
			newSide = kSideLeft;
		else if (above > boxHeight - avoidanceRect.top)
			newSide = kSideAbove;
		else if (below > boxHeight + avoidanceRect.bottom)
			newSide = kSideBelow;
		else if (before > boxWidth - avoidanceRect.left)
			newSide = kSideLeft;
		else if (after > boxWidth + avoidanceRect.right)
			newSide = kSideRight;
		else
			newSide = kSideAbove;
		if (side != newSide)
		{
			side = newSide;
			flags |= kBoxChanged;
		}
		int half;   // codegen-only: declared for both cases together; known only from the bytes
		switch (side)
		{
			case kSideAbove:
			{
				if (boxWidth < tile.x * 3)
					boxWidth = tile.x * 3;
				if (boxHeight < tile.x * 3 / 2)
					boxHeight = tile.x * 3 / 2;
				half = tile.x / 2;
				boxArea.left = Clamp(tip.x - boxWidth / 2, constraintRect.left, constraintRect.right - boxWidth);
				boxArea.right = boxArea.left + boxWidth;
				boxArea.top = tip.y + avoidanceRect.top - boxHeight;
				boxArea.bottom = boxArea.top + boxHeight;
				totalArea = boxArea;
				totalArea.bottom += tile.y * 3 / 2;
				int inset = half + tile.x;
				tip.x = Clamp(tip.x, boxArea.left + inset, boxArea.right - inset);
				tail.left = tip.x - half;
				tail.right = tail.left + tile.x;
				tail.top = boxArea.bottom - tile.y + tile.y / 2;
				tail.bottom = tail.top + tile.y * 2;
				break;
			}
			case kSideBelow:
			{
				if (boxWidth < tile.x * 3)
					boxWidth = tile.x * 3;
				if (boxHeight < tile.x * 3 / 2)
					boxHeight = tile.x * 3 / 2;
				half = tile.x / 2;
				boxArea.left = Clamp(tip.x - boxWidth / 2, constraintRect.left, constraintRect.right - boxWidth);
				boxArea.right = boxArea.left + boxWidth;
				boxArea.top = tip.y + avoidanceRect.bottom;
				boxArea.bottom = boxArea.top + boxHeight;
				totalArea = boxArea;
				totalArea.top -= tile.y * 3 / 2;
				int inset = half + tile.x;
				tip.x = Clamp(tip.x, boxArea.left + inset, boxArea.right - inset);
				tail.left = tip.x - half;
				tail.right = tail.left + tile.x;
				tail.bottom = tile.y / 2 + boxArea.top;
				tail.top = tail.bottom - tile.y * 2;
				break;
			}
			case kSideLeft:
			{
				if (boxHeight < tile.x * 2)
					boxHeight = tile.x * 2;
				boxArea.left = tip.x + avoidanceRect.left - boxWidth;
				boxArea.right = boxArea.left + boxWidth;
				boxArea.top = Clamp(tip.y - boxHeight / 2, constraintRect.top, constraintRect.bottom - boxHeight);
				boxArea.bottom = boxArea.top + boxHeight;
				totalArea = boxArea;
				totalArea.right += tile.x * 3 / 2;
				tip.y = Clamp(tip.y, boxArea.top + tile.y, boxArea.bottom - tile.y);
				tail.top = tip.y - tile.x / 2;
				tail.bottom = tail.top + tile.y;
				tail.left = boxArea.right - tile.x + tile.x / 2;
				tail.right = tail.left + tile.x * 2;
				break;
			}
			case kSideRight:
			{
				if (boxHeight < tile.x * 2)
					boxHeight = tile.x * 2;
				boxArea.left = tip.x + avoidanceRect.right;
				boxArea.right = boxArea.left + boxWidth;
				boxArea.top = Clamp(tip.y - boxHeight / 2, constraintRect.top, constraintRect.bottom - boxHeight);
				boxArea.bottom = boxArea.top + boxHeight;
				totalArea = boxArea;
				totalArea.left -= tile.x * 3 / 2;
				tip.y = Clamp(tip.y, boxArea.top + tile.y, boxArea.bottom - tile.y);
				tail.top = tip.y - tile.x / 2;
				tail.bottom = tail.top + tile.y;
				tail.right = boxArea.left + tile.x / 2;
				tail.left = tail.right - tile.x * 2;
				break;
			}
		}
		if (!(tailArea == tail))
		{
			tailArea = tail;
			flags |= kBoxChanged;
		}
	}
	if (flags & kBoxChanged)
	{
		cRZRect box = boxArea;
		cRZRect tail = tailArea;
		box.Offset(-totalArea.left, -totalArea.top);
		tail.Offset(-totalArea.left, -totalArea.top);
		// unsigned in the original: a negative height counts as one above 0
		uint32_t upperHeight = titleBottom - tile.y;
		uint32_t lowerHeight = box.Height() - titleBottom - tile.y;
		if (!boxBuffer || boxBuffer->Width() != totalArea.Width() || boxBuffer->Height() != totalArea.Height())
		{
			if (graphicSystem)
				graphicSystem->CreateBuffer(reinterpret_cast<cIGZBuffer **>(boxBuffer.AsPPVoid()));
			if (boxBuffer)
				boxBuffer->Init(totalArea.Width(), totalArea.Height(), cGZBufferColorType(1, 0));
		}
		if (boxBuffer && boxBuffer->Lock(0x8010))
		{
			boxBuffer->Fill(0, 0);
			if (backgroundImage)
			{
				if (upperHeight > 0)
				{
					RZDrawBltTiled(boxBuffer, backgroundImage, &cRZRect(0, tile.y, tile.x, tile.y * 2), &cRZRect(box.left, box.top + tile.y, box.left + tile.x, box.top + upperHeight + tile.y), 0, 0, 0);
					RZDrawBltTiled(boxBuffer, backgroundImage, &cRZRect(tile.x * 3, tile.y, tile.x * 4, tile.y * 2), &cRZRect(box.right - tile.x, box.top + tile.y, box.right, box.top + upperHeight + tile.y), 0, 0, 0);
					RZDrawBltTiled(boxBuffer, backgroundImage, &cRZRect(tile.x, tile.y, tile.x * 2, tile.y * 2), &cRZRect(box.left + tile.x, box.top + tile.y, box.right - tile.x, box.top + upperHeight + tile.y), 0, 0, 0);
				}
				if (lowerHeight > 0)
				{
					RZDrawBltTiled(boxBuffer, backgroundImage, &cRZRect(0, tile.y * 2, tile.x, tile.y * 3), &cRZRect(box.left, box.bottom - lowerHeight - tile.y, box.left + tile.x, box.bottom - tile.y), 0, 0, 0);
					RZDrawBltTiled(boxBuffer, backgroundImage, &cRZRect(tile.x * 3, tile.y * 2, tile.x * 4, tile.y * 3), &cRZRect(box.right - tile.x, box.bottom - lowerHeight - tile.y, box.right, box.bottom - tile.y), 0, 0, 0);
					RZDrawBltTiled(boxBuffer, backgroundImage, &cRZRect(tile.x, tile.y * 2, tile.x * 2, tile.y * 3), &cRZRect(box.left + tile.x, box.bottom - lowerHeight - tile.y, box.right - tile.x, box.bottom - tile.y), 0, 0, 0);
				}
				boxBuffer->Blt(backgroundImage, cRZRect(0, 0, tile.x, tile.y), cRZRect(box.left, box.top, box.left + tile.x, box.top + tile.y), 0);
				boxBuffer->Blt(backgroundImage, cRZRect(tile.x * 3, 0, tile.x * 4, tile.y), cRZRect(box.right - tile.x, box.top, box.right, box.top + tile.y), 0);
				boxBuffer->Blt(backgroundImage, cRZRect(0, tile.y * 3, tile.x, tile.y * 4), cRZRect(box.left, box.bottom - tile.y, box.left + tile.x, box.bottom), 0);
				boxBuffer->Blt(backgroundImage, cRZRect(tile.x * 3, tile.y * 3, tile.x * 4, tile.y * 4), cRZRect(box.right - tile.x, box.bottom - tile.y, box.right, box.bottom), 0);
				RZDrawBltTiled(boxBuffer, backgroundImage, &cRZRect(tile.x, 0, tile.x * 2, tile.y), &cRZRect(box.left + tile.x, box.top, box.right - tile.x, box.top + tile.y), 0, 0, 0);
				RZDrawBltTiled(boxBuffer, backgroundImage, &cRZRect(tile.x, tile.y * 3, tile.x * 2, tile.y * 4), &cRZRect(box.left + tile.x, box.bottom - tile.y, box.right - tile.x, box.bottom), 0, 0, 0);
				switch (side)
				{
					case kSideAbove:
						boxBuffer->Blt(backgroundImage, cRZRect(tile.x * 4, tile.y * 2, tile.x * 5, tile.y * 4), tail, 0);
						break;
					case kSideBelow:
						boxBuffer->Blt(backgroundImage, cRZRect(tile.x * 4, 0, tile.x * 5, tile.y * 2), tail, 0);
						break;
					case kSideLeft:
						boxBuffer->Blt(backgroundImage, cRZRect(tile.x * 2, tile.y * 4, tile.x * 4, tile.y * 5), tail, 0);
						break;
					case kSideRight:
						boxBuffer->Blt(backgroundImage, cRZRect(0, tile.y * 4, tile.x * 2, tile.y * 5), tail, 0);
						break;
				}
			}
			cRZRect textArea;
			textArea.left = box.left + marginX + iconWidth;
			textArea.right = textArea.left + textWidth;
			textArea.top = box.top + (boxArea.Height() - textHeight) / 2;
			textArea.bottom = textArea.top + textHeight;
			if (textBuffer)
				boxBuffer->Blt(textBuffer, *textBuffer->GetBufferArea(), textArea, 0);
			boxBuffer->Unlock(0x8010);
		}
	}
	flags = 0;
	const cRZRect *origin = GetParentWin()->GetAreaAbsolute();
	cRZPoint offset(-origin->left, -origin->top);
	if (boxBuffer)
		member6C->Blt(boxBuffer, *boxBuffer->GetBufferArea(), totalArea.OffsetBy(offset));
	if (icon)
	{
		cRZRect area;
		area.left = boxArea.left + marginX;
		area.right = area.left + icon->Width();
		area.top = boxArea.top + (boxArea.Height() - iconHeight) / 2;
		area.bottom = area.top + icon->Height();
		member6C->Blt(icon, *icon->GetBufferArea(), area.OffsetBy(offset));
	}
	if (meterImage)
	{
		cRZRect area = meterArea;
		area.Offset(boxArea.left + marginX + iconWidth, boxArea.top + marginX);   // (marginX twice, as in the original)
		area.Offset(offset.x, offset.y);
		member6C->BltTiled(meterImage, cRZRect(0, meterImage->Height() / 2, meterImage->Width(), meterImage->Height() / 2 + area.Height()), area, 0, 0);
		area.right = area.left + (int)(area.Width() * meterLevel);
		member6C->BltTiled(meterImage, cRZRect(0, 0, meterImage->Width(), area.Height()), area, 0, 0);
	}
	return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
