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

// ---- cGZWinGrid_009ACC5A (name from the Mac build symbols; interface ID 0xDAA6B9BE =
// cIGZWinGrid_009ACC5A): a scrollable table of cells. Like cGZWinBtn the interface is the
// FIRST base (cIGZWinGrid_009ACC5A at +0, cGZWin at +4, own members from +0xDC). cGZWin
// overrides are compiled with `this` at +4. Interface slots are numbered; the
// ones the code makes clear carry the Mac symbol names (inferred).

struct cBitFlags_009ACC5A
{
	uint32_t value;
	operator uint32_t() const { return value; }
	cBitFlags_009ACC5A &operator=(uint32_t v) { value = v; return *this; }
	void Toggle_009ACC5A(uint32_t bit) { value = (value & bit) ? (value & ~bit) : (value | bit); }
};

// (members with destructors, as the grid's destructor shows them; each
// destructor is a function of its own)
struct cMember170_009ACC5A { ~cMember170_009ACC5A(); uint8_t d[0x24]; };   // 0x00A6D837
struct cMember194_009ACC5A { ~cMember194_009ACC5A(); uint8_t d[4]; };   // 0x0096EDBC
struct cGridSet22C_009ACC5A { ~cGridSet22C_009ACC5A(); uint8_t d[0xC]; };   // 0x009A8FBE
struct cGridSet25X_009ACC5A { ~cGridSet25X_009ACC5A(); uint8_t d[0xC]; };   // 0x009A8FD5
struct cGridMap2A8_009ACC5A { ~cGridMap2A8_009ACC5A(); uint8_t d[0xC]; };   // 0x00671290
struct cGridRowsA_009ACC5A { ~cGridRowsA_009ACC5A(); uint8_t d[0xC]; };   // 0x009AB80B
struct cGridRowsB_009ACC5A { ~cGridRowsB_009ACC5A(); uint8_t d[0xC]; };   // 0x009AB822
struct cGridMatrixA_009ACC5A
{
	~cGridMatrixA_009ACC5A() { Reset(); }
	bool Reset();         // 0x009AB9AB
	void ClearRows_009ACC5A();     // 0x009AB5C1
	cGridRowsA_009ACC5A rows;
	int32_t cellCount;
	int32_t rowMin, rowMax, colMin, colMax;
	bool fixed;
};
struct cGridMatrixB_009ACC5A
{
	~cGridMatrixB_009ACC5A() { Reset(); }
	bool Reset();         // 0x009AB9C5
	void ClearRows_009ACC5A();     // 0x009AB5EA
	cGridRowsB_009ACC5A rows;
	int32_t cellCount;
	int32_t rowMin, rowMax, colMin, colMax;
	bool fixed;
};

class cIGZCtlA_009ACC5A : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};

// (the nine-word cell format a grid keeps as its default: the font first)
struct cCellFormat_009ACC5A
{
	cIGZUnknown *font;
	uint32_t rest[8];
};

