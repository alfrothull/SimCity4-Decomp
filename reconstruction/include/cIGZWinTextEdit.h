#ifndef SC4_CIGZWINTEXTEDIT_H
#define SC4_CIGZWINTEXTEDIT_H
// cIGZWinTextEdit (IID 0x231A1C57): 90 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 20, 51 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZBuffer;
class cIGZFont;
class cIGZString;
class cIGZWin;
struct cRZColor;
struct cRZRect;

class cIGZWinTextEdit : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual cIGZWin *AsIGZWin() = 0;
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;
	virtual void GetTextArea(cRZRect &area) = 0;
	virtual cIGZFont *GetFont() = 0;
	virtual void SetFont(cIGZFont *font) = 0;
	virtual bool SetFontStyle(uint32_t style) = 0;   // slot 10
	virtual bool GetFontStyle(uint32_t &style) = 0;
	virtual bool SetFontColor(uint32_t color) = 0;   // slot 13
	virtual bool SetFontColor(int32_t index, uint32_t color) = 0;   // slot 12
	virtual bool GetFontColor(int32_t index, uint32_t &color) = 0;
	virtual bool SetColor(int32_t index, cRZColor color) = 0;
	virtual bool GetColor(int32_t index, cRZColor &color) = 0;
	virtual bool ClearFontColor(int32_t index) = 0;
	virtual void SetCaretColor(uint32_t color) = 0;
	virtual bool GetCaretColor(uint32_t &param_1) const = 0;
	virtual bool SetFillColor(cRZColor color) = 0;   // slot 21
	virtual bool SetFillColor(uint32_t color) = 0;   // slot 20
	virtual uint32_t GetHighlightFillColor() = 0;
	virtual void SetHighlightFillColor(uint32_t color) = 0;
	virtual void GetBackgroundImage(cIGZBuffer *&buffer, bool &param_2) = 0;
	virtual void SetBackgroundImage(cIGZBuffer *buffer, bool param_2) = 0;
	virtual bool ScrollLineUp() = 0;
	virtual bool ScrollLineDown() = 0;
	virtual bool ScrollToStart() = 0;
	virtual bool ScrollToEnd() = 0;
	virtual bool ScrollPageUp() = 0;   // slot 30
	virtual bool ScrollPageDown() = 0;
	virtual uint32_t GetMaximumTextToAllow() = 0;
	virtual void SetMaximumTextToAllow(uint32_t value) = 0;
	virtual uint32_t GetFirstVisibleLine() = 0;
	virtual uint32_t GetLineCount() = 0;
	virtual uint32_t GetLineHeight() = 0;
	virtual void SetOutlineUse(bool enabled, uint32_t color) = 0;
	virtual void GetOutlineUse(bool &enabled, uint32_t &color) const = 0;
	virtual uint32_t GetTextGutterX() = 0;
	virtual void SetTextGutterX(uint32_t value) = 0;   // slot 40
	virtual uint32_t GetTextGutterY() = 0;
	virtual void SetTextGutterY(uint32_t value) = 0;
	virtual bool ResizeWindowForExactLineHeights() = 0;
	virtual const char *GetText() = 0;   // slot 46
	virtual void GetText(cIGZString &text) = 0;   // slot 45
	virtual void GetText(char *textBuffer, uint32_t *param_2) = 0;   // slot 44
	virtual uint32_t GetTextLength() = 0;
	virtual bool SetText(char *text, uint32_t textLength, bool sendTextChangedMessage) = 0;   // slot 49
	virtual void SetText(const cIGZString &text, bool sendTextChangedMessage) = 0;   // slot 48
	virtual uint32_t InsertText(char *text, uint32_t textLength, uint32_t index) = 0;   // slot 51
	virtual void InsertText(char *text, uint32_t textLength, uint32_t line, uint32_t column) = 0;   // slot 50
	virtual bool RemoveChar(uint32_t param_1, bool param_2, cIGZString *param_3) = 0;
	virtual uint32_t RemoveText(uint32_t index, uint32_t length, cIGZString *removedText) = 0;   // slot 55
	virtual uint32_t RemoveText(uint32_t line, uint32_t column, uint32_t length, cIGZString *removedText) = 0;   // slot 54
	virtual uint32_t RemoveText(uint32_t fromLine, uint32_t fromColumn, uint32_t toLine, uint32_t toColumn, cIGZString *removedText) = 0;   // slot 53
	virtual size_t FindText(const char *text, size_t position, size_t count, bool fromStart) = 0;
	virtual void GetIndexFromPosition(uint32_t &index, int32_t param_2, int32_t param_3) = 0;
	virtual void GetColumnFromPosition(uint32_t param_1, uint32_t &column, int32_t param_3) = 0;
	virtual void GetLineAndColumnFromPosition(uint32_t &line, uint32_t &column, int32_t param_3, int32_t param_4) = 0;
	virtual void GetPositionFromLineAndColumn(uint32_t line, uint32_t column, int32_t &param_3, int32_t &param_4) = 0;   // slot 60
	virtual void GetLineAndColumnFromIndex(uint32_t &line, uint32_t &column, uint32_t index) = 0;
	virtual bool GetIndexFromLineAndColumn(uint32_t line, uint32_t column, uint32_t &index) = 0;
	virtual uint32_t GetCharacterCountOfLine(uint32_t line) = 0;
	virtual bool SetInsertMode(bool value) = 0;
	virtual bool GetInsertMode() = 0;
	virtual bool SetInsertionIndex(uint32_t index) = 0;
	virtual bool GetInsertionIndex(uint32_t &index) = 0;
	virtual bool SetInsertionLineAndColumn(uint32_t line, uint32_t column) = 0;
	virtual bool GetInsertionLineAndColumn(uint32_t &line, uint32_t &column) = 0;
	virtual void IncrementInsertionPosition(int32_t param_1) = 0;   // slot 70
	virtual void IncrementInsertionPositionByWord(int32_t param_1) = 0;
	virtual bool SetCaretPeriod(uint32_t value) = 0;
	virtual bool GetCaretPeriod(uint32_t &value) = 0;
	virtual bool GetSelection(uint32_t &start, uint32_t &end) = 0;
	virtual bool SetSelection(uint32_t start, uint32_t end) = 0;
	virtual void SetFlag(int32_t flags) = 0;
	virtual void SetFlags(int32_t flags) = 0;
	virtual void ClearFlag(int32_t flags) = 0;
	virtual bool IsFlagSet(int32_t flags) = 0;
	virtual int32_t GetFlags() = 0;   // slot 80
	virtual void SetMaxUndoLevelCount(uint32_t value) = 0;
	virtual uint32_t GetMaxUndoLevelCount() const = 0;
	virtual bool Undo() = 0;
	virtual bool Redo() = 0;
	virtual bool GetScrollBarImageVertical(cIGZBuffer *&buffer, cRZRect &imageArea) = 0;
	virtual bool GetScrollBarImageHorizontal(cIGZBuffer *&buffer, cRZRect &imageArea) = 0;
	virtual bool SetScrollBarImageVertical(cIGZBuffer *buffer, const cRZRect &imageArea) = 0;
	virtual bool SetScrollBarImageHorizontal(cIGZBuffer *buffer, const cRZRect &imageArea) = 0;
	virtual bool SetSoundID(int32_t index, int32_t soundID) = 0;
};

#endif
