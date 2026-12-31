// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <math.h>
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

// ---- cGZWinGrid_009AEE63 (name from the Mac build symbols; interface ID 0xDAA6B9BE =
// cIGZWinGrid_009AEE63): a scrollable table of cells_009AEE63. Like cGZWinBtn the interface is the
// FIRST base (cIGZWinGrid_009AEE63 at +0, cGZWin at +4, own members from +0xDC). cGZWin
// overrides are compiled with `this` at +4. Interface slots are numbered; the
// ones the code makes clear carry the Mac symbol names (inferred).

struct cBitFlags_009AEE63
{
	uint32_t value;
	cBitFlags_009AEE63(uint32_t v) : value(v) {}
	operator uint32_t() const { return value; }
	cBitFlags_009AEE63 &operator=(uint32_t v) { value = v; return *this; }
	void Toggle_009AEE63(uint32_t bit) { value = (value & bit) ? (value & ~bit) : (value | bit); }
};

// (members with destructors, as the grid's destructor shows them; each
// destructor is a function of its own)
struct cMember170_009AEE63 { cMember170_009AEE63(uint32_t n); /* 0x0088FEDF */ ~cMember170_009AEE63(); uint8_t d[0x18]; };   // 0x00A6D837
struct cAllocTemp_009AEE63 { cAllocTemp_009AEE63() {} };
struct cMember194_009AEE63 { cMember194_009AEE63(const cAllocTemp_009AEE63 &a); /* 0x009A88C4 */ ~cMember194_009AEE63(); uint8_t d[4]; };   // 0x0096EDBC
struct cGridSet22C_009AEE63 { cGridSet22C_009AEE63(); /* 0x0089508C */ ~cGridSet22C_009AEE63(); uint8_t d[0xC]; };   // 0x009A8FBE
struct cGridSet25X_009AEE63 { cGridSet25X_009AEE63(); /* 0x0092E6C9 */ ~cGridSet25X_009AEE63(); uint8_t d[0xC]; };   // 0x009A8FD5
struct cGridMap2A8_009AEE63 { cGridMap2A8_009AEE63(); /* 0x00671890 */ ~cGridMap2A8_009AEE63(); uint8_t d[0xC]; };   // 0x00671290
struct cGridRowsA_009AEE63 { cGridRowsA_009AEE63(); ~cGridRowsA_009AEE63(); uint8_t d[0xC]; };   // 0x009AB80B (ctor 0x009AB992)
struct cGridRowsB_009AEE63 { ~cGridRowsB_009AEE63(); uint8_t d[0xC]; };   // 0x009AB822
struct cGridMatrixA_009AEE63
{
	cGridMatrixA_009AEE63();   // 0x009ABB63
	~cGridMatrixA_009AEE63() { Reset(); }
	bool Reset();         // 0x009AB9AB
	void ClearRows_009AEE63();     // 0x009AB5C1
	cGridRowsA_009AEE63 rows;
	int32_t cellCount;
	int32_t rowMin, rowMax, colMin, colMax;
	bool fixed;
};
struct cGridMatrixB_009AEE63
{
	cGridMatrixB_009AEE63();   // 0x009ABB63 (the same code as cGridMatrixA_009AEE63's)
	~cGridMatrixB_009AEE63() { Reset(); }
	bool Reset();         // 0x009AB9C5
	void ClearRows_009AEE63();     // 0x009AB5EA
	cGridRowsB_009AEE63 rows;
	int32_t cellCount;
	int32_t rowMin, rowMax, colMin, colMax;
	bool fixed;
};

struct cFieldFmt_009AEE63 { cFieldFmt_009AEE63(); /* 0x009A5BF2 */ uint8_t d[0x24]; };
struct cLastCell_009AEE63 { int32_t kind, a, b; cLastCell_009AEE63() : kind(0), a(-1), b(-1) {} };

class cIGZCtlA_009AEE63 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};

// (the nine-word cell format a grid keeps as its default: the font first)
struct cCellFormat_009AEE63
{
	cIGZUnknown *font;
	uint32_t rest[8];
};

