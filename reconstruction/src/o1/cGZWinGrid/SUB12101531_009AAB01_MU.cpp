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
#include <math.h>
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
#include <math.h>
#pragma warning(disable: 4716)

// ---- cGZWinGrid_009AAB01 (name from the Mac build symbols; interface ID 0xDAA6B9BE =
// cIGZWinGrid_009AAB01): a scrollable table of cells. Like cGZWinBtn the interface is the
// FIRST base (cIGZWinGrid_009AAB01 at +0, cGZWin at +4, own members from +0xDC). cGZWin
// overrides are compiled with `this` at +4. Interface slots are numbered; the
// ones the code makes clear carry the Mac symbol names (inferred).

struct cBitFlags_009AAB01
{
	uint32_t value;
	operator uint32_t() const { return value; }
	cBitFlags_009AAB01 &operator=(uint32_t v) { value = v; return *this; }
	void Toggle_009AAB01(uint32_t bit) { value = (value & bit) ? (value & ~bit) : (value | bit); }
};

// (members with destructors, as the grid's destructor shows them; each
// destructor is a function of its own)
struct cMember170_009AAB01 { ~cMember170_009AAB01(); uint8_t d[0x24]; };   // 0x00A6D837
struct cMember194_009AAB01 { ~cMember194_009AAB01(); uint8_t d[4]; };   // 0x0096EDBC
struct cGridSet22C_009AAB01 { ~cGridSet22C_009AAB01(); uint8_t d[0xC]; };   // 0x009A8FBE
struct cGridSet25X_009AAB01 { ~cGridSet25X_009AAB01(); uint8_t d[0xC]; };   // 0x009A8FD5
struct cGridMap2A8_009AAB01 { ~cGridMap2A8_009AAB01(); uint8_t d[0xC]; };   // 0x00671290
struct cGridRowsA_009AAB01 { ~cGridRowsA_009AAB01(); uint8_t d[0xC]; };   // 0x009AB80B
struct cGridRowsB_009AAB01 { ~cGridRowsB_009AAB01(); uint8_t d[0xC]; };   // 0x009AB822
struct cGridMatrixA_009AAB01
{
	~cGridMatrixA_009AAB01() { Reset(); }
	bool Reset();         // 0x009AB9AB
	void ClearRows_009AAB01();     // 0x009AB5C1
	cGridRowsA_009AAB01 rows;
	int32_t cellCount;
	int32_t rowMin, rowMax, colMin, colMax;
	bool fixed;
};
struct cGridMatrixB_009AAB01
{
	~cGridMatrixB_009AAB01() { Reset(); }
	bool Reset();         // 0x009AB9C5
	void ClearRows_009AAB01();     // 0x009AB5EA
	cGridRowsB_009AAB01 rows;
	int32_t cellCount;
	int32_t rowMin, rowMax, colMin, colMax;
	bool fixed;
};

class cIGZCtlA_009AAB01 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};

// (the nine-word cell format a grid keeps as its default: the font first)
struct cCellFormat_009AAB01
{
	cIGZUnknown *font;
	uint32_t rest[8];
};

