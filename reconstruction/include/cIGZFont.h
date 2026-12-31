#ifndef SC4_CIGZFONT_H
#define SC4_CIGZFONT_H
// cIGZFont: 57 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 23, 24, 45 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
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
	virtual void GetName(cIGZString &name) = 0;
	virtual int32_t GetStyle() = 0;   // slot 7
	virtual bool GetStyle(int32_t mask) const = 0;   // slot 6
	virtual void SetStyle(int32_t mask, bool enabled) = 0;
	virtual int32_t GetType() = 0;
	virtual uint32_t GetSize() const = 0;   // slot 10
	virtual bool SetSize(uint32_t size) = 0;
	virtual uint32_t GetFontColor() = 0;
	virtual uint32_t GetFontBackgroundColor() = 0;
	virtual void SetFontColor(uint32_t color, uint32_t backgroundColor) = 0;
	virtual int32_t GetAntialiasing() = 0;
	virtual void SetAntialiasing(int32_t mode) = 0;
	virtual float GetAntialiasingGammaCorrection() = 0;
	virtual void SetAntialiasingGammaCorrection(float value) = 0;
	virtual float GetAntialiasingSharpness() = 0;
	virtual void SetAntialiasingSharpness(float value) = 0;   // slot 20
	virtual void GetFilePath(cIGZString &path) = 0;
	virtual void SetFilePath(const cIGZString &path) = 0;
	virtual bool GetCodePage(int32_t &codePage) = 0;
	virtual bool SetCodePage(int32_t codePage) = 0;
	virtual bool IsCodePageAvailable(int32_t codePage) = 0;
	virtual bool IsCharEncodingAvailable(int32_t encoding) = 0;
	virtual bool IsCharAvailable(void *buffer, uint32_t bufferLength) = 0;
	virtual bool PreloadChars(void *buffer, uint32_t bufferLength) = 0;
	virtual void GetScaling(float &param_1, float &param_2) = 0;
	virtual void SetScaling(float param_1, float param_2) = 0;   // slot 30
	virtual void GetAdvanceScaling(float &param_1, float &param_2) = 0;
	virtual void SetAdvanceScaling(float param_1, float param_2) = 0;
	virtual void GetSpacingAdjustment(int32_t &param_1, int32_t &param_2) = 0;
	virtual void SetSpacingAdjustment(int32_t param_1, int32_t param_2) = 0;
	virtual int32_t GetLineHeight() = 0;
	virtual int32_t CharWidth(void *buffer, uint32_t bufferLength) = 0;
	virtual int32_t CharHeight(void *buffer, uint32_t bufferLength) = 0;
	virtual int32_t GetSizeAboveBaseline() = 0;
	virtual int32_t GetSizeBelowBaseline() = 0;
	virtual int32_t GetAdvanceWidth(void *buffer, uint32_t bufferLength) = 0;   // slot 40
	virtual uint32_t CalculateWordsToFitInWidth(void *buffer, uint32_t bufferLength, uint32_t width, uint32_t *stringWidth, int32_t mode) = 0;
	virtual uint32_t CalculateCharsToFitInWidth(void *buffer, uint32_t bufferLength, uint32_t width, uint32_t *stringWidth) = 0;
	virtual uint32_t CalculateNumberOfLines(void *buffer, uint32_t bufferLength, uint32_t param_3) = 0;
	virtual uint32_t CalculateWidthOfLines(void *buffer, uint32_t bufferLength, uint32_t param_3) = 0;
	virtual void CalculateTextArea(void *buffer, uint32_t bufferLength, cRZRect &bounds, bool multiLine, bool multiLineHeightOnly) = 0;   // slot 46
	virtual bool CalculateTextArea(void *buffer, uint32_t bufferLength, cRZRect &bounds, int32_t param_4, int32_t param_5, int32_t param_6) = 0;   // slot 45
	virtual void TextArea(void *buffer, uint32_t bufferLength, cRZRect &area) = 0;
	virtual uint32_t GetStringWidth(void *buffer, uint32_t bufferLength) = 0;
	virtual uint32_t GetStringVisibleWidth(void *buffer, uint32_t bufferLength, uint32_t &stringLength) = 0;
	virtual uint32_t FormatForEllipsis(cIGZString &text, const cIGZString &ellipsis, const cRZRect &area, bool skipCalculations) = 0;   // slot 50
	virtual bool DrawTextLine(void *renderState, int32_t param_2, int32_t param_3, void *buffer, uint32_t bufferLength, uint32_t param_6, uint32_t param_7, const cRZRect *param_8, cRZPoint *param_9) = 0;
	virtual bool DrawTextParagraph(void *renderState, const cRZRect &param_2, void *buffer, uint32_t bufferLength, int32_t param_5, uint32_t param_6, uint32_t param_7, const cRZRect *param_8, cRZPoint *param_9) = 0;
	virtual cIGZFontRenderer *GetRenderer() = 0;
	virtual void SetRenderer(cIGZFontRenderer *pRenderer) = 0;
	virtual bool LockSurfaceForFontUse(void *renderState) = 0;
	virtual bool UnlockSurfaceForFontUse(void *renderState) = 0;
};

#endif
