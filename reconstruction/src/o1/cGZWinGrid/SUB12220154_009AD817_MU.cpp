// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZDrawContext.h"
#include "cIGZDrawSystem.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMgr.h"
#include "models/RZSysServPtr.h"
#include "cIGZFont.h"

// (the fade effect a window surface exposes)
class cIGZWinSurfaceFade : public cIGZUnknown
{
public:
	virtual void SetFade(uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha) = 0;   // slot 3
};


typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

// (a buffer's drawing access: slot 4)
class cIGZBufferPixels : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual cIGZDrawContext *GetPixels() = 0;   // slot 4
};

#include <string>
#include <algorithm>
#pragma warning(disable: 4716)

// ---- cGZWinGrid_009AD817 (name from the Mac build symbols; interface ID 0xDAA6B9BE =
// cIGZWinGrid_009AD817): a scrollable table of cells. Like cGZWinBtn the interface is the
// FIRST base (cIGZWinGrid_009AD817 at +0, cGZWin at +4, own members from +0xDC). cGZWin
// overrides are compiled with `this` at +4. Interface slots are numbered; the
// ones the code makes clear carry the Mac symbol names (inferred).

class cIGZCtlA_009AD817 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};

// (the nine-word cell format a grid keeps as its default: the font first)
struct cCellFormat_009AD817
{
	cIGZUnknown *font;
	uint32_t rest[8];
};