class __declspec(novtable) cIGZWinGrid_009AAB01 : public cIGZUnknown
{
public:
	virtual bool Initialize() = 0;   // 3
	virtual void Slot04() = 0;   // 4
	virtual cIGZWin * AsIGZWin() = 0;   // 5
	virtual bool Slot06() = 0;   // 6
	virtual void SetGridArea_009AAB01(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;   // 7
	virtual bool GetGridArea_009AAB01(cRZRect *out) = 0;   // 8
	virtual bool GetCellArea_009AAB01(cRZRect *out) = 0;   // 9
	virtual void SetFlagBits_009AAB01(uint32_t flag) = 0;   // 10
	virtual void SetFlags_009AAB01(uint32_t flags) = 0;   // 11
	virtual void ClearFlag_009AAB01(uint32_t flag) = 0;   // 12
	virtual bool IsFlagSet_009AAB01(uint32_t flag) = 0;   // 13
	virtual uint32_t GetFlags_009AAB01() = 0;   // 14
	virtual void SetDefaultFont_009AAB01(cIGZFont *font) = 0;   // 15
	virtual cIGZFont * GetDefaultFont_009AAB01() = 0;   // 16
	virtual bool SetDefaultFontColor_009AAB01(uint32_t color, uint32_t index) = 0;   // 17
	virtual bool GetDefaultFontColor_009AAB01(uint32_t *color, uint32_t index) = 0;   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 20
	virtual bool SetDefaultTextWrapping_009AAB01(bool wrap) = 0;   // 21
	virtual bool GetDefaultTextWrapping_009AAB01() = 0;   // 22
	virtual bool GetGutters_009AAB01(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 23
	virtual bool SetGutters_009AAB01(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 24
	virtual bool GetCellGutters_009AAB01(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 25
	virtual bool SetCellGutters_009AAB01(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 26
	virtual void SetOutlineUse_009AAB01(bool use, uint32_t color) = 0;   // 27
	virtual void Slot28() = 0;   // 28
	virtual int32_t PauseRecalculations_009AAB01(bool pause) = 0;   // 29
	virtual bool Slot30_009AAB01(int32_t columns, int32_t selectionRule, bool flag) = 0;   // 30
	virtual bool ScrollCellsVertically_009AAB01(int32_t amount) = 0;   // 31
	virtual bool ScrollCellsHorizontally_009AAB01(int32_t amount) = 0;   // 32
	virtual bool ScrollPagesVertically_009AAB01(int32_t pages) = 0;   // 33
	virtual bool ScrollPagesHorizontally_009AAB01(int32_t pages) = 0;   // 34
	virtual bool ScrollToColumn_009AAB01(int32_t x) = 0;   // 35
	virtual bool ScrollToRow_009AAB01(int32_t y) = 0;   // 36
	virtual bool ScrollToCell_009AAB01(int32_t column, int32_t row) = 0;   // 37
	virtual bool GetSelectionRules_009AAB01(int32_t *a, int32_t *b) = 0;   // 38
	virtual bool SetSelectionRules_009AAB01(int32_t a, int32_t b) = 0;   // 39
	virtual uint32_t GetSelectionCount_009AAB01() = 0;   // 40
	virtual bool Slot41_009AAB01(int32_t *cells, int32_t *count) = 0;   // 41
	virtual bool Slot42_009AAB01(int32_t *column, int32_t *row) = 0;   // 42
	virtual bool Slot43_009AAB01(int32_t a, int32_t b) = 0;   // 43
	virtual bool Slot44_009AAB01(int32_t a, int32_t b, int32_t c) = 0;   // 44
	virtual bool Slot45_009AAB01(int32_t a, int32_t b) = 0;   // 45
	virtual bool Slot46() = 0;   // 46
	virtual bool EnableFixedRanges_009AAB01(bool columns, bool rows) = 0;   // 47
	virtual bool SetCellLimits_009AAB01(int32_t columns, int32_t rows) = 0;   // 48
	virtual bool GetCellLimits_009AAB01(int32_t *columns, int32_t *rows) = 0;   // 49
	virtual bool Slot50(cRZRect *out) = 0;   // 50
	virtual bool GetCellVisibleRange_009AAB01(cRZRect *range) = 0;   // 51
	virtual bool IsColumnWithinBounds_009AAB01(int32_t column) = 0;   // 52
	virtual bool IsRowWithinBounds_009AAB01(int32_t row) = 0;   // 53
	virtual bool IsCellWithinBounds_009AAB01(int32_t column, int32_t row) = 0;   // 54
	virtual bool GetMostRecentlyAddedCell_009AAB01(int32_t *column, int32_t *row) = 0;   // 55
	virtual bool SetBackgroundColor_009AAB01(uint32_t color) = 0;   // 56
	virtual bool SetBackgroundBitmap_009AAB01(cIGZUnknown *bitmap) = 0;   // 57
	virtual bool SetGridColors_009AAB01(uint32_t a, uint32_t b) = 0;   // 58
	virtual void Slot59_009AAB01() = 0;   // 59
	virtual bool SetDefaultTextAlignment_009AAB01(int32_t alignment) = 0;   // 60
	virtual bool Slot61_009AAB01(int32_t first, int32_t count, bool value) = 0;   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value) = 0;   // 62
	virtual void Slot63() = 0;   // 63
	virtual void SetDefaultColumnWidth_009AAB01(int32_t width) = 0;   // 64
	virtual bool Slot65_009AAB01(int32_t first, int32_t count, int32_t value) = 0;   // 65
	virtual void SetDefaultRowHeight_009AAB01(int32_t height) = 0;   // 66
	virtual bool Slot67_009AAB01(int32_t first, int32_t count, int32_t value) = 0;   // 67
	virtual void Slot68_009AAB01() = 0;   // 68
	virtual void Slot69_009AAB01() = 0;   // 69
	virtual int32_t GetColumnWidth_009AAB01(int32_t first, int32_t count) = 0;   // 70
	virtual int32_t GetRowHeight_009AAB01(int32_t first, int32_t count) = 0;   // 71
	virtual bool Slot72_009AAB01(int32_t index, cRZRect *out) = 0;   // 72
	virtual bool Slot73_009AAB01(int32_t index, cRZRect *out) = 0;   // 73
	virtual bool EnableHeaders_009AAB01(bool columns, bool rows) = 0;   // 74
	virtual bool GetHeaderSizes_009AAB01(int32_t *a, int32_t *b) = 0;   // 75
	virtual bool SetHeaderSizes_009AAB01(int32_t a, int32_t b) = 0;   // 76
	virtual bool SetHeadingFormat_009AAB01(const cCellFormat_009AAB01 *format) = 0;   // 77
	virtual bool GetColumnHeading_009AAB01(int32_t index, cIGZString *out) = 0;   // 78
	virtual bool SetColumnHeading_009AAB01(int32_t index, cIGZString *text) = 0;   // 79
	virtual bool GetRowHeading_009AAB01(int32_t index, cIGZString *out) = 0;   // 80
	virtual bool SetRowHeading_009AAB01(int32_t index, cIGZString *text) = 0;   // 81
	virtual bool ClearAllRowHeadings_009AAB01() = 0;   // 82
	virtual bool ClearAllColumnHeadings_009AAB01() = 0;   // 83
	virtual void Slot84_009AAB01() = 0;   // 84
	virtual void Slot85_009AAB01() = 0;   // 85
	virtual void Slot86_009AAB01() = 0;   // 86
	virtual bool Slot87_009AAB01(int32_t a, int32_t b) = 0;   // 87
	virtual bool Slot88_009AAB01(int32_t a, int32_t b) = 0;   // 88
	virtual bool Slot89_009AAB01(int32_t a, int32_t b, int32_t c) = 0;   // 89
	virtual void Slot90_009AAB01() = 0;   // 90
	virtual void Slot91_009AAB01() = 0;   // 91
	virtual void Slot92_009AAB01() = 0;   // 92
	virtual void Slot93_009AAB01() = 0;   // 93
	virtual void Slot94_009AAB01() = 0;   // 94
	virtual bool Slot95_009AAB01(int32_t a, int32_t b, uint32_t *out) = 0;   // 95
	virtual bool Slot96_009AAB01(int32_t a, int32_t b) = 0;   // 96
	virtual bool Slot97_009AAB01(int32_t x, int32_t y, int32_t w, int32_t h) = 0;   // 97
	virtual bool Slot98_009AAB01() = 0;   // 98
	virtual void Slot99_009AAB01() = 0;   // 99
	virtual void Slot100() = 0;   // 100
	virtual void Slot101_009AAB01() = 0;   // 101
	virtual void Slot102_009AAB01() = 0;   // 102
	virtual void Slot103_009AAB01() = 0;   // 103
	virtual bool IsCellVisible_009AAB01(int32_t column, int32_t row) = 0;   // 104
	virtual bool MakeCellVisible_009AAB01(int32_t column, int32_t row) = 0;   // 105
	virtual bool Slot106_009AAB01(int32_t a, int32_t b, cRZRect *out) = 0;   // 106
	virtual bool GetFirstVisibleCell_009AAB01(int32_t *column, int32_t *row) = 0;   // 107
	virtual bool SetFirstVisibleCell_009AAB01(int32_t column, int32_t row) = 0;   // 108
	virtual bool GetVisibleColumnAndRowCount_009AAB01(float *columns, float *rows) = 0;   // 109
	virtual bool Slot110_009AAB01(int32_t x, int32_t z, int32_t *kind, int32_t *cell) = 0;   // 110
	virtual void Slot111_009AAB01() = 0;   // 111
	virtual void Slot112_009AAB01() = 0;   // 112
	virtual bool Slot113_009AAB01(int32_t a, int32_t b, uint32_t *out) = 0;   // 113
	virtual void Slot114_009AAB01() = 0;   // 114
	virtual bool Slot115_009AAB01(int32_t a, int32_t b, uint32_t *out) = 0;   // 115
	virtual void Slot116_009AAB01() = 0;   // 116
	virtual void Slot117_009AAB01() = 0;   // 117
	virtual void Slot118_009AAB01() = 0;   // 118
	virtual bool Slot119_009AAB01(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 119
	virtual cIGZUnknown * GetCellExtraData_009AAB01(int32_t column, int32_t row) = 0;   // 120
	virtual bool Slot121_009AAB01(int32_t key, int32_t value) = 0;   // 121
	virtual int32_t Slot122_009AAB01(int32_t key) = 0;   // 122
	virtual bool Slot123_009AAB01(int32_t key, int32_t value) = 0;   // 123
	virtual int32_t Slot124_009AAB01(int32_t key) = 0;   // 124
	virtual bool SetExtraData_009AAB01(void *data) = 0;   // 125
	virtual void * GetExtraData_009AAB01() = 0;   // 126
	virtual bool GetCellExtraDataObject_009AAB01(int32_t column, int32_t row, uint32_t iid, void **out) = 0;   // 127
	virtual bool Slot128_009AAB01(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 128
	virtual bool GetExtraDataObject_009AAB01(uint32_t iid, void **out) = 0;   // 129
	virtual bool SetExtraDataObject_009AAB01(cIGZUnknown *object) = 0;   // 130
	virtual void Slot131_009AAB01() = 0;   // 131
	virtual void Slot132_009AAB01() = 0;   // 132
	virtual void Slot133_009AAB01() = 0;   // 133
	virtual bool SetOwnerDrawNotification_009AAB01(cIGZUnknown *buffer) = 0;   // 134
	virtual bool GetBufferToDrawTo_009AAB01(cIGZBuffer **buffer, cRZRect *rect) = 0;   // 135
	virtual bool SetScrollBarImageVertical_009AAB01(cIGZUnknown *image, const cRZRect *area) = 0;   // 136
	virtual bool SetScrollBarImageHorizontal_009AAB01(cIGZUnknown *image, const cRZRect *area) = 0;   // 137
	virtual bool SetSoundID_009AAB01(int32_t index, uint32_t soundID) = 0;   // 138
	virtual bool MakeDropDown_009AAB01() = 0;   // 139
	virtual bool GetMatrixData_009AAB01(void **matrix) = 0;   // 140
	virtual bool Slot141_009AAB01(int32_t index) = 0;   // 141
};

class cGZWinGrid_009AAB01 : public cIGZWinGrid_009AAB01, public cGZWin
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
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);
	virtual bool GZOnSetFocus(cIGZWin *lostFocus);
	virtual bool GZOnKillFocus(cIGZWin *gainedFocus);
	virtual bool GZOnCharacter(uint8_t character);
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual ~cGZWinGrid_009AAB01();
	virtual bool Initialize();   // 3
	virtual void Slot04();   // 4
	virtual cIGZWin * AsIGZWin();   // 5
	virtual bool Slot06();   // 6
	virtual void SetGridArea_009AAB01(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 7
	virtual bool GetGridArea_009AAB01(cRZRect *out);   // 8
	virtual bool GetCellArea_009AAB01(cRZRect *out);   // 9
	virtual void SetFlagBits_009AAB01(uint32_t flag);   // 10
	virtual void SetFlags_009AAB01(uint32_t flags);   // 11
	virtual void ClearFlag_009AAB01(uint32_t flag);   // 12
	virtual bool IsFlagSet_009AAB01(uint32_t flag);   // 13
	virtual uint32_t GetFlags_009AAB01();   // 14
	virtual void SetDefaultFont_009AAB01(cIGZFont *font);   // 15
	virtual cIGZFont * GetDefaultFont_009AAB01();   // 16
	virtual bool SetDefaultFontColor_009AAB01(uint32_t color, uint32_t index);   // 17
	virtual bool GetDefaultFontColor_009AAB01(uint32_t *color, uint32_t index);   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count);   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count);   // 20
	virtual bool SetDefaultTextWrapping_009AAB01(bool wrap);   // 21
	virtual bool GetDefaultTextWrapping_009AAB01();   // 22
	virtual bool GetGutters_009AAB01(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 23
	virtual bool SetGutters_009AAB01(int32_t a, int32_t b, int32_t c, int32_t d);   // 24
	virtual bool GetCellGutters_009AAB01(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 25
	virtual bool SetCellGutters_009AAB01(int32_t a, int32_t b, int32_t c, int32_t d);   // 26
	virtual void SetOutlineUse_009AAB01(bool use, uint32_t color);   // 27
	virtual void Slot28();   // 28
	virtual int32_t PauseRecalculations_009AAB01(bool pause);   // 29
	virtual bool Slot30_009AAB01(int32_t columns, int32_t selectionRule, bool flag);   // 30
	virtual bool ScrollCellsVertically_009AAB01(int32_t amount);   // 31
	virtual bool ScrollCellsHorizontally_009AAB01(int32_t amount);   // 32
	virtual bool ScrollPagesVertically_009AAB01(int32_t pages);   // 33
	virtual bool ScrollPagesHorizontally_009AAB01(int32_t pages);   // 34
	virtual bool ScrollToColumn_009AAB01(int32_t x);   // 35
	virtual bool ScrollToRow_009AAB01(int32_t y);   // 36
	virtual bool ScrollToCell_009AAB01(int32_t column, int32_t row);   // 37
	virtual bool GetSelectionRules_009AAB01(int32_t *a, int32_t *b);   // 38
	virtual bool SetSelectionRules_009AAB01(int32_t a, int32_t b);   // 39
	virtual uint32_t GetSelectionCount_009AAB01();   // 40
	virtual bool Slot41_009AAB01(int32_t *cells, int32_t *count);   // 41
	virtual bool Slot42_009AAB01(int32_t *column, int32_t *row);   // 42
	virtual bool Slot43_009AAB01(int32_t a, int32_t b);   // 43
	virtual bool Slot44_009AAB01(int32_t a, int32_t b, int32_t c);   // 44
	virtual bool Slot45_009AAB01(int32_t a, int32_t b);   // 45
	virtual bool Slot46();   // 46
	virtual bool EnableFixedRanges_009AAB01(bool columns, bool rows);   // 47
	virtual bool SetCellLimits_009AAB01(int32_t columns, int32_t rows);   // 48
	virtual bool GetCellLimits_009AAB01(int32_t *columns, int32_t *rows);   // 49
	virtual bool Slot50(cRZRect *out);   // 50
	virtual bool GetCellVisibleRange_009AAB01(cRZRect *range);   // 51
	virtual bool IsColumnWithinBounds_009AAB01(int32_t column);   // 52
	virtual bool IsRowWithinBounds_009AAB01(int32_t row);   // 53
	virtual bool IsCellWithinBounds_009AAB01(int32_t column, int32_t row);   // 54
	virtual bool GetMostRecentlyAddedCell_009AAB01(int32_t *column, int32_t *row);   // 55
	virtual bool SetBackgroundColor_009AAB01(uint32_t color);   // 56
	virtual bool SetBackgroundBitmap_009AAB01(cIGZUnknown *bitmap);   // 57
	virtual bool SetGridColors_009AAB01(uint32_t a, uint32_t b);   // 58
	virtual void Slot59_009AAB01();   // 59
	virtual bool SetDefaultTextAlignment_009AAB01(int32_t alignment);   // 60
	virtual bool Slot61_009AAB01(int32_t first, int32_t count, bool value);   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value);   // 62
	virtual void Slot63();   // 63
	virtual void SetDefaultColumnWidth_009AAB01(int32_t width);   // 64
	virtual bool Slot65_009AAB01(int32_t first, int32_t count, int32_t value);   // 65
	virtual void SetDefaultRowHeight_009AAB01(int32_t height);   // 66
	virtual bool Slot67_009AAB01(int32_t first, int32_t count, int32_t value);   // 67
	virtual void Slot68_009AAB01();   // 68
	virtual void Slot69_009AAB01();   // 69
	virtual int32_t GetColumnWidth_009AAB01(int32_t first, int32_t count);   // 70
	virtual int32_t GetRowHeight_009AAB01(int32_t first, int32_t count);   // 71
	virtual bool Slot72_009AAB01(int32_t index, cRZRect *out);   // 72
	virtual bool Slot73_009AAB01(int32_t index, cRZRect *out);   // 73
	virtual bool EnableHeaders_009AAB01(bool columns, bool rows);   // 74
	virtual bool GetHeaderSizes_009AAB01(int32_t *a, int32_t *b);   // 75
	virtual bool SetHeaderSizes_009AAB01(int32_t a, int32_t b);   // 76
	virtual bool SetHeadingFormat_009AAB01(const cCellFormat_009AAB01 *format);   // 77
	virtual bool GetColumnHeading_009AAB01(int32_t index, cIGZString *out);   // 78
	virtual bool SetColumnHeading_009AAB01(int32_t index, cIGZString *text);   // 79
	virtual bool GetRowHeading_009AAB01(int32_t index, cIGZString *out);   // 80
	virtual bool SetRowHeading_009AAB01(int32_t index, cIGZString *text);   // 81
	virtual bool ClearAllRowHeadings_009AAB01();   // 82
	virtual bool ClearAllColumnHeadings_009AAB01();   // 83
	virtual void Slot84_009AAB01();   // 84
	virtual void Slot85_009AAB01();   // 85
	virtual void Slot86_009AAB01();   // 86
	virtual bool Slot87_009AAB01(int32_t a, int32_t b);   // 87
	virtual bool Slot88_009AAB01(int32_t a, int32_t b);   // 88
	virtual bool Slot89_009AAB01(int32_t a, int32_t b, int32_t c);   // 89
	virtual void Slot90_009AAB01();   // 90
	virtual void Slot91_009AAB01();   // 91
	virtual void Slot92_009AAB01();   // 92
	virtual void Slot93_009AAB01();   // 93
	virtual void Slot94_009AAB01();   // 94
	virtual bool Slot95_009AAB01(int32_t a, int32_t b, uint32_t *out);   // 95
	virtual bool Slot96_009AAB01(int32_t a, int32_t b);   // 96
	virtual bool Slot97_009AAB01(int32_t x, int32_t y, int32_t w, int32_t h);   // 97
	virtual bool Slot98_009AAB01();   // 98
	virtual void Slot99_009AAB01();   // 99
	virtual void Slot100();   // 100
	virtual void Slot101_009AAB01();   // 101
	virtual void Slot102_009AAB01();   // 102
	virtual void Slot103_009AAB01();   // 103
	virtual bool IsCellVisible_009AAB01(int32_t column, int32_t row);   // 104
	virtual bool MakeCellVisible_009AAB01(int32_t column, int32_t row);   // 105
	virtual bool Slot106_009AAB01(int32_t a, int32_t b, cRZRect *out);   // 106
	virtual bool GetFirstVisibleCell_009AAB01(int32_t *column, int32_t *row);   // 107
	virtual bool SetFirstVisibleCell_009AAB01(int32_t column, int32_t row);   // 108
	virtual bool GetVisibleColumnAndRowCount_009AAB01(float *columns, float *rows);   // 109
	virtual bool Slot110_009AAB01(int32_t x, int32_t z, int32_t *kind, int32_t *cell);   // 110
	virtual void Slot111_009AAB01();   // 111
	virtual void Slot112_009AAB01();   // 112
	virtual bool Slot113_009AAB01(int32_t a, int32_t b, uint32_t *out);   // 113
	virtual void Slot114_009AAB01();   // 114
	virtual bool Slot115_009AAB01(int32_t a, int32_t b, uint32_t *out);   // 115
	virtual void Slot116_009AAB01();   // 116
	virtual void Slot117_009AAB01();   // 117
	virtual void Slot118_009AAB01();   // 118
	virtual bool Slot119_009AAB01(int32_t a, int32_t b, cIGZUnknown *object);   // 119
	virtual cIGZUnknown * GetCellExtraData_009AAB01(int32_t column, int32_t row);   // 120
	virtual bool Slot121_009AAB01(int32_t key, int32_t value);   // 121
	virtual int32_t Slot122_009AAB01(int32_t key);   // 122
	virtual bool Slot123_009AAB01(int32_t key, int32_t value);   // 123
	virtual int32_t Slot124_009AAB01(int32_t key);   // 124
	virtual bool SetExtraData_009AAB01(void *data);   // 125
	virtual void * GetExtraData_009AAB01();   // 126
	virtual bool GetCellExtraDataObject_009AAB01(int32_t column, int32_t row, uint32_t iid, void **out);   // 127
	virtual bool Slot128_009AAB01(int32_t a, int32_t b, cIGZUnknown *object);   // 128
	virtual bool GetExtraDataObject_009AAB01(uint32_t iid, void **out);   // 129
	virtual bool SetExtraDataObject_009AAB01(cIGZUnknown *object);   // 130
	virtual void Slot131_009AAB01();   // 131
	virtual void Slot132_009AAB01();   // 132
	virtual void Slot133_009AAB01();   // 133
	virtual bool SetOwnerDrawNotification_009AAB01(cIGZUnknown *buffer);   // 134
	virtual bool GetBufferToDrawTo_009AAB01(cIGZBuffer **buffer, cRZRect *rect);   // 135
	virtual bool SetScrollBarImageVertical_009AAB01(cIGZUnknown *image, const cRZRect *area);   // 136
	virtual bool SetScrollBarImageHorizontal_009AAB01(cIGZUnknown *image, const cRZRect *area);   // 137
	virtual bool SetSoundID_009AAB01(int32_t index, uint32_t soundID);   // 138
	virtual bool MakeDropDown_009AAB01();   // 139
	virtual bool GetMatrixData_009AAB01(void **matrix);   // 140
	virtual bool Slot141_009AAB01(int32_t index);   // 141
	bool Method9ABAEF_009AAB01();   // 0x009ABAEF
	bool Method9A82C6_009AAB01();   // 0x009A82C6
	bool Method9A6FD7_009AAB01(int32_t vertical, int32_t horizontal);   // 0x009A6FD7
	void Method9A5CEE_009AAB01();   // 0x009A5CEE
	bool Method9A71FD_009AAB01();
	bool Method9A7405_009AAB01();
	void Method9A85B6_009AAB01(uint32_t key, uint32_t modifiers);   // 0x009A85B6
	bool Method9A7178_009AAB01(bool vertical, bool horizontal);   // 0x009A7178
	bool Method9AAB01(int32_t a, int32_t b, void *p, bool flag);   // 0x009AAB01
	void Method9AEE63_009AAB01();   // 0x009AEE63
	int32_t Method9AD684_009AAB01(int32_t index);   // 0x009AD684
	int32_t Method9AE387_009AAB01(int32_t index);   // 0x009AE387
	void Finalize_009AAB01();   // 0x009A5CD7
	void RequestRedraw_009AAB01();   // 0x009A5FAA
	void ScrollPageVertically_009AAB01(bool backward);   // 0x009A5F23
	void ScrollPageHorizontally_009AAB01(bool backward);   // 0x009A5F48

protected:
	cBitFlags_009AAB01 flags;   // +0xDC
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
	uint8_t pad16C[4];
	cMember170_009AAB01 m170;   // +0x170
	cMember194_009AAB01 m194;   // +0x194
	int32_t defaultTextAlignment;   // +0x198
	cGridMatrixA_009AAB01 m19C;   // +0x19C
	cGridMatrixA_009AAB01 m1C0;   // +0x1C0
	cGridMatrixB_009AAB01 m1E4;   // +0x1E4
	cIGZFont * defaultFont;   // +0x208
	uint32_t fontColors[6];   // +0x20C
	uint8_t pad224[8];
	cGridSet22C_009AAB01 set22C;   // +0x22C
	int32_t lastKind;   // +0x238
	int32_t lastCellA;   // +0x23C
	int32_t lastCellB;   // +0x240
	int32_t lastKind2;   // +0x244
	int32_t lastCell2A;   // +0x248
	int32_t lastCell2B;   // +0x24C
	cGridSet25X_009AAB01 set250;   // +0x250
	cGridSet25X_009AAB01 set25C;   // +0x25C
	cIGZUnknown * extraObject;   // +0x268
	cIGZUnknown * scrollBarV;   // +0x26C
	cIGZUnknown * scrollBarH;   // +0x270
	cIGZUnknown * scrollImageV;   // +0x274
	cIGZUnknown * scrollImageH;   // +0x278
	cRZRect scrollAreaV;   // +0x27C
	cRZRect scrollAreaH;   // +0x28C
	uint32_t soundIDs[3];   // +0x29C
	cGridMap2A8_009AAB01 m2A8;   // +0x2A8
	cGridMap2A8_009AAB01 m2B4;   // +0x2B4
	cCellFormat_009AAB01 cellFormat;   // +0x2C0
};
#pragma code_seg()
struct cGridSelNode_009AAB01
{
	cGridSelNode_009AAB01 *next;
	cGridSelNode_009AAB01 *prev;
	int32_t column;
	int32_t row;
};
struct cGridSelList_009AAB01
{
	cGridSelNode_009AAB01 *head;
	bool empty() const { return head->next == head; }
	cGridSelNode_009AAB01 &front() { return *head->next; }
	void Unknown9A841F_009AAB01();   // 0x009A841F
	void Unknown89408D_009AAB01(int32_t *cell);   // 0x0089408D
};


// (helpers the cell code calls: the matrix lookup inside the grid, the
// per-kind worker, and two free helpers; each is a function of its own)
struct cH8CellMap_009AAB01
{
	bool Lookup(int32_t a, int32_t b, void *out);   // 0x009A9BD7
};
struct cH8Grid_009AAB01
{
	void Unknown9A9837(int32_t a, int32_t b, cIGZUnknown *obj);   // 0x009A9837
};
struct cH8Obj_009AAB01 : public cIGZUnknown
{
	virtual void Slot03(); virtual void Slot04(); virtual void Slot05(); virtual void Slot06();
	virtual void Slot07(); virtual void Slot08(); virtual void Slot09(); virtual void Slot10();
	virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
	virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18();
	virtual void Slot19(); virtual void Slot20(); virtual void Slot21(); virtual void Slot22();
	virtual void Slot23(); virtual void Slot24(); virtual void Slot25(); virtual void Slot26_009AAB01();
	virtual void Slot27(); virtual void Slot28(int32_t value);
};
struct cH8Cell_009AAB01
{
	int32_t kind;   // +0
	uint8_t pad4[8];
	cIGZUnknown *obj;   // +0xC
	cIGZUnknown **slot10;   // +0x10
	cIGZUnknown *obj14;   // +0x14
};
void Unknown9A5C20_009AAB01(void *p);   // 0x009A5C20
void Unknown9A5C9F_009AAB01(void *p);   // 0x009A5C9F
#pragma code_seg(".text$009AAB01")
bool cGZWinGrid_009AAB01::Method9AAB01(int32_t a, int32_t b, void *p, bool flag)
{
	cH8Cell_009AAB01 *node = (cH8Cell_009AAB01 *)p;
	if (!node)
	{
		if (reinterpret_cast<cH8CellMap_009AAB01 *>((char *)this + 0x1E4)->Lookup(a, b, &p))
			node = *(cH8Cell_009AAB01 **)p;
	}
	if (node)
	{
	switch (node->kind)
	{
	case 1:
		reinterpret_cast<cH8Grid_009AAB01 *>(this)->Unknown9A9837(a, b, node->obj);
		node->obj = 0;
		break;
	case 2:
		if (node->obj)
			static_cast<cH8Obj_009AAB01 *>(node->obj)->Slot28(1);
		node->obj = 0;
		break;
	case 4:
		node->obj->Release();
		node->obj = 0;
		break;
	}
	if (node->slot10)
	{
		if (*node->slot10)
			(*node->slot10)->Release();
		Unknown9A5C20_009AAB01(node->slot10);
		node->slot10 = 0;
	}
	if (node->obj14)
	{
		if (*(int32_t *)((char *)this + 0x188) == 2)
			node->obj14->Release();
		node->obj14 = 0;
	}
	if (flag)
		Unknown9A5C9F_009AAB01(node);
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: e3-b; model claude-fable-5-2
