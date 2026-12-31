// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <list>
#include <map>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZDrawContext.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMgr.h"
#include "cIGZFont.h"

#pragma warning(disable: 4716)

// ---- cGZWinGrid_009AA991 (name from the Mac build symbols; interface ID 0xDAA6B9BE =
// cIGZWinGrid_009AA991): a scrollable table of cells. Like cGZWinBtn the interface is the
// FIRST base (cIGZWinGrid_009AA991 at +0, cGZWin at +4, own members from +0xDC). cGZWin
// overrides are compiled with `this` at +4. Interface slots are numbered; the
// ones the code makes clear carry the Mac symbol names (inferred).

struct cBitFlags_009AA991
{
	uint32_t value;
	operator uint32_t() const { return value; }
	cBitFlags_009AA991 &operator=(uint32_t v) { value = v; return *this; }
	void Toggle_009AA991(uint32_t bit) { value = (value & bit) ? (value & ~bit) : (value | bit); }
};

// (members with destructors, as the grid's destructor shows them; each
// destructor is a function of its own)
struct cMember170_009AA991 { ~cMember170_009AA991(); uint8_t d[0x24]; };   // 0x00A6D837
struct cMember194_009AA991 { ~cMember194_009AA991(); uint8_t d[4]; };   // 0x0096EDBC
struct cGridSet22C_009AA991 { ~cGridSet22C_009AA991(); uint8_t d[0xC]; };   // 0x009A8FBE
struct cGridSet25X_009AA991 { ~cGridSet25X_009AA991(); uint8_t d[0xC]; };   // 0x009A8FD5
struct cGridMap2A8_009AA991 { ~cGridMap2A8_009AA991(); uint8_t d[0xC]; };   // 0x00671290
struct cGridRowsA_009AA991 { cGridRowsA_009AA991(); ~cGridRowsA_009AA991(); uint8_t d[0xC]; };   // 0x009AB80B (ctor 0x009AB992)
struct cGridRowsB_009AA991 { ~cGridRowsB_009AA991(); uint8_t d[0xC]; };   // 0x009AB822
struct cGridMatrixA_009AA991
{
	cGridMatrixA_009AA991();   // 0x009ABB63
	~cGridMatrixA_009AA991() { Reset(); }
	bool Reset();         // 0x009AB9AB
	void ClearRows_009AA991();     // 0x009AB5C1
	cGridRowsA_009AA991 rows;
	int32_t cellCount;
	int32_t rowMin, rowMax, colMin, colMax;
	bool fixed;
};
struct cGridMatrixB_009AA991
{
	~cGridMatrixB_009AA991() { Reset(); }
	bool Reset();         // 0x009AB9C5
	void ClearRows_009AA991();     // 0x009AB5EA
	cGridRowsB_009AA991 rows;
	int32_t cellCount;
	int32_t rowMin, rowMax, colMin, colMax;
	bool fixed;
};

// (the nine-word cell format a grid keeps as its default: the font first)
struct cCellFormat_009AA991
{
	cIGZUnknown *font;
	uint32_t rest[8];
};

