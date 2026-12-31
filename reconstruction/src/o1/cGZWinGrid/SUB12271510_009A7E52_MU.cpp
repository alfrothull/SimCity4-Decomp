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

// 0x0048ED90, visible body (integrated: GM168_0048ED90_M.cpp)
inline bool cRZRect::Intersect(const cRZRect &a, const cRZRect &b)
{
	if (a.right < b.left || a.left > b.right || a.bottom < b.top || a.top > b.bottom)
	{
		bottom = 0;
		top = 0;
		right = 0;
		left = 0;
		return false;
	}
	left = a.left > b.left ? a.left : b.left;
	top = a.top > b.top ? a.top : b.top;
	right = a.right < b.right ? a.right : b.right;
	bottom = a.bottom < b.bottom ? a.bottom : b.bottom;
	return true;
}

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

// ---- cGZWinGrid_009A7E52 (name from the Mac build symbols; interface ID 0xDAA6B9BE =
// cIGZWinGrid_009A7E52): a scrollable table of cells. Like cGZWinBtn the interface is the
// FIRST base (cIGZWinGrid_009A7E52 at +0, cGZWin at +4, own members from +0xDC). cGZWin
// overrides are compiled with `this` at +4. Interface slots are numbered; the
// ones the code makes clear carry the Mac symbol names (inferred).

class cIGZCtlA_009A7E52 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};

// (the nine-word cell format a grid keeps as its default: the font first)
struct cCellFormat_009A7E52
{
	cIGZUnknown *font;
	uint32_t rest[8];
};

