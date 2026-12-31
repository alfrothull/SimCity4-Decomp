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

// ---- cGZWinGrid_009AE48F (name from the Mac build symbols; interface ID 0xDAA6B9BE =
// cIGZWinGrid_009AE48F): a scrollable table of cells. Like cGZWinBtn the interface is the
// FIRST base (cIGZWinGrid_009AE48F at +0, cGZWin at +4, own members from +0xDC). cGZWin
// overrides are compiled with `this` at +4. Interface slots are numbered; the
// ones the code makes clear carry the Mac symbol names (inferred).

class cIGZCtlA_009AE48F : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};

// (the nine-word cell format a grid keeps as its default: the font first)
struct cCellFormat_009AE48F
{
	cIGZUnknown *font;
	uint32_t rest[8];
};

class __declspec(novtable) cIGZWinGrid_009AE48F : public cIGZUnknown
{
public:
	virtual bool Initialize() = 0;   // 3
	virtual void Slot04() = 0;   // 4
	virtual cIGZWin * AsIGZWin() = 0;   // 5
	virtual bool Slot06() = 0;   // 6
	virtual void SetGridArea_009AE48F(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;   // 7
	virtual bool GetGridArea_009AE48F(cRZRect *out) = 0;   // 8
	virtual bool GetCellArea_009AE48F(cRZRect *out) = 0;   // 9
	virtual void SetFlagBits_009AE48F(uint32_t flag) = 0;   // 10
	virtual void SetFlags_009AE48F(uint32_t flags) = 0;   // 11
	virtual void ClearFlag_009AE48F(uint32_t flag) = 0;   // 12
	virtual bool IsFlagSet_009AE48F(uint32_t flag) = 0;   // 13
	virtual uint32_t GetFlags_009AE48F() = 0;   // 14
	virtual void SetDefaultFont_009AE48F(cIGZFont *font) = 0;   // 15
	virtual cIGZFont * GetDefaultFont_009AE48F() = 0;   // 16
	virtual bool SetDefaultFontColor_009AE48F(uint32_t color, uint32_t index) = 0;   // 17
	virtual bool GetDefaultFontColor_009AE48F(uint32_t *color, uint32_t index) = 0;   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 20
	virtual bool SetDefaultTextWrapping_009AE48F(bool wrap) = 0;   // 21
	virtual bool GetDefaultTextWrapping_009AE48F() = 0;   // 22
	virtual bool GetGutters_009AE48F(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 23
	virtual bool SetGutters_009AE48F(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 24
	virtual bool GetCellGutters_009AE48F(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 25
	virtual bool SetCellGutters_009AE48F(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 26
	virtual void SetOutlineUse_009AE48F(bool use, uint32_t color) = 0;   // 27
	virtual void Slot28() = 0;   // 28
	virtual int32_t PauseRecalculations_009AE48F(bool pause) = 0;   // 29
	virtual bool Slot30_009AE48F(int32_t columns, int32_t selectionRule, bool flag) = 0;   // 30
	virtual bool ScrollCellsVertically(int32_t amount) = 0;   // 31
	virtual bool ScrollCellsHorizontally_009AE48F(int32_t amount) = 0;   // 32
	virtual bool ScrollPagesVertically_009AE48F(int32_t pages) = 0;   // 33
	virtual bool ScrollPagesHorizontally_009AE48F(int32_t pages) = 0;   // 34
	virtual bool ScrollToColumn_009AE48F(int32_t x) = 0;   // 35
	virtual bool ScrollToRow_009AE48F(int32_t y) = 0;   // 36
	virtual bool ScrollToCell_009AE48F(int32_t column, int32_t row) = 0;   // 37
	virtual bool GetSelectionRules_009AE48F(int32_t *a, int32_t *b) = 0;   // 38
	virtual bool SetSelectionRules_009AE48F(int32_t a, int32_t b) = 0;   // 39
	virtual uint32_t GetSelectionCount_009AE48F() = 0;   // 40
	virtual bool Slot41_009AE48F(int32_t *cells, int32_t *count) = 0;   // 41
	virtual bool Slot42_009AE48F(int32_t *column, int32_t *row) = 0;   // 42
	virtual bool Slot43_009AE48F(int32_t a, int32_t b) = 0;   // 43
	virtual bool Slot44_009AE48F(int32_t a, int32_t b, int32_t c) = 0;   // 44
	virtual bool Slot45_009AE48F(int32_t a, int32_t b) = 0;   // 45
	virtual bool Slot46() = 0;   // 46
	virtual bool EnableFixedRanges_009AE48F(bool columns, bool rows) = 0;   // 47
	virtual bool SetCellLimits_009AE48F(int32_t columns, int32_t rows) = 0;   // 48
	virtual bool GetCellLimits_009AE48F(int32_t *columns, int32_t *rows) = 0;   // 49
	virtual bool Slot50(cRZRect *out) = 0;   // 50
	virtual bool GetCellVisibleRange_009AE48F(cRZRect *range) = 0;   // 51
	virtual bool IsColumnWithinBounds_009AE48F(int32_t column) = 0;   // 52
	virtual bool IsRowWithinBounds_009AE48F(int32_t row) = 0;   // 53
	virtual bool IsCellWithinBounds_009AE48F(int32_t column, int32_t row) = 0;   // 54
	virtual bool GetMostRecentlyAddedCell_009AE48F(int32_t *column, int32_t *row) = 0;   // 55
	virtual bool SetBackgroundColor_009AE48F(uint32_t color) = 0;   // 56
	virtual bool SetBackgroundBitmap_009AE48F(cIGZUnknown *bitmap) = 0;   // 57
	virtual bool SetGridColors_009AE48F(uint32_t a, uint32_t b) = 0;   // 58
	virtual void Slot59_009AE48F() = 0;   // 59
	virtual bool SetDefaultTextAlignment_009AE48F(int32_t alignment) = 0;   // 60
	virtual bool Slot61_009AE48F(int32_t first, int32_t count, bool value) = 0;   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value) = 0;   // 62
	virtual void Slot63() = 0;   // 63
	virtual void SetDefaultColumnWidth_009AE48F(int32_t width) = 0;   // 64
	virtual bool Slot65_009AE48F(int32_t first, int32_t count, int32_t value) = 0;   // 65
	virtual void SetDefaultRowHeight_009AE48F(int32_t height) = 0;   // 66
	virtual bool Slot67_009AE48F(int32_t first, int32_t count, int32_t value) = 0;   // 67
	virtual void Slot68_009AE48F() = 0;   // 68
	virtual void Slot69_009AE48F() = 0;   // 69
	virtual int32_t GetColumnWidth_009AE48F(int32_t first, int32_t count) = 0;   // 70
	virtual int32_t GetRowHeight_009AE48F(int32_t first, int32_t count) = 0;   // 71
	virtual bool Slot72_009AE48F(int32_t index, cRZRect *out) = 0;   // 72
	virtual bool Slot73_009AE48F(int32_t index, cRZRect *out) = 0;   // 73
	virtual bool EnableHeaders_009AE48F(bool columns, bool rows) = 0;   // 74
	virtual bool GetHeaderSizes_009AE48F(int32_t *a, int32_t *b) = 0;   // 75
	virtual bool SetHeaderSizes_009AE48F(int32_t a, int32_t b) = 0;   // 76
	virtual bool SetHeadingFormat_009AE48F(const cCellFormat_009AE48F *format) = 0;   // 77
	virtual bool GetColumnHeading_009AE48F(int32_t index, cIGZString *out) = 0;   // 78
	virtual bool SetColumnHeading_009AE48F(int32_t index, cIGZString *text) = 0;   // 79
	virtual bool GetRowHeading_009AE48F(int32_t index, cIGZString *out) = 0;   // 80
	virtual bool SetRowHeading_009AE48F(int32_t index, cIGZString *text) = 0;   // 81
	virtual bool ClearAllRowHeadings_009AE48F() = 0;   // 82
	virtual bool ClearAllColumnHeadings_009AE48F() = 0;   // 83
	virtual bool Slot84_009AE48F(int32_t a, int32_t b, struct cGridFormatBase_009AE48F *out) = 0;   // 84
	virtual void Slot85_009AE48F() = 0;   // 85
	virtual void Slot86_009AE48F() = 0;   // 86
	virtual bool Slot87_009AE48F(int32_t a, int32_t b) = 0;   // 87
	virtual bool Slot88_009AE48F(int32_t a, int32_t b) = 0;   // 88
	virtual bool Slot89_009AE48F(int32_t a, int32_t b, int32_t c) = 0;   // 89
	virtual void Slot90_009AE48F() = 0;   // 90
	virtual void Slot91_009AE48F() = 0;   // 91
	virtual void Slot92_009AE48F() = 0;   // 92
	virtual void Slot93_009AE48F() = 0;   // 93
	virtual void Slot94_009AE48F() = 0;   // 94
	virtual bool Slot95_009AE48F(int32_t a, int32_t b, uint32_t *out) = 0;   // 95
	virtual bool Slot96_009AE48F(int32_t a, int32_t b) = 0;   // 96
	virtual bool Slot97_009AE48F(int32_t x, int32_t y, int32_t w, int32_t h) = 0;   // 97
	virtual bool Slot98_009AE48F() = 0;   // 98
	virtual void Slot99_009AE48F() = 0;   // 99
	virtual void Slot100() = 0;   // 100
	virtual void Slot101_009AE48F() = 0;   // 101
	virtual void Slot102_009AE48F() = 0;   // 102
	virtual void Slot103_009AE48F() = 0;   // 103
	virtual bool IsCellVisible_009AE48F(int32_t column, int32_t row) = 0;   // 104
	virtual bool MakeCellVisible_009AE48F(int32_t column, int32_t row) = 0;   // 105
	virtual bool Slot106_009AE48F(int32_t a, int32_t b, cRZRect *out) = 0;   // 106
	virtual bool GetFirstVisibleCell_009AE48F(int32_t *column, int32_t *row) = 0;   // 107
	virtual bool SetFirstVisibleCell_009AE48F(int32_t column, int32_t row) = 0;   // 108
	virtual bool GetVisibleColumnAndRowCount_009AE48F(float *columns, float *rows) = 0;   // 109
	virtual void Slot110_009AE48F() = 0;   // 110
	virtual bool Slot111_009AE48F(int32_t a, int32_t b, cIGZString *out) = 0;   // 111
	virtual void Slot112_009AE48F() = 0;   // 112
	virtual bool Slot113_009AE48F(int32_t a, int32_t b, uint32_t *out) = 0;   // 113
	virtual void Slot114_009AE48F() = 0;   // 114
	virtual bool Slot115_009AE48F(int32_t a, int32_t b, uint32_t *out) = 0;   // 115
	virtual void Slot116_009AE48F() = 0;   // 116
	virtual bool Slot117_009AE48F(cIGZUnknown *obj, int32_t key, int32_t *outA, int32_t *outB) = 0;   // 117
	virtual void Slot118_009AE48F() = 0;   // 118
	virtual bool Slot119_009AE48F(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 119
	virtual cIGZUnknown * GetCellExtraData_009AE48F(int32_t column, int32_t row) = 0;   // 120
	virtual bool Slot121_009AE48F(int32_t key, int32_t value) = 0;   // 121
	virtual int32_t Slot122_009AE48F(int32_t key) = 0;   // 122
	virtual bool Slot123_009AE48F(int32_t key, int32_t value) = 0;   // 123
	virtual int32_t Slot124_009AE48F(int32_t key) = 0;   // 124
	virtual bool SetExtraData_009AE48F(void *data) = 0;   // 125
	virtual void * GetExtraData_009AE48F() = 0;   // 126
	virtual bool GetCellExtraDataObject_009AE48F(int32_t column, int32_t row, uint32_t iid, void **out) = 0;   // 127
	virtual bool Slot128_009AE48F(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 128
	virtual bool GetExtraDataObject_009AE48F(uint32_t iid, void **out) = 0;   // 129
	virtual bool SetExtraDataObject_009AE48F(cIGZUnknown *object) = 0;   // 130
	virtual void Slot131_009AE48F() = 0;   // 131
	virtual void Slot132_009AE48F() = 0;   // 132
	virtual void Slot133_009AE48F() = 0;   // 133
	virtual bool SetOwnerDrawNotification_009AE48F(cIGZUnknown *buffer) = 0;   // 134
	virtual bool GetBufferToDrawTo_009AE48F(cIGZBuffer **buffer, cRZRect *rect) = 0;   // 135
	virtual bool SetScrollBarImageVertical_009AE48F(cIGZUnknown *image, const cRZRect *area) = 0;   // 136
	virtual bool SetScrollBarImageHorizontal_009AE48F(cIGZUnknown *image, const cRZRect *area) = 0;   // 137
	virtual bool SetSoundID_009AE48F(int32_t index, uint32_t soundID) = 0;   // 138
	virtual bool MakeDropDown_009AE48F() = 0;   // 139
	virtual bool GetMatrixData_009AE48F(void **matrix) = 0;   // 140
	virtual bool Slot141_009AE48F(int32_t index) = 0;   // 141
};

class cGZWinGrid_009AE48F : public cIGZWinGrid_009AE48F, public cGZWin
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
	virtual ~cGZWinGrid_009AE48F();
	virtual bool Initialize();   // 3
	virtual void Slot04();   // 4
	virtual cIGZWin * AsIGZWin();   // 5
	virtual bool Slot06();   // 6
	virtual void SetGridArea_009AE48F(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 7
	virtual bool GetGridArea_009AE48F(cRZRect *out);   // 8
	virtual bool GetCellArea_009AE48F(cRZRect *out);   // 9
	virtual void SetFlagBits_009AE48F(uint32_t flag);   // 10
	virtual void SetFlags_009AE48F(uint32_t flags);   // 11
	virtual void ClearFlag_009AE48F(uint32_t flag);   // 12
	virtual bool IsFlagSet_009AE48F(uint32_t flag);   // 13
	virtual uint32_t GetFlags_009AE48F();   // 14
	virtual void SetDefaultFont_009AE48F(cIGZFont *font);   // 15
	virtual cIGZFont * GetDefaultFont_009AE48F();   // 16
	virtual bool SetDefaultFontColor_009AE48F(uint32_t color, uint32_t index);   // 17
	virtual bool GetDefaultFontColor_009AE48F(uint32_t *color, uint32_t index);   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count);   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count);   // 20
	virtual bool SetDefaultTextWrapping_009AE48F(bool wrap);   // 21
	virtual bool GetDefaultTextWrapping_009AE48F();   // 22
	virtual bool GetGutters_009AE48F(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 23
	virtual bool SetGutters_009AE48F(int32_t a, int32_t b, int32_t c, int32_t d);   // 24
	virtual bool GetCellGutters_009AE48F(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 25
	virtual bool SetCellGutters_009AE48F(int32_t a, int32_t b, int32_t c, int32_t d);   // 26
	virtual void SetOutlineUse_009AE48F(bool use, uint32_t color);   // 27
	virtual void Slot28();   // 28
	virtual int32_t PauseRecalculations_009AE48F(bool pause);   // 29
	virtual bool Slot30_009AE48F(int32_t columns, int32_t selectionRule, bool flag);   // 30
	virtual bool ScrollCellsVertically(int32_t amount);   // 31
	virtual bool ScrollCellsHorizontally_009AE48F(int32_t amount);   // 32
	virtual bool ScrollPagesVertically_009AE48F(int32_t pages);   // 33
	virtual bool ScrollPagesHorizontally_009AE48F(int32_t pages);   // 34
	virtual bool ScrollToColumn_009AE48F(int32_t x);   // 35
	virtual bool ScrollToRow_009AE48F(int32_t y);   // 36
	virtual bool ScrollToCell_009AE48F(int32_t column, int32_t row);   // 37
	virtual bool GetSelectionRules_009AE48F(int32_t *a, int32_t *b);   // 38
	virtual bool SetSelectionRules_009AE48F(int32_t a, int32_t b);   // 39
	virtual uint32_t GetSelectionCount_009AE48F();   // 40
	virtual bool Slot41_009AE48F(int32_t *cells, int32_t *count);   // 41
	virtual bool Slot42_009AE48F(int32_t *column, int32_t *row);   // 42
	virtual bool Slot43_009AE48F(int32_t a, int32_t b);   // 43
	virtual bool Slot44_009AE48F(int32_t a, int32_t b, int32_t c);   // 44
	virtual bool Slot45_009AE48F(int32_t a, int32_t b);   // 45
	virtual bool Slot46();   // 46
	virtual bool EnableFixedRanges_009AE48F(bool columns, bool rows);   // 47
	virtual bool SetCellLimits_009AE48F(int32_t columns, int32_t rows);   // 48
	virtual bool GetCellLimits_009AE48F(int32_t *columns, int32_t *rows);   // 49
	virtual bool Slot50(cRZRect *out);   // 50
	virtual bool GetCellVisibleRange_009AE48F(cRZRect *range);   // 51
	virtual bool IsColumnWithinBounds_009AE48F(int32_t column);   // 52
	virtual bool IsRowWithinBounds_009AE48F(int32_t row);   // 53
	virtual bool IsCellWithinBounds_009AE48F(int32_t column, int32_t row);   // 54
	virtual bool GetMostRecentlyAddedCell_009AE48F(int32_t *column, int32_t *row);   // 55
	virtual bool SetBackgroundColor_009AE48F(uint32_t color);   // 56
	virtual bool SetBackgroundBitmap_009AE48F(cIGZUnknown *bitmap);   // 57
	virtual bool SetGridColors_009AE48F(uint32_t a, uint32_t b);   // 58
	virtual void Slot59_009AE48F();   // 59
	virtual bool SetDefaultTextAlignment_009AE48F(int32_t alignment);   // 60
	virtual bool Slot61_009AE48F(int32_t first, int32_t count, bool value);   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value);   // 62
	virtual void Slot63();   // 63
	virtual void SetDefaultColumnWidth_009AE48F(int32_t width);   // 64
	virtual bool Slot65_009AE48F(int32_t first, int32_t count, int32_t value);   // 65
	virtual void SetDefaultRowHeight_009AE48F(int32_t height);   // 66
	virtual bool Slot67_009AE48F(int32_t first, int32_t count, int32_t value);   // 67
	virtual void Slot68_009AE48F();   // 68
	virtual void Slot69_009AE48F();   // 69
	virtual int32_t GetColumnWidth_009AE48F(int32_t first, int32_t count);   // 70
	virtual int32_t GetRowHeight_009AE48F(int32_t first, int32_t count);   // 71
	virtual bool Slot72_009AE48F(int32_t index, cRZRect *out);   // 72
	virtual bool Slot73_009AE48F(int32_t index, cRZRect *out);   // 73
	virtual bool EnableHeaders_009AE48F(bool columns, bool rows);   // 74
	virtual bool GetHeaderSizes_009AE48F(int32_t *a, int32_t *b);   // 75
	virtual bool SetHeaderSizes_009AE48F(int32_t a, int32_t b);   // 76
	virtual bool SetHeadingFormat_009AE48F(const cCellFormat_009AE48F *format);   // 77
	virtual bool GetColumnHeading_009AE48F(int32_t index, cIGZString *out);   // 78
	virtual bool SetColumnHeading_009AE48F(int32_t index, cIGZString *text);   // 79
	virtual bool GetRowHeading_009AE48F(int32_t index, cIGZString *out);   // 80
	virtual bool SetRowHeading_009AE48F(int32_t index, cIGZString *text);   // 81
	virtual bool ClearAllRowHeadings_009AE48F();   // 82
	virtual bool ClearAllColumnHeadings_009AE48F();   // 83
	virtual bool Slot84_009AE48F(int32_t a, int32_t b, struct cGridFormatBase_009AE48F *out);   // 84
	virtual void Slot85_009AE48F();   // 85
	virtual void Slot86_009AE48F();   // 86
	virtual bool Slot87_009AE48F(int32_t a, int32_t b);   // 87
	virtual bool Slot88_009AE48F(int32_t a, int32_t b);   // 88
	virtual bool Slot89_009AE48F(int32_t a, int32_t b, int32_t c);   // 89
	virtual void Slot90_009AE48F();   // 90
	virtual void Slot91_009AE48F();   // 91
	virtual void Slot92_009AE48F();   // 92
	virtual void Slot93_009AE48F();   // 93
	virtual void Slot94_009AE48F();   // 94
	virtual bool Slot95_009AE48F(int32_t a, int32_t b, uint32_t *out);   // 95
	virtual bool Slot96_009AE48F(int32_t a, int32_t b);   // 96
	virtual bool Slot97_009AE48F(int32_t x, int32_t y, int32_t w, int32_t h);   // 97
	virtual bool Slot98_009AE48F();   // 98
	virtual void Slot99_009AE48F();   // 99
	virtual void Slot100();   // 100
	virtual void Slot101_009AE48F();   // 101
	virtual void Slot102_009AE48F();   // 102
	virtual void Slot103_009AE48F();   // 103
	virtual bool IsCellVisible_009AE48F(int32_t column, int32_t row);   // 104
	virtual bool MakeCellVisible_009AE48F(int32_t column, int32_t row);   // 105
	virtual bool Slot106_009AE48F(int32_t a, int32_t b, cRZRect *out);   // 106
	virtual bool GetFirstVisibleCell_009AE48F(int32_t *column, int32_t *row);   // 107
	virtual bool SetFirstVisibleCell_009AE48F(int32_t column, int32_t row);   // 108
	virtual bool GetVisibleColumnAndRowCount_009AE48F(float *columns, float *rows);   // 109
	virtual void Slot110_009AE48F();   // 110
	virtual bool Slot111_009AE48F(int32_t a, int32_t b, cIGZString *out);   // 111
	virtual void Slot112_009AE48F();   // 112
	virtual bool Slot113_009AE48F(int32_t a, int32_t b, uint32_t *out);   // 113
	virtual void Slot114_009AE48F();   // 114
	virtual bool Slot115_009AE48F(int32_t a, int32_t b, uint32_t *out);   // 115
	virtual void Slot116_009AE48F();   // 116
	virtual bool Slot117_009AE48F(cIGZUnknown *obj, int32_t key, int32_t *outA, int32_t *outB);   // 117
	virtual void Slot118_009AE48F();   // 118
	virtual bool Slot119_009AE48F(int32_t a, int32_t b, cIGZUnknown *object);   // 119
	virtual cIGZUnknown * GetCellExtraData_009AE48F(int32_t column, int32_t row);   // 120
	virtual bool Slot121_009AE48F(int32_t key, int32_t value);   // 121
	virtual int32_t Slot122_009AE48F(int32_t key);   // 122
	virtual bool Slot123_009AE48F(int32_t key, int32_t value);   // 123
	virtual int32_t Slot124_009AE48F(int32_t key);   // 124
	virtual bool SetExtraData_009AE48F(void *data);   // 125
	virtual void * GetExtraData_009AE48F();   // 126
	virtual bool GetCellExtraDataObject_009AE48F(int32_t column, int32_t row, uint32_t iid, void **out);   // 127
	virtual bool Slot128_009AE48F(int32_t a, int32_t b, cIGZUnknown *object);   // 128
	virtual bool GetExtraDataObject_009AE48F(uint32_t iid, void **out);   // 129
	virtual bool SetExtraDataObject_009AE48F(cIGZUnknown *object);   // 130
	virtual void Slot131_009AE48F();   // 131
	virtual void Slot132_009AE48F();   // 132
	virtual void Slot133_009AE48F();   // 133
	virtual bool SetOwnerDrawNotification_009AE48F(cIGZUnknown *buffer);   // 134
	virtual bool GetBufferToDrawTo_009AE48F(cIGZBuffer **buffer, cRZRect *rect);   // 135
	virtual bool SetScrollBarImageVertical_009AE48F(cIGZUnknown *image, const cRZRect *area);   // 136
	virtual bool SetScrollBarImageHorizontal_009AE48F(cIGZUnknown *image, const cRZRect *area);   // 137
	virtual bool SetSoundID_009AE48F(int32_t index, uint32_t soundID);   // 138
	virtual bool MakeDropDown_009AE48F();   // 139
	virtual bool GetMatrixData_009AE48F(void **matrix);   // 140
	virtual bool Slot141_009AE48F(int32_t index);   // 141
	void Method9A5CEE_009AE48F();   // 0x009A5CEE
	bool Method9A7178_009AE48F(bool vertical, bool horizontal);   // 0x009A7178
	void Method9AAB01_009AE48F(int32_t a, int32_t b, void *p, int32_t flag);   // 0x009AAB01
	void Method9AEE63_009AE48F();   // 0x009AEE63
	int32_t Method9AD684_009AE48F(int32_t index);   // 0x009AD684
	int32_t Method9AE387_009AE48F(int32_t index);   // 0x009AE387
	void Finalize_009AE48F();   // 0x009A5CD7
	void Method9A60BB_009AE48F(struct cGridCellPaint_009AE48F *p);   // 0x009A60BB
	void PlaceWindowInCell_009AE48F(int32_t column, int32_t row, cIGZWin *win, bool sizeW, bool sizeH);   // 0x009A6C45
	bool Method9A6FD7_009AE48F(bool vertical, bool horizontal);   // 0x009A6FD7
	void Method9ACD43_009AE48F(int32_t first, int32_t count, int32_t value);   // 0x009ACD43
	void Method9ACC5A_009AE48F(int32_t first, int32_t count, int32_t value);   // 0x009ACC5A
	int32_t Method9AD6FA_009AE48F(int32_t a, int32_t b, struct cGridCellEntry_009AE48F *e);   // 0x009AD6FA
	void RequestRedraw_009AE48F();   // 0x009A5FAA
	void ScrollPageVertically_009AE48F(bool backward);   // 0x009A5F23
	void ScrollPageHorizontally_009AE48F(bool backward);   // 0x009A5F48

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
	cCellFormat_009AE48F cellFormat;   // +0x2C0
};
#pragma code_seg()

#pragma code_seg(".text$009AE48F")
bool cGZWinGrid_009AE48F::ScrollCellsVertically(int32_t amount)
{
	int32_t old = scrollY;
	if ((rowLimit != -1 && rowLimit != 0) || !(flags & 0x10000))
	{
		int32_t count = rowLimit;
		if (!(flags & 0x10000))
		{
			cRZRect r(0, 0, 0, 0);
			Slot50(&r);
			count = r.bottom + 1;
		}
		scrollY += amount;
		if (scrollY >= count)
			scrollY = count - 1;
		if (scrollY < 0)
			scrollY = 0;
		if (scrollY > 0)
		{
			int32_t total = 0;
			while (scrollY >= 0 && total < cellHeight)
			{
				total = 0;
				for (int32_t row = scrollY; row < count; ++row)
				{
					total += Method9AE387_009AE48F(row);
					if (total >= cellHeight)
						break;
				}
				if (total < cellHeight)
					--scrollY;
			}
		}
	}
	else
		scrollY = old + amount;
	if (scrollY < 0)
		scrollY = 0;
	if (old != scrollY)
	{
		RequestRedraw_009AE48F();
		layoutDirty = true;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