class __declspec(novtable) cIGZWinGrid_009ACC5A : public cIGZUnknown
{
public:
	virtual bool Initialize() = 0;   // 3
	virtual void Slot04() = 0;   // 4
	virtual cIGZWin * AsIGZWin() = 0;   // 5
	virtual bool Slot06() = 0;   // 6
	virtual void SetGridArea_009ACC5A(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;   // 7
	virtual bool GetGridArea_009ACC5A(cRZRect *out) = 0;   // 8
	virtual bool GetCellArea_009ACC5A(cRZRect *out) = 0;   // 9
	virtual void SetFlagBits_009ACC5A(uint32_t flag) = 0;   // 10
	virtual void SetFlags_009ACC5A(uint32_t flags) = 0;   // 11
	virtual void ClearFlag_009ACC5A(uint32_t flag) = 0;   // 12
	virtual bool IsFlagSet_009ACC5A(uint32_t flag) = 0;   // 13
	virtual uint32_t GetFlags_009ACC5A() = 0;   // 14
	virtual void SetDefaultFont_009ACC5A(cIGZFont *font) = 0;   // 15
	virtual cIGZFont * GetDefaultFont_009ACC5A() = 0;   // 16
	virtual bool SetDefaultFontColor_009ACC5A(uint32_t color, uint32_t index) = 0;   // 17
	virtual bool GetDefaultFontColor_009ACC5A(uint32_t *color, uint32_t index) = 0;   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 20
	virtual bool SetDefaultTextWrapping_009ACC5A(bool wrap) = 0;   // 21
	virtual bool GetDefaultTextWrapping_009ACC5A() = 0;   // 22
	virtual bool GetGutters_009ACC5A(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 23
	virtual bool SetGutters_009ACC5A(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 24
	virtual bool GetCellGutters_009ACC5A(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 25
	virtual bool SetCellGutters_009ACC5A(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 26
	virtual void SetOutlineUse_009ACC5A(bool use, uint32_t color) = 0;   // 27
	virtual void Slot28() = 0;   // 28
	virtual int32_t PauseRecalculations_009ACC5A(bool pause) = 0;   // 29
	virtual bool Slot30_009ACC5A(int32_t columns, int32_t selectionRule, bool flag) = 0;   // 30
	virtual bool ScrollCellsVertically_009ACC5A(int32_t amount) = 0;   // 31
	virtual bool ScrollCellsHorizontally_009ACC5A(int32_t amount) = 0;   // 32
	virtual bool ScrollPagesVertically_009ACC5A(int32_t pages) = 0;   // 33
	virtual bool ScrollPagesHorizontally_009ACC5A(int32_t pages) = 0;   // 34
	virtual bool ScrollToColumn_009ACC5A(int32_t x) = 0;   // 35
	virtual bool ScrollToRow_009ACC5A(int32_t y) = 0;   // 36
	virtual bool ScrollToCell_009ACC5A(int32_t column, int32_t row) = 0;   // 37
	virtual bool GetSelectionRules_009ACC5A(int32_t *a, int32_t *b) = 0;   // 38
	virtual bool SetSelectionRules_009ACC5A(int32_t a, int32_t b) = 0;   // 39
	virtual uint32_t GetSelectionCount_009ACC5A() = 0;   // 40
	virtual bool Slot41_009ACC5A(int32_t *cells, int32_t *count) = 0;   // 41
	virtual bool Slot42_009ACC5A(int32_t *column, int32_t *row) = 0;   // 42
	virtual bool Slot43_009ACC5A(int32_t a, int32_t b) = 0;   // 43
	virtual bool Slot44_009ACC5A(int32_t a, int32_t b, int32_t c) = 0;   // 44
	virtual bool Slot45_009ACC5A(int32_t a, int32_t b) = 0;   // 45
	virtual bool Slot46() = 0;   // 46
	virtual bool EnableFixedRanges_009ACC5A(bool columns, bool rows) = 0;   // 47
	virtual bool SetCellLimits_009ACC5A(int32_t columns, int32_t rows) = 0;   // 48
	virtual bool GetCellLimits_009ACC5A(int32_t *columns, int32_t *rows) = 0;   // 49
	virtual bool Slot50(cRZRect *out) = 0;   // 50
	virtual bool GetCellVisibleRange_009ACC5A(cRZRect *range) = 0;   // 51
	virtual bool IsColumnWithinBounds_009ACC5A(int32_t column) = 0;   // 52
	virtual bool IsRowWithinBounds_009ACC5A(int32_t row) = 0;   // 53
	virtual bool IsCellWithinBounds_009ACC5A(int32_t column, int32_t row) = 0;   // 54
	virtual bool GetMostRecentlyAddedCell_009ACC5A(int32_t *column, int32_t *row) = 0;   // 55
	virtual bool SetBackgroundColor_009ACC5A(uint32_t color) = 0;   // 56
	virtual bool SetBackgroundBitmap_009ACC5A(cIGZUnknown *bitmap) = 0;   // 57
	virtual bool SetGridColors_009ACC5A(uint32_t a, uint32_t b) = 0;   // 58
	virtual void Slot59_009ACC5A() = 0;   // 59
	virtual bool SetDefaultTextAlignment_009ACC5A(int32_t alignment) = 0;   // 60
	virtual bool Slot61_009ACC5A(int32_t first, int32_t count, bool value) = 0;   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value) = 0;   // 62
	virtual void Slot63() = 0;   // 63
	virtual void SetDefaultColumnWidth_009ACC5A(int32_t width) = 0;   // 64
	virtual bool Slot65_009ACC5A(int32_t first, int32_t count, int32_t value) = 0;   // 65
	virtual void SetDefaultRowHeight_009ACC5A(int32_t height) = 0;   // 66
	virtual bool Slot67_009ACC5A(int32_t first, int32_t count, int32_t value) = 0;   // 67
	virtual void Slot68_009ACC5A() = 0;   // 68
	virtual void Slot69_009ACC5A() = 0;   // 69
	virtual int32_t GetColumnWidth_009ACC5A(int32_t first, int32_t count) = 0;   // 70
	virtual int32_t GetRowHeight_009ACC5A(int32_t first, int32_t count) = 0;   // 71
	virtual bool Slot72_009ACC5A(int32_t index, cRZRect *out) = 0;   // 72
	virtual bool Slot73_009ACC5A(int32_t index, cRZRect *out) = 0;   // 73
	virtual bool EnableHeaders_009ACC5A(bool columns, bool rows) = 0;   // 74
	virtual bool GetHeaderSizes_009ACC5A(int32_t *a, int32_t *b) = 0;   // 75
	virtual bool SetHeaderSizes_009ACC5A(int32_t a, int32_t b) = 0;   // 76
	virtual bool SetHeadingFormat_009ACC5A(const cCellFormat_009ACC5A *format) = 0;   // 77
	virtual bool GetColumnHeading_009ACC5A(int32_t index, cIGZString *out) = 0;   // 78
	virtual bool SetColumnHeading_009ACC5A(int32_t index, cIGZString *text) = 0;   // 79
	virtual bool GetRowHeading_009ACC5A(int32_t index, cIGZString *out) = 0;   // 80
	virtual bool SetRowHeading_009ACC5A(int32_t index, cIGZString *text) = 0;   // 81
	virtual bool ClearAllRowHeadings_009ACC5A() = 0;   // 82
	virtual bool ClearAllColumnHeadings_009ACC5A() = 0;   // 83
	virtual void Slot84_009ACC5A() = 0;   // 84
	virtual void Slot85_009ACC5A() = 0;   // 85
	virtual void Slot86_009ACC5A() = 0;   // 86
	virtual bool Slot87_009ACC5A(int32_t a, int32_t b) = 0;   // 87
	virtual bool Slot88_009ACC5A(int32_t a, int32_t b) = 0;   // 88
	virtual bool Slot89_009ACC5A(int32_t a, int32_t b, int32_t c) = 0;   // 89
	virtual void Slot90_009ACC5A() = 0;   // 90
	virtual void Slot91_009ACC5A() = 0;   // 91
	virtual void Slot92_009ACC5A() = 0;   // 92
	virtual void Slot93_009ACC5A() = 0;   // 93
	virtual void Slot94_009ACC5A() = 0;   // 94
	virtual bool Slot95_009ACC5A(int32_t a, int32_t b, uint32_t *out) = 0;   // 95
	virtual bool Slot96_009ACC5A(int32_t a, int32_t b) = 0;   // 96
	virtual bool Slot97_009ACC5A(int32_t x, int32_t y, int32_t w, int32_t h) = 0;   // 97
	virtual bool Slot98_009ACC5A() = 0;   // 98
	virtual void Slot99_009ACC5A() = 0;   // 99
	virtual void Slot100() = 0;   // 100
	virtual void Slot101_009ACC5A() = 0;   // 101
	virtual void Slot102_009ACC5A() = 0;   // 102
	virtual void Slot103_009ACC5A() = 0;   // 103
	virtual bool IsCellVisible_009ACC5A(int32_t column, int32_t row) = 0;   // 104
	virtual bool MakeCellVisible_009ACC5A(int32_t column, int32_t row) = 0;   // 105
	virtual bool Slot106_009ACC5A(int32_t a, int32_t b, cRZRect *out) = 0;   // 106
	virtual bool GetFirstVisibleCell_009ACC5A(int32_t *column, int32_t *row) = 0;   // 107
	virtual bool SetFirstVisibleCell_009ACC5A(int32_t column, int32_t row) = 0;   // 108
	virtual bool GetVisibleColumnAndRowCount_009ACC5A(float *columns, float *rows) = 0;   // 109
	virtual bool Slot110_009ACC5A(int32_t x, int32_t z, int32_t *kind, int32_t *cell) = 0;   // 110
	virtual void Slot111_009ACC5A() = 0;   // 111
	virtual void Slot112_009ACC5A() = 0;   // 112
	virtual bool Slot113_009ACC5A(int32_t a, int32_t b, uint32_t *out) = 0;   // 113
	virtual void Slot114_009ACC5A() = 0;   // 114
	virtual bool Slot115_009ACC5A(int32_t a, int32_t b, uint32_t *out) = 0;   // 115
	virtual void Slot116_009ACC5A() = 0;   // 116
	virtual void Slot117_009ACC5A() = 0;   // 117
	virtual void Slot118_009ACC5A() = 0;   // 118
	virtual bool Slot119_009ACC5A(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 119
	virtual cIGZUnknown * GetCellExtraData_009ACC5A(int32_t column, int32_t row) = 0;   // 120
	virtual bool Slot121_009ACC5A(int32_t key, int32_t value) = 0;   // 121
	virtual int32_t Slot122_009ACC5A(int32_t key) = 0;   // 122
	virtual bool Slot123_009ACC5A(int32_t key, int32_t value) = 0;   // 123
	virtual int32_t Slot124_009ACC5A(int32_t key) = 0;   // 124
	virtual bool SetExtraData_009ACC5A(void *data) = 0;   // 125
	virtual void * GetExtraData_009ACC5A() = 0;   // 126
	virtual bool GetCellExtraDataObject_009ACC5A(int32_t column, int32_t row, uint32_t iid, void **out) = 0;   // 127
	virtual bool Slot128_009ACC5A(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 128
	virtual bool GetExtraDataObject_009ACC5A(uint32_t iid, void **out) = 0;   // 129
	virtual bool SetExtraDataObject_009ACC5A(cIGZUnknown *object) = 0;   // 130
	virtual void Slot131_009ACC5A() = 0;   // 131
	virtual void Slot132_009ACC5A() = 0;   // 132
	virtual void Slot133_009ACC5A() = 0;   // 133
	virtual bool SetOwnerDrawNotification_009ACC5A(cIGZUnknown *buffer) = 0;   // 134
	virtual bool GetBufferToDrawTo_009ACC5A(cIGZBuffer **buffer, cRZRect *rect) = 0;   // 135
	virtual bool SetScrollBarImageVertical_009ACC5A(cIGZUnknown *image, const cRZRect *area) = 0;   // 136
	virtual bool SetScrollBarImageHorizontal_009ACC5A(cIGZUnknown *image, const cRZRect *area) = 0;   // 137
	virtual bool SetSoundID_009ACC5A(int32_t index, uint32_t soundID) = 0;   // 138
	virtual bool MakeDropDown_009ACC5A() = 0;   // 139
	virtual bool GetMatrixData_009ACC5A(void **matrix) = 0;   // 140
	virtual bool Slot141_009ACC5A(int32_t index) = 0;   // 141
};

class cGZWinGrid_009ACC5A : public cIGZWinGrid_009ACC5A, public cGZWin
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
	virtual ~cGZWinGrid_009ACC5A();
	virtual bool Initialize();   // 3
	virtual void Slot04();   // 4
	virtual cIGZWin * AsIGZWin();   // 5
	virtual bool Slot06();   // 6
	virtual void SetGridArea_009ACC5A(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 7
	virtual bool GetGridArea_009ACC5A(cRZRect *out);   // 8
	virtual bool GetCellArea_009ACC5A(cRZRect *out);   // 9
	virtual void SetFlagBits_009ACC5A(uint32_t flag);   // 10
	virtual void SetFlags_009ACC5A(uint32_t flags);   // 11
	virtual void ClearFlag_009ACC5A(uint32_t flag);   // 12
	virtual bool IsFlagSet_009ACC5A(uint32_t flag);   // 13
	virtual uint32_t GetFlags_009ACC5A();   // 14
	virtual void SetDefaultFont_009ACC5A(cIGZFont *font);   // 15
	virtual cIGZFont * GetDefaultFont_009ACC5A();   // 16
	virtual bool SetDefaultFontColor_009ACC5A(uint32_t color, uint32_t index);   // 17
	virtual bool GetDefaultFontColor_009ACC5A(uint32_t *color, uint32_t index);   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count);   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count);   // 20
	virtual bool SetDefaultTextWrapping_009ACC5A(bool wrap);   // 21
	virtual bool GetDefaultTextWrapping_009ACC5A();   // 22
	virtual bool GetGutters_009ACC5A(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 23
	virtual bool SetGutters_009ACC5A(int32_t a, int32_t b, int32_t c, int32_t d);   // 24
	virtual bool GetCellGutters_009ACC5A(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 25
	virtual bool SetCellGutters_009ACC5A(int32_t a, int32_t b, int32_t c, int32_t d);   // 26
	virtual void SetOutlineUse_009ACC5A(bool use, uint32_t color);   // 27
	virtual void Slot28();   // 28
	virtual int32_t PauseRecalculations_009ACC5A(bool pause);   // 29
	virtual bool Slot30_009ACC5A(int32_t columns, int32_t selectionRule, bool flag);   // 30
	virtual bool ScrollCellsVertically_009ACC5A(int32_t amount);   // 31
	virtual bool ScrollCellsHorizontally_009ACC5A(int32_t amount);   // 32
	virtual bool ScrollPagesVertically_009ACC5A(int32_t pages);   // 33
	virtual bool ScrollPagesHorizontally_009ACC5A(int32_t pages);   // 34
	virtual bool ScrollToColumn_009ACC5A(int32_t x);   // 35
	virtual bool ScrollToRow_009ACC5A(int32_t y);   // 36
	virtual bool ScrollToCell_009ACC5A(int32_t column, int32_t row);   // 37
	virtual bool GetSelectionRules_009ACC5A(int32_t *a, int32_t *b);   // 38
	virtual bool SetSelectionRules_009ACC5A(int32_t a, int32_t b);   // 39
	virtual uint32_t GetSelectionCount_009ACC5A();   // 40
	virtual bool Slot41_009ACC5A(int32_t *cells, int32_t *count);   // 41
	virtual bool Slot42_009ACC5A(int32_t *column, int32_t *row);   // 42
	virtual bool Slot43_009ACC5A(int32_t a, int32_t b);   // 43
	virtual bool Slot44_009ACC5A(int32_t a, int32_t b, int32_t c);   // 44
	virtual bool Slot45_009ACC5A(int32_t a, int32_t b);   // 45
	virtual bool Slot46();   // 46
	virtual bool EnableFixedRanges_009ACC5A(bool columns, bool rows);   // 47
	virtual bool SetCellLimits_009ACC5A(int32_t columns, int32_t rows);   // 48
	virtual bool GetCellLimits_009ACC5A(int32_t *columns, int32_t *rows);   // 49
	virtual bool Slot50(cRZRect *out);   // 50
	virtual bool GetCellVisibleRange_009ACC5A(cRZRect *range);   // 51
	virtual bool IsColumnWithinBounds_009ACC5A(int32_t column);   // 52
	virtual bool IsRowWithinBounds_009ACC5A(int32_t row);   // 53
	virtual bool IsCellWithinBounds_009ACC5A(int32_t column, int32_t row);   // 54
	virtual bool GetMostRecentlyAddedCell_009ACC5A(int32_t *column, int32_t *row);   // 55
	virtual bool SetBackgroundColor_009ACC5A(uint32_t color);   // 56
	virtual bool SetBackgroundBitmap_009ACC5A(cIGZUnknown *bitmap);   // 57
	virtual bool SetGridColors_009ACC5A(uint32_t a, uint32_t b);   // 58
	virtual void Slot59_009ACC5A();   // 59
	virtual bool SetDefaultTextAlignment_009ACC5A(int32_t alignment);   // 60
	virtual bool Slot61_009ACC5A(int32_t first, int32_t count, bool value);   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value);   // 62
	virtual void Slot63();   // 63
	virtual void SetDefaultColumnWidth_009ACC5A(int32_t width);   // 64
	virtual bool Slot65_009ACC5A(int32_t first, int32_t count, int32_t value);   // 65
	virtual void SetDefaultRowHeight_009ACC5A(int32_t height);   // 66
	virtual bool Slot67_009ACC5A(int32_t first, int32_t count, int32_t value);   // 67
	virtual void Slot68_009ACC5A();   // 68
	virtual void Slot69_009ACC5A();   // 69
	virtual int32_t GetColumnWidth_009ACC5A(int32_t first, int32_t count);   // 70
	virtual int32_t GetRowHeight_009ACC5A(int32_t first, int32_t count);   // 71
	virtual bool Slot72_009ACC5A(int32_t index, cRZRect *out);   // 72
	virtual bool Slot73_009ACC5A(int32_t index, cRZRect *out);   // 73
	virtual bool EnableHeaders_009ACC5A(bool columns, bool rows);   // 74
	virtual bool GetHeaderSizes_009ACC5A(int32_t *a, int32_t *b);   // 75
	virtual bool SetHeaderSizes_009ACC5A(int32_t a, int32_t b);   // 76
	virtual bool SetHeadingFormat_009ACC5A(const cCellFormat_009ACC5A *format);   // 77
	virtual bool GetColumnHeading_009ACC5A(int32_t index, cIGZString *out);   // 78
	virtual bool SetColumnHeading_009ACC5A(int32_t index, cIGZString *text);   // 79
	virtual bool GetRowHeading_009ACC5A(int32_t index, cIGZString *out);   // 80
	virtual bool SetRowHeading_009ACC5A(int32_t index, cIGZString *text);   // 81
	virtual bool ClearAllRowHeadings_009ACC5A();   // 82
	virtual bool ClearAllColumnHeadings_009ACC5A();   // 83
	virtual void Slot84_009ACC5A();   // 84
	virtual void Slot85_009ACC5A();   // 85
	virtual void Slot86_009ACC5A();   // 86
	virtual bool Slot87_009ACC5A(int32_t a, int32_t b);   // 87
	virtual bool Slot88_009ACC5A(int32_t a, int32_t b);   // 88
	virtual bool Slot89_009ACC5A(int32_t a, int32_t b, int32_t c);   // 89
	virtual void Slot90_009ACC5A();   // 90
	virtual void Slot91_009ACC5A();   // 91
	virtual void Slot92_009ACC5A();   // 92
	virtual void Slot93_009ACC5A();   // 93
	virtual void Slot94_009ACC5A();   // 94
	virtual bool Slot95_009ACC5A(int32_t a, int32_t b, uint32_t *out);   // 95
	virtual bool Slot96_009ACC5A(int32_t a, int32_t b);   // 96
	virtual bool Slot97_009ACC5A(int32_t x, int32_t y, int32_t w, int32_t h);   // 97
	virtual bool Slot98_009ACC5A();   // 98
	virtual void Slot99_009ACC5A();   // 99
	virtual void Slot100();   // 100
	virtual void Slot101_009ACC5A();   // 101
	virtual void Slot102_009ACC5A();   // 102
	virtual void Slot103_009ACC5A();   // 103
	virtual bool IsCellVisible_009ACC5A(int32_t column, int32_t row);   // 104
	virtual bool MakeCellVisible_009ACC5A(int32_t column, int32_t row);   // 105
	virtual bool Slot106_009ACC5A(int32_t a, int32_t b, cRZRect *out);   // 106
	virtual bool GetFirstVisibleCell_009ACC5A(int32_t *column, int32_t *row);   // 107
	virtual bool SetFirstVisibleCell_009ACC5A(int32_t column, int32_t row);   // 108
	virtual bool GetVisibleColumnAndRowCount_009ACC5A(float *columns, float *rows);   // 109
	virtual bool Slot110_009ACC5A(int32_t x, int32_t z, int32_t *kind, int32_t *cell);   // 110
	virtual void Slot111_009ACC5A();   // 111
	virtual void Slot112_009ACC5A();   // 112
	virtual bool Slot113_009ACC5A(int32_t a, int32_t b, uint32_t *out);   // 113
	virtual void Slot114_009ACC5A();   // 114
	virtual bool Slot115_009ACC5A(int32_t a, int32_t b, uint32_t *out);   // 115
	virtual void Slot116_009ACC5A();   // 116
	virtual void Slot117_009ACC5A();   // 117
	virtual void Slot118_009ACC5A();   // 118
	virtual bool Slot119_009ACC5A(int32_t a, int32_t b, cIGZUnknown *object);   // 119
	virtual cIGZUnknown * GetCellExtraData_009ACC5A(int32_t column, int32_t row);   // 120
	virtual bool Slot121_009ACC5A(int32_t key, int32_t value);   // 121
	virtual int32_t Slot122_009ACC5A(int32_t key);   // 122
	virtual bool Slot123_009ACC5A(int32_t key, int32_t value);   // 123
	virtual int32_t Slot124_009ACC5A(int32_t key);   // 124
	virtual bool SetExtraData_009ACC5A(void *data);   // 125
	virtual void * GetExtraData_009ACC5A();   // 126
	virtual bool GetCellExtraDataObject_009ACC5A(int32_t column, int32_t row, uint32_t iid, void **out);   // 127
	virtual bool Slot128_009ACC5A(int32_t a, int32_t b, cIGZUnknown *object);   // 128
	virtual bool GetExtraDataObject_009ACC5A(uint32_t iid, void **out);   // 129
	virtual bool SetExtraDataObject_009ACC5A(cIGZUnknown *object);   // 130
	virtual void Slot131_009ACC5A();   // 131
	virtual void Slot132_009ACC5A();   // 132
	virtual void Slot133_009ACC5A();   // 133
	virtual bool SetOwnerDrawNotification_009ACC5A(cIGZUnknown *buffer);   // 134
	virtual bool GetBufferToDrawTo_009ACC5A(cIGZBuffer **buffer, cRZRect *rect);   // 135
	virtual bool SetScrollBarImageVertical_009ACC5A(cIGZUnknown *image, const cRZRect *area);   // 136
	virtual bool SetScrollBarImageHorizontal_009ACC5A(cIGZUnknown *image, const cRZRect *area);   // 137
	virtual bool SetSoundID_009ACC5A(int32_t index, uint32_t soundID);   // 138
	virtual bool MakeDropDown_009ACC5A();   // 139
	virtual bool GetMatrixData_009ACC5A(void **matrix);   // 140
	virtual bool Slot141_009ACC5A(int32_t index);   // 141
	bool Method9ABAEF_009ACC5A();   // 0x009ABAEF
	bool Method9A82C6_009ACC5A();   // 0x009A82C6
	bool Method9A6FD7_009ACC5A(int32_t vertical, int32_t horizontal);   // 0x009A6FD7
	void Method9A5CEE_009ACC5A();   // 0x009A5CEE
	bool Method9A71FD_009ACC5A();
	bool Method9A7405_009ACC5A();
	void Method9A85B6_009ACC5A(uint32_t key, uint32_t modifiers);   // 0x009A85B6
	bool Method9A7178_009ACC5A(bool vertical, bool horizontal);   // 0x009A7178
	void Method9AAB01_009ACC5A(int32_t a, int32_t b, void *p, int32_t flag);   // 0x009AAB01
	void Method9AEE63_009ACC5A();   // 0x009AEE63
	int32_t Method9AD684_009ACC5A(int32_t index);   // 0x009AD684
	int32_t Method9AE387_009ACC5A(int32_t index);   // 0x009AE387
	void Finalize_009ACC5A();   // 0x009A5CD7
	void RequestRedraw_009ACC5A();   // 0x009A5FAA
	void ScrollPageVertically_009ACC5A(bool backward);   // 0x009A5F23
	void ScrollPageHorizontally_009ACC5A(bool backward);   // 0x009A5F48
	void Method9ACC5A(int32_t first, int32_t count, int32_t value);   // 0x009ACC5A
	void Method9ACD43_009ACC5A(int32_t first, int32_t count, int32_t value);   // 0x009ACD43

protected:
	cBitFlags_009ACC5A flags;   // +0xDC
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
	cMember170_009ACC5A m170;   // +0x170
	cMember194_009ACC5A m194;   // +0x194
	int32_t defaultTextAlignment;   // +0x198
	cGridMatrixA_009ACC5A m19C;   // +0x19C
	cGridMatrixA_009ACC5A m1C0;   // +0x1C0
	cGridMatrixB_009ACC5A m1E4;   // +0x1E4
	cIGZFont * defaultFont;   // +0x208
	uint32_t fontColors[6];   // +0x20C
	uint8_t pad224[8];
	cGridSet22C_009ACC5A set22C;   // +0x22C
	int32_t lastKind;   // +0x238
	int32_t lastCellA;   // +0x23C
	int32_t lastCellB;   // +0x240
	int32_t lastKind2;   // +0x244
	int32_t lastCell2A;   // +0x248
	int32_t lastCell2B;   // +0x24C
	cGridSet25X_009ACC5A set250;   // +0x250
	cGridSet25X_009ACC5A set25C;   // +0x25C
	cIGZUnknown * extraObject;   // +0x268
	cIGZUnknown * scrollBarV;   // +0x26C
	cIGZUnknown * scrollBarH;   // +0x270
	cIGZUnknown * scrollImageV;   // +0x274
	cIGZUnknown * scrollImageH;   // +0x278
	cRZRect scrollAreaV;   // +0x27C
	cRZRect scrollAreaH;   // +0x28C
	uint32_t soundIDs[3];   // +0x29C
	cGridMap2A8_009ACC5A m2A8;   // +0x2A8
	cGridMap2A8_009ACC5A m2B4;   // +0x2B4
	cCellFormat_009ACC5A cellFormat;   // +0x2C0
};
#pragma code_seg()

// (helpers the slots below only call: the maps inside the grid, at offsets of
// its object; each is a plain member function of the original)
struct cGridCellMap_009ACC5A
{
	int32_t GetCellRange_009ACC5A(int32_t colLo, int32_t colHi, int32_t rowLo, int32_t rowHi, void *buffer);   // 0x009A92DB
	void Method9AB5EA_009ACC5A();   // 0x009AB5EA
	uint8_t map[0xC];
	int32_t cellCount;
	bool Lookup(int32_t a, int32_t b, void *out);   // 0x009A9BD7
	bool Insert(int32_t a, int32_t b, void *format, int32_t flag);   // 0x009AC02F
	bool Method9AB6B4_009ACC5A(int32_t a, int32_t b, void *out);   // 0x009AB6B4
	int32_t Method9A91D4_009ACC5A(int32_t *p);   // 0x009A91D4
	int32_t Method9A917D_009ACC5A(int32_t *p);   // 0x009A917D
	int32_t Method9A9225_009ACC5A(int32_t *p);   // 0x009A9225
	int32_t Method9A91A6_009ACC5A(int32_t *p);   // 0x009A91A6
};
struct cGridHeadingMap_009ACC5A
{
	cIGZString *Lookup(int32_t *key);   // 0x00671F80
	void Clear();                             // 0x0066F8A0
};
struct cGridIndexMap_009ACC5A
{
	int32_t &Lookup(int32_t *key);   // 0x0096A7B0
};
struct cGridCellEntry_009ACC5A
{
	int32_t type;
	int32_t pad4[2];
	uint32_t value;
	uint32_t pad10;
	cIGZUnknown *extra;
};
struct cGridListNode_009ACC5A
{
	cGridListNode_009ACC5A *next;
};

#define GRID_AT(type, offset) (reinterpret_cast<type *>(reinterpret_cast<char *>(this) + (offset)))


// (the format of one grid row/column/cell: 0x28 bytes, constructor 0x009A5BF2
// for the 0x24-byte base, 0x009A5C36 for this one)
struct cGridFormatBase_009ACC5A
{
	__declspec(noinline) cGridFormatBase_009ACC5A();   // 0x009A5BF2
	int32_t field0;
	int32_t colors[6];
	uint8_t f1C; bool f1D; uint8_t f1E, f1F;
	int32_t f20;
};
struct cGridFormat_009ACC5A : public cGridFormatBase_009ACC5A
{
	cGridFormat_009ACC5A();   // 0x009A5C36
	cGridFormat_009ACC5A(const cGridFormat_009ACC5A &src);   // 0x009A5C4A
	int16_t w24, w26;
};


class cIGZScrollImage_009ACC5A : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void *GetRect_009ACC5A() = 0;   // slot 12
};
class cIGZScrollBarB_009ACC5A : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual void SetImage_009ACC5A(void *area, cIGZUnknown *image, int32_t flag) = 0;   // slot 17
};


// (the selection: a list of (column, row) pairs at +0x194)
struct cGridSelNode_009ACC5A
{
	cGridSelNode_009ACC5A *next;
	cGridSelNode_009ACC5A *prev;
	int32_t column;
	int32_t row;
};
struct cGridSelList_009ACC5A
{
	cGridSelNode_009ACC5A *head;
	bool empty() const { return head->next == head; }
	cGridSelNode_009ACC5A &front() { return *head->next; }
	void Unknown9A841F_009ACC5A();   // 0x009A841F
	void Unknown89408D_009ACC5A(int32_t *cell);   // 0x0089408D
};

class cIGZGridSound_009ACC5A : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0;
	virtual bool Play_009ACC5A(cIGZUnknown *sound) = 0;   // slot 8
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0;
	virtual bool Create(int32_t a, uint32_t iid, cIGZUnknown **outPtr, uint32_t id, uint32_t b, uint32_t c, uint32_t d) = 0;   // slot 13
};
cIGZGridSound_009ACC5A *RZGetBtnSound_009ACC5A();   // 0x00913C9E

struct cColorSlot_009ACC5A
{
	int32_t v;
	cColorSlot_009ACC5A &operator=(int32_t x) { v = x; return *this; }
};

// (the font service: slot 5 looks a font up by ID)
class cIGZFontSvc_009ACC5A : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZFont *GetFont(uint32_t id) = 0;   // slot 5
};
cIGZFontSvc_009ACC5A *RZGetFontSvc_009ACC5A();   // 0x00913C72

class cIGZScrollBarC_009ACC5A : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual void SetPosition_009ACC5A(int32_t position) = 0;   // slot 5
	virtual void Unused06() = 0;
	virtual void SetRange_009ACC5A(int32_t minimum, int32_t maximum) = 0;   // slot 7
	virtual void Unused08() = 0; virtual void Unused09() = 0; virtual void Unused10() = 0;
	virtual void Unused11() = 0; virtual void Unused12() = 0; virtual void Unused13() = 0;
	virtual void Unused14() = 0;
	virtual void SetThumb_009ACC5A(int32_t position, int32_t size) = 0;   // slot 15
};
struct cF172Node_009ACC5A;
cF172Node_009ACC5A *__cdecl F172Increment_009ACC5A(cF172Node_009ACC5A *n);   // 0x0040D4C0
struct cF172Node_009ACC5A { uint8_t pad[0x10]; int32_t key; int32_t col; uint8_t value[0x28]; };
struct cF172RowIter_009ACC5A
{
	void *m;
	void *row;
	cF172Node_009ACC5A *col;
	bool Equals(const cF172RowIter_009ACC5A &o) const;   // 0x009A75A3
};
struct cF172CellIter_009ACC5A
{
	void *m;
	void *row;
	void *cell;
	bool Equals(const cF172CellIter_009ACC5A &o) const;   // 0x009A7577
	void Next();   // 0x009A8FEC
};
struct cF172Fmt_009ACC5A { uint8_t pad[0x26]; int16_t w26; };
struct cF172Mat_009ACC5A
{
	void *rows;
	int32_t cellCount;
	bool Lookup(int32_t a, int32_t b, void *out);   // 0x009A9BD7
	bool Insert(int32_t a, int32_t b, void *format, int32_t flag);   // 0x009AC02F
	cF172RowIter_009ACC5A RowBegin_009ACC5A(int32_t row);   // 0x009A9A09
	cF172RowIter_009ACC5A RowEnd_009ACC5A(int32_t row);   // 0x009A9A4C
	cF172CellIter_009ACC5A FindCol(int32_t col);   // 0x009A9122
};
__forceinline void SetW(cF172Fmt_009ACC5A *p, int16_t v) { p->w26 = v; }
#pragma code_seg(".text$009ACC5A")
void cGZWinGrid_009ACC5A::Method9ACC5A(int32_t first, int32_t count, int32_t value)
{
	int32_t last = 0x7FFFFFFF;
	if (rowLimit != -1 && rowLimit != 0)
		last = rowLimit - 1;
	if (count == 0x7FFFFFFF)
	{
		count = 0x7FFFFFFF - first;
		if (first + count > last)
			count = last - first + 1;
		if (value == -1)
		{
			cF172Mat_009ACC5A *m = reinterpret_cast<cF172Mat_009ACC5A *>(&m1C0);
			cF172CellIter_009ACC5A it = m->FindCol(0);
			cF172CellIter_009ACC5A end;
			end.cell = 0;
			end.m = m;
			end.row = m->rows;
			for (; !it.Equals(end); it.Next())
				reinterpret_cast<cF172Fmt_009ACC5A *>((char *)it.cell + 4)->w26 = -1;
			return;
		}
	}
	if (count)
	{
		cF172Mat_009ACC5A *m = reinterpret_cast<cF172Mat_009ACC5A *>(&m1C0);
		cF172Fmt_009ACC5A *p;
		for (; count; ++first, --count)
		{
			if (!m->Lookup(0, first, &p))
			{
				if (value == -1)
					continue;
				cGridFormat_009ACC5A fmt;
				m->Insert(0, first, &fmt, 0);
				if (m->Lookup(0, first, &p))
					p->w26 = (int16_t)value;
				continue;
			}
			p->w26 = (int16_t)value;
		}
	}
}
#pragma code_seg()
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