class cIGZWinGrid_009A7E52 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // 3
	virtual void Slot04() = 0;   // 4
	virtual cIGZWin * AsIGZWin() = 0;   // 5
	virtual bool Slot06() = 0;   // 6
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;   // 7
	virtual bool GetGridArea_009A7E52(cRZRect *out) = 0;   // 8
	virtual bool GetCellArea_009A7E52(cRZRect *out) = 0;   // 9
	virtual void SetFlag(uint32_t flag) = 0;   // 10
	virtual void SetFlags_009A7E52(uint32_t flags) = 0;   // 11
	virtual void ClearFlag_009A7E52(uint32_t flag) = 0;   // 12
	virtual bool IsFlagSet_009A7E52(uint32_t flag) = 0;   // 13
	virtual uint32_t GetFlags_009A7E52() = 0;   // 14
	virtual void SetDefaultFont_009A7E52(cIGZFont *font) = 0;   // 15
	virtual cIGZFont * GetDefaultFont_009A7E52() = 0;   // 16
	virtual bool SetDefaultFontColor_009A7E52(uint32_t color, uint32_t index) = 0;   // 17
	virtual bool GetDefaultFontColor_009A7E52(uint32_t *color, uint32_t index) = 0;   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 20
	virtual bool SetDefaultTextWrapping_009A7E52(bool wrap) = 0;   // 21
	virtual bool GetDefaultTextWrapping_009A7E52() = 0;   // 22
	virtual bool GetGutters_009A7E52(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 23
	virtual bool SetGutters_009A7E52(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 24
	virtual bool GetCellGutters_009A7E52(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 25
	virtual bool SetCellGutters_009A7E52(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 26
	virtual void SetOutlineUse_009A7E52(bool use, uint32_t color) = 0;   // 27
	virtual void Slot28() = 0;   // 28
	virtual int32_t PauseRecalculations_009A7E52(bool pause) = 0;   // 29
	virtual bool Slot30_009A7E52(int32_t columns, int32_t selectionRule, bool flag) = 0;   // 30
	virtual bool ScrollCellsVertically_009A7E52(int32_t amount) = 0;   // 31
	virtual bool ScrollCellsHorizontally_009A7E52(int32_t amount) = 0;   // 32
	virtual bool ScrollPagesVertically_009A7E52(int32_t pages) = 0;   // 33
	virtual bool ScrollPagesHorizontally_009A7E52(int32_t pages) = 0;   // 34
	virtual bool ScrollToColumn_009A7E52(int32_t x) = 0;   // 35
	virtual bool ScrollToRow_009A7E52(int32_t y) = 0;   // 36
	virtual bool ScrollToCell_009A7E52(int32_t column, int32_t row) = 0;   // 37
	virtual bool GetSelectionRules_009A7E52(int32_t *a, int32_t *b) = 0;   // 38
	virtual bool SetSelectionRules_009A7E52(int32_t a, int32_t b) = 0;   // 39
	virtual uint32_t GetSelectionCount_009A7E52() = 0;   // 40
	virtual bool Slot41_009A7E52(int32_t *cells, int32_t *count) = 0;   // 41
	virtual bool Slot42_009A7E52(int32_t *column, int32_t *row) = 0;   // 42
	virtual bool Slot43_009A7E52(int32_t a, int32_t b) = 0;   // 43
	virtual bool Slot44_009A7E52(int32_t a, int32_t b, int32_t c) = 0;   // 44
	virtual bool Slot45_009A7E52(int32_t a, int32_t b) = 0;   // 45
	virtual bool Slot46() = 0;   // 46
	virtual bool EnableFixedRanges_009A7E52(bool columns, bool rows) = 0;   // 47
	virtual bool SetCellLimits_009A7E52(int32_t columns, int32_t rows) = 0;   // 48
	virtual bool GetCellLimits_009A7E52(int32_t *columns, int32_t *rows) = 0;   // 49
	virtual bool Slot50(cRZRect *out) = 0;   // 50
	virtual bool GetCellVisibleRange_009A7E52(cRZRect *range) = 0;   // 51
	virtual bool IsColumnWithinBounds_009A7E52(int32_t column) = 0;   // 52
	virtual bool IsRowWithinBounds_009A7E52(int32_t row) = 0;   // 53
	virtual bool IsCellWithinBounds_009A7E52(int32_t column, int32_t row) = 0;   // 54
	virtual bool GetMostRecentlyAddedCell_009A7E52(int32_t *column, int32_t *row) = 0;   // 55
	virtual bool SetBackgroundColor_009A7E52(uint32_t color) = 0;   // 56
	virtual bool SetBackgroundBitmap_009A7E52(cIGZUnknown *bitmap) = 0;   // 57
	virtual bool SetGridColors_009A7E52(uint32_t a, uint32_t b) = 0;   // 58
	virtual void Slot59_009A7E52() = 0;   // 59
	virtual bool SetDefaultTextAlignment_009A7E52(int32_t alignment) = 0;   // 60
	virtual bool Slot61_009A7E52(int32_t first, int32_t count, bool value) = 0;   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value) = 0;   // 62
	virtual void Slot63() = 0;   // 63
	virtual void SetDefaultColumnWidth_009A7E52(int32_t width) = 0;   // 64
	virtual bool Slot65_009A7E52(int32_t first, int32_t count, int32_t value) = 0;   // 65
	virtual void SetDefaultRowHeight_009A7E52(int32_t height) = 0;   // 66
	virtual bool Slot67_009A7E52(int32_t first, int32_t count, int32_t value) = 0;   // 67
	virtual void Slot68_009A7E52() = 0;   // 68
	virtual void Slot69_009A7E52() = 0;   // 69
	virtual int32_t GetColumnWidth_009A7E52(int32_t first, int32_t count) = 0;   // 70
	virtual int32_t GetRowHeight_009A7E52(int32_t first, int32_t count) = 0;   // 71
	virtual bool Slot72_009A7E52(int32_t index, cRZRect *out) = 0;   // 72
	virtual bool Slot73_009A7E52(int32_t index, cRZRect *out) = 0;   // 73
	virtual bool EnableHeaders_009A7E52(bool columns, bool rows) = 0;   // 74
	virtual bool GetHeaderSizes_009A7E52(int32_t *a, int32_t *b) = 0;   // 75
	virtual bool SetHeaderSizes_009A7E52(int32_t a, int32_t b) = 0;   // 76
	virtual bool SetHeadingFormat_009A7E52(const cCellFormat_009A7E52 *format) = 0;   // 77
	virtual bool GetColumnHeading_009A7E52(int32_t index, cIGZString *out) = 0;   // 78
	virtual bool SetColumnHeading_009A7E52(int32_t index, cIGZString *text) = 0;   // 79
	virtual bool GetRowHeading_009A7E52(int32_t index, cIGZString *out) = 0;   // 80
	virtual bool SetRowHeading_009A7E52(int32_t index, cIGZString *text) = 0;   // 81
	virtual bool ClearAllRowHeadings_009A7E52() = 0;   // 82
	virtual bool ClearAllColumnHeadings_009A7E52() = 0;   // 83
	virtual bool Slot84_009A7E52(int32_t a, int32_t b, struct cGridFormatBase_009A7E52 *out) = 0;   // 84
	virtual void Slot85_009A7E52() = 0;   // 85
	virtual void Slot86_009A7E52() = 0;   // 86
	virtual bool Slot87_009A7E52(int32_t a, int32_t b) = 0;   // 87
	virtual bool Slot88_009A7E52(int32_t a, int32_t b) = 0;   // 88
	virtual bool Slot89_009A7E52(int32_t a, int32_t b, int32_t c) = 0;   // 89
	virtual void Slot90_009A7E52() = 0;   // 90
	virtual void Slot91_009A7E52() = 0;   // 91
	virtual void Slot92_009A7E52() = 0;   // 92
	virtual void Slot93_009A7E52() = 0;   // 93
	virtual void Slot94_009A7E52() = 0;   // 94
	virtual bool Slot95_009A7E52(int32_t a, int32_t b, uint32_t *out) = 0;   // 95
	virtual bool Slot96_009A7E52(int32_t a, int32_t b) = 0;   // 96
	virtual bool Slot97_009A7E52(int32_t x, int32_t y, int32_t w, int32_t h) = 0;   // 97
	virtual bool Slot98_009A7E52() = 0;   // 98
	virtual void Slot99_009A7E52() = 0;   // 99
	virtual void Slot100() = 0;   // 100
	virtual void Slot101_009A7E52() = 0;   // 101
	virtual void Slot102_009A7E52() = 0;   // 102
	virtual void Slot103_009A7E52() = 0;   // 103
	virtual bool IsCellVisible_009A7E52(int32_t column, int32_t row) = 0;   // 104
	virtual bool MakeCellVisible_009A7E52(int32_t column, int32_t row) = 0;   // 105
	virtual bool Slot106_009A7E52(int32_t a, int32_t b, cRZRect *out) = 0;   // 106
	virtual bool GetFirstVisibleCell_009A7E52(int32_t *column, int32_t *row) = 0;   // 107
	virtual bool SetFirstVisibleCell_009A7E52(int32_t column, int32_t row) = 0;   // 108
	virtual bool GetVisibleColumnAndRowCount_009A7E52(float *columns, float *rows) = 0;   // 109
	virtual void Slot110_009A7E52() = 0;   // 110
	virtual bool Slot111_009A7E52(int32_t a, int32_t b, cIGZString *out) = 0;   // 111
	virtual void Slot112_009A7E52() = 0;   // 112
	virtual bool Slot113_009A7E52(int32_t a, int32_t b, uint32_t *out) = 0;   // 113
	virtual void Slot114_009A7E52() = 0;   // 114
	virtual bool Slot115_009A7E52(int32_t a, int32_t b, uint32_t *out) = 0;   // 115
	virtual void Slot116_009A7E52() = 0;   // 116
	virtual bool Slot117_009A7E52(cIGZUnknown *obj, int32_t key, int32_t *outA, int32_t *outB) = 0;   // 117
	virtual void Slot118_009A7E52() = 0;   // 118
	virtual bool Slot119_009A7E52(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 119
	virtual cIGZUnknown * GetCellExtraData_009A7E52(int32_t column, int32_t row) = 0;   // 120
	virtual bool Slot121_009A7E52(int32_t key, int32_t value) = 0;   // 121
	virtual int32_t Slot122_009A7E52(int32_t key) = 0;   // 122
	virtual bool Slot123_009A7E52(int32_t key, int32_t value) = 0;   // 123
	virtual int32_t Slot124_009A7E52(int32_t key) = 0;   // 124
	virtual bool SetExtraData_009A7E52(void *data) = 0;   // 125
	virtual void * GetExtraData_009A7E52() = 0;   // 126
	virtual bool GetCellExtraDataObject_009A7E52(int32_t column, int32_t row, uint32_t iid, void **out) = 0;   // 127
	virtual bool Slot128_009A7E52(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 128
	virtual bool GetExtraDataObject_009A7E52(uint32_t iid, void **out) = 0;   // 129
	virtual bool SetExtraDataObject_009A7E52(cIGZUnknown *object) = 0;   // 130
	virtual void Slot131_009A7E52() = 0;   // 131
	virtual void Slot132_009A7E52() = 0;   // 132
	virtual void Slot133_009A7E52() = 0;   // 133
	virtual bool SetOwnerDrawNotification_009A7E52(cIGZUnknown *buffer) = 0;   // 134
	virtual bool GetBufferToDrawTo_009A7E52(cIGZBuffer **buffer, cRZRect *rect) = 0;   // 135
	virtual bool SetScrollBarImageVertical_009A7E52(cIGZUnknown *image, const cRZRect *area) = 0;   // 136
	virtual bool SetScrollBarImageHorizontal_009A7E52(cIGZUnknown *image, const cRZRect *area) = 0;   // 137
	virtual bool SetSoundID_009A7E52(int32_t index, uint32_t soundID) = 0;   // 138
	virtual bool MakeDropDown_009A7E52() = 0;   // 139
	virtual bool GetMatrixData_009A7E52(void **matrix) = 0;   // 140
	virtual bool Slot141_009A7E52(int32_t index) = 0;   // 141
};

class cGZWinGrid_009A7E52 : public cIGZWinGrid_009A7E52, public cGZWin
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
	virtual ~cGZWinGrid_009A7E52();
	virtual bool Init();   // 3
	virtual void Slot04();   // 4
	virtual cIGZWin * AsIGZWin();   // 5
	virtual bool Slot06();   // 6
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 7
	virtual bool GetGridArea_009A7E52(cRZRect *out);   // 8
	virtual bool GetCellArea_009A7E52(cRZRect *out);   // 9
	virtual void SetFlag(uint32_t flag);   // 10
	virtual void SetFlags_009A7E52(uint32_t flags);   // 11
	virtual void ClearFlag_009A7E52(uint32_t flag);   // 12
	virtual bool IsFlagSet_009A7E52(uint32_t flag);   // 13
	virtual uint32_t GetFlags_009A7E52();   // 14
	virtual void SetDefaultFont_009A7E52(cIGZFont *font);   // 15
	virtual cIGZFont * GetDefaultFont_009A7E52();   // 16
	virtual bool SetDefaultFontColor_009A7E52(uint32_t color, uint32_t index);   // 17
	virtual bool GetDefaultFontColor_009A7E52(uint32_t *color, uint32_t index);   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count);   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count);   // 20
	virtual bool SetDefaultTextWrapping_009A7E52(bool wrap);   // 21
	virtual bool GetDefaultTextWrapping_009A7E52();   // 22
	virtual bool GetGutters_009A7E52(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 23
	virtual bool SetGutters_009A7E52(int32_t a, int32_t b, int32_t c, int32_t d);   // 24
	virtual bool GetCellGutters_009A7E52(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 25
	virtual bool SetCellGutters_009A7E52(int32_t a, int32_t b, int32_t c, int32_t d);   // 26
	virtual void SetOutlineUse_009A7E52(bool use, uint32_t color);   // 27
	virtual void Slot28();   // 28
	virtual int32_t PauseRecalculations_009A7E52(bool pause);   // 29
	virtual bool Slot30_009A7E52(int32_t columns, int32_t selectionRule, bool flag);   // 30
	virtual bool ScrollCellsVertically_009A7E52(int32_t amount);   // 31
	virtual bool ScrollCellsHorizontally_009A7E52(int32_t amount);   // 32
	virtual bool ScrollPagesVertically_009A7E52(int32_t pages);   // 33
	virtual bool ScrollPagesHorizontally_009A7E52(int32_t pages);   // 34
	virtual bool ScrollToColumn_009A7E52(int32_t x);   // 35
	virtual bool ScrollToRow_009A7E52(int32_t y);   // 36
	virtual bool ScrollToCell_009A7E52(int32_t column, int32_t row);   // 37
	virtual bool GetSelectionRules_009A7E52(int32_t *a, int32_t *b);   // 38
	virtual bool SetSelectionRules_009A7E52(int32_t a, int32_t b);   // 39
	virtual uint32_t GetSelectionCount_009A7E52();   // 40
	virtual bool Slot41_009A7E52(int32_t *cells, int32_t *count);   // 41
	virtual bool Slot42_009A7E52(int32_t *column, int32_t *row);   // 42
	virtual bool Slot43_009A7E52(int32_t a, int32_t b);   // 43
	virtual bool Slot44_009A7E52(int32_t a, int32_t b, int32_t c);   // 44
	virtual bool Slot45_009A7E52(int32_t a, int32_t b);   // 45
	virtual bool Slot46();   // 46
	virtual bool EnableFixedRanges_009A7E52(bool columns, bool rows);   // 47
	virtual bool SetCellLimits_009A7E52(int32_t columns, int32_t rows);   // 48
	virtual bool GetCellLimits_009A7E52(int32_t *columns, int32_t *rows);   // 49
	virtual bool Slot50(cRZRect *out);   // 50
	virtual bool GetCellVisibleRange_009A7E52(cRZRect *range);   // 51
	virtual bool IsColumnWithinBounds_009A7E52(int32_t column);   // 52
	virtual bool IsRowWithinBounds_009A7E52(int32_t row);   // 53
	virtual bool IsCellWithinBounds_009A7E52(int32_t column, int32_t row);   // 54
	virtual bool GetMostRecentlyAddedCell_009A7E52(int32_t *column, int32_t *row);   // 55
	virtual bool SetBackgroundColor_009A7E52(uint32_t color);   // 56
	virtual bool SetBackgroundBitmap_009A7E52(cIGZUnknown *bitmap);   // 57
	virtual bool SetGridColors_009A7E52(uint32_t a, uint32_t b);   // 58
	virtual void Slot59_009A7E52();   // 59
	virtual bool SetDefaultTextAlignment_009A7E52(int32_t alignment);   // 60
	virtual bool Slot61_009A7E52(int32_t first, int32_t count, bool value);   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value);   // 62
	virtual void Slot63();   // 63
	virtual void SetDefaultColumnWidth_009A7E52(int32_t width);   // 64
	virtual bool Slot65_009A7E52(int32_t first, int32_t count, int32_t value);   // 65
	virtual void SetDefaultRowHeight_009A7E52(int32_t height);   // 66
	virtual bool Slot67_009A7E52(int32_t first, int32_t count, int32_t value);   // 67
	virtual void Slot68_009A7E52();   // 68
	virtual void Slot69_009A7E52();   // 69
	virtual int32_t GetColumnWidth_009A7E52(int32_t first, int32_t count);   // 70
	virtual int32_t GetRowHeight_009A7E52(int32_t first, int32_t count);   // 71
	virtual bool Slot72_009A7E52(int32_t index, cRZRect *out);   // 72
	virtual bool Slot73_009A7E52(int32_t index, cRZRect *out);   // 73
	virtual bool EnableHeaders_009A7E52(bool columns, bool rows);   // 74
	virtual bool GetHeaderSizes_009A7E52(int32_t *a, int32_t *b);   // 75
	virtual bool SetHeaderSizes_009A7E52(int32_t a, int32_t b);   // 76
	virtual bool SetHeadingFormat_009A7E52(const cCellFormat_009A7E52 *format);   // 77
	virtual bool GetColumnHeading_009A7E52(int32_t index, cIGZString *out);   // 78
	virtual bool SetColumnHeading_009A7E52(int32_t index, cIGZString *text);   // 79
	virtual bool GetRowHeading_009A7E52(int32_t index, cIGZString *out);   // 80
	virtual bool SetRowHeading_009A7E52(int32_t index, cIGZString *text);   // 81
	virtual bool ClearAllRowHeadings_009A7E52();   // 82
	virtual bool ClearAllColumnHeadings_009A7E52();   // 83
	virtual bool Slot84_009A7E52(int32_t a, int32_t b, struct cGridFormatBase_009A7E52 *out);   // 84
	virtual void Slot85_009A7E52();   // 85
	virtual void Slot86_009A7E52();   // 86
	virtual bool Slot87_009A7E52(int32_t a, int32_t b);   // 87
	virtual bool Slot88_009A7E52(int32_t a, int32_t b);   // 88
	virtual bool Slot89_009A7E52(int32_t a, int32_t b, int32_t c);   // 89
	virtual void Slot90_009A7E52();   // 90
	virtual void Slot91_009A7E52();   // 91
	virtual void Slot92_009A7E52();   // 92
	virtual void Slot93_009A7E52();   // 93
	virtual void Slot94_009A7E52();   // 94
	virtual bool Slot95_009A7E52(int32_t a, int32_t b, uint32_t *out);   // 95
	virtual bool Slot96_009A7E52(int32_t a, int32_t b);   // 96
	virtual bool Slot97_009A7E52(int32_t x, int32_t y, int32_t w, int32_t h);   // 97
	virtual bool Slot98_009A7E52();   // 98
	virtual void Slot99_009A7E52();   // 99
	virtual void Slot100();   // 100
	virtual void Slot101_009A7E52();   // 101
	virtual void Slot102_009A7E52();   // 102
	virtual void Slot103_009A7E52();   // 103
	virtual bool IsCellVisible_009A7E52(int32_t column, int32_t row);   // 104
	virtual bool MakeCellVisible_009A7E52(int32_t column, int32_t row);   // 105
	virtual bool Slot106_009A7E52(int32_t a, int32_t b, cRZRect *out);   // 106
	virtual bool GetFirstVisibleCell_009A7E52(int32_t *column, int32_t *row);   // 107
	virtual bool SetFirstVisibleCell_009A7E52(int32_t column, int32_t row);   // 108
	virtual bool GetVisibleColumnAndRowCount_009A7E52(float *columns, float *rows);   // 109
	virtual void Slot110_009A7E52();   // 110
	virtual bool Slot111_009A7E52(int32_t a, int32_t b, cIGZString *out);   // 111
	virtual void Slot112_009A7E52();   // 112
	virtual bool Slot113_009A7E52(int32_t a, int32_t b, uint32_t *out);   // 113
	virtual void Slot114_009A7E52();   // 114
	virtual bool Slot115_009A7E52(int32_t a, int32_t b, uint32_t *out);   // 115
	virtual void Slot116_009A7E52();   // 116
	virtual bool Slot117_009A7E52(cIGZUnknown *obj, int32_t key, int32_t *outA, int32_t *outB);   // 117
	virtual void Slot118_009A7E52();   // 118
	virtual bool Slot119_009A7E52(int32_t a, int32_t b, cIGZUnknown *object);   // 119
	virtual cIGZUnknown * GetCellExtraData_009A7E52(int32_t column, int32_t row);   // 120
	virtual bool Slot121_009A7E52(int32_t key, int32_t value);   // 121
	virtual int32_t Slot122_009A7E52(int32_t key);   // 122
	virtual bool Slot123_009A7E52(int32_t key, int32_t value);   // 123
	virtual int32_t Slot124_009A7E52(int32_t key);   // 124
	virtual bool SetExtraData_009A7E52(void *data);   // 125
	virtual void * GetExtraData_009A7E52();   // 126
	virtual bool GetCellExtraDataObject_009A7E52(int32_t column, int32_t row, uint32_t iid, void **out);   // 127
	virtual bool Slot128_009A7E52(int32_t a, int32_t b, cIGZUnknown *object);   // 128
	virtual bool GetExtraDataObject_009A7E52(uint32_t iid, void **out);   // 129
	virtual bool SetExtraDataObject_009A7E52(cIGZUnknown *object);   // 130
	virtual void Slot131_009A7E52();   // 131
	virtual void Slot132_009A7E52();   // 132
	virtual void Slot133_009A7E52();   // 133
	virtual bool SetOwnerDrawNotification_009A7E52(cIGZUnknown *buffer);   // 134
	virtual bool GetBufferToDrawTo_009A7E52(cIGZBuffer **buffer, cRZRect *rect);   // 135
	virtual bool SetScrollBarImageVertical_009A7E52(cIGZUnknown *image, const cRZRect *area);   // 136
	virtual bool SetScrollBarImageHorizontal_009A7E52(cIGZUnknown *image, const cRZRect *area);   // 137
	virtual bool SetSoundID_009A7E52(int32_t index, uint32_t soundID);   // 138
	virtual bool MakeDropDown_009A7E52();   // 139
	virtual bool GetMatrixData_009A7E52(void **matrix);   // 140
	virtual bool Slot141_009A7E52(int32_t index);   // 141
	void Method9A5CEE_009A7E52();   // 0x009A5CEE
	bool Method9A7178_009A7E52(bool vertical, bool horizontal);   // 0x009A7178
	void Method9AAB01_009A7E52(int32_t a, int32_t b, void *p, int32_t flag);   // 0x009AAB01
	void Method9AEE63_009A7E52();   // 0x009AEE63
	int32_t Method9AD684_009A7E52(int32_t index);   // 0x009AD684
	int32_t Method9AE387_009A7E52(int32_t index);   // 0x009AE387
	void Finalize_009A7E52();   // 0x009A5CD7
	void Method9A60BB_009A7E52(struct cGridCellPaint_009A7E52 *p);   // 0x009A60BB
	void DrawCell(struct cGridCellPaint_009A7E52 *p);   // 0x009A7E52
	void GetCellMetrics_009A7E52(class cIGZCellTarget_009A7E52 *target, struct cGridCellRec_009A7E52 *cell, cRZRect *rect, int32_t *vertical, int32_t *colorA, int32_t *colorB);   // 0x009A5FE3, a member that does not use this: the binary keeps this in ecx up to the call
	void PlaceWindowInCell_009A7E52(int32_t column, int32_t row, cIGZWin *win, bool sizeW, bool sizeH);   // 0x009A6C45
	bool Method9A6FD7_009A7E52(bool vertical, bool horizontal);   // 0x009A6FD7
	void Method9ACD43_009A7E52(int32_t first, int32_t count, int32_t value);   // 0x009ACD43
	void Method9ACC5A_009A7E52(int32_t first, int32_t count, int32_t value);   // 0x009ACC5A
	int32_t Method9AD6FA_009A7E52(int32_t a, int32_t b, struct cGridCellEntry_009A7E52 *e);   // 0x009AD6FA
	void RequestRedraw_009A7E52();   // 0x009A5FAA
	void ScrollPageVertically_009A7E52(bool backward);   // 0x009A5F23
	void ScrollPageHorizontally_009A7E52(bool backward);   // 0x009A5F48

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
	int32_t gridOffsetX;   // +0x154
	int32_t gridOffsetY;   // +0x158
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
	cCellFormat_009A7E52 cellFormat;   // +0x2C0
};
#pragma code_seg()

// (helpers the slots below only call: the maps inside the grid, at offsets of
// its object; each is a plain member function of the original)
struct cGridCellMap_009A7E52
{
	bool Lookup(int32_t a, int32_t b, void *out);   // 0x009A9BD7
	int32_t Method9A9B9E_009A7E52(int32_t index);   // 0x009A9B9E
	int32_t Method9A92DB_009A7E52(int32_t lo, int32_t hi, int32_t a, int32_t b, void *buffer);   // 0x009A92DB
	int32_t Method9A9B7D_009A7E52(int32_t index);   // 0x009A9B7D
	bool Insert(int32_t a, int32_t b, void *format, int32_t flag);   // 0x009AC02F
	bool InsertEntry_009A7E52(int32_t a, int32_t b, struct cGridCellEntry_009A7E52 **entry, int32_t flag);   // 0x009AC157
	bool Method9AB6B4_009A7E52(int32_t a, int32_t b, void *out);   // 0x009AB6B4
	int32_t Method9A91D4_009A7E52(int32_t *p);   // 0x009A91D4
	int32_t Method9A917D_009A7E52(int32_t *p);   // 0x009A917D
	int32_t Method9A9225_009A7E52(int32_t *p);   // 0x009A9225
	int32_t Method9A91A6_009A7E52(int32_t *p);   // 0x009A91A6
};
struct cGridHeadingMap_009A7E52
{
	cIGZString *Lookup(int32_t *key);   // 0x00671F80
	void Clear();                             // 0x0066F8A0
};
struct cGridIndexMap_009A7E52
{
	int32_t &Lookup(int32_t *key);   // 0x0096A7B0
};
struct cGridCellEntry_009A7E52
{
	int32_t type;
	int32_t pad4[2];
	uint32_t value;
	uint32_t pad10;
	cIGZUnknown *extra;
};
struct cGridListNode_009A7E52
{
	cGridListNode_009A7E52 *next;
};

#define GRID_AT(type, offset) (reinterpret_cast<type *>(reinterpret_cast<char *>(this) + (offset)))


// (the format of one grid row/column/cell: 0x28 bytes, constructor 0x009A5BF2
// for the 0x24-byte base, 0x009A5C36 for this one)
struct cGridFormatBase_009A7E52
{
	__declspec(noinline) cGridFormatBase_009A7E52();   // 0x009A5BF2
	int32_t field0;
	int32_t colors[6];
	uint8_t f1C; bool f1D; uint8_t f1E, f1F;
	int32_t f20;
};
struct cGridFormat_009A7E52 : public cGridFormatBase_009A7E52
{
	cGridFormat_009A7E52();   // 0x009A5C36
	cGridFormat_009A7E52(const cGridFormat_009A7E52 &src);   // 0x009A5C4A
	int16_t w24, w26;
};


// (the surface a cell is measured against: slots 6 and 7 give the two extents)
class cIGZCellTarget_009A7E52 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual int32_t GetExtentA_009A7E52() = 0;   // slot 6
	virtual int32_t GetExtentB_009A7E52() = 0;   // slot 7
};
// (a font that measures a text height from the target's extents: slot 37)
class cIGZMeasureFont_009A7E52 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0; virtual void Unused17() = 0;
	virtual void Unused18() = 0; virtual void Unused19() = 0; virtual void Unused20() = 0;
	virtual void Unused21() = 0; virtual void Unused22() = 0; virtual void Unused23() = 0;
	virtual void Unused24() = 0; virtual void Unused25() = 0; virtual void Unused26() = 0;
	virtual void Unused27() = 0; virtual void Unused28() = 0; virtual void Unused29() = 0;
	virtual void Unused30() = 0; virtual void Unused31() = 0; virtual void Unused32() = 0;
	virtual void Unused33() = 0; virtual void Unused34() = 0; virtual void Unused35() = 0;
	virtual void Unused36() = 0;
	virtual int32_t Measure(int32_t a, int32_t b) = 0;   // slot 37
	virtual void U38_009A7E52() = 0;
	virtual void U39_009A7E52() = 0;
	virtual void U40_009A7E52() = 0;
	virtual int32_t FitText(const char *start, int32_t length, int32_t width, int32_t *lineWidth, int32_t mode) = 0;   // slot 41
	virtual void U42_009A7E52() = 0;
	virtual int32_t MeasureText(const char *start, int32_t length, int32_t width) = 0;   // slot 43
	virtual void U44_009A7E52() = 0; virtual void U45_009A7E52() = 0; virtual void U46_009A7E52() = 0;
	virtual void U47_009A7E52() = 0; virtual void U48_009A7E52() = 0; virtual void U49_009A7E52() = 0;
	virtual void U50_009A7E52() = 0; virtual void U51_009A7E52() = 0;
	virtual void DrawText(class cIGZCellCanvas_009A7E52 *canvas, const cRZRect *rect, const char *text, int32_t length,
		int32_t vertical, int32_t colorA, int32_t colorB, const cRZRect *clip, int32_t flags) = 0;   // slot 52
};
struct cGridCellFormat_009A7E52
{
	cIGZMeasureFont_009A7E52 *font;   // +0x00
	int32_t c4, c8, cC, c10, c14, c18;
	uint8_t f1C, alignV, alignH, f1F;
};
struct cGridCellRec_009A7E52
{
	uint8_t pad[0x20];
	cGridCellFormat_009A7E52 *format;   // +0x20
	uint8_t pad24[4];
	bool flagA;   // +0x28
	bool flagB;   // +0x29
};

