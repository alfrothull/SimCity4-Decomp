#ifndef SC4_CIGZFONT_H
#define SC4_CIGZFONT_H
// cIGZFont: 57 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 23, 24, 45 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
// const as in the Mac symbols of the methods of cGZFont (vtable 0x00AC55D8).
// A text is 16-bit characters for code page 16 and bytes for every other one (8 is UTF-8). Lengths and counts are in these units.
// Slots 51 and 52: position is in and out. If given, it says where to begin, and then where the text ended.
#include "gzcom.h"

class cIGZFontRenderer;
class cIGZString;
struct cRZPoint;
struct cRZRect;

class cIGZFont : public cIGZUnknown
{
public:
	class AntialiasingMode;
	class Type;
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual void GetName(cIGZString &name) const = 0;
	virtual int32_t GetStyle() const = 0;   // slot 7
	virtual bool GetStyle(int32_t mask) const = 0;   // slot 6
	virtual void SetStyle(int32_t mask, bool enabled) = 0;
	virtual int32_t GetType() const = 0;
	virtual uint32_t GetSize() const = 0;   // slot 10
	virtual bool SetSize(uint32_t size) = 0;
	virtual uint32_t GetFontColor() const = 0;
	virtual uint32_t GetFontBackgroundColor() const = 0;
	virtual void SetFontColor(uint32_t color, uint32_t backgroundColor) = 0;
	virtual int32_t GetAntialiasing() = 0;
	virtual void SetAntialiasing(int32_t mode) = 0;
	virtual float GetAntialiasingGammaCorrection() = 0;
	virtual void SetAntialiasingGammaCorrection(float value) = 0;
	virtual float GetAntialiasingSharpness() = 0;
	virtual void SetAntialiasingSharpness(float value) = 0;   // slot 20
	virtual void GetFilePath(cIGZString &path) const = 0;
	virtual void SetFilePath(const cIGZString &path) = 0;
	virtual bool GetCodePage(int32_t &codePage) const = 0;
	virtual bool SetCodePage(int32_t codePage) = 0;
	virtual bool IsCodePageAvailable(int32_t codePage) = 0;
	virtual bool IsCharEncodingAvailable(int32_t encoding) = 0;
	virtual bool IsCharAvailable(void *buffer, uint32_t bufferLength) = 0;
	virtual bool PreloadChars(void *buffer, uint32_t bufferLength) = 0;
	virtual void GetScaling(float &x, float &y) const = 0;
	virtual void SetScaling(float x, float y) = 0;   // slot 30
	virtual void GetAdvanceScaling(float &x, float &y) const = 0;
	virtual void SetAdvanceScaling(float x, float y) = 0;
	virtual void GetSpacingAdjustment(int32_t &x, int32_t &y) const = 0;
	virtual void SetSpacingAdjustment(int32_t x, int32_t y) = 0;
	virtual int32_t GetLineHeight() = 0;
	virtual int32_t CharWidth(const void *buffer, uint32_t bufferLength) = 0;
	virtual int32_t CharHeight(const void *buffer, uint32_t bufferLength) = 0;
	virtual int32_t GetSizeAboveBaseline() = 0;
	virtual int32_t GetSizeBelowBaseline() = 0;
	virtual int32_t GetAdvanceWidth(const void *buffer, uint32_t bufferLength) = 0;   // slot 40
	virtual uint32_t CalculateWordsToFitInWidth(const void *buffer, uint32_t bufferLength, uint32_t width, uint32_t *stringWidth, int32_t mode) = 0;
	virtual uint32_t CalculateCharsToFitInWidth(const void *buffer, uint32_t bufferLength, uint32_t width, uint32_t *stringWidth) = 0;
	virtual uint32_t CalculateNumberOfLines(const void *buffer, uint32_t bufferLength, uint32_t width) = 0;
	virtual uint32_t CalculateWidthOfLines(const void *buffer, uint32_t bufferLength, uint32_t height) = 0;
	virtual void CalculateTextArea(const void *buffer, uint32_t bufferLength, cRZRect &bounds, bool multiLine, bool multiLineHeightOnly) = 0;   // slot 46
	virtual bool CalculateTextArea(const void *buffer, uint32_t bufferLength, cRZRect &bounds, int32_t param_4, int32_t param_5, int32_t param_6) = 0;   // slot 45
	virtual void TextArea(const void *buffer, uint32_t bufferLength, cRZRect &area) = 0;
	virtual uint32_t GetStringWidth(const void *buffer, uint32_t bufferLength) = 0;
	virtual uint32_t GetStringVisibleWidth(const void *buffer, uint32_t bufferLength, uint32_t &stringLength) = 0;
	virtual uint32_t FormatForEllipsis(cIGZString &text, const cIGZString &ellipsis, const cRZRect &area, bool skipCalculations) = 0;   // slot 50
	virtual bool DrawTextLine(void *renderState, int32_t x, int32_t y, const void *buffer, uint32_t bufferLength, uint32_t color, uint32_t backgroundColor, const cRZRect *clip, cRZPoint *position) = 0;
	virtual bool DrawTextParagraph(void *renderState, const cRZRect &area, const void *buffer, uint32_t bufferLength, int32_t alignment, uint32_t color, uint32_t backgroundColor, const cRZRect *clip, cRZPoint *position) = 0;
	virtual cIGZFontRenderer *GetRenderer() const = 0;
	virtual void SetRenderer(cIGZFontRenderer *pRenderer) = 0;
	virtual bool LockSurfaceForFontUse(void *renderState) = 0;
	virtual bool UnlockSurfaceForFontUse(void *renderState) = 0;
};

#endif
