#ifndef SC4_CIGZWINGRID_H
#define SC4_CIGZWINGRID_H
// cIGZWinGrid (IID 0xDAA6B9BE): 140 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 29, 74, 125 is not the one of gzcom-dll: the program returns something else, or nothing.
#include "gzcom.h"

class cIGZBuffer;
class cIGZFont;
class cIGZMessageTarget;
class cIGZString;
class cIGZUnknown;
class cIGZWin;
struct cRZRect;

class cIGZWinGrid : public cIGZUnknown
{
public:
	class CellCoordinates;
	class CellData;
	class CellFormat;
	class CellFormatExtra;
	class CursorHitTestResult;
	typedef int32_t(*SortCallback)(const CellData *lhs, const CellData *rhs);

	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual cIGZWin *AsIGZWin() = 0;
	virtual bool Refresh() = 0;
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;
	virtual bool GetGridArea(cRZRect &rect) = 0;
	virtual bool GetCellArea(cRZRect &rect) = 0;
	virtual void SetFlag(int32_t flag) = 0;   // slot 10
	virtual void SetFlags(int32_t flags) = 0;
	virtual void ClearFlag(int32_t flag) = 0;
	virtual bool IsFlagSet(int32_t flag) = 0;
	virtual int32_t GetFlags() = 0;
	virtual void SetDefaultFont(cIGZFont *pFont) = 0;
	virtual cIGZFont *GetDefaultFont() = 0;
	virtual bool SetDefaultFontColor(uint32_t color, int32_t index) = 0;
	virtual bool GetDefaultFontColor(uint32_t &color, int32_t index) = 0;
	virtual bool SetDefaultFontColorByColumns(uint32_t color, int32_t index, int32_t startColumn, int32_t columnCount) = 0;
	virtual bool SetDefaultFontColorByRows(uint32_t color, int32_t index, int32_t row, int32_t rowCount) = 0;   // slot 20
	virtual bool SetDefaultTextWrapping(bool enable) = 0;
	virtual bool GetDefaultTextWrapping() = 0;
	virtual bool GetGutters(int32_t &left, int32_t &top, int32_t &right, int32_t &bottom) = 0;
	virtual bool SetGutters(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;
	virtual bool GetCellGutters(int32_t &left, int32_t &top, int32_t &right, int32_t &bottom) = 0;
	virtual bool SetCellGutters(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;
	virtual void SetOutlineUse(bool enabled, uint32_t color) = 0;
	virtual uint32_t GetOutlineColor() = 0;
	virtual int32_t PauseRecalculations(bool pause) = 0;
	virtual bool ActLikeAListbox(int32_t columnCellLimit, int32_t selectedItemLimit, bool allOwnSelection) = 0;   // slot 30
	virtual bool ScrollCellsVertically(int32_t count) = 0;
	virtual bool ScrollCellsHorizontally(int32_t count) = 0;
	virtual bool ScrollPagesVertically(int32_t count) = 0;
	virtual bool ScrollPagesHorizontally(int32_t count) = 0;
	virtual bool ScrollToColumn(int32_t column) = 0;
	virtual bool ScrollToRow(int32_t row) = 0;
	virtual bool ScrollToCell(int32_t column, int32_t row) = 0;
	virtual bool GetSelectionRules(int32_t &rules, int32_t &itemLimit) = 0;
	virtual bool SetSelectionRules(int32_t rules, int32_t itemLimit) = 0;
	virtual uint32_t GetSelectionCount() = 0;   // slot 40
	virtual bool GetSelections(CellCoordinates *rgCellCoordinates, int32_t &count) = 0;
	virtual bool GetSelection(int32_t &column, int32_t &row) = 0;
	virtual bool SetSelection(int32_t column, int32_t row) = 0;
	virtual bool AddCellToSelection(int32_t column, int32_t row, bool select) = 0;
	virtual bool GetCellIsSelected(int32_t column, int32_t row) = 0;
	virtual bool ClearSelection() = 0;
	virtual bool EnableFixedRanges(bool columns, bool rows) = 0;
	virtual bool SetCellLimits(int32_t columnCellLimit, int32_t rowCellLimit) = 0;
	virtual bool GetCellLimits(int32_t &columnLimit, int32_t &rowLimit) = 0;
	virtual bool GetCellUsedRange(cRZRect &range) = 0;   // slot 50
	virtual bool GetCellVisibleRange(cRZRect &range) = 0;
	virtual bool IsColumnWithinBounds(int32_t column) = 0;
	virtual bool IsRowWithinBounds(int32_t row) = 0;
	virtual bool IsCellWithinBounds(int32_t column, int32_t row) = 0;
	virtual bool GetMostRecentlyAddedCell(int32_t &column, int32_t &row) = 0;
	virtual bool SetBackgroundColor(uint32_t color) = 0;
	virtual bool SetBackgroundBitmap(cIGZBuffer *unknown1) = 0;
	virtual bool SetGridColors(int32_t columnColor, int32_t rowColor) = 0;
	virtual void GetGridColors(int32_t &columnColor, int32_t &rowColor) = 0;
	virtual bool SetDefaultTextAlignment(int32_t alignment) = 0;   // slot 60
	virtual bool SetDefaultTextAlignmentByColumns(int32_t columnStartIndex, int32_t count, int32_t alignment) = 0;
	virtual bool SetDefaultTextAlignmentByRows(int32_t rowStartIndex, int32_t count, int32_t alignment) = 0;
	virtual int32_t GetDefaultTextAlignment() = 0;
	virtual void SetDefaultColumnWidth(int32_t value) = 0;
	virtual bool SetColumnWidth(int32_t columnStartIndex, int32_t count, int32_t width) = 0;
	virtual void SetDefaultRowHeight(int32_t value) = 0;
	virtual bool SetRowHeight(int32_t rowStartIndex, int32_t count, int32_t height) = 0;
	virtual int32_t GetDefaultColumnWidth() = 0;
	virtual int32_t GetDefaultRowHeight() = 0;
	virtual int32_t GetColumnWidth(int32_t columnStartIndex, int32_t columnCount) = 0;   // slot 70
	virtual int32_t GetRowHeight(int32_t rowStartIndex, int32_t rowCount) = 0;
	virtual bool GetColumnHeaderArea(int32_t column, cRZRect &area) = 0;
	virtual bool GetRowHeaderArea(int32_t row, cRZRect &area) = 0;
	virtual bool EnableHeaders(bool columnHeaders, bool rowHeaders) = 0;
	virtual bool GetHeaderSizes(int32_t &columnHeaderSize, int32_t &rowHeaderSize) = 0;
	virtual bool SetHeaderSizes(int32_t columnHeaderSize, int32_t rowHeaderSize) = 0;
	virtual bool SetHeadingFormat(const CellFormat &format) = 0;
	virtual bool GetColumnHeading(int32_t column, cIGZString &text) = 0;
	virtual bool SetColumnHeading(int32_t column, const cIGZString &text) = 0;
	virtual bool GetRowHeading(int32_t row, cIGZString &text) = 0;   // slot 80
	virtual bool SetRowHeading(int32_t row, const cIGZString &text) = 0;
	virtual bool ClearAllRowHeadings() = 0;
	virtual bool ClearAllColumnHeadings() = 0;
	virtual bool GetCellFormat(int32_t column, int32_t row, CellFormat &format) = 0;
	virtual bool SetCellFormat(int32_t column, int32_t row, const CellFormat &format) = 0;
	virtual bool ClearCellFormat(int32_t column, int32_t row) = 0;
	virtual bool GetColCellFormatExtra(int32_t column, CellFormatExtra **ppFormatExtra) = 0;
	virtual bool GetRowCellFormatExtra(int32_t row, CellFormatExtra **ppFormatExtra) = 0;
	virtual bool GetColRowCellFormatExtra(int32_t column, int32_t row, CellFormatExtra **ppFormatExtra) = 0;
	virtual bool SetCellFont(int32_t column, int32_t row, cIGZFont *pFont) = 0;   // slot 90
	virtual bool SetCellColors(int32_t column, int32_t row, int32_t index, uint32_t color) = 0;
	virtual bool SetCellWrapping(int32_t column, int32_t row, int32_t wrapping) = 0;
	virtual bool SetCellAlignment(int32_t column, int32_t row, int32_t unknown3, int32_t unknown4) = 0;
	virtual bool SetCellBorder(int32_t column, int32_t row, int32_t unknown3, int32_t unknown4) = 0;
	virtual bool GetCellType(int32_t column, int32_t row, int32_t &type) = 0;
	virtual bool ClearCell(int32_t column, int32_t row) = 0;
	virtual bool ClearCellRect(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;
	virtual bool ClearAllCells() = 0;
	virtual bool DeleteCell(int32_t unknown1, int32_t unknown2, int32_t unknown3, int32_t unknown4) = 0;
	virtual bool DeleteColumns(int32_t startIndex, int32_t count, int32_t unknown3) = 0;   // slot 100
	virtual bool DeleteRows(int32_t column, int32_t row, int32_t unknown3) = 0;
	virtual bool CopyColumns(int32_t sourceIndex, int32_t destIndex, int32_t count, bool move) = 0;
	virtual bool CopyRows(int32_t sourceIndex, int32_t destIndex, int32_t count, bool move) = 0;
	virtual bool IsCellVisible(int32_t column, int32_t row) = 0;
	virtual bool MakeCellVisible(int32_t column, int32_t row) = 0;
	virtual bool GetCellRect(int32_t column, int32_t row, cRZRect &area) = 0;
	virtual bool GetFirstVisibleCell(int32_t &column, int32_t &row) = 0;
	virtual bool SetFirstVisibleCell(int32_t column, int32_t row) = 0;
	virtual bool GetVisibleColumnAndRowCount(float &columnCount, float &rowCount) = 0;
	virtual bool DoCursorHitTest(int32_t cursorX, int32_t cursorY, CursorHitTestResult &result, CellCoordinates &coords) = 0;   // slot 110
	virtual bool GetCellTextValue(int32_t column, int32_t row, cIGZString &text) = 0;
	virtual bool SetCellTextValue(int32_t column, int32_t row, const char *text, uint32_t length, int32_t unknown5, bool editable) = 0;
	virtual bool GetCellBitmap(int32_t column, int32_t row, cIGZBuffer **ppBuffer) = 0;
	virtual bool SetCellBitmap(int32_t column, int32_t row, cIGZBuffer *pBuffer, int32_t unknown4) = 0;
	virtual bool GetCellWindow(int32_t column, int32_t row, cIGZWin **ppWindow) = 0;
	virtual bool SetCellWindow(int32_t column, int32_t row, cIGZWin *pWin, bool dynamicWidth, bool dynamicHeight, int32_t unknown6) = 0;
	virtual bool IsWindowACellWindow(cIGZWin *pWin, uint32_t windowID, int32_t *column, int32_t *row) = 0;
	virtual void ResizeColumnToFitCellWindows(int32_t column, int32_t row) = 0;
	virtual bool SetCellExtraData(int32_t column, int32_t row, void *data) = 0;
	virtual void *GetCellExtraData(int32_t column, int32_t row) = 0;   // slot 120
	virtual bool SetColumnExtraData(int32_t column, void *data) = 0;
	virtual void *GetColumnExtraData(int32_t column) = 0;
	virtual bool SetRowExtraData(int32_t row, void *data) = 0;
	virtual void *GetRowExtraData(int32_t row) = 0;
	virtual void SetExtraData(void *data) = 0;
	virtual void *GetExtraData() = 0;
	virtual bool GetCellExtraDataObject(int32_t column, int32_t row, uint32_t riid, void **ppvObj) = 0;
	virtual bool SetCellExtraDataObject(int32_t column, int32_t row, cIGZUnknown *pUnknown) = 0;
	virtual bool GetExtraDataObject(uint32_t riid, void **ppvObj) = 0;
	virtual bool SetExtraDataObject(cIGZUnknown *pUnknown) = 0;   // slot 130
	virtual void SortColumn(int32_t columnStartIndex, int32_t sortOrder, bool sortAll, SortCallback callback) = 0;
	virtual void SortRow(int32_t rowStartIndex, int32_t sortOrder, bool sortAll, SortCallback callback) = 0;
	virtual bool FindCellText(const char *text, uint32_t textLength, int32_t unknown3, int32_t unknown4, int32_t unknown5, int32_t unknown6, int32_t &outColumn, int32_t &outRow, bool exact) = 0;
	virtual bool SetOwnerDrawNotification(cIGZMessageTarget *pMessageTarget) = 0;
	virtual bool GetBufferToDrawTo(cIGZBuffer **ppBuffer, cRZRect &drawArea) = 0;
	virtual bool SetScrollBarImageVertical(cIGZBuffer *buffer, const cRZRect &area) = 0;
	virtual bool SetScrollBarImageHorizontal(cIGZBuffer *buffer, const cRZRect &area) = 0;
	virtual bool SetSoundID(int32_t index, int32_t id) = 0;
	virtual bool MakeDropDown() = 0;
};

#endif