#pragma code_seg()

class cIGZCellCanvas_009A7E52 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual bool Begin(uint32_t state) = 0;   // slot 6
	virtual void End(uint32_t state) = 0;   // slot 7
	virtual void Unused08() = 0; virtual void Unused09() = 0; virtual void Unused10() = 0;
	virtual void Unused11() = 0; virtual void Unused12() = 0; virtual void Unused13() = 0;
	virtual void Unused14() = 0; virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual void Unused17() = 0; virtual void Unused18() = 0; virtual void Unused19() = 0;
	virtual void FillRectColor(int32_t color, const cRZRect *rect, int32_t flag) = 0;   // slot 20
	virtual void Unused21() = 0; virtual void Unused22() = 0; virtual void Unused23() = 0;
	virtual void Unused24() = 0; virtual void Unused25() = 0; virtual void Unused26() = 0;
	virtual void Unused27() = 0; virtual void Unused28() = 0;
	virtual void DrawImage(class cIGZCellImage_009A7E52 *image, const cRZRect *source, const cRZRect *dest, const cRZRect *clip) = 0;   // slot 29
};
struct cGridCellPaint_009A7E52
{
	uint8_t pad0[0xC];
	cRZRect *rect;   // +0x0C
	cRZRect *clip;   // +0x10
	cRZRect *bounds;   // +0x14
	cIGZCellCanvas_009A7E52 *canvas;   // +0x18
	uint8_t pad1C[4];
	cGridCellFormat_009A7E52 *format;   // +0x20
	cGridCellEntry_009A7E52 *item;   // +0x24
	bool flagA;   // +0x28
};