class cIGZWinGrid_009AA991 : public cIGZUnknown
{
public:
	virtual bool Initialize() = 0;   // 3
	virtual void Slot04() = 0;   // 4
	virtual cIGZWin * AsIGZWin() = 0;   // 5
	virtual bool Slot06() = 0;   // 6
	virtual void SetArea_2_009AA991(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;   // 7
	virtual bool GetGridArea_009AA991(cRZRect *out) = 0;   // 8
	virtual bool GetCellArea_009AA991(cRZRect *out) = 0;   // 9
	virtual void SetFlag(uint32_t flag) = 0;   // 10
	virtual void SetFlags_009AA991(uint32_t flags) = 0;   // 11
	virtual void ClearFlag_009AA991(uint32_t flag) = 0;   // 12
	virtual bool IsFlagSet_009AA991(uint32_t flag) = 0;   // 13
	virtual uint32_t GetFlags_009AA991() = 0;   // 14
	virtual void SetDefaultFont_009AA991(cIGZFont *font) = 0;   // 15
	virtual cIGZFont * GetDefaultFont_009AA991() = 0;   // 16
	virtual bool SetDefaultFontColor_009AA991(uint32_t color, uint32_t index) = 0;   // 17
	virtual bool GetDefaultFontColor_009AA991(uint32_t *color, uint32_t index) = 0;   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 20
	virtual bool SetDefaultTextWrapping_009AA991(bool wrap) = 0;   // 21
	virtual bool GetDefaultTextWrapping_009AA991() = 0;   // 22
	virtual bool GetGutters_009AA991(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 23
	virtual bool SetGutters_009AA991(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 24
	virtual bool GetCellGutters_009AA991(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 25
	virtual bool SetCellGutters_009AA991(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 26
	virtual void SetOutlineUse_009AA991(bool use, uint32_t color) = 0;   // 27
	virtual void Slot28() = 0;   // 28
	virtual int32_t PauseRecalculations_009AA991(bool pause) = 0;   // 29
	virtual bool Slot30_009AA991(int32_t columns, int32_t selectionRule, bool flag) = 0;   // 30
	virtual bool ScrollCellsVertically_009AA991(int32_t amount) = 0;   // 31
	virtual bool ScrollCellsHorizontally_009AA991(int32_t amount) = 0;   // 32
	virtual bool ScrollPagesVertically_009AA991(int32_t pages) = 0;   // 33
	virtual bool ScrollPagesHorizontally_009AA991(int32_t pages) = 0;   // 34
	virtual bool ScrollToColumn_009AA991(int32_t x) = 0;   // 35
	virtual bool ScrollToRow_009AA991(int32_t y) = 0;   // 36
	virtual bool ScrollToCell_009AA991(int32_t column, int32_t row) = 0;   // 37
	virtual bool GetSelectionRules_009AA991(int32_t *a, int32_t *b) = 0;   // 38
	virtual bool SetSelectionRules_009AA991(int32_t a, int32_t b) = 0;   // 39
	virtual uint32_t GetSelectionCount_009AA991() = 0;   // 40
	virtual bool Slot41_009AA991(int32_t *cells, int32_t *count) = 0;   // 41
	virtual bool Slot42_009AA991(int32_t *column, int32_t *row) = 0;   // 42
	virtual bool Slot43_009AA991(int32_t a, int32_t b) = 0;   // 43
	virtual bool Slot44_009AA991(int32_t a, int32_t b, bool c) = 0;   // 44
	virtual bool Slot45_009AA991(int32_t a, int32_t b) = 0;   // 45
	virtual bool Slot46() = 0;   // 46
	virtual bool EnableFixedRanges_009AA991(bool columns, bool rows) = 0;   // 47
	virtual bool SetCellLimits_009AA991(int32_t columns, int32_t rows) = 0;   // 48
	virtual bool GetCellLimits_009AA991(int32_t *columns, int32_t *rows) = 0;   // 49
	virtual bool Slot50(cRZRect *out) = 0;   // 50
	virtual bool GetCellVisibleRange_009AA991(cRZRect *range) = 0;   // 51
	virtual bool IsColumnWithinBounds_009AA991(int32_t column) = 0;   // 52
	virtual bool IsRowWithinBounds_009AA991(int32_t row) = 0;   // 53
	virtual bool IsCellWithinBounds_009AA991(int32_t column, int32_t row) = 0;   // 54
	virtual bool GetMostRecentlyAddedCell_009AA991(int32_t *column, int32_t *row) = 0;   // 55
	virtual bool SetBackgroundColor_009AA991(uint32_t color) = 0;   // 56
	virtual bool SetBackgroundBitmap_009AA991(cIGZUnknown *bitmap) = 0;   // 57
	virtual bool SetGridColors_009AA991(uint32_t a, uint32_t b) = 0;   // 58
	virtual void Slot59_009AA991() = 0;   // 59
	virtual bool SetDefaultTextAlignment_009AA991(int32_t alignment) = 0;   // 60
	virtual bool Slot61_009AA991(int32_t first, int32_t count, bool value) = 0;   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value) = 0;   // 62
	virtual void Slot63() = 0;   // 63
	virtual void SetDefaultColumnWidth_009AA991(int32_t width) = 0;   // 64
	virtual bool Slot65_009AA991(int32_t first, int32_t count, int32_t value) = 0;   // 65
	virtual void SetDefaultRowHeight_009AA991(int32_t height) = 0;   // 66
	virtual bool Slot67_009AA991(int32_t first, int32_t count, int32_t value) = 0;   // 67
	virtual void Slot68_009AA991() = 0;   // 68
	virtual void Slot69_009AA991() = 0;   // 69
	virtual int32_t GetColumnWidth_009AA991(int32_t first, int32_t count) = 0;   // 70
	virtual int32_t GetRowHeight_009AA991(int32_t first, int32_t count) = 0;   // 71
	virtual bool Slot72_009AA991(int32_t index, cRZRect *out) = 0;   // 72
	virtual bool Slot73_009AA991(int32_t index, cRZRect *out) = 0;   // 73
	virtual bool EnableHeaders_009AA991(bool columns, bool rows) = 0;   // 74
	virtual bool GetHeaderSizes_009AA991(int32_t *a, int32_t *b) = 0;   // 75
	virtual bool SetHeaderSizes_009AA991(int32_t a, int32_t b) = 0;   // 76
	virtual bool SetHeadingFormat_009AA991(const cCellFormat_009AA991 *format) = 0;   // 77
	virtual bool GetColumnHeading_009AA991(int32_t index, cIGZString *out) = 0;   // 78
	virtual bool SetColumnHeading_009AA991(int32_t index, cIGZString *text) = 0;   // 79
	virtual bool GetRowHeading_009AA991(int32_t index, cIGZString *out) = 0;   // 80
	virtual bool SetRowHeading_009AA991(int32_t index, cIGZString *text) = 0;   // 81
	virtual bool ClearAllRowHeadings_009AA991() = 0;   // 82
	virtual bool ClearAllColumnHeadings_009AA991() = 0;   // 83
	virtual bool Slot84_009AA991(int32_t a, int32_t b, cCellFormat_009AA991 *out) = 0;   // 84
	virtual void Slot85_009AA991() = 0;   // 85
	virtual bool Slot86_009AA991(int32_t a, int32_t b) = 0;   // 86
	virtual bool Slot87_009AA991(int32_t a, int32_t b) = 0;   // 87
	virtual bool Slot88_009AA991(int32_t a, int32_t b) = 0;   // 88
	virtual bool Slot89_009AA991(int32_t a, int32_t b, int32_t c) = 0;   // 89
	virtual bool Slot90_009AA991(int32_t a, int32_t b, cIGZUnknown *font) = 0;   // 90
	virtual bool Slot91_009AA991(int32_t a, int32_t b, int32_t idx, int32_t value) = 0;   // 91
	virtual bool Slot92_009AA991(int32_t a, int32_t b, uint8_t value) = 0;   // 92
	virtual void Slot93_009AA991() = 0;   // 93
	virtual void Slot94_009AA991() = 0;   // 94
	virtual bool Slot95_009AA991(int32_t a, int32_t b, uint32_t *out) = 0;   // 95
	virtual bool Slot96_009AA991(int32_t a, int32_t b) = 0;   // 96
	virtual bool Slot97_009AA991(int32_t x, int32_t y, int32_t w, int32_t h) = 0;   // 97
	virtual bool Slot98_009AA991() = 0;   // 98
	virtual void Slot99_009AA991() = 0;   // 99
	virtual bool Slot100(int32_t first, int32_t count, int32_t mode) = 0;   // 100
	virtual bool Slot101_009AA991(int32_t first, int32_t count, int32_t mode) = 0;   // 101
	virtual void Slot102_009AA991() = 0;   // 102
	virtual void Slot103_009AA991() = 0;   // 103
	virtual bool IsCellVisible_009AA991(int32_t column, int32_t row) = 0;   // 104
	virtual bool MakeCellVisible_009AA991(int32_t column, int32_t row) = 0;   // 105
	virtual bool Slot106_009AA991(int32_t a, int32_t b, cRZRect *out) = 0;   // 106
	virtual bool GetFirstVisibleCell_009AA991(int32_t *column, int32_t *row) = 0;   // 107
	virtual bool SetFirstVisibleCell_009AA991(int32_t column, int32_t row) = 0;   // 108
	virtual bool GetVisibleColumnAndRowCount_009AA991(float *columns, float *rows) = 0;   // 109
	virtual bool Slot110_009AA991(int32_t x, int32_t z, int32_t *kind, int32_t *cell) = 0;   // 110
	virtual bool Slot111_009AA991(int32_t a, int32_t b, cIGZString *out) = 0;   // 111
	virtual void Slot112_009AA991() = 0;   // 112
	virtual bool Slot113_009AA991(int32_t a, int32_t b, uint32_t *out) = 0;   // 113
	virtual void Slot114_009AA991() = 0;   // 114
	virtual bool Slot115_009AA991(int32_t a, int32_t b, uint32_t *out) = 0;   // 115
	virtual void Slot116_009AA991() = 0;   // 116
	virtual void Slot117_009AA991() = 0;   // 117
	virtual void Slot118_009AA991() = 0;   // 118
	virtual bool Slot119_009AA991(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 119
	virtual cIGZUnknown * GetCellExtraData_009AA991(int32_t column, int32_t row) = 0;   // 120
	virtual bool Slot121_009AA991(int32_t key, int32_t value) = 0;   // 121
	virtual int32_t Slot122_009AA991(int32_t key) = 0;   // 122
	virtual bool Slot123_009AA991(int32_t key, int32_t value) = 0;   // 123
	virtual int32_t Slot124_009AA991(int32_t key) = 0;   // 124
	virtual bool SetExtraData_009AA991(void *data) = 0;   // 125
	virtual void * GetExtraData_009AA991() = 0;   // 126
	virtual bool GetCellExtraDataObject_009AA991(int32_t column, int32_t row, uint32_t iid, void **out) = 0;   // 127
	virtual bool Slot128_009AA991(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 128
	virtual bool GetExtraDataObject_009AA991(uint32_t iid, void **out) = 0;   // 129
	virtual bool SetExtraDataObject_009AA991(cIGZUnknown *object) = 0;   // 130
	virtual void Slot131_009AA991() = 0;   // 131
	virtual void Slot132_009AA991() = 0;   // 132
	virtual bool Slot133_009AA991(const char *s, int32_t len, int32_t a, int32_t b, int32_t c, int32_t d, int32_t *outA, int32_t *outB, bool exact) = 0;   // 133
	virtual bool SetOwnerDrawNotification_009AA991(cIGZUnknown *buffer) = 0;   // 134
	virtual bool GetBufferToDrawTo_009AA991(cIGZBuffer **buffer, cRZRect *rect) = 0;   // 135
	virtual bool SetScrollBarImageVertical_009AA991(cIGZUnknown *image, const cRZRect *area) = 0;   // 136
	virtual bool SetScrollBarImageHorizontal_009AA991(cIGZUnknown *image, const cRZRect *area) = 0;   // 137
	virtual bool SetSoundID_009AA991(int32_t index, uint32_t soundID) = 0;   // 138
	virtual bool MakeDropDown_009AA991() = 0;   // 139
	virtual bool GetMatrixData_009AA991(void **matrix) = 0;   // 140
	virtual bool Slot141_009AA991(int32_t index) = 0;   // 141
};

class cGZWinGrid_009AA991 : public cIGZWinGrid_009AA991, public cGZWin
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
	virtual ~cGZWinGrid_009AA991();
	virtual bool Initialize();   // 3
	virtual void Slot04();   // 4
	virtual cIGZWin * AsIGZWin();   // 5
	virtual bool Slot06();   // 6
	virtual void SetArea_2_009AA991(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 7
	virtual bool GetGridArea_009AA991(cRZRect *out);   // 8
	virtual bool GetCellArea_009AA991(cRZRect *out);   // 9
	virtual void SetFlag(uint32_t flag);   // 10
	virtual void SetFlags_009AA991(uint32_t flags);   // 11
	virtual void ClearFlag_009AA991(uint32_t flag);   // 12
	virtual bool IsFlagSet_009AA991(uint32_t flag);   // 13
	virtual uint32_t GetFlags_009AA991();   // 14
	virtual void SetDefaultFont_009AA991(cIGZFont *font);   // 15
	virtual cIGZFont * GetDefaultFont_009AA991();   // 16
	virtual bool SetDefaultFontColor_009AA991(uint32_t color, uint32_t index);   // 17
	virtual bool GetDefaultFontColor_009AA991(uint32_t *color, uint32_t index);   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count);   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count);   // 20
	virtual bool SetDefaultTextWrapping_009AA991(bool wrap);   // 21
	virtual bool GetDefaultTextWrapping_009AA991();   // 22
	virtual bool GetGutters_009AA991(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 23
	virtual bool SetGutters_009AA991(int32_t a, int32_t b, int32_t c, int32_t d);   // 24
	virtual bool GetCellGutters_009AA991(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 25
	virtual bool SetCellGutters_009AA991(int32_t a, int32_t b, int32_t c, int32_t d);   // 26
	virtual void SetOutlineUse_009AA991(bool use, uint32_t color);   // 27
	virtual void Slot28();   // 28
	virtual int32_t PauseRecalculations_009AA991(bool pause);   // 29
	virtual bool Slot30_009AA991(int32_t columns, int32_t selectionRule, bool flag);   // 30
	virtual bool ScrollCellsVertically_009AA991(int32_t amount);   // 31
	virtual bool ScrollCellsHorizontally_009AA991(int32_t amount);   // 32
	virtual bool ScrollPagesVertically_009AA991(int32_t pages);   // 33
	virtual bool ScrollPagesHorizontally_009AA991(int32_t pages);   // 34
	virtual bool ScrollToColumn_009AA991(int32_t x);   // 35
	virtual bool ScrollToRow_009AA991(int32_t y);   // 36
	virtual bool ScrollToCell_009AA991(int32_t column, int32_t row);   // 37
	virtual bool GetSelectionRules_009AA991(int32_t *a, int32_t *b);   // 38
	virtual bool SetSelectionRules_009AA991(int32_t a, int32_t b);   // 39
	virtual uint32_t GetSelectionCount_009AA991();   // 40
	virtual bool Slot41_009AA991(int32_t *cells, int32_t *count);   // 41
	virtual bool Slot42_009AA991(int32_t *column, int32_t *row);   // 42
	virtual bool Slot43_009AA991(int32_t a, int32_t b);   // 43
	virtual bool Slot44_009AA991(int32_t a, int32_t b, bool c);   // 44
	virtual bool Slot45_009AA991(int32_t a, int32_t b);   // 45
	virtual bool Slot46();   // 46
	virtual bool EnableFixedRanges_009AA991(bool columns, bool rows);   // 47
	virtual bool SetCellLimits_009AA991(int32_t columns, int32_t rows);   // 48
	virtual bool GetCellLimits_009AA991(int32_t *columns, int32_t *rows);   // 49
	virtual bool Slot50(cRZRect *out);   // 50
	virtual bool GetCellVisibleRange_009AA991(cRZRect *range);   // 51
	virtual bool IsColumnWithinBounds_009AA991(int32_t column);   // 52
	virtual bool IsRowWithinBounds_009AA991(int32_t row);   // 53
	virtual bool IsCellWithinBounds_009AA991(int32_t column, int32_t row);   // 54
	virtual bool GetMostRecentlyAddedCell_009AA991(int32_t *column, int32_t *row);   // 55
	virtual bool SetBackgroundColor_009AA991(uint32_t color);   // 56
	virtual bool SetBackgroundBitmap_009AA991(cIGZUnknown *bitmap);   // 57
	virtual bool SetGridColors_009AA991(uint32_t a, uint32_t b);   // 58
	virtual void Slot59_009AA991();   // 59
	virtual bool SetDefaultTextAlignment_009AA991(int32_t alignment);   // 60
	virtual bool Slot61_009AA991(int32_t first, int32_t count, bool value);   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value);   // 62
	virtual void Slot63();   // 63
	virtual void SetDefaultColumnWidth_009AA991(int32_t width);   // 64
	virtual bool Slot65_009AA991(int32_t first, int32_t count, int32_t value);   // 65
	virtual void SetDefaultRowHeight_009AA991(int32_t height);   // 66
	virtual bool Slot67_009AA991(int32_t first, int32_t count, int32_t value);   // 67
	virtual void Slot68_009AA991();   // 68
	virtual void Slot69_009AA991();   // 69
	virtual int32_t GetColumnWidth_009AA991(int32_t first, int32_t count);   // 70
	virtual int32_t GetRowHeight_009AA991(int32_t first, int32_t count);   // 71
	virtual bool Slot72_009AA991(int32_t index, cRZRect *out);   // 72
	virtual bool Slot73_009AA991(int32_t index, cRZRect *out);   // 73
	virtual bool EnableHeaders_009AA991(bool columns, bool rows);   // 74
	virtual bool GetHeaderSizes_009AA991(int32_t *a, int32_t *b);   // 75
	virtual bool SetHeaderSizes_009AA991(int32_t a, int32_t b);   // 76
	virtual bool SetHeadingFormat_009AA991(const cCellFormat_009AA991 *format);   // 77
	virtual bool GetColumnHeading_009AA991(int32_t index, cIGZString *out);   // 78
	virtual bool SetColumnHeading_009AA991(int32_t index, cIGZString *text);   // 79
	virtual bool GetRowHeading_009AA991(int32_t index, cIGZString *out);   // 80
	virtual bool SetRowHeading_009AA991(int32_t index, cIGZString *text);   // 81
	virtual bool ClearAllRowHeadings_009AA991();   // 82
	virtual bool ClearAllColumnHeadings_009AA991();   // 83
	virtual bool Slot84_009AA991(int32_t a, int32_t b, cCellFormat_009AA991 *out);   // 84
	virtual void Slot85_009AA991();   // 85
	virtual bool Slot86_009AA991(int32_t a, int32_t b);   // 86
	virtual bool Slot87_009AA991(int32_t a, int32_t b);   // 87
	virtual bool Slot88_009AA991(int32_t a, int32_t b);   // 88
	virtual bool Slot89_009AA991(int32_t a, int32_t b, int32_t c);   // 89
	virtual bool Slot90_009AA991(int32_t a, int32_t b, cIGZUnknown *font);   // 90
	virtual bool Slot91_009AA991(int32_t a, int32_t b, int32_t idx, int32_t value);   // 91
	virtual bool Slot92_009AA991(int32_t a, int32_t b, uint8_t value);   // 92
	virtual void Slot93_009AA991();   // 93
	virtual void Slot94_009AA991();   // 94
	virtual bool Slot95_009AA991(int32_t a, int32_t b, uint32_t *out);   // 95
	virtual bool Slot96_009AA991(int32_t a, int32_t b);   // 96
	virtual bool Slot97_009AA991(int32_t x, int32_t y, int32_t w, int32_t h);   // 97
	virtual bool Slot98_009AA991();   // 98
	virtual void Slot99_009AA991();   // 99
	virtual bool Slot100(int32_t first, int32_t count, int32_t mode);   // 100
	virtual bool Slot101_009AA991(int32_t first, int32_t count, int32_t mode);   // 101
	virtual void Slot102_009AA991();   // 102
	virtual void Slot103_009AA991();   // 103
	virtual bool IsCellVisible_009AA991(int32_t column, int32_t row);   // 104
	virtual bool MakeCellVisible_009AA991(int32_t column, int32_t row);   // 105
	virtual bool Slot106_009AA991(int32_t a, int32_t b, cRZRect *out);   // 106
	virtual bool GetFirstVisibleCell_009AA991(int32_t *column, int32_t *row);   // 107
	virtual bool SetFirstVisibleCell_009AA991(int32_t column, int32_t row);   // 108
	virtual bool GetVisibleColumnAndRowCount_009AA991(float *columns, float *rows);   // 109
	virtual bool Slot110_009AA991(int32_t x, int32_t z, int32_t *kind, int32_t *cell);   // 110
	virtual bool Slot111_009AA991(int32_t a, int32_t b, cIGZString *out);   // 111
	virtual void Slot112_009AA991();   // 112
	virtual bool Slot113_009AA991(int32_t a, int32_t b, uint32_t *out);   // 113
	virtual void Slot114_009AA991();   // 114
	virtual bool Slot115_009AA991(int32_t a, int32_t b, uint32_t *out);   // 115
	virtual void Slot116_009AA991();   // 116
	virtual void Slot117_009AA991();   // 117
	virtual void Slot118_009AA991();   // 118
	virtual bool Slot119_009AA991(int32_t a, int32_t b, cIGZUnknown *object);   // 119
	virtual cIGZUnknown * GetCellExtraData_009AA991(int32_t column, int32_t row);   // 120
	virtual bool Slot121_009AA991(int32_t key, int32_t value);   // 121
	virtual int32_t Slot122_009AA991(int32_t key);   // 122
	virtual bool Slot123_009AA991(int32_t key, int32_t value);   // 123
	virtual int32_t Slot124_009AA991(int32_t key);   // 124
	virtual bool SetExtraData_009AA991(void *data);   // 125
	virtual void * GetExtraData_009AA991();   // 126
	virtual bool GetCellExtraDataObject_009AA991(int32_t column, int32_t row, uint32_t iid, void **out);   // 127
	virtual bool Slot128_009AA991(int32_t a, int32_t b, cIGZUnknown *object);   // 128
	virtual bool GetExtraDataObject_009AA991(uint32_t iid, void **out);   // 129
	virtual bool SetExtraDataObject_009AA991(cIGZUnknown *object);   // 130
	virtual void Slot131_009AA991();   // 131
	virtual void Slot132_009AA991();   // 132
	virtual bool Slot133_009AA991(const char *s, int32_t len, int32_t a, int32_t b, int32_t c, int32_t d, int32_t *outA, int32_t *outB, bool exact);   // 133
	virtual bool SetOwnerDrawNotification_009AA991(cIGZUnknown *buffer);   // 134
	virtual bool GetBufferToDrawTo_009AA991(cIGZBuffer **buffer, cRZRect *rect);   // 135
	virtual bool SetScrollBarImageVertical_009AA991(cIGZUnknown *image, const cRZRect *area);   // 136
	virtual bool SetScrollBarImageHorizontal_009AA991(cIGZUnknown *image, const cRZRect *area);   // 137
	virtual bool SetSoundID_009AA991(int32_t index, uint32_t soundID);   // 138
	virtual bool MakeDropDown_009AA991();   // 139
	virtual bool GetMatrixData_009AA991(void **matrix);   // 140
	virtual bool Slot141_009AA991(int32_t index);   // 141
	bool Method9ABAEF_009AA991();   // 0x009ABAEF
	bool Method9A82C6_009AA991();   // 0x009A82C6
	bool Method9A6FD7_009AA991(int32_t vertical, int32_t horizontal);   // 0x009A6FD7
	void Method9A5CEE_009AA991();   // 0x009A5CEE
	bool Method9A71FD_009AA991();
	bool Method9A7405_009AA991();
	void Method9A85B6_009AA991(uint32_t key, uint32_t modifiers);   // 0x009A85B6
	bool Method9A7178_009AA991(bool vertical, bool horizontal);   // 0x009A7178
	bool Method9AAB01_009AA991(int32_t a, int32_t b, void *p, bool flag);   // 0x009AAB01
	void Method9AEE63_009AA991();   // 0x009AEE63
	void Method9ACD43_009AA991(int32_t first, int32_t count, int32_t value);   // 0x009ACD43
	void Method9ACC5A_009AA991(int32_t first, int32_t count, int32_t value);   // 0x009ACC5A
	int32_t Method9AD684_009AA991(int32_t index);   // 0x009AD684
	int32_t Method9AE387_009AA991(int32_t index);   // 0x009AE387
	void Finalize_009AA991();   // 0x009A5CD7
	void RequestRedraw_009AA991();   // 0x009A5FAA
	void ScrollPageVertically_009AA991(bool backward);   // 0x009A5F23
	void ScrollPageHorizontally_009AA991(bool backward);   // 0x009A5F48
	void Method9AA991();   // 0x009AA991
	bool Method9AE282_009AA991(int32_t a, int32_t b, int32_t mode);   // 0x009AE282
	bool Method9AE2EF_009AA991(int32_t a, int32_t b, int32_t mode);   // 0x009AE2EF
	void Method9ADE44_009AA991(int32_t col, int32_t a, int32_t b, int32_t mode);   // 0x009ADE44

protected:
	cBitFlags_009AA991 flags;   // +0xDC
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
	cMember170_009AA991 m170;   // +0x170
	cMember194_009AA991 m194;   // +0x194
	int32_t defaultTextAlignment;   // +0x198
	cGridMatrixA_009AA991 m19C;   // +0x19C
	cGridMatrixA_009AA991 m1C0;   // +0x1C0
	cGridMatrixB_009AA991 m1E4;   // +0x1E4
	cIGZFont * defaultFont;   // +0x208
	uint32_t fontColors[6];   // +0x20C
	uint8_t pad224[8];
	cGridSet22C_009AA991 set22C;   // +0x22C
	int32_t lastKind;   // +0x238
	int32_t lastCellA;   // +0x23C
	int32_t lastCellB;   // +0x240
	int32_t lastKind2;   // +0x244
	int32_t lastCell2A;   // +0x248
	int32_t lastCell2B;   // +0x24C
	cGridSet25X_009AA991 set250;   // +0x250
	cGridSet25X_009AA991 set25C;   // +0x25C
	cIGZUnknown * extraObject;   // +0x268
	cIGZUnknown * scrollBarV;   // +0x26C
	cIGZUnknown * scrollBarH;   // +0x270
	cIGZUnknown * scrollImageV;   // +0x274
	cIGZUnknown * scrollImageH;   // +0x278
	cRZRect scrollAreaV;   // +0x27C
	cRZRect scrollAreaH;   // +0x28C
	uint32_t soundIDs[3];   // +0x29C
	cGridMap2A8_009AA991 m2A8;   // +0x2A8
	cGridMap2A8_009AA991 m2B4;   // +0x2B4
	cCellFormat_009AA991 cellFormat;   // +0x2C0
};
#pragma code_seg()
struct cF121Ent_009AA991
{
	int32_t kind, b, a;
	cIGZUnknown *obj;
	int32_t p, q, r;
	cF121Ent_009AA991(int32_t k, int32_t bb, int32_t aa, cIGZUnknown *o, int32_t x, int32_t y);   // 0x009A5C6F
};
struct cF121Map_009AA991 { bool InsertCell_009AA991(int32_t a, int32_t b, void *p, void *q); bool Lookup(int32_t a, int32_t b, void *out); bool RemoveCell_009AA991(int32_t a, int32_t b, void *p); int32_t Count_009AA991(int32_t a, int32_t b, int32_t c, int32_t d); int32_t GetCellRange_009AA991(int32_t a, int32_t b, int32_t c, int32_t d, void *buf); void RemoveColumn_009AA991(int32_t first, int32_t count); void RemoveRow_009AA991(int32_t first, int32_t count); };
struct cF121Pool_009AA991 { void *Allocate(); };   // 0x005A6290
extern cF121Pool_009AA991 gF121FmtPool_009AA991;   // 0x00B17BEC
extern cF121Pool_009AA991 gF121EntryPool_009AA991;   // 0x00B17C0C
struct cF121Fmt0_009AA991
{
	cIGZUnknown *font;
	int32_t colors[6];
	uint8_t b1C, b1D, b1E, b1F;
	int32_t f20;
	cF121Fmt0_009AA991();   // 0x009A5BF2
	static void *operator new(size_t) { return gF121FmtPool_009AA991.Allocate(); }
};
struct cF121Entry_009AA991
{
	cF121Entry_009AA991() { w0 = 0; w1 = 0; w2 = 0; w3 = 0; fmt = 0; extra = 0; w6 = 0; }
	static void *operator new(size_t) { return gF121EntryPool_009AA991.Allocate(); }
	int32_t w0, w1, w2, w3;
	cF121Fmt0_009AA991 *fmt;
	cIGZUnknown *extra;
	int32_t w6;
};
struct cF172SetNode_009AA991 { int32_t color; cF172SetNode_009AA991 *parent; cF172SetNode_009AA991 *left; cF172SetNode_009AA991 *right; cF121Ent_009AA991 val; };
cF172SetNode_009AA991 *__cdecl F172Increment_009AA991(cF172SetNode_009AA991 *n);   // 0x0040D4C0
#pragma code_seg(".text$009AA991")
void cGZWinGrid_009AA991::Method9AA991()
{
	if (!IsInitialized())
		return;
	cRZRect visible;
	GetCellVisibleRange_009AA991(&visible);
	cF172SetNode_009AA991 *end = *(cF172SetNode_009AA991 **)&set22C;
	cF172SetNode_009AA991 *node = end->left;
	if (node == end)
		return;
	do
	{
		if (node->val.kind == 1)
		{
			cF121Entry_009AA991 **slot;
			if (((cF121Map_009AA991 *)((char *)this + 0x1E4))->Lookup(node->val.b, node->val.a, &slot))
			{
				cF121Entry_009AA991 *cell = *slot;
				if (cell)
				{
					cIGZWin *win = (cIGZWin *)cell->w3;
					if (win)
					{
						if (visible.ContainsInclusive(cell->w1, cell->w2))
						{
							cRZRect r;
							Slot106_009AA991(cell->w1, cell->w2, &r);
							r.left += cellGutters[0];
							r.top += cellGutters[1];
							r.right -= cellGutters[2];
							r.bottom -= cellGutters[3];
							win->ShowWindow();
							win->GZWinMoveTo(r.left, r.top);
							if (cell->w6 & 1)
								win->SetW(r.right - r.left);
							if (cell->w6 & 2)
								win->SetH(r.bottom - r.top);
						}
						else
							win->HideWindow();
					}
				}
			}
		}
		node = F172Increment_009AA991(node);
	} while (node != end);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
