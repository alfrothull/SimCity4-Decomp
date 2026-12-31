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

class cIGZScrollImage_009A6FD7 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void *GetRect() = 0;   // slot 12
};
class cIGZScrollBarB_009A6FD7 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
	 virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual void SetImage(void *area, cIGZUnknown *image, int32_t flag) = 0;   // slot 17
};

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

// ---- cGZWinGrid_009A6FD7 (name from the Mac build symbols; interface ID 0xDAA6B9BE =
// cIGZWinGrid_009A6FD7): a scrollable table of cells. Like cGZWinBtn the interface is the
// FIRST base (cIGZWinGrid_009A6FD7 at +0, cGZWin at +4, own members from +0xDC). cGZWin
// overrides are compiled with `this` at +4. Interface slots are numbered; the
// ones the code makes clear carry the Mac symbol names (inferred).

class cIGZCtlA_009A6FD7 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};

// (the nine-word cell format a grid keeps as its default: the font first)
struct cCellFormat_009A6FD7
{
	cIGZUnknown *font;
	uint32_t rest[8];
};

class cIGZWinGrid_009A6FD7 : public cIGZUnknown
{
public:
	virtual bool Initialize() = 0;   // 3
	virtual void Slot04() = 0;   // 4
	virtual cIGZWin * AsIGZWin() = 0;   // 5
	virtual bool Slot06() = 0;   // 6
	virtual void SetGridArea_009A6FD7(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;   // 7
	virtual bool GetGridArea_009A6FD7(cRZRect *out) = 0;   // 8
	virtual bool GetCellArea_009A6FD7(cRZRect *out) = 0;   // 9
	virtual void SetFlagBits_009A6FD7(uint32_t flag) = 0;   // 10
	virtual void SetFlags_009A6FD7(uint32_t flags) = 0;   // 11
	virtual void ClearFlag_009A6FD7(uint32_t flag) = 0;   // 12
	virtual bool IsFlagSet_009A6FD7(uint32_t flag) = 0;   // 13
	virtual uint32_t GetFlags_009A6FD7() = 0;   // 14
	virtual void SetDefaultFont_009A6FD7(cIGZFont *font) = 0;   // 15
	virtual cIGZFont * GetDefaultFont_009A6FD7() = 0;   // 16
	virtual bool SetDefaultFontColor_009A6FD7(uint32_t color, uint32_t index) = 0;   // 17
	virtual bool GetDefaultFontColor_009A6FD7(uint32_t *color, uint32_t index) = 0;   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 20
	virtual bool SetDefaultTextWrapping_009A6FD7(bool wrap) = 0;   // 21
	virtual bool GetDefaultTextWrapping_009A6FD7() = 0;   // 22
	virtual bool GetGutters_009A6FD7(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 23
	virtual bool SetGutters_009A6FD7(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 24
	virtual bool GetCellGutters_009A6FD7(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 25
	virtual bool SetCellGutters_009A6FD7(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 26
	virtual void SetOutlineUse_009A6FD7(bool use, uint32_t color) = 0;   // 27
	virtual void Slot28() = 0;   // 28
	virtual int32_t PauseRecalculations_009A6FD7(bool pause) = 0;   // 29
	virtual bool Slot30_009A6FD7(int32_t columns, int32_t selectionRule, bool flag) = 0;   // 30
	virtual bool ScrollCellsVertically_009A6FD7(int32_t amount) = 0;   // 31
	virtual bool ScrollCellsHorizontally_009A6FD7(int32_t amount) = 0;   // 32
	virtual bool ScrollPagesVertically_009A6FD7(int32_t pages) = 0;   // 33
	virtual bool ScrollPagesHorizontally_009A6FD7(int32_t pages) = 0;   // 34
	virtual bool ScrollToColumn_009A6FD7(int32_t x) = 0;   // 35
	virtual bool ScrollToRow_009A6FD7(int32_t y) = 0;   // 36
	virtual bool ScrollToCell_009A6FD7(int32_t column, int32_t row) = 0;   // 37
	virtual bool GetSelectionRules_009A6FD7(int32_t *a, int32_t *b) = 0;   // 38
	virtual bool SetSelectionRules_009A6FD7(int32_t a, int32_t b) = 0;   // 39
	virtual uint32_t GetSelectionCount_009A6FD7() = 0;   // 40
	virtual bool Slot41_009A6FD7(int32_t *cells, int32_t *count) = 0;   // 41
	virtual bool Slot42_009A6FD7(int32_t *column, int32_t *row) = 0;   // 42
	virtual bool Slot43_009A6FD7(int32_t a, int32_t b) = 0;   // 43
	virtual bool Slot44_009A6FD7(int32_t a, int32_t b, int32_t c) = 0;   // 44
	virtual bool Slot45_009A6FD7(int32_t a, int32_t b) = 0;   // 45
	virtual bool Slot46() = 0;   // 46
	virtual bool EnableFixedRanges_009A6FD7(bool columns, bool rows) = 0;   // 47
	virtual bool SetCellLimits_009A6FD7(int32_t columns, int32_t rows) = 0;   // 48
	virtual bool GetCellLimits_009A6FD7(int32_t *columns, int32_t *rows) = 0;   // 49
	virtual bool Slot50(cRZRect *out) = 0;   // 50
	virtual bool GetCellVisibleRange_009A6FD7(cRZRect *range) = 0;   // 51
	virtual bool IsColumnWithinBounds_009A6FD7(int32_t column) = 0;   // 52
	virtual bool IsRowWithinBounds_009A6FD7(int32_t row) = 0;   // 53
	virtual bool IsCellWithinBounds_009A6FD7(int32_t column, int32_t row) = 0;   // 54
	virtual bool GetMostRecentlyAddedCell_009A6FD7(int32_t *column, int32_t *row) = 0;   // 55
	virtual bool SetBackgroundColor_009A6FD7(uint32_t color) = 0;   // 56
	virtual bool SetBackgroundBitmap_009A6FD7(cIGZUnknown *bitmap) = 0;   // 57
	virtual bool SetGridColors_009A6FD7(uint32_t a, uint32_t b) = 0;   // 58
	virtual void Slot59_009A6FD7() = 0;   // 59
	virtual bool SetDefaultTextAlignment_009A6FD7(int32_t alignment) = 0;   // 60
	virtual bool Slot61_009A6FD7(int32_t first, int32_t count, bool value) = 0;   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value) = 0;   // 62
	virtual void Slot63() = 0;   // 63
	virtual void SetDefaultColumnWidth_009A6FD7(int32_t width) = 0;   // 64
	virtual bool Slot65_009A6FD7(int32_t first, int32_t count, int32_t value) = 0;   // 65
	virtual void SetDefaultRowHeight_009A6FD7(int32_t height) = 0;   // 66
	virtual bool Slot67_009A6FD7(int32_t first, int32_t count, int32_t value) = 0;   // 67
	virtual void Slot68_009A6FD7() = 0;   // 68
	virtual void Slot69_009A6FD7() = 0;   // 69
	virtual int32_t GetColumnWidth_009A6FD7(int32_t first, int32_t count) = 0;   // 70
	virtual int32_t GetRowHeight_009A6FD7(int32_t first, int32_t count) = 0;   // 71
	virtual bool Slot72_009A6FD7(int32_t index, cRZRect *out) = 0;   // 72
	virtual bool Slot73_009A6FD7(int32_t index, cRZRect *out) = 0;   // 73
	virtual bool EnableHeaders_009A6FD7(bool columns, bool rows) = 0;   // 74
	virtual bool GetHeaderSizes_009A6FD7(int32_t *a, int32_t *b) = 0;   // 75
	virtual bool SetHeaderSizes_009A6FD7(int32_t a, int32_t b) = 0;   // 76
	virtual bool SetHeadingFormat_009A6FD7(const cCellFormat_009A6FD7 *format) = 0;   // 77
	virtual bool GetColumnHeading_009A6FD7(int32_t index, cIGZString *out) = 0;   // 78
	virtual bool SetColumnHeading_009A6FD7(int32_t index, cIGZString *text) = 0;   // 79
	virtual bool GetRowHeading_009A6FD7(int32_t index, cIGZString *out) = 0;   // 80
	virtual bool SetRowHeading_009A6FD7(int32_t index, cIGZString *text) = 0;   // 81
	virtual bool ClearAllRowHeadings_009A6FD7() = 0;   // 82
	virtual bool ClearAllColumnHeadings_009A6FD7() = 0;   // 83
	virtual bool Slot84_009A6FD7(int32_t a, int32_t b, struct cGridFormatBase_009A6FD7 *out) = 0;   // 84
	virtual void Slot85_009A6FD7() = 0;   // 85
	virtual void Slot86_009A6FD7() = 0;   // 86
	virtual bool Slot87_009A6FD7(int32_t a, int32_t b) = 0;   // 87
	virtual bool Slot88_009A6FD7(int32_t a, int32_t b) = 0;   // 88
	virtual bool Slot89_009A6FD7(int32_t a, int32_t b, int32_t c) = 0;   // 89
	virtual void Slot90_009A6FD7() = 0;   // 90
	virtual void Slot91_009A6FD7() = 0;   // 91
	virtual void Slot92_009A6FD7() = 0;   // 92
	virtual void Slot93_009A6FD7() = 0;   // 93
	virtual void Slot94_009A6FD7() = 0;   // 94
	virtual bool Slot95_009A6FD7(int32_t a, int32_t b, uint32_t *out) = 0;   // 95
	virtual bool Slot96_009A6FD7(int32_t a, int32_t b) = 0;   // 96
	virtual bool Slot97_009A6FD7(int32_t x, int32_t y, int32_t w, int32_t h) = 0;   // 97
	virtual bool Slot98_009A6FD7() = 0;   // 98
	virtual void Slot99_009A6FD7() = 0;   // 99
	virtual void Slot100() = 0;   // 100
	virtual void Slot101_009A6FD7() = 0;   // 101
	virtual void Slot102_009A6FD7() = 0;   // 102
	virtual void Slot103_009A6FD7() = 0;   // 103
	virtual bool IsCellVisible_009A6FD7(int32_t column, int32_t row) = 0;   // 104
	virtual bool MakeCellVisible_009A6FD7(int32_t column, int32_t row) = 0;   // 105
	virtual bool Slot106_009A6FD7(int32_t a, int32_t b, cRZRect *out) = 0;   // 106
	virtual bool GetFirstVisibleCell_009A6FD7(int32_t *column, int32_t *row) = 0;   // 107
	virtual bool SetFirstVisibleCell_009A6FD7(int32_t column, int32_t row) = 0;   // 108
	virtual bool GetVisibleColumnAndRowCount_009A6FD7(float *columns, float *rows) = 0;   // 109
	virtual void Slot110_009A6FD7() = 0;   // 110
	virtual bool Slot111_009A6FD7(int32_t a, int32_t b, cIGZString *out) = 0;   // 111
	virtual void Slot112_009A6FD7() = 0;   // 112
	virtual bool Slot113_009A6FD7(int32_t a, int32_t b, uint32_t *out) = 0;   // 113
	virtual void Slot114_009A6FD7() = 0;   // 114
	virtual bool Slot115_009A6FD7(int32_t a, int32_t b, uint32_t *out) = 0;   // 115
	virtual void Slot116_009A6FD7() = 0;   // 116
	virtual bool Slot117_009A6FD7(cIGZUnknown *obj, int32_t key, int32_t *outA, int32_t *outB) = 0;   // 117
	virtual void Slot118_009A6FD7() = 0;   // 118
	virtual bool Slot119_009A6FD7(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 119
	virtual cIGZUnknown * GetCellExtraData_009A6FD7(int32_t column, int32_t row) = 0;   // 120
	virtual bool Slot121_009A6FD7(int32_t key, int32_t value) = 0;   // 121
	virtual int32_t Slot122_009A6FD7(int32_t key) = 0;   // 122
	virtual bool Slot123_009A6FD7(int32_t key, int32_t value) = 0;   // 123
	virtual int32_t Slot124_009A6FD7(int32_t key) = 0;   // 124
	virtual bool SetExtraData_009A6FD7(void *data) = 0;   // 125
	virtual void * GetExtraData_009A6FD7() = 0;   // 126
	virtual bool GetCellExtraDataObject_009A6FD7(int32_t column, int32_t row, uint32_t iid, void **out) = 0;   // 127
	virtual bool Slot128_009A6FD7(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 128
	virtual bool GetExtraDataObject_009A6FD7(uint32_t iid, void **out) = 0;   // 129
	virtual bool SetExtraDataObject_009A6FD7(cIGZUnknown *object) = 0;   // 130
	virtual void Slot131_009A6FD7() = 0;   // 131
	virtual void Slot132_009A6FD7() = 0;   // 132
	virtual void Slot133_009A6FD7() = 0;   // 133
	virtual bool SetOwnerDrawNotification_009A6FD7(cIGZUnknown *buffer) = 0;   // 134
	virtual bool GetBufferToDrawTo_009A6FD7(cIGZBuffer **buffer, cRZRect *rect) = 0;   // 135
	virtual bool SetScrollBarImageVertical_009A6FD7(cIGZUnknown *image, const cRZRect *area) = 0;   // 136
	virtual bool SetScrollBarImageHorizontal_009A6FD7(cIGZUnknown *image, const cRZRect *area) = 0;   // 137
	virtual bool SetSoundID_009A6FD7(int32_t index, uint32_t soundID) = 0;   // 138
	virtual bool MakeDropDown_009A6FD7() = 0;   // 139
	virtual bool GetMatrixData_009A6FD7(void **matrix) = 0;   // 140
	virtual bool Slot141_009A6FD7(int32_t index) = 0;   // 141
};

class cGZWinGrid_009A6FD7 : public cIGZWinGrid_009A6FD7, public cGZWin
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
	virtual ~cGZWinGrid_009A6FD7();
	virtual bool Initialize();   // 3
	virtual void Slot04();   // 4
	virtual cIGZWin * AsIGZWin();   // 5
	virtual bool Slot06();   // 6
	virtual void SetGridArea_009A6FD7(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 7
	virtual bool GetGridArea_009A6FD7(cRZRect *out);   // 8
	virtual bool GetCellArea_009A6FD7(cRZRect *out);   // 9
	virtual void SetFlagBits_009A6FD7(uint32_t flag);   // 10
	virtual void SetFlags_009A6FD7(uint32_t flags);   // 11
	virtual void ClearFlag_009A6FD7(uint32_t flag);   // 12
	virtual bool IsFlagSet_009A6FD7(uint32_t flag);   // 13
	virtual uint32_t GetFlags_009A6FD7();   // 14
	virtual void SetDefaultFont_009A6FD7(cIGZFont *font);   // 15
	virtual cIGZFont * GetDefaultFont_009A6FD7();   // 16
	virtual bool SetDefaultFontColor_009A6FD7(uint32_t color, uint32_t index);   // 17
	virtual bool GetDefaultFontColor_009A6FD7(uint32_t *color, uint32_t index);   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count);   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count);   // 20
	virtual bool SetDefaultTextWrapping_009A6FD7(bool wrap);   // 21
	virtual bool GetDefaultTextWrapping_009A6FD7();   // 22
	virtual bool GetGutters_009A6FD7(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 23
	virtual bool SetGutters_009A6FD7(int32_t a, int32_t b, int32_t c, int32_t d);   // 24
	virtual bool GetCellGutters_009A6FD7(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 25
	virtual bool SetCellGutters_009A6FD7(int32_t a, int32_t b, int32_t c, int32_t d);   // 26
	virtual void SetOutlineUse_009A6FD7(bool use, uint32_t color);   // 27
	virtual void Slot28();   // 28
	virtual int32_t PauseRecalculations_009A6FD7(bool pause);   // 29
	virtual bool Slot30_009A6FD7(int32_t columns, int32_t selectionRule, bool flag);   // 30
	virtual bool ScrollCellsVertically_009A6FD7(int32_t amount);   // 31
	virtual bool ScrollCellsHorizontally_009A6FD7(int32_t amount);   // 32
	virtual bool ScrollPagesVertically_009A6FD7(int32_t pages);   // 33
	virtual bool ScrollPagesHorizontally_009A6FD7(int32_t pages);   // 34
	virtual bool ScrollToColumn_009A6FD7(int32_t x);   // 35
	virtual bool ScrollToRow_009A6FD7(int32_t y);   // 36
	virtual bool ScrollToCell_009A6FD7(int32_t column, int32_t row);   // 37
	virtual bool GetSelectionRules_009A6FD7(int32_t *a, int32_t *b);   // 38
	virtual bool SetSelectionRules_009A6FD7(int32_t a, int32_t b);   // 39
	virtual uint32_t GetSelectionCount_009A6FD7();   // 40
	virtual bool Slot41_009A6FD7(int32_t *cells, int32_t *count);   // 41
	virtual bool Slot42_009A6FD7(int32_t *column, int32_t *row);   // 42
	virtual bool Slot43_009A6FD7(int32_t a, int32_t b);   // 43
	virtual bool Slot44_009A6FD7(int32_t a, int32_t b, int32_t c);   // 44
	virtual bool Slot45_009A6FD7(int32_t a, int32_t b);   // 45
	virtual bool Slot46();   // 46
	virtual bool EnableFixedRanges_009A6FD7(bool columns, bool rows);   // 47
	virtual bool SetCellLimits_009A6FD7(int32_t columns, int32_t rows);   // 48
	virtual bool GetCellLimits_009A6FD7(int32_t *columns, int32_t *rows);   // 49
	virtual bool Slot50(cRZRect *out);   // 50
	virtual bool GetCellVisibleRange_009A6FD7(cRZRect *range);   // 51
	virtual bool IsColumnWithinBounds_009A6FD7(int32_t column);   // 52
	virtual bool IsRowWithinBounds_009A6FD7(int32_t row);   // 53
	virtual bool IsCellWithinBounds_009A6FD7(int32_t column, int32_t row);   // 54
	virtual bool GetMostRecentlyAddedCell_009A6FD7(int32_t *column, int32_t *row);   // 55
	virtual bool SetBackgroundColor_009A6FD7(uint32_t color);   // 56
	virtual bool SetBackgroundBitmap_009A6FD7(cIGZUnknown *bitmap);   // 57
	virtual bool SetGridColors_009A6FD7(uint32_t a, uint32_t b);   // 58
	virtual void Slot59_009A6FD7();   // 59
	virtual bool SetDefaultTextAlignment_009A6FD7(int32_t alignment);   // 60
	virtual bool Slot61_009A6FD7(int32_t first, int32_t count, bool value);   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value);   // 62
	virtual void Slot63();   // 63
	virtual void SetDefaultColumnWidth_009A6FD7(int32_t width);   // 64
	virtual bool Slot65_009A6FD7(int32_t first, int32_t count, int32_t value);   // 65
	virtual void SetDefaultRowHeight_009A6FD7(int32_t height);   // 66
	virtual bool Slot67_009A6FD7(int32_t first, int32_t count, int32_t value);   // 67
	virtual void Slot68_009A6FD7();   // 68
	virtual void Slot69_009A6FD7();   // 69
	virtual int32_t GetColumnWidth_009A6FD7(int32_t first, int32_t count);   // 70
	virtual int32_t GetRowHeight_009A6FD7(int32_t first, int32_t count);   // 71
	virtual bool Slot72_009A6FD7(int32_t index, cRZRect *out);   // 72
	virtual bool Slot73_009A6FD7(int32_t index, cRZRect *out);   // 73
	virtual bool EnableHeaders_009A6FD7(bool columns, bool rows);   // 74
	virtual bool GetHeaderSizes_009A6FD7(int32_t *a, int32_t *b);   // 75
	virtual bool SetHeaderSizes_009A6FD7(int32_t a, int32_t b);   // 76
	virtual bool SetHeadingFormat_009A6FD7(const cCellFormat_009A6FD7 *format);   // 77
	virtual bool GetColumnHeading_009A6FD7(int32_t index, cIGZString *out);   // 78
	virtual bool SetColumnHeading_009A6FD7(int32_t index, cIGZString *text);   // 79
	virtual bool GetRowHeading_009A6FD7(int32_t index, cIGZString *out);   // 80
	virtual bool SetRowHeading_009A6FD7(int32_t index, cIGZString *text);   // 81
	virtual bool ClearAllRowHeadings_009A6FD7();   // 82
	virtual bool ClearAllColumnHeadings_009A6FD7();   // 83
	virtual bool Slot84_009A6FD7(int32_t a, int32_t b, struct cGridFormatBase_009A6FD7 *out);   // 84
	virtual void Slot85_009A6FD7();   // 85
	virtual void Slot86_009A6FD7();   // 86
	virtual bool Slot87_009A6FD7(int32_t a, int32_t b);   // 87
	virtual bool Slot88_009A6FD7(int32_t a, int32_t b);   // 88
	virtual bool Slot89_009A6FD7(int32_t a, int32_t b, int32_t c);   // 89
	virtual void Slot90_009A6FD7();   // 90
	virtual void Slot91_009A6FD7();   // 91
	virtual void Slot92_009A6FD7();   // 92
	virtual void Slot93_009A6FD7();   // 93
	virtual void Slot94_009A6FD7();   // 94
	virtual bool Slot95_009A6FD7(int32_t a, int32_t b, uint32_t *out);   // 95
	virtual bool Slot96_009A6FD7(int32_t a, int32_t b);   // 96
	virtual bool Slot97_009A6FD7(int32_t x, int32_t y, int32_t w, int32_t h);   // 97
	virtual bool Slot98_009A6FD7();   // 98
	virtual void Slot99_009A6FD7();   // 99
	virtual void Slot100();   // 100
	virtual void Slot101_009A6FD7();   // 101
	virtual void Slot102_009A6FD7();   // 102
	virtual void Slot103_009A6FD7();   // 103
	virtual bool IsCellVisible_009A6FD7(int32_t column, int32_t row);   // 104
	virtual bool MakeCellVisible_009A6FD7(int32_t column, int32_t row);   // 105
	virtual bool Slot106_009A6FD7(int32_t a, int32_t b, cRZRect *out);   // 106
	virtual bool GetFirstVisibleCell_009A6FD7(int32_t *column, int32_t *row);   // 107
	virtual bool SetFirstVisibleCell_009A6FD7(int32_t column, int32_t row);   // 108
	virtual bool GetVisibleColumnAndRowCount_009A6FD7(float *columns, float *rows);   // 109
	virtual void Slot110_009A6FD7();   // 110
	virtual bool Slot111_009A6FD7(int32_t a, int32_t b, cIGZString *out);   // 111
	virtual void Slot112_009A6FD7();   // 112
	virtual bool Slot113_009A6FD7(int32_t a, int32_t b, uint32_t *out);   // 113
	virtual void Slot114_009A6FD7();   // 114
	virtual bool Slot115_009A6FD7(int32_t a, int32_t b, uint32_t *out);   // 115
	virtual void Slot116_009A6FD7();   // 116
	virtual bool Slot117_009A6FD7(cIGZUnknown *obj, int32_t key, int32_t *outA, int32_t *outB);   // 117
	virtual void Slot118_009A6FD7();   // 118
	virtual bool Slot119_009A6FD7(int32_t a, int32_t b, cIGZUnknown *object);   // 119
	virtual cIGZUnknown * GetCellExtraData_009A6FD7(int32_t column, int32_t row);   // 120
	virtual bool Slot121_009A6FD7(int32_t key, int32_t value);   // 121
	virtual int32_t Slot122_009A6FD7(int32_t key);   // 122
	virtual bool Slot123_009A6FD7(int32_t key, int32_t value);   // 123
	virtual int32_t Slot124_009A6FD7(int32_t key);   // 124
	virtual bool SetExtraData_009A6FD7(void *data);   // 125
	virtual void * GetExtraData_009A6FD7();   // 126
	virtual bool GetCellExtraDataObject_009A6FD7(int32_t column, int32_t row, uint32_t iid, void **out);   // 127
	virtual bool Slot128_009A6FD7(int32_t a, int32_t b, cIGZUnknown *object);   // 128
	virtual bool GetExtraDataObject_009A6FD7(uint32_t iid, void **out);   // 129
	virtual bool SetExtraDataObject_009A6FD7(cIGZUnknown *object);   // 130
	virtual void Slot131_009A6FD7();   // 131
	virtual void Slot132_009A6FD7();   // 132
	virtual void Slot133_009A6FD7();   // 133
	virtual bool SetOwnerDrawNotification_009A6FD7(cIGZUnknown *buffer);   // 134
	virtual bool GetBufferToDrawTo_009A6FD7(cIGZBuffer **buffer, cRZRect *rect);   // 135
	virtual bool SetScrollBarImageVertical_009A6FD7(cIGZUnknown *image, const cRZRect *area);   // 136
	virtual bool SetScrollBarImageHorizontal_009A6FD7(cIGZUnknown *image, const cRZRect *area);   // 137
	virtual bool SetSoundID_009A6FD7(int32_t index, uint32_t soundID);   // 138
	virtual bool MakeDropDown_009A6FD7();   // 139
	virtual bool GetMatrixData_009A6FD7(void **matrix);   // 140
	virtual bool Slot141_009A6FD7(int32_t index);   // 141
	void Method9A5CEE_009A6FD7();   // 0x009A5CEE
	bool Method9A7178_009A6FD7(bool vertical, bool horizontal);   // 0x009A7178
	void Method9AAB01_009A6FD7(int32_t a, int32_t b, void *p, int32_t flag);   // 0x009AAB01
	void Method9AEE63_009A6FD7();   // 0x009AEE63
	int32_t Method9AD684_009A6FD7(int32_t index);   // 0x009AD684
	int32_t Method9AE387_009A6FD7(int32_t index);   // 0x009AE387
	void Finalize_009A6FD7();   // 0x009A5CD7
	void Method9A60BB_009A6FD7(struct cGridCellPaint_009A6FD7 *p);   // 0x009A60BB
	void PlaceWindowInCell_009A6FD7(int32_t column, int32_t row, cIGZWin *win, bool sizeW, bool sizeH);   // 0x009A6C45
	bool Method9A6FD7(bool vertical, bool horizontal);   // 0x009A6FD7
	void Method9ACD43_009A6FD7(int32_t first, int32_t count, int32_t value);   // 0x009ACD43
	void Method9ACC5A_009A6FD7(int32_t first, int32_t count, int32_t value);   // 0x009ACC5A
	int32_t Method9AD6FA_009A6FD7(int32_t a, int32_t b, struct cGridCellEntry_009A6FD7 *e);   // 0x009AD6FA
	void RequestRedraw_009A6FD7();   // 0x009A5FAA
	void ScrollPageVertically_009A6FD7(bool backward);   // 0x009A5F23
	void ScrollPageHorizontally_009A6FD7(bool backward);   // 0x009A5F48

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
	cIGZScrollBarB_009A6FD7 *scrollBarV;   // +0x26C
	cIGZScrollBarB_009A6FD7 *scrollBarH;   // +0x270
	cIGZScrollImage_009A6FD7 *scrollImageV;   // +0x274
	cIGZScrollImage_009A6FD7 *scrollImageH;   // +0x278
	cRZRect scrollAreaV;   // +0x27C
	cRZRect scrollAreaH;   // +0x28C
	uint32_t soundIDs[3];   // +0x29C
	uint8_t pad2A8[24];
	cCellFormat_009A6FD7 cellFormat;   // +0x2C0
};
#pragma code_seg()

// (helpers the slots below only call: the maps inside the grid, at offsets of
// its object; each is a plain member function of the original)
struct cGridCellMap_009A6FD7
{
	bool Lookup(int32_t a, int32_t b, void *out);   // 0x009A9BD7
	int32_t Method9A9B9E_009A6FD7(int32_t index);   // 0x009A9B9E
	int32_t Method9A92DB_009A6FD7(int32_t lo, int32_t hi, int32_t a, int32_t b, void *buffer);   // 0x009A92DB
	int32_t Method9A9B7D_009A6FD7(int32_t index);   // 0x009A9B7D
	bool Insert(int32_t a, int32_t b, void *format, int32_t flag);   // 0x009AC02F
	bool InsertEntry_009A6FD7(int32_t a, int32_t b, struct cGridCellEntry_009A6FD7 **entry, int32_t flag);   // 0x009AC157
	bool Method9AB6B4_009A6FD7(int32_t a, int32_t b, void *out);   // 0x009AB6B4
	int32_t Method9A91D4_009A6FD7(int32_t *p);   // 0x009A91D4
	int32_t Method9A917D_009A6FD7(int32_t *p);   // 0x009A917D
	int32_t Method9A9225_009A6FD7(int32_t *p);   // 0x009A9225
	int32_t Method9A91A6_009A6FD7(int32_t *p);   // 0x009A91A6
};
struct cGridHeadingMap_009A6FD7
{
	cIGZString *Lookup(int32_t *key);   // 0x00671F80
	void Clear();                             // 0x0066F8A0
};
struct cGridIndexMap_009A6FD7
{
	int32_t &Lookup(int32_t *key);   // 0x0096A7B0
};
struct cGridCellEntry_009A6FD7
{
	int32_t type;
	int32_t pad4[2];
	uint32_t value;
	uint32_t pad10;
	cIGZUnknown *extra;
};
struct cGridListNode_009A6FD7
{
	cGridListNode_009A6FD7 *next;
};

#define GRID_AT(type, offset) (reinterpret_cast<type *>(reinterpret_cast<char *>(this) + (offset)))


// (the format of one grid row/column/cell: 0x28 bytes, constructor 0x009A5BF2
// for the 0x24-byte base, 0x009A5C36 for this one)
struct cGridFormatBase_009A6FD7
{
	__declspec(noinline) cGridFormatBase_009A6FD7();   // 0x009A5BF2
	int32_t field0;
	int32_t colors[6];
	uint8_t f1C; bool f1D; uint8_t f1E, f1F;
	int32_t f20;
};
struct cGridFormat_009A6FD7 : public cGridFormatBase_009A6FD7
{
	cGridFormat_009A6FD7();   // 0x009A5C36
	cGridFormat_009A6FD7(const cGridFormat_009A6FD7 &src);   // 0x009A5C4A
	int16_t w24, w26;
};


// (the surface a cell is measured against: slots 6 and 7 give the two extents)
class cIGZCellTarget_009A6FD7 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual int32_t GetExtentA_009A6FD7() = 0;   // slot 6
	virtual int32_t GetExtentB_009A6FD7() = 0;   // slot 7
};
// (a font that measures a text height from the target's extents: slot 37)
class cIGZMeasureFont_009A6FD7 : public cIGZUnknown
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
	virtual void U38_009A6FD7() = 0;
	virtual void U39_009A6FD7() = 0;
	virtual void U40_009A6FD7() = 0;
	virtual void U41_009A6FD7() = 0;
	virtual void U42_009A6FD7() = 0;
	virtual int32_t MeasureText(const char *start, int32_t length, int32_t width) = 0;   // slot 43
};
struct cGridCellFormat_009A6FD7
{
	cIGZMeasureFont_009A6FD7 *font;   // +0x00
	int32_t c4, c8, cC, c10, c14, c18;
	uint8_t f1C, alignV, alignH, f1F;
};
struct cGridCellRec_009A6FD7
{
	uint8_t pad[0x20];
	cGridCellFormat_009A6FD7 *format;   // +0x20
	uint8_t pad24[4];
	bool flagA;   // +0x28
	bool flagB;   // +0x29
};
void __stdcall GridCellMetrics_009A6FD7(cIGZCellTarget_009A6FD7 *target, cGridCellRec_009A6FD7 *cell, cRZRect *rect, int32_t *vertical, int32_t *colorA, int32_t *colorB);

// (the framework service at 0x00913C72 seen through its control factory, slot 17)
class cIGZCtlFactory_009A6FD7 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual cIGZScrollBarB_009A6FD7 *CreateControl(uint32_t clsid, int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // slot 17
};
cIGZCtlFactory_009A6FD7 *RZGetCtlFactory_009A6FD7();   // 0x00913C72

// creates the scroll bars the grid's flags ask for and gives them their image
#pragma code_seg(".text$009A6FD7")
bool cGZWinGrid_009A6FD7::Method9A6FD7(bool vertical, bool horizontal)
{
	bool changed = false;
	if (vertical && (flags & 4) && !scrollBarV)
	{
		changed = true;
		scrollBarV = RZGetCtlFactory_009A6FD7()->CreateControl(0x1A7C4511, 2, 0, 100, 0);
		if (scrollBarV)
		{
			if (scrollImageV)
			{
				if (scrollAreaV.IsEmpty())
					scrollBarV->SetImage(scrollImageV->GetRect(), scrollImageV, 0);
				else
					scrollBarV->SetImage(&scrollAreaV, scrollImageV, 0);
			}
			cIGZWin *focused = GetFocusWindow();
			ChildAdd(scrollBarV->AsIGZWin());
			FocusWindow(focused);
		}
		else
			ClearFlag_009A6FD7(4);
	}
	if (horizontal && (flags & 2) && !scrollBarH)
	{
		changed = true;
		scrollBarH = RZGetCtlFactory_009A6FD7()->CreateControl(0x1A7C4510, 1, 0, 100, 0);
		if (scrollBarH)
		{
			if (scrollImageH)
			{
				if (scrollAreaH.IsEmpty())
					scrollBarH->SetImage(scrollImageH->GetRect(), scrollImageH, 0);
				else
					scrollBarH->SetImage(&scrollAreaH, scrollImageH, 0);
			}
			cIGZWin *focused = GetFocusWindow();
			ChildAdd(scrollBarH->AsIGZWin());
			FocusWindow(focused);
		}
		else
			ClearFlag_009A6FD7(2);
	}
	if (changed)
		layoutDirty = true;
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