#pragma code_seg()

class cIGZScrollImage_009A7E52 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void *GetRect() = 0;   // slot 12
};
class cIGZScrollBarB_009A7E52 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual void SetImage_009A7E52(void *area, cIGZUnknown *image, int32_t flag) = 0;   // slot 17
};
// (the framework service at 0x00913C72 seen through its control factory, slot 17)
class cIGZCtlFactory_009A7E52 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual cIGZUnknown *CreateControl_009A7E52(uint32_t clsid, int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // slot 17
};
cIGZCtlFactory_009A7E52 *RZGetCtlFactory_009A7E52();   // 0x00913C72

#pragma code_seg()

// (the pool the grid's cell entries come from: seven words each)
struct cGridEntryPool_009A7E52
{
	void *Allocate();   // 0x005A6290
};
extern cGridEntryPool_009A7E52 gGridEntryPool_009A7E52;   // 0x00B17C0C
struct cGridNewEntry_009A7E52
{
	cGridNewEntry_009A7E52() { w0 = 0; w1 = 0; w2 = 0; w3 = 0; w4 = 0; extra = 0; w6 = 0; }
	static void *operator new(size_t) { return gGridEntryPool_009A7E52.Allocate(); }
	int32_t w0, w1, w2, w3, w4;
	cIGZUnknown *extra;
	int32_t w6;
};