class __declspec(novtable) cIGZWinGrid_009AD817 : public cIGZUnknown
{
public:
	virtual bool Initialize() = 0;   // 3
	virtual void Slot04() = 0;   // 4
	virtual cIGZWin * AsIGZWin() = 0;   // 5
	virtual bool Slot06() = 0;   // 6
	virtual void SetGridArea_009AD817(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;   // 7
	virtual bool GetGridArea_009AD817(cRZRect *out) = 0;   // 8
	virtual bool GetCellArea_009AD817(cRZRect *out) = 0;   // 9
	virtual void SetFlagBits_009AD817(uint32_t flag) = 0;   // 10
	virtual void SetFlags_009AD817(uint32_t flags) = 0;   // 11
	virtual void ClearFlag_009AD817(uint32_t flag) = 0;   // 12
	virtual bool IsFlagSet_009AD817(uint32_t flag) = 0;   // 13
	virtual uint32_t GetFlags_009AD817() = 0;   // 14
	virtual void SetDefaultFont_009AD817(cIGZFont *font) = 0;   // 15
	virtual cIGZFont * GetDefaultFont_009AD817() = 0;   // 16
	virtual bool SetDefaultFontColor_009AD817(uint32_t color, uint32_t index) = 0;   // 17
	virtual bool GetDefaultFontColor_009AD817(uint32_t *color, uint32_t index) = 0;   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 20
	virtual bool SetDefaultTextWrapping_009AD817(bool wrap) = 0;   // 21
	virtual bool GetDefaultTextWrapping_009AD817() = 0;   // 22
	virtual bool GetGutters_009AD817(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 23
	virtual bool SetGutters_009AD817(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 24
	virtual bool GetCellGutters_009AD817(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 25
	virtual bool SetCellGutters_009AD817(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 26
	virtual void SetOutlineUse_009AD817(bool use, uint32_t color) = 0;   // 27
	virtual void Slot28() = 0;   // 28
	virtual int32_t PauseRecalculations_009AD817(bool pause) = 0;   // 29
	virtual bool Slot30_009AD817(int32_t columns, int32_t selectionRule, bool flag) = 0;   // 30
	virtual bool ScrollCellsVertically_009AD817(int32_t amount) = 0;   // 31
	virtual bool ScrollCellsHorizontally(int32_t amount) = 0;   // 32
	virtual bool ScrollPagesVertically_009AD817(int32_t pages) = 0;   // 33
	virtual bool ScrollPagesHorizontally_009AD817(int32_t pages) = 0;   // 34
	virtual bool ScrollToColumn_009AD817(int32_t x) = 0;   // 35
	virtual bool ScrollToRow_009AD817(int32_t y) = 0;   // 36
	virtual bool ScrollToCell_009AD817(int32_t column, int32_t row) = 0;   // 37
	virtual bool GetSelectionRules_009AD817(int32_t *a, int32_t *b) = 0;   // 38
	virtual bool SetSelectionRules_009AD817(int32_t a, int32_t b) = 0;   // 39
	virtual uint32_t GetSelectionCount_009AD817() = 0;   // 40
	virtual bool Slot41_009AD817(int32_t *cells, int32_t *count) = 0;   // 41
	virtual bool Slot42_009AD817(int32_t *column, int32_t *row) = 0;   // 42
	virtual bool Slot43_009AD817(int32_t a, int32_t b) = 0;   // 43
	virtual bool Slot44_009AD817(int32_t a, int32_t b, int32_t c) = 0;   // 44
	virtual bool Slot45_009AD817(int32_t a, int32_t b) = 0;   // 45
	virtual bool Slot46() = 0;   // 46
	virtual bool EnableFixedRanges_009AD817(bool columns, bool rows) = 0;   // 47
	virtual bool SetCellLimits_009AD817(int32_t columns, int32_t rows) = 0;   // 48
	virtual bool GetCellLimits_009AD817(int32_t *columns, int32_t *rows) = 0;   // 49
	virtual bool Slot50(cRZRect *out) = 0;   // 50
	virtual bool GetCellVisibleRange_009AD817(cRZRect *range) = 0;   // 51
	virtual bool IsColumnWithinBounds_009AD817(int32_t column) = 0;   // 52
	virtual bool IsRowWithinBounds_009AD817(int32_t row) = 0;   // 53
	virtual bool IsCellWithinBounds_009AD817(int32_t column, int32_t row) = 0;   // 54
	virtual bool GetMostRecentlyAddedCell_009AD817(int32_t *column, int32_t *row) = 0;   // 55
	virtual bool SetBackgroundColor_009AD817(uint32_t color) = 0;   // 56
	virtual bool SetBackgroundBitmap_009AD817(cIGZUnknown *bitmap) = 0;   // 57
	virtual bool SetGridColors_009AD817(uint32_t a, uint32_t b) = 0;   // 58
	virtual void Slot59_009AD817() = 0;   // 59
	virtual bool SetDefaultTextAlignment_009AD817(int32_t alignment) = 0;   // 60
	virtual bool Slot61_009AD817(int32_t first, int32_t count, bool value) = 0;   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value) = 0;   // 62
	virtual void Slot63() = 0;   // 63
	virtual void SetDefaultColumnWidth_009AD817(int32_t width) = 0;   // 64
	virtual bool Slot65_009AD817(int32_t first, int32_t count, int32_t value) = 0;   // 65
	virtual void SetDefaultRowHeight_009AD817(int32_t height) = 0;   // 66
	virtual bool Slot67_009AD817(int32_t first, int32_t count, int32_t value) = 0;   // 67
	virtual void Slot68_009AD817() = 0;   // 68
	virtual void Slot69_009AD817() = 0;   // 69
	virtual int32_t GetColumnWidth_009AD817(int32_t first, int32_t count) = 0;   // 70
	virtual int32_t GetRowHeight_009AD817(int32_t first, int32_t count) = 0;   // 71
	virtual bool Slot72_009AD817(int32_t index, cRZRect *out) = 0;   // 72
	virtual bool Slot73_009AD817(int32_t index, cRZRect *out) = 0;   // 73
	virtual bool EnableHeaders_009AD817(bool columns, bool rows) = 0;   // 74
	virtual bool GetHeaderSizes_009AD817(int32_t *a, int32_t *b) = 0;   // 75
	virtual bool SetHeaderSizes_009AD817(int32_t a, int32_t b) = 0;   // 76
	virtual bool SetHeadingFormat_009AD817(const cCellFormat_009AD817 *format) = 0;   // 77
	virtual bool GetColumnHeading_009AD817(int32_t index, cIGZString *out) = 0;   // 78
	virtual bool SetColumnHeading_009AD817(int32_t index, cIGZString *text) = 0;   // 79
	virtual bool GetRowHeading_009AD817(int32_t index, cIGZString *out) = 0;   // 80
	virtual bool SetRowHeading_009AD817(int32_t index, cIGZString *text) = 0;   // 81
	virtual bool ClearAllRowHeadings_009AD817() = 0;   // 82
	virtual bool ClearAllColumnHeadings_009AD817() = 0;   // 83
	virtual bool Slot84_009AD817(int32_t a, int32_t b, struct cGridFormatBase_009AD817 *out) = 0;   // 84
	virtual void Slot85_009AD817() = 0;   // 85
	virtual void Slot86_009AD817() = 0;   // 86
	virtual bool Slot87_009AD817(int32_t a, int32_t b) = 0;   // 87
	virtual bool Slot88_009AD817(int32_t a, int32_t b) = 0;   // 88
	virtual bool Slot89_009AD817(int32_t a, int32_t b, int32_t c) = 0;   // 89
	virtual void Slot90_009AD817() = 0;   // 90
	virtual void Slot91_009AD817() = 0;   // 91
	virtual void Slot92_009AD817() = 0;   // 92
	virtual void Slot93_009AD817() = 0;   // 93
	virtual void Slot94_009AD817() = 0;   // 94
	virtual bool Slot95_009AD817(int32_t a, int32_t b, uint32_t *out) = 0;   // 95
	virtual bool Slot96_009AD817(int32_t a, int32_t b) = 0;   // 96
	virtual bool Slot97_009AD817(int32_t x, int32_t y, int32_t w, int32_t h) = 0;   // 97
	virtual bool Slot98_009AD817() = 0;   // 98
	virtual void Slot99_009AD817() = 0;   // 99
	virtual void Slot100() = 0;   // 100
	virtual void Slot101_009AD817() = 0;   // 101
	virtual void Slot102_009AD817() = 0;   // 102
	virtual void Slot103_009AD817() = 0;   // 103
	virtual bool IsCellVisible_009AD817(int32_t column, int32_t row) = 0;   // 104
	virtual bool MakeCellVisible_009AD817(int32_t column, int32_t row) = 0;   // 105
	virtual bool Slot106_009AD817(int32_t a, int32_t b, cRZRect *out) = 0;   // 106
	virtual bool GetFirstVisibleCell_009AD817(int32_t *column, int32_t *row) = 0;   // 107
	virtual bool SetFirstVisibleCell_009AD817(int32_t column, int32_t row) = 0;   // 108
	virtual bool GetVisibleColumnAndRowCount_009AD817(float *columns, float *rows) = 0;   // 109
	virtual void Slot110_009AD817() = 0;   // 110
	virtual bool Slot111_009AD817(int32_t a, int32_t b, cIGZString *out) = 0;   // 111
	virtual void Slot112_009AD817() = 0;   // 112
	virtual bool Slot113_009AD817(int32_t a, int32_t b, uint32_t *out) = 0;   // 113
	virtual void Slot114_009AD817() = 0;   // 114
	virtual bool Slot115_009AD817(int32_t a, int32_t b, uint32_t *out) = 0;   // 115
	virtual void Slot116_009AD817() = 0;   // 116
	virtual bool Slot117_009AD817(cIGZUnknown *obj, int32_t key, int32_t *outA, int32_t *outB) = 0;   // 117
	virtual void Slot118_009AD817() = 0;   // 118
	virtual bool Slot119_009AD817(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 119
	virtual cIGZUnknown * GetCellExtraData_009AD817(int32_t column, int32_t row) = 0;   // 120
	virtual bool Slot121_009AD817(int32_t key, int32_t value) = 0;   // 121
	virtual int32_t Slot122_009AD817(int32_t key) = 0;   // 122
	virtual bool Slot123_009AD817(int32_t key, int32_t value) = 0;   // 123
	virtual int32_t Slot124_009AD817(int32_t key) = 0;   // 124
	virtual bool SetExtraData_009AD817(void *data) = 0;   // 125
	virtual void * GetExtraData_009AD817() = 0;   // 126
	virtual bool GetCellExtraDataObject_009AD817(int32_t column, int32_t row, uint32_t iid, void **out) = 0;   // 127
	virtual bool Slot128_009AD817(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 128
	virtual bool GetExtraDataObject_009AD817(uint32_t iid, void **out) = 0;   // 129
	virtual bool SetExtraDataObject_009AD817(cIGZUnknown *object) = 0;   // 130
	virtual void Slot131_009AD817() = 0;   // 131
	virtual void Slot132_009AD817() = 0;   // 132
	virtual void Slot133_009AD817() = 0;   // 133
	virtual bool SetOwnerDrawNotification_009AD817(cIGZUnknown *buffer) = 0;   // 134
	virtual bool GetBufferToDrawTo_009AD817(cIGZBuffer **buffer, cRZRect *rect) = 0;   // 135
	virtual bool SetScrollBarImageVertical_009AD817(cIGZUnknown *image, const cRZRect *area) = 0;   // 136
	virtual bool SetScrollBarImageHorizontal_009AD817(cIGZUnknown *image, const cRZRect *area) = 0;   // 137
	virtual bool SetSoundID_009AD817(int32_t index, uint32_t soundID) = 0;   // 138
	virtual bool MakeDropDown_009AD817() = 0;   // 139
	virtual bool GetMatrixData_009AD817(void **matrix) = 0;   // 140
	virtual bool Slot141_009AD817(int32_t index) = 0;   // 141
};

class cGZWinGrid_009AD817 : public cIGZWinGrid_009AD817, public cGZWin
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);
	virtual uint32_t SetFlag(uint32_t flag, bool value);
	virtual bool GZPaint();
	virtual void SetFillColor(uint32_t color);
	virtual bool GZOnMouseWheel(int32_t x, int32_t z, uint32_t flags, int32_t delta);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);
	virtual bool GZOnSetFocus(cIGZWin *lostFocus);
	virtual bool GZOnKillFocus(cIGZWin *gainedFocus);
	virtual ~cGZWinGrid_009AD817();
	virtual bool Initialize();   // 3
	virtual void Slot04();   // 4
	virtual cIGZWin * AsIGZWin();   // 5
	virtual bool Slot06();   // 6
	virtual void SetGridArea_009AD817(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 7
	virtual bool GetGridArea_009AD817(cRZRect *out);   // 8
	virtual bool GetCellArea_009AD817(cRZRect *out);   // 9
	virtual void SetFlagBits_009AD817(uint32_t flag);   // 10
	virtual void SetFlags_009AD817(uint32_t flags);   // 11
	virtual void ClearFlag_009AD817(uint32_t flag);   // 12
	virtual bool IsFlagSet_009AD817(uint32_t flag);   // 13
	virtual uint32_t GetFlags_009AD817();   // 14
	virtual void SetDefaultFont_009AD817(cIGZFont *font);   // 15
	virtual cIGZFont * GetDefaultFont_009AD817();   // 16
	virtual bool SetDefaultFontColor_009AD817(uint32_t color, uint32_t index);   // 17
	virtual bool GetDefaultFontColor_009AD817(uint32_t *color, uint32_t index);   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count);   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count);   // 20
	virtual bool SetDefaultTextWrapping_009AD817(bool wrap);   // 21
	virtual bool GetDefaultTextWrapping_009AD817();   // 22
	virtual bool GetGutters_009AD817(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 23
	virtual bool SetGutters_009AD817(int32_t a, int32_t b, int32_t c, int32_t d);   // 24
	virtual bool GetCellGutters_009AD817(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 25
	virtual bool SetCellGutters_009AD817(int32_t a, int32_t b, int32_t c, int32_t d);   // 26
	virtual void SetOutlineUse_009AD817(bool use, uint32_t color);   // 27
	virtual void Slot28();   // 28
	virtual int32_t PauseRecalculations_009AD817(bool pause);   // 29
	virtual bool Slot30_009AD817(int32_t columns, int32_t selectionRule, bool flag);   // 30
	virtual bool ScrollCellsVertically_009AD817(int32_t amount);   // 31
	virtual bool ScrollCellsHorizontally(int32_t amount);   // 32
	virtual bool ScrollPagesVertically_009AD817(int32_t pages);   // 33
	virtual bool ScrollPagesHorizontally_009AD817(int32_t pages);   // 34
	virtual bool ScrollToColumn_009AD817(int32_t x);   // 35
	virtual bool ScrollToRow_009AD817(int32_t y);   // 36
	virtual bool ScrollToCell_009AD817(int32_t column, int32_t row);   // 37
	virtual bool GetSelectionRules_009AD817(int32_t *a, int32_t *b);   // 38
	virtual bool SetSelectionRules_009AD817(int32_t a, int32_t b);   // 39
	virtual uint32_t GetSelectionCount_009AD817();   // 40
	virtual bool Slot41_009AD817(int32_t *cells, int32_t *count);   // 41
	virtual bool Slot42_009AD817(int32_t *column, int32_t *row);   // 42
	virtual bool Slot43_009AD817(int32_t a, int32_t b);   // 43
	virtual bool Slot44_009AD817(int32_t a, int32_t b, int32_t c);   // 44
	virtual bool Slot45_009AD817(int32_t a, int32_t b);   // 45
	virtual bool Slot46();   // 46
	virtual bool EnableFixedRanges_009AD817(bool columns, bool rows);   // 47
	virtual bool SetCellLimits_009AD817(int32_t columns, int32_t rows);   // 48
	virtual bool GetCellLimits_009AD817(int32_t *columns, int32_t *rows);   // 49
	virtual bool Slot50(cRZRect *out);   // 50
	virtual bool GetCellVisibleRange_009AD817(cRZRect *range);   // 51
	virtual bool IsColumnWithinBounds_009AD817(int32_t column);   // 52
	virtual bool IsRowWithinBounds_009AD817(int32_t row);   // 53
	virtual bool IsCellWithinBounds_009AD817(int32_t column, int32_t row);   // 54
	virtual bool GetMostRecentlyAddedCell_009AD817(int32_t *column, int32_t *row);   // 55
	virtual bool SetBackgroundColor_009AD817(uint32_t color);   // 56
	virtual bool SetBackgroundBitmap_009AD817(cIGZUnknown *bitmap);   // 57
	virtual bool SetGridColors_009AD817(uint32_t a, uint32_t b);   // 58
	virtual void Slot59_009AD817();   // 59
	virtual bool SetDefaultTextAlignment_009AD817(int32_t alignment);   // 60
	virtual bool Slot61_009AD817(int32_t first, int32_t count, bool value);   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value);   // 62
	virtual void Slot63();   // 63
	virtual void SetDefaultColumnWidth_009AD817(int32_t width);   // 64
	virtual bool Slot65_009AD817(int32_t first, int32_t count, int32_t value);   // 65
	virtual void SetDefaultRowHeight_009AD817(int32_t height);   // 66
	virtual bool Slot67_009AD817(int32_t first, int32_t count, int32_t value);   // 67
	virtual void Slot68_009AD817();   // 68
	virtual void Slot69_009AD817();   // 69
	virtual int32_t GetColumnWidth_009AD817(int32_t first, int32_t count);   // 70
	virtual int32_t GetRowHeight_009AD817(int32_t first, int32_t count);   // 71
	virtual bool Slot72_009AD817(int32_t index, cRZRect *out);   // 72
	virtual bool Slot73_009AD817(int32_t index, cRZRect *out);   // 73
	virtual bool EnableHeaders_009AD817(bool columns, bool rows);   // 74
	virtual bool GetHeaderSizes_009AD817(int32_t *a, int32_t *b);   // 75
	virtual bool SetHeaderSizes_009AD817(int32_t a, int32_t b);   // 76
	virtual bool SetHeadingFormat_009AD817(const cCellFormat_009AD817 *format);   // 77
	virtual bool GetColumnHeading_009AD817(int32_t index, cIGZString *out);   // 78
	virtual bool SetColumnHeading_009AD817(int32_t index, cIGZString *text);   // 79
	virtual bool GetRowHeading_009AD817(int32_t index, cIGZString *out);   // 80
	virtual bool SetRowHeading_009AD817(int32_t index, cIGZString *text);   // 81
	virtual bool ClearAllRowHeadings_009AD817();   // 82
	virtual bool ClearAllColumnHeadings_009AD817();   // 83
	virtual bool Slot84_009AD817(int32_t a, int32_t b, struct cGridFormatBase_009AD817 *out);   // 84
	virtual void Slot85_009AD817();   // 85
	virtual void Slot86_009AD817();   // 86
	virtual bool Slot87_009AD817(int32_t a, int32_t b);   // 87
	virtual bool Slot88_009AD817(int32_t a, int32_t b);   // 88
	virtual bool Slot89_009AD817(int32_t a, int32_t b, int32_t c);   // 89
	virtual void Slot90_009AD817();   // 90
	virtual void Slot91_009AD817();   // 91
	virtual void Slot92_009AD817();   // 92
	virtual void Slot93_009AD817();   // 93
	virtual void Slot94_009AD817();   // 94
	virtual bool Slot95_009AD817(int32_t a, int32_t b, uint32_t *out);   // 95
	virtual bool Slot96_009AD817(int32_t a, int32_t b);   // 96
	virtual bool Slot97_009AD817(int32_t x, int32_t y, int32_t w, int32_t h);   // 97
	virtual bool Slot98_009AD817();   // 98
	virtual void Slot99_009AD817();   // 99
	virtual void Slot100();   // 100
	virtual void Slot101_009AD817();   // 101
	virtual void Slot102_009AD817();   // 102
	virtual void Slot103_009AD817();   // 103
	virtual bool IsCellVisible_009AD817(int32_t column, int32_t row);   // 104
	virtual bool MakeCellVisible_009AD817(int32_t column, int32_t row);   // 105
	virtual bool Slot106_009AD817(int32_t a, int32_t b, cRZRect *out);   // 106
	virtual bool GetFirstVisibleCell_009AD817(int32_t *column, int32_t *row);   // 107
	virtual bool SetFirstVisibleCell_009AD817(int32_t column, int32_t row);   // 108
	virtual bool GetVisibleColumnAndRowCount_009AD817(float *columns, float *rows);   // 109
	virtual void Slot110_009AD817();   // 110
	virtual bool Slot111_009AD817(int32_t a, int32_t b, cIGZString *out);   // 111
	virtual void Slot112_009AD817();   // 112
	virtual bool Slot113_009AD817(int32_t a, int32_t b, uint32_t *out);   // 113
	virtual void Slot114_009AD817();   // 114
	virtual bool Slot115_009AD817(int32_t a, int32_t b, uint32_t *out);   // 115
	virtual void Slot116_009AD817();   // 116
	virtual bool Slot117_009AD817(cIGZUnknown *obj, int32_t key, int32_t *outA, int32_t *outB);   // 117
	virtual void Slot118_009AD817();   // 118
	virtual bool Slot119_009AD817(int32_t a, int32_t b, cIGZUnknown *object);   // 119
	virtual cIGZUnknown * GetCellExtraData_009AD817(int32_t column, int32_t row);   // 120
	virtual bool Slot121_009AD817(int32_t key, int32_t value);   // 121
	virtual int32_t Slot122_009AD817(int32_t key);   // 122
	virtual bool Slot123_009AD817(int32_t key, int32_t value);   // 123
	virtual int32_t Slot124_009AD817(int32_t key);   // 124
	virtual bool SetExtraData_009AD817(void *data);   // 125
	virtual void * GetExtraData_009AD817();   // 126
	virtual bool GetCellExtraDataObject_009AD817(int32_t column, int32_t row, uint32_t iid, void **out);   // 127
	virtual bool Slot128_009AD817(int32_t a, int32_t b, cIGZUnknown *object);   // 128
	virtual bool GetExtraDataObject_009AD817(uint32_t iid, void **out);   // 129
	virtual bool SetExtraDataObject_009AD817(cIGZUnknown *object);   // 130
	virtual void Slot131_009AD817();   // 131
	virtual void Slot132_009AD817();   // 132
	virtual void Slot133_009AD817();   // 133
	virtual bool SetOwnerDrawNotification_009AD817(cIGZUnknown *buffer);   // 134
	virtual bool GetBufferToDrawTo_009AD817(cIGZBuffer **buffer, cRZRect *rect);   // 135
	virtual bool SetScrollBarImageVertical_009AD817(cIGZUnknown *image, const cRZRect *area);   // 136
	virtual bool SetScrollBarImageHorizontal_009AD817(cIGZUnknown *image, const cRZRect *area);   // 137
	virtual bool SetSoundID_009AD817(int32_t index, uint32_t soundID);   // 138
	virtual bool MakeDropDown_009AD817();   // 139
	virtual bool GetMatrixData_009AD817(void **matrix);   // 140
	virtual bool Slot141_009AD817(int32_t index);   // 141
	void Method9A5CEE_009AD817();   // 0x009A5CEE
	bool Method9A7178_009AD817(bool vertical, bool horizontal);   // 0x009A7178
	void Method9AAB01_009AD817(int32_t a, int32_t b, void *p, int32_t flag);   // 0x009AAB01
	void Method9AEE63_009AD817();   // 0x009AEE63
	int32_t Method9AD684_009AD817(int32_t index);   // 0x009AD684
	int32_t Method9AE387_009AD817(int32_t index);   // 0x009AE387
	void Finalize_009AD817();   // 0x009A5CD7
	void Method9A60BB_009AD817(struct cGridCellPaint_009AD817 *p);   // 0x009A60BB
	void PlaceWindowInCell_009AD817(int32_t column, int32_t row, cIGZWin *win, bool sizeW, bool sizeH);   // 0x009A6C45
	bool Method9A6FD7_009AD817(bool vertical, bool horizontal);   // 0x009A6FD7
	void Method9ACD43_009AD817(int32_t first, int32_t count, int32_t value);   // 0x009ACD43
	void Method9ACC5A_009AD817(int32_t first, int32_t count, int32_t value);   // 0x009ACC5A
	int32_t Method9AD6FA_009AD817(int32_t a, int32_t b, struct cGridCellEntry_009AD817 *e);   // 0x009AD6FA
	void RequestRedraw_009AD817();   // 0x009A5FAA
	void ScrollPageVertically_009AD817(bool backward);   // 0x009A5F23
	void ScrollPageHorizontally_009AD817(bool backward);   // 0x009A5F48

protected:
	uint32_t flags;   // +0xDC
	int32_t unknownE0;   // +0xE0
	uint8_t layoutDirty;   // +0xE4
	uint8_t padE5[3];
	int32_t pauseCount;   // +0xE8
	uint8_t redrawPending;   // +0xEC
	uint8_t padED[3];
	int32_t gutters[4];   // +0xF0
	int32_t cellGutters[4];   // +0x100
	int32_t headerSizes[2];   // +0x110
	int32_t gridWidth;   // +0x118
	int32_t gridHeight;   // +0x11C
	int32_t cellWidth;   // +0x120
	int32_t cellHeight;   // +0x124
	int32_t scrollX;   // +0x128
	int32_t scrollY;   // +0x12C
	float visibleColumns;   // +0x130
	float visibleRows;   // +0x134
	int32_t columnLimit;   // +0x138
	int32_t rowLimit;   // +0x13C
	int32_t defaultColumnWidth;   // +0x140
	int32_t defaultRowHeight;   // +0x144
	uint32_t outlineColor;   // +0x148
	uint32_t gridColorA;   // +0x14C
	uint32_t gridColorB;   // +0x150
	uint8_t pad154[8];
	int32_t recentColumn;   // +0x15C
	int32_t recentRow;   // +0x160
	cIGZUnknown * bitmap164;   // +0x164
	cIGZUnknown * buffer168;   // +0x168
	uint8_t pad16C[28];
	int32_t extraKind;   // +0x188
	int32_t selectionRuleA;   // +0x18C
	int32_t selectionRuleB;   // +0x190
	uint8_t pad194[4];
	int32_t defaultTextAlignment;   // +0x198
	uint8_t pad19C[72];
	uint32_t matrixData;   // +0x1E4
	uint8_t pad1E8[32];
	cIGZFont * defaultFont;   // +0x208
	uint32_t fontColors[6];   // +0x20C
	uint8_t pad224[68];
	cIGZUnknown * extraObject;   // +0x268
	cIGZUnknown * scrollBarV;   // +0x26C
	cIGZUnknown * scrollBarH;   // +0x270
	cIGZUnknown * scrollImageV;   // +0x274
	cIGZUnknown * scrollImageH;   // +0x278
	cRZRect scrollAreaV;   // +0x27C
	cRZRect scrollAreaH;   // +0x28C
	uint32_t soundIDs[3];   // +0x29C
	uint8_t pad2A8[24];
	cCellFormat_009AD817 cellFormat;   // +0x2C0
};
#pragma code_seg()

#pragma code_seg(".text$009AD817")
bool cGZWinGrid_009AD817::ScrollCellsHorizontally(int32_t amount)
{
	int32_t old = scrollX;
	if ((columnLimit != -1 && columnLimit != 0) || !(flags & 0x8000))
	{
		int32_t count = columnLimit;
		if (!(flags & 0x10000))
		{
			cRZRect r(0, 0, 0, 0);
			Slot50(&r);
			count = r.right + 1;
		}
		scrollX += amount;
		if (scrollX >= count)
			scrollX = count - 1;
		if (scrollX < 0)
			scrollX = 0;
		if (scrollX > 0)
		{
			int32_t total = 0;
			while (scrollX >= 0 && total < cellWidth)
			{
				total = 0;
				for (int32_t column = scrollX; column < count; ++column)
				{
					total += Method9AD684_009AD817(column);
					if (total >= cellWidth)
						break;
				}
				if (total < cellWidth)
					--scrollX;
			}
		}
	}
	else
		scrollX = old + amount;
	if (scrollX < 0)
		scrollX = 0;
	if (old != scrollX)
	{
		RequestRedraw_009AD817();
		layoutDirty = true;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