class cIGZWinGrid_009AEE63 : public cIGZUnknown
{
public:
	virtual bool Initialize() = 0;   // 3
	virtual void Slot04() = 0;   // 4
	virtual cIGZWin * AsIGZWin() = 0;   // 5
	virtual bool Slot06() = 0;   // 6
	virtual void SetGridArea_009AEE63(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;   // 7
	virtual bool GetGridArea_009AEE63(cRZRect *out) = 0;   // 8
	virtual bool GetCellArea_009AEE63(cRZRect *out) = 0;   // 9
	virtual void SetFlagBits_009AEE63(uint32_t flag) = 0;   // 10
	virtual void SetFlags_009AEE63(uint32_t flags) = 0;   // 11
	virtual void ClearFlag_009AEE63(uint32_t flag) = 0;   // 12
	virtual bool IsFlagSet_009AEE63(uint32_t flag) = 0;   // 13
	virtual uint32_t GetFlags_009AEE63() = 0;   // 14
	virtual void SetDefaultFont_009AEE63(cIGZFont *font) = 0;   // 15
	virtual cIGZFont * GetDefaultFont_009AEE63() = 0;   // 16
	virtual bool SetDefaultFontColor_009AEE63(uint32_t color, uint32_t index) = 0;   // 17
	virtual bool GetDefaultFontColor_009AEE63(uint32_t *color, uint32_t index) = 0;   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 20
	virtual bool SetDefaultTextWrapping_009AEE63(bool wrap) = 0;   // 21
	virtual bool GetDefaultTextWrapping_009AEE63() = 0;   // 22
	virtual bool GetGutters_009AEE63(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 23
	virtual bool SetGutters_009AEE63(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 24
	virtual bool GetCellGutters_009AEE63(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 25
	virtual bool SetCellGutters_009AEE63(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 26
	virtual void SetOutlineUse_009AEE63(bool use, uint32_t color) = 0;   // 27
	virtual void Slot28() = 0;   // 28
	virtual int32_t PauseRecalculations_009AEE63(bool pause) = 0;   // 29
	virtual bool Slot30_009AEE63(int32_t columns, int32_t selectionRule, bool flag) = 0;   // 30
	virtual bool ScrollCellsVertically_009AEE63(int32_t amount) = 0;   // 31
	virtual bool ScrollCellsHorizontally_009AEE63(int32_t amount) = 0;   // 32
	virtual bool ScrollPagesVertically_009AEE63(int32_t pages) = 0;   // 33
	virtual bool ScrollPagesHorizontally_009AEE63(int32_t pages) = 0;   // 34
	virtual bool ScrollToColumn_009AEE63(int32_t x) = 0;   // 35
	virtual bool ScrollToRow_009AEE63(int32_t y) = 0;   // 36
	virtual bool ScrollToCell_009AEE63(int32_t column, int32_t row) = 0;   // 37
	virtual bool GetSelectionRules_009AEE63(int32_t *a, int32_t *b) = 0;   // 38
	virtual bool SetSelectionRules_009AEE63(int32_t a, int32_t b) = 0;   // 39
	virtual uint32_t GetSelectionCount_009AEE63() = 0;   // 40
	virtual bool Slot41_009AEE63(int32_t *cells_009AEE63, int32_t *count) = 0;   // 41
	virtual bool Slot42_009AEE63(int32_t *column, int32_t *row) = 0;   // 42
	virtual bool Slot43_009AEE63(int32_t a, int32_t b) = 0;   // 43
	virtual bool Slot44_009AEE63(int32_t a, int32_t b, bool c) = 0;   // 44
	virtual bool Slot45_009AEE63(int32_t a, int32_t b) = 0;   // 45
	virtual bool Slot46() = 0;   // 46
	virtual bool EnableFixedRanges_009AEE63(bool columns, bool rows) = 0;   // 47
	virtual bool SetCellLimits_009AEE63(int32_t columns, int32_t rows) = 0;   // 48
	virtual bool GetCellLimits_009AEE63(int32_t *columns, int32_t *rows) = 0;   // 49
	virtual bool Slot50(cRZRect *out) = 0;   // 50
	virtual bool GetCellVisibleRange_009AEE63(cRZRect *range) = 0;   // 51
	virtual bool IsColumnWithinBounds_009AEE63(int32_t column) = 0;   // 52
	virtual bool IsRowWithinBounds_009AEE63(int32_t row) = 0;   // 53
	virtual bool IsCellWithinBounds_009AEE63(int32_t column, int32_t row) = 0;   // 54
	virtual bool GetMostRecentlyAddedCell_009AEE63(int32_t *column, int32_t *row) = 0;   // 55
	virtual bool SetBackgroundColor_009AEE63(uint32_t color) = 0;   // 56
	virtual bool SetBackgroundBitmap_009AEE63(cIGZUnknown *bitmap) = 0;   // 57
	virtual bool SetGridColors_009AEE63(uint32_t a, uint32_t b) = 0;   // 58
	virtual void Slot59_009AEE63() = 0;   // 59
	virtual bool SetDefaultTextAlignment_009AEE63(int32_t alignment) = 0;   // 60
	virtual bool Slot61_009AEE63(int32_t first, int32_t count, bool value) = 0;   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value) = 0;   // 62
	virtual void Slot63() = 0;   // 63
	virtual void SetDefaultColumnWidth_009AEE63(int32_t width) = 0;   // 64
	virtual bool Slot65_009AEE63(int32_t first, int32_t count, int32_t value) = 0;   // 65
	virtual void SetDefaultRowHeight_009AEE63(int32_t height) = 0;   // 66
	virtual bool Slot67_009AEE63(int32_t first, int32_t count, int32_t value) = 0;   // 67
	virtual void Slot68_009AEE63() = 0;   // 68
	virtual void Slot69_009AEE63() = 0;   // 69
	virtual int32_t GetColumnWidth_009AEE63(int32_t first, int32_t count) = 0;   // 70
	virtual int32_t GetRowHeight_009AEE63(int32_t first, int32_t count) = 0;   // 71
	virtual bool Slot72_009AEE63(int32_t index, cRZRect *out) = 0;   // 72
	virtual bool Slot73_009AEE63(int32_t index, cRZRect *out) = 0;   // 73
	virtual bool EnableHeaders_009AEE63(bool columns, bool rows) = 0;   // 74
	virtual bool GetHeaderSizes_009AEE63(int32_t *a, int32_t *b) = 0;   // 75
	virtual bool SetHeaderSizes_009AEE63(int32_t a, int32_t b) = 0;   // 76
	virtual bool SetHeadingFormat_009AEE63(const cCellFormat_009AEE63 *format) = 0;   // 77
	virtual bool GetColumnHeading_009AEE63(int32_t index, cIGZString *out) = 0;   // 78
	virtual bool SetColumnHeading_009AEE63(int32_t index, cIGZString *text) = 0;   // 79
	virtual bool GetRowHeading_009AEE63(int32_t index, cIGZString *out) = 0;   // 80
	virtual bool SetRowHeading_009AEE63(int32_t index, cIGZString *text) = 0;   // 81
	virtual bool ClearAllRowHeadings_009AEE63() = 0;   // 82
	virtual bool ClearAllColumnHeadings_009AEE63() = 0;   // 83
	virtual bool Slot84_009AEE63(int32_t a, int32_t b, cCellFormat_009AEE63 *out) = 0;   // 84
	virtual void Slot85_009AEE63() = 0;   // 85
	virtual bool Slot86_009AEE63(int32_t a, int32_t b) = 0;   // 86
	virtual bool Slot87_009AEE63(int32_t a, int32_t b) = 0;   // 87
	virtual bool Slot88_009AEE63(int32_t a, int32_t b) = 0;   // 88
	virtual bool Slot89_009AEE63(int32_t a, int32_t b, int32_t c) = 0;   // 89
	virtual bool Slot90_009AEE63(int32_t a, int32_t b, cIGZUnknown *font) = 0;   // 90
	virtual bool Slot91_009AEE63(int32_t a, int32_t b, int32_t idx, int32_t value) = 0;   // 91
	virtual void Slot92_009AEE63() = 0;   // 92
	virtual void Slot93_009AEE63() = 0;   // 93
	virtual void Slot94_009AEE63() = 0;   // 94
	virtual bool Slot95_009AEE63(int32_t a, int32_t b, uint32_t *out) = 0;   // 95
	virtual bool Slot96_009AEE63(int32_t a, int32_t b) = 0;   // 96
	virtual bool Slot97_009AEE63(int32_t x, int32_t y, int32_t w, int32_t h) = 0;   // 97
	virtual bool Slot98_009AEE63() = 0;   // 98
	virtual void Slot99_009AEE63() = 0;   // 99
	virtual bool Slot100(int32_t first, int32_t count, int32_t mode) = 0;   // 100
	virtual bool Slot101_009AEE63(int32_t first, int32_t count, int32_t mode) = 0;   // 101
	virtual void Slot102_009AEE63() = 0;   // 102
	virtual void Slot103_009AEE63() = 0;   // 103
	virtual bool IsCellVisible_009AEE63(int32_t column, int32_t row) = 0;   // 104
	virtual bool MakeCellVisible_009AEE63(int32_t column, int32_t row) = 0;   // 105
	virtual bool Slot106_009AEE63(int32_t a, int32_t b, cRZRect *out) = 0;   // 106
	virtual bool GetFirstVisibleCell_009AEE63(int32_t *column, int32_t *row) = 0;   // 107
	virtual bool SetFirstVisibleCell_009AEE63(int32_t column, int32_t row) = 0;   // 108
	virtual bool GetVisibleColumnAndRowCount_009AEE63(float *columns, float *rows) = 0;   // 109
	virtual bool Slot110_009AEE63(int32_t x, int32_t z, int32_t *kind, int32_t *cell) = 0;   // 110
	virtual bool Slot111_009AEE63(int32_t a, int32_t b, cIGZString *out) = 0;   // 111
	virtual void Slot112_009AEE63() = 0;   // 112
	virtual bool Slot113_009AEE63(int32_t a, int32_t b, uint32_t *out) = 0;   // 113
	virtual void Slot114_009AEE63() = 0;   // 114
	virtual bool Slot115_009AEE63(int32_t a, int32_t b, uint32_t *out) = 0;   // 115
	virtual void Slot116_009AEE63() = 0;   // 116
	virtual void Slot117_009AEE63() = 0;   // 117
	virtual void Slot118_009AEE63() = 0;   // 118
	virtual bool Slot119_009AEE63(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 119
	virtual cIGZUnknown * GetCellExtraData_009AEE63(int32_t column, int32_t row) = 0;   // 120
	virtual bool Slot121_009AEE63(int32_t key, int32_t value) = 0;   // 121
	virtual int32_t Slot122_009AEE63(int32_t key) = 0;   // 122
	virtual bool Slot123_009AEE63(int32_t key, int32_t value) = 0;   // 123
	virtual int32_t Slot124_009AEE63(int32_t key) = 0;   // 124
	virtual bool SetExtraData_009AEE63(void *data) = 0;   // 125
	virtual void * GetExtraData_009AEE63() = 0;   // 126
	virtual bool GetCellExtraDataObject_009AEE63(int32_t column, int32_t row, uint32_t iid, void **out) = 0;   // 127
	virtual bool Slot128_009AEE63(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 128
	virtual bool GetExtraDataObject_009AEE63(uint32_t iid, void **out) = 0;   // 129
	virtual bool SetExtraDataObject_009AEE63(cIGZUnknown *object) = 0;   // 130
	virtual void Slot131_009AEE63() = 0;   // 131
	virtual void Slot132_009AEE63() = 0;   // 132
	virtual bool Slot133_009AEE63(const char *s, int32_t len, int32_t a, int32_t b, int32_t c, int32_t d, int32_t *outA, int32_t *outB, bool exact) = 0;   // 133
	virtual bool SetOwnerDrawNotification_009AEE63(cIGZUnknown *buffer) = 0;   // 134
	virtual bool GetBufferToDrawTo_009AEE63(cIGZBuffer **buffer, cRZRect *rect) = 0;   // 135
	virtual bool SetScrollBarImageVertical_009AEE63(cIGZUnknown *image, const cRZRect *area) = 0;   // 136
	virtual bool SetScrollBarImageHorizontal_009AEE63(cIGZUnknown *image, const cRZRect *area) = 0;   // 137
	virtual bool SetSoundID_009AEE63(int32_t index, uint32_t soundID) = 0;   // 138
	virtual bool MakeDropDown_009AEE63() = 0;   // 139
};

class cGZWinGrid_009AEE63 : public cIGZWinGrid_009AEE63, public cGZWin
{
public:
	cGZWinGrid_009AEE63(uint32_t f);   // 0x009ABC95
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
	virtual ~cGZWinGrid_009AEE63();
	virtual bool Initialize();   // 3
	virtual void Slot04();   // 4
	virtual cIGZWin * AsIGZWin();   // 5
	virtual bool Slot06();   // 6
	virtual void SetGridArea_009AEE63(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 7
	virtual bool GetGridArea_009AEE63(cRZRect *out);   // 8
	virtual bool GetCellArea_009AEE63(cRZRect *out);   // 9
	virtual void SetFlagBits_009AEE63(uint32_t flag);   // 10
	virtual void SetFlags_009AEE63(uint32_t flags);   // 11
	virtual void ClearFlag_009AEE63(uint32_t flag);   // 12
	virtual bool IsFlagSet_009AEE63(uint32_t flag);   // 13
	virtual uint32_t GetFlags_009AEE63();   // 14
	virtual void SetDefaultFont_009AEE63(cIGZFont *font);   // 15
	virtual cIGZFont * GetDefaultFont_009AEE63();   // 16
	virtual bool SetDefaultFontColor_009AEE63(uint32_t color, uint32_t index);   // 17
	virtual bool GetDefaultFontColor_009AEE63(uint32_t *color, uint32_t index);   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count);   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count);   // 20
	virtual bool SetDefaultTextWrapping_009AEE63(bool wrap);   // 21
	virtual bool GetDefaultTextWrapping_009AEE63();   // 22
	virtual bool GetGutters_009AEE63(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 23
	virtual bool SetGutters_009AEE63(int32_t a, int32_t b, int32_t c, int32_t d);   // 24
	virtual bool GetCellGutters_009AEE63(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 25
	virtual bool SetCellGutters_009AEE63(int32_t a, int32_t b, int32_t c, int32_t d);   // 26
	virtual void SetOutlineUse_009AEE63(bool use, uint32_t color);   // 27
	virtual void Slot28();   // 28
	virtual int32_t PauseRecalculations_009AEE63(bool pause);   // 29
	virtual bool Slot30_009AEE63(int32_t columns, int32_t selectionRule, bool flag);   // 30
	virtual bool ScrollCellsVertically_009AEE63(int32_t amount);   // 31
	virtual bool ScrollCellsHorizontally_009AEE63(int32_t amount);   // 32
	virtual bool ScrollPagesVertically_009AEE63(int32_t pages);   // 33
	virtual bool ScrollPagesHorizontally_009AEE63(int32_t pages);   // 34
	virtual bool ScrollToColumn_009AEE63(int32_t x);   // 35
	virtual bool ScrollToRow_009AEE63(int32_t y);   // 36
	virtual bool ScrollToCell_009AEE63(int32_t column, int32_t row);   // 37
	virtual bool GetSelectionRules_009AEE63(int32_t *a, int32_t *b);   // 38
	virtual bool SetSelectionRules_009AEE63(int32_t a, int32_t b);   // 39
	virtual uint32_t GetSelectionCount_009AEE63();   // 40
	virtual bool Slot41_009AEE63(int32_t *cells_009AEE63, int32_t *count);   // 41
	virtual bool Slot42_009AEE63(int32_t *column, int32_t *row);   // 42
	virtual bool Slot43_009AEE63(int32_t a, int32_t b);   // 43
	virtual bool Slot44_009AEE63(int32_t a, int32_t b, bool c);   // 44
	virtual bool Slot45_009AEE63(int32_t a, int32_t b);   // 45
	virtual bool Slot46();   // 46
	virtual bool EnableFixedRanges_009AEE63(bool columns, bool rows);   // 47
	virtual bool SetCellLimits_009AEE63(int32_t columns, int32_t rows);   // 48
	virtual bool GetCellLimits_009AEE63(int32_t *columns, int32_t *rows);   // 49
	virtual bool Slot50(cRZRect *out);   // 50
	virtual bool GetCellVisibleRange_009AEE63(cRZRect *range);   // 51
	virtual bool IsColumnWithinBounds_009AEE63(int32_t column);   // 52
	virtual bool IsRowWithinBounds_009AEE63(int32_t row);   // 53
	virtual bool IsCellWithinBounds_009AEE63(int32_t column, int32_t row);   // 54
	virtual bool GetMostRecentlyAddedCell_009AEE63(int32_t *column, int32_t *row);   // 55
	virtual bool SetBackgroundColor_009AEE63(uint32_t color);   // 56
	virtual bool SetBackgroundBitmap_009AEE63(cIGZUnknown *bitmap);   // 57
	virtual bool SetGridColors_009AEE63(uint32_t a, uint32_t b);   // 58
	virtual void Slot59_009AEE63();   // 59
	virtual bool SetDefaultTextAlignment_009AEE63(int32_t alignment);   // 60
	virtual bool Slot61_009AEE63(int32_t first, int32_t count, bool value);   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value);   // 62
	virtual void Slot63();   // 63
	virtual void SetDefaultColumnWidth_009AEE63(int32_t width);   // 64
	virtual bool Slot65_009AEE63(int32_t first, int32_t count, int32_t value);   // 65
	virtual void SetDefaultRowHeight_009AEE63(int32_t height);   // 66
	virtual bool Slot67_009AEE63(int32_t first, int32_t count, int32_t value);   // 67
	virtual void Slot68_009AEE63();   // 68
	virtual void Slot69_009AEE63();   // 69
	virtual int32_t GetColumnWidth_009AEE63(int32_t first, int32_t count);   // 70
	virtual int32_t GetRowHeight_009AEE63(int32_t first, int32_t count);   // 71
	virtual bool Slot72_009AEE63(int32_t index, cRZRect *out);   // 72
	virtual bool Slot73_009AEE63(int32_t index, cRZRect *out);   // 73
	virtual bool EnableHeaders_009AEE63(bool columns, bool rows);   // 74
	virtual bool GetHeaderSizes_009AEE63(int32_t *a, int32_t *b);   // 75
	virtual bool SetHeaderSizes_009AEE63(int32_t a, int32_t b);   // 76
	virtual bool SetHeadingFormat_009AEE63(const cCellFormat_009AEE63 *format);   // 77
	virtual bool GetColumnHeading_009AEE63(int32_t index, cIGZString *out);   // 78
	virtual bool SetColumnHeading_009AEE63(int32_t index, cIGZString *text);   // 79
	virtual bool GetRowHeading_009AEE63(int32_t index, cIGZString *out);   // 80
	virtual bool SetRowHeading_009AEE63(int32_t index, cIGZString *text);   // 81
	virtual bool ClearAllRowHeadings_009AEE63();   // 82
	virtual bool ClearAllColumnHeadings_009AEE63();   // 83
	virtual bool Slot84_009AEE63(int32_t a, int32_t b, cCellFormat_009AEE63 *out);   // 84
	virtual void Slot85_009AEE63();   // 85
	virtual bool Slot86_009AEE63(int32_t a, int32_t b);   // 86
	virtual bool Slot87_009AEE63(int32_t a, int32_t b);   // 87
	virtual bool Slot88_009AEE63(int32_t a, int32_t b);   // 88
	virtual bool Slot89_009AEE63(int32_t a, int32_t b, int32_t c);   // 89
	virtual bool Slot90_009AEE63(int32_t a, int32_t b, cIGZUnknown *font);   // 90
	virtual bool Slot91_009AEE63(int32_t a, int32_t b, int32_t idx, int32_t value);   // 91
	virtual void Slot92_009AEE63();   // 92
	virtual void Slot93_009AEE63();   // 93
	virtual void Slot94_009AEE63();   // 94
	virtual bool Slot95_009AEE63(int32_t a, int32_t b, uint32_t *out);   // 95
	virtual bool Slot96_009AEE63(int32_t a, int32_t b);   // 96
	virtual bool Slot97_009AEE63(int32_t x, int32_t y, int32_t w, int32_t h);   // 97
	virtual bool Slot98_009AEE63();   // 98
	virtual void Slot99_009AEE63();   // 99
	virtual bool Slot100(int32_t first, int32_t count, int32_t mode);   // 100
	virtual bool Slot101_009AEE63(int32_t first, int32_t count, int32_t mode);   // 101
	virtual void Slot102_009AEE63();   // 102
	virtual void Slot103_009AEE63();   // 103
	virtual bool IsCellVisible_009AEE63(int32_t column, int32_t row);   // 104
	virtual bool MakeCellVisible_009AEE63(int32_t column, int32_t row);   // 105
	virtual bool Slot106_009AEE63(int32_t a, int32_t b, cRZRect *out);   // 106
	virtual bool GetFirstVisibleCell_009AEE63(int32_t *column, int32_t *row);   // 107
	virtual bool SetFirstVisibleCell_009AEE63(int32_t column, int32_t row);   // 108
	virtual bool GetVisibleColumnAndRowCount_009AEE63(float *columns, float *rows);   // 109
	virtual bool Slot110_009AEE63(int32_t x, int32_t z, int32_t *kind, int32_t *cell);   // 110
	virtual bool Slot111_009AEE63(int32_t a, int32_t b, cIGZString *out);   // 111
	virtual void Slot112_009AEE63();   // 112
	virtual bool Slot113_009AEE63(int32_t a, int32_t b, uint32_t *out);   // 113
	virtual void Slot114_009AEE63();   // 114
	virtual bool Slot115_009AEE63(int32_t a, int32_t b, uint32_t *out);   // 115
	virtual void Slot116_009AEE63();   // 116
	virtual void Slot117_009AEE63();   // 117
	virtual void Slot118_009AEE63();   // 118
	virtual bool Slot119_009AEE63(int32_t a, int32_t b, cIGZUnknown *object);   // 119
	virtual cIGZUnknown * GetCellExtraData_009AEE63(int32_t column, int32_t row);   // 120
	virtual bool Slot121_009AEE63(int32_t key, int32_t value);   // 121
	virtual int32_t Slot122_009AEE63(int32_t key);   // 122
	virtual bool Slot123_009AEE63(int32_t key, int32_t value);   // 123
	virtual int32_t Slot124_009AEE63(int32_t key);   // 124
	virtual bool SetExtraData_009AEE63(void *data);   // 125
	virtual void * GetExtraData_009AEE63();   // 126
	virtual bool GetCellExtraDataObject_009AEE63(int32_t column, int32_t row, uint32_t iid, void **out);   // 127
	virtual bool Slot128_009AEE63(int32_t a, int32_t b, cIGZUnknown *object);   // 128
	virtual bool GetExtraDataObject_009AEE63(uint32_t iid, void **out);   // 129
	virtual bool SetExtraDataObject_009AEE63(cIGZUnknown *object);   // 130
	virtual void Slot131_009AEE63();   // 131
	virtual void Slot132_009AEE63();   // 132
	virtual bool Slot133_009AEE63(const char *s, int32_t len, int32_t a, int32_t b, int32_t c, int32_t d, int32_t *outA, int32_t *outB, bool exact);   // 133
	virtual bool SetOwnerDrawNotification_009AEE63(cIGZUnknown *buffer);   // 134
	virtual bool GetBufferToDrawTo_009AEE63(cIGZBuffer **buffer, cRZRect *rect);   // 135
	virtual bool SetScrollBarImageVertical_009AEE63(cIGZUnknown *image, const cRZRect *area);   // 136
	virtual bool SetScrollBarImageHorizontal_009AEE63(cIGZUnknown *image, const cRZRect *area);   // 137
	virtual bool SetSoundID_009AEE63(int32_t index, uint32_t soundID);   // 138
	virtual bool MakeDropDown_009AEE63();   // 139
	virtual bool GetMatrixData_009AEE63(void **matrix);   // 140
	virtual bool Slot141_009AEE63(int32_t index);   // 141
	bool Method9ABAEF_009AEE63();   // 0x009ABAEF
	bool Method9A82C6_009AEE63();   // 0x009A82C6
	bool Method9A6FD7_009AEE63(int32_t vertical, int32_t horizontal);   // 0x009A6FD7
	void Method9A5CEE_009AEE63();   // 0x009A5CEE
	bool Method9A71FD_009AEE63();
	bool Method9A7405_009AEE63();
	void Method9A85B6_009AEE63(uint32_t key, uint32_t modifiers);   // 0x009A85B6
	bool Method9A7178_009AEE63(bool vertical, bool horizontal);   // 0x009A7178
	bool Method9AAB01_009AEE63(int32_t a, int32_t b, void *p, bool flag);   // 0x009AAB01
	bool UpdateVisibleExtents();   // 0x009AEE63
	void Method9AA991_009AEE63();   // 0x009AA991
	void Method9ACD43_009AEE63(int32_t first, int32_t count, int32_t value);   // 0x009ACD43
	void Method9ACC5A_009AEE63(int32_t first, int32_t count, int32_t value);   // 0x009ACC5A
	int32_t Method9AD684_009AEE63(int32_t index);   // 0x009AD684
	int32_t Method9AE387_009AEE63(int32_t index);   // 0x009AE387
	void Finalize_009AEE63();   // 0x009A5CD7
	void RequestRedraw_009AEE63();   // 0x009A5FAA
	void ScrollPageVertically_009AEE63(bool backward);   // 0x009A5F23
	void ScrollPageHorizontally_009AEE63(bool backward);   // 0x009A5F48
	bool Method9AE282_009AEE63(int32_t a, int32_t b, int32_t mode);   // 0x009AE282
	bool Method9AE2EF_009AEE63(int32_t a, int32_t b, int32_t mode);   // 0x009AE2EF
	void Method9ADE44_009AEE63(int32_t col, int32_t a, int32_t b, int32_t mode);   // 0x009ADE44

protected:
	uint32_t flags;   // +0xDC
	int32_t unknownE0;   // +0xE0
	uint8_t layoutDirty;   // +0xE4
	uint8_t padE5[3];
	int32_t pauseCount;   // +0xE8
	uint8_t redrawPending;   // +0xEC
	uint8_t padED[3];
	int32_t gutterL, gutterT, gutterR, gutterB;   // +0xF0
	int32_t cellGutterL, cellGutterT, cellGutterR, cellGutterB;   // +0x100
	int32_t headerSize0;   // +0x110
	int32_t headerSize1;   // +0x114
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
	int32_t v154;
	int32_t v158;
	int32_t recentColumn;   // +0x15C
	int32_t recentRow;   // +0x160
	cIGZUnknown * bitmap164;   // +0x164
	cIGZUnknown * buffer168;   // +0x168
	uint8_t pad16C[4];
	cMember170_009AEE63 m170;   // +0x170
	int32_t v188;
	int32_t v18C;
	int32_t v190;
	cMember194_009AEE63 m194;   // +0x194
	int32_t defaultTextAlignment;   // +0x198
	cGridMatrixA_009AEE63 m19C;   // +0x19C
	cGridMatrixA_009AEE63 m1C0;   // +0x1C0
	cGridMatrixB_009AEE63 m1E4;   // +0x1E4
	cFieldFmt_009AEE63 fmt208;   // +0x208
	cGridSet22C_009AEE63 set22C;   // +0x22C
	cLastCell_009AEE63 last238;   // +0x238
	cLastCell_009AEE63 last244;   // +0x244
	cGridSet25X_009AEE63 set250;   // +0x250
	cGridSet25X_009AEE63 set25C;   // +0x25C
	cIGZUnknown * extraObject;   // +0x268
	cIGZUnknown * scrollBarV;   // +0x26C
	cIGZUnknown * scrollBarH;   // +0x270
	cIGZUnknown * scrollImageV;   // +0x274
	cIGZUnknown * scrollImageH;   // +0x278
	cRZRect scrollAreaV;   // +0x27C
	cRZRect scrollAreaH;   // +0x28C
	uint32_t soundIDs[3];   // +0x29C
	cGridMap2A8_009AEE63 m2A8;   // +0x2A8
	cGridMap2A8_009AEE63 m2B4;   // +0x2B4
	cFieldFmt_009AEE63 fmt2C0;   // +0x2C0
};

extern int32_t gGridUpdateDepth_009AEE63;   // 0x00BAC064

#pragma code_seg(".text$009AEE63")
// how many columns and rows (the last one partly) fit in the cell area
bool cGZWinGrid_009AEE63::UpdateVisibleExtents()
{
	if (gGridUpdateDepth_009AEE63 >= 2)
		return true;
	++gGridUpdateDepth_009AEE63;
	if (pauseCount <= 0 && IsInitialized())
	{
		cRZRect grid, cellArea;
		GetGridArea_009AEE63(&grid);
		GetCellArea_009AEE63(&cellArea);
		gridWidth = grid.Width();
		gridHeight = grid.Height();
		cellWidth = cellArea.Width();
		cellHeight = cellArea.Height();
		{
			visibleColumns = 0;
			int32_t total = 0;
			int32_t index = scrollX;
			int32_t limit = (columnLimit == -1 || columnLimit == 0) ? 0x7FFFFFFF : columnLimit;
			if (!(flags & 0x8000))
			{
				cRZRect cells_009AEE63(0, 0, 0, 0);
				Slot50(&cells_009AEE63);
				if (cells_009AEE63.right <= limit)
					limit = cells_009AEE63.right + 1;
			}
			for (; index < limit; ++index)
			{
				int32_t previous = total;
				total += Method9AD684_009AEE63(index);
				if (total > cellWidth)
				{
					float part = ((float)cellWidth - previous) / ((float)total - previous);
					if (fabs(part) > 0.05f)
						visibleColumns += part;
					break;
				}
				visibleColumns += 1.0f;
			}
		}
		{
			visibleRows = 0;
			int32_t total = 0;
			int32_t index = scrollY;
			int32_t limit = (rowLimit == -1 || rowLimit == 0) ? 0x7FFFFFFF : rowLimit;
			if (!(flags & 0x10000))
			{
				cRZRect cells_009AEE63(0, 0, 0, 0);
				Slot50(&cells_009AEE63);
				if (cells_009AEE63.bottom <= limit)
					limit = cells_009AEE63.bottom + 1;
			}
			for (; index < limit; ++index)
			{
				int32_t previous = total;
				total += Method9AE387_009AEE63(index);
				if (total > cellHeight)
				{
					float part = ((float)cellHeight - previous) / ((float)total - previous);
					if (fabs(part) > 0.05f)
						visibleRows += part;
					break;
				}
				visibleRows += 1.0f;
			}
		}
		int32_t before = (scrollBarV ? 2 : 0) | (scrollBarH ? 1 : 0);
		Method9A82C6_009AEE63();
		int32_t after = (scrollBarV ? 2 : 0) | (scrollBarH ? 1 : 0);
		if (before != after)
			UpdateVisibleExtents();
		if (gGridUpdateDepth_009AEE63 == 1)
			Method9AA991_009AEE63();
	}
	--gGridUpdateDepth_009AEE63;
	layoutDirty = false;
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