#pragma code_seg()

// (a cell's text: a record with the characters from +4 to +8)
struct cGridTextRange_009A7E52
{
	int32_t pad0;
	const char *start;
	const char *finish;
	uint32_t Length() const { return finish - start; }
};
struct cGridTextRange2_009A7E52
{
	int32_t pad0;
	const char *start;
};
// (an object that can copy its text out: slot 45)
class cIGZTextSource_009A7E52 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0; virtual void Unused17() = 0;
	virtual void Unused18() = 0; virtual void Unused19() = 0; virtual void Unused20() = 0;
	virtual void Unused21() = 0; virtual void Unused22() = 0; virtual void Unused23() = 0;
	virtual void Unused24() = 0; virtual void Unused25() = 0; virtual void Unused26() = 0;
	virtual void Unused27() = 0; virtual void Unused28() = 0; virtual void Unused29() = 0;
	virtual void Unused30() = 0; virtual void Unused31() = 0; virtual void Unused32() = 0;
	virtual void Unused33() = 0; virtual void Unused34() = 0; virtual void Unused35() = 0;
	virtual void Unused36() = 0; virtual void Unused37() = 0; virtual void Unused38() = 0;
	virtual void Unused39() = 0; virtual void Unused40() = 0; virtual void Unused41() = 0;
	virtual void Unused42() = 0; virtual void Unused43() = 0; virtual void Unused44() = 0;
	virtual void GetText_009A7E52(cIGZString *out) = 0;   // slot 45
};

#pragma code_seg()

struct cGridCellRef_009A7E52
{
	int32_t a, b, c;
};

#pragma code_seg()

// (cell contents measured by slot 10 and slot 42)
class cIGZCellSizeA_009A7E52 : public cIGZUnknown
{
public:
	virtual void S03() = 0;
	virtual void S04() = 0;
	virtual void S05_009A7E52() = 0;
	virtual void S06_009A7E52() = 0;
	virtual void S07_009A7E52() = 0;
	virtual void S08() = 0;
	virtual void S09_009A7E52() = 0;
	virtual int32_t GetSize_009A7E52() = 0;   // slot 10
};
class cIGZCellSizeB_009A7E52 : public cIGZUnknown
{
public:
	virtual void S03() = 0;
	virtual void S04() = 0;
	virtual void S05_009A7E52() = 0;
	virtual void S06_009A7E52() = 0;
	virtual void S07_009A7E52() = 0;
	virtual void S08() = 0;
	virtual void S09_009A7E52() = 0;
	virtual void S10_009A7E52() = 0;
	virtual void S11_009A7E52() = 0;
	virtual void S12() = 0;
	virtual void S13_009A7E52() = 0;
	virtual void S14_009A7E52() = 0;
	virtual void S15_009A7E52() = 0;
	virtual void S16() = 0;
	virtual void S17_009A7E52() = 0;
	virtual void S18() = 0;
	virtual void S19() = 0;
	virtual void S20() = 0;
	virtual void S21() = 0;
	virtual void S22() = 0;
	virtual void S23() = 0;
	virtual void S24() = 0;
	virtual void S25() = 0;
	virtual void S26() = 0;
	virtual void S27() = 0;
	virtual void S28() = 0;
	virtual void S29() = 0;
	virtual void S30_009A7E52() = 0;
	virtual void S31_009A7E52() = 0;
	virtual void S32() = 0;
	virtual void S33() = 0;
	virtual void S34() = 0;
	virtual void S35() = 0;
	virtual void S36() = 0;
	virtual void S37_009A7E52() = 0;
	virtual void S38() = 0;
	virtual void S39_009A7E52() = 0;
	virtual void S40() = 0;
	virtual void S41_009A7E52() = 0;
	virtual int32_t GetSize_009A7E52() = 0;   // slot 42
};

#pragma code_seg()

// (a node of the tree at +0x22C: key, two values, an object with a numeric ID in slot 63)
class cIGZKeyed_009A7E52 : public cIGZUnknown
{
public:
	virtual void K03_009A7E52() = 0;
	virtual void K04_009A7E52() = 0;
	virtual void K05_009A7E52() = 0;
	virtual void K06_009A7E52() = 0;
	virtual void K07_009A7E52() = 0;
	virtual void K08_009A7E52() = 0;
	virtual void K09_009A7E52() = 0;
	virtual void K10_009A7E52() = 0;
	virtual void K11_009A7E52() = 0;
	virtual void K12_009A7E52() = 0;
	virtual void K13_009A7E52() = 0;
	virtual void K14_009A7E52() = 0;
	virtual void K15_009A7E52() = 0;
	virtual void K16_009A7E52() = 0;
	virtual void K17_009A7E52() = 0;
	virtual void K18_009A7E52() = 0;
	virtual void K19_009A7E52() = 0;
	virtual void K20_009A7E52() = 0;
	virtual void K21_009A7E52() = 0;
	virtual void K22_009A7E52() = 0;
	virtual void K23_009A7E52() = 0;
	virtual void K24_009A7E52() = 0;
	virtual void K25_009A7E52() = 0;
	virtual void K26_009A7E52() = 0;
	virtual void K27_009A7E52() = 0;
	virtual void K28_009A7E52() = 0;
	virtual void K29_009A7E52() = 0;
	virtual void K30_009A7E52() = 0;
	virtual void K31_009A7E52() = 0;
	virtual void K32_009A7E52() = 0;
	virtual void K33_009A7E52() = 0;
	virtual void K34_009A7E52() = 0;
	virtual void K35_009A7E52() = 0;
	virtual void K36_009A7E52() = 0;
	virtual void K37_009A7E52() = 0;
	virtual void K38_009A7E52() = 0;
	virtual void K39_009A7E52() = 0;
	virtual void K40_009A7E52() = 0;
	virtual void K41_009A7E52() = 0;
	virtual void K42_009A7E52() = 0;
	virtual void K43_009A7E52() = 0;
	virtual void K44_009A7E52() = 0;
	virtual void K45_009A7E52() = 0;
	virtual void K46_009A7E52() = 0;
	virtual void K47_009A7E52() = 0;
	virtual void K48_009A7E52() = 0;
	virtual void K49_009A7E52() = 0;
	virtual void K50_009A7E52() = 0;
	virtual void K51_009A7E52() = 0;
	virtual void K52_009A7E52() = 0;
	virtual void K53_009A7E52() = 0;
	virtual void K54_009A7E52() = 0;
	virtual void K55_009A7E52() = 0;
	virtual void K56_009A7E52() = 0;
	virtual void K57_009A7E52() = 0;
	virtual void K58_009A7E52() = 0;
	virtual void K59_009A7E52() = 0;
	virtual void K60_009A7E52() = 0;
	virtual void K61_009A7E52() = 0;
	virtual void K62_009A7E52() = 0;
	virtual int32_t GetKey_009A7E52() = 0;   // slot 63
};
struct cGridKeyNode_009A7E52
{
	int32_t color;   // +0x00
	cGridKeyNode_009A7E52 *parent;
	cGridKeyNode_009A7E52 *left;
	cGridKeyNode_009A7E52 *right;
	int32_t key;   // +0x10
	int32_t valueA;   // +0x14
	int32_t valueB;   // +0x18
	cIGZKeyed_009A7E52 *object;   // +0x1C
	static cGridKeyNode_009A7E52 *Increment_009A7E52(cGridKeyNode_009A7E52 *node);   // 0x0040D4C0
};

#pragma code_seg()

// (an image cell's picture: slot 11 gives its rectangle)
class cIGZCellImage_009A7E52 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0;
	virtual void GetRect(cRZRect *rect) = 0;   // slot 11
};
// (a text cell's string: a cRZString)
class cGridCellText_009A7E52 : public cIGZString, public std::string
{
	uint32_t refCount;   // +0x10
};

enum { kGridNoColor = 0x40000000 };


#pragma code_seg(".text$009A7E52")
// Fills the background of a cell and draws its item: an image (type 4) or a text (type 2).
void cGZWinGrid_009A7E52::DrawCell(cGridCellPaint_009A7E52 *p)
{
	cRZRect rect = *p->rect;
	if ((flags & 0x20) && gridColorA != kGridNoColor)
		rect.left += gridOffsetX;
	if ((flags & 0x40) && gridColorB != kGridNoColor)
		rect.top += gridOffsetY;
	cRZRect clip = rect;
	if (p->clip)
		clip.Intersect(clip, *p->clip);
	if (!(flags & 0x20000))
	{
		if (p->flagA)
		{
			if (p->format->c18 != kGridNoColor && p->canvas->Begin(0x8001))
			{
				p->canvas->FillRectColor(p->format->c18, &clip, 0);
				p->canvas->End(0x8001);
			}
		}
		else
		{
			if (p->format->c8 != kGridNoColor && p->canvas->Begin(0x8001))
			{
				p->canvas->FillRectColor(p->format->c8, &clip, 0);
				p->canvas->End(0x8001);
			}
		}
	}
	rect.left += cellGutters[0];
	rect.top += cellGutters[1];
	rect.right -= cellGutters[2];
	rect.bottom -= cellGutters[3];
	cGridCellEntry_009A7E52 *item = p->item;
	if (!item)
		return;
	switch (item->type)
	{
	case 1:
		return;
	case 4:
	{
		cIGZCellImage_009A7E52 *image = reinterpret_cast<cIGZCellImage_009A7E52 *>(item->value);
		if (image)
		{
			cRZRect dest = rect;
			cRZRect source;
			image->GetRect(&source);
			dest.right = dest.left + source.Width();
			dest.bottom = dest.top + source.Height();
			if (p->format->alignV == 3)
			{
				dest.left = rect.left + rect.Width() / 2 - source.Width() / 2;
				dest.right = dest.left + source.Width();
			}
			else if (p->format->alignV == 4)
			{
				dest.right = rect.right;
				dest.left = dest.right - source.Width();
			}
			if (p->format->alignH == 6)
			{
				dest.top = rect.top + rect.Height() / 2 - source.Height() / 2;
				dest.bottom = dest.top + source.Height();
			}
			else if (p->format->alignH == 7)
			{
				dest.bottom = rect.bottom;
				dest.top = dest.bottom - source.Height();
			}
			if (flags & 0x20000)
				clip.right = p->bounds->right;
			if (p->canvas->Begin(0x8010))
			{
				p->canvas->DrawImage(image, &source, &dest, &clip);
				p->canvas->End(0x8010);
			}
		}
		break;
	}
	case 2:
	{
		cGridCellText_009A7E52 *text = reinterpret_cast<cGridCellText_009A7E52 *>(item->value);
		if (text)
		{
			cIGZMeasureFont_009A7E52 *font = p->format->font;
			int32_t vertical, colorA, colorB;
			GetCellMetrics_009A7E52(reinterpret_cast<cIGZCellTarget_009A7E52 *>(text), reinterpret_cast<cGridCellRec_009A7E52 *>(p), &rect, &vertical, &colorA, &colorB);
			if (flags & 0x20000)
			{
				rect.right = p->bounds->right;
				clip.right = p->bounds->right;
			}
			if (colorB != kGridNoColor && (flags & 0x80000))
			{
				const char *pos = text->c_str();
				const char *end = pos + text->size();
				while (pos < end)
				{
					int32_t lineWidth;
					pos += font->FitText(pos, end - pos, rect.right - rect.left, &lineWidth, 2);
					cRZRect line;
					line.left = rect.left;
					line.top = rect.top;
					line.right = rect.left + lineWidth;
					line.bottom = rect.bottom;
					member6C->SetColor(ConvertNativeToPackedRGB(colorB));
					member6C->Fill(line);
				}
			}
			font->DrawText(p->canvas, &rect, text->c_str(), text->size(), vertical, colorA, colorB, &clip, 0);
		}
		break;
	}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
