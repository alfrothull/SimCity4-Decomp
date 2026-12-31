// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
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

// ---- cGZWinGrid_009A903E (name from the Mac build symbols; interface ID 0xDAA6B9BE =
// cIGZWinGrid_009A903E): a scrollable table of cells. Like cGZWinBtn the interface is the
// FIRST base (cIGZWinGrid_009A903E at +0, cGZWin at +4, own members from +0xDC). cGZWin
// overrides are compiled with `this` at +4. Interface slots are numbered; the
// ones the code makes clear carry the Mac symbol names (inferred).

struct cBitFlags_009A903E
{
	uint32_t value;
	operator uint32_t() const { return value; }
	cBitFlags_009A903E &operator=(uint32_t v) { value = v; return *this; }
	void Toggle_009A903E(uint32_t bit) { value = (value & bit) ? (value & ~bit) : (value | bit); }
};

// (members with destructors, as the grid's destructor shows them; each
// destructor is a function of its own)
struct cMember170_009A903E { ~cMember170_009A903E(); uint8_t d[0x24]; };   // 0x00A6D837
struct cMember194_009A903E { ~cMember194_009A903E(); uint8_t d[4]; };   // 0x0096EDBC
struct cGridSet22C_009A903E { ~cGridSet22C_009A903E(); uint8_t d[0xC]; };   // 0x009A8FBE
struct cGridSet25X_009A903E { ~cGridSet25X_009A903E(); uint8_t d[0xC]; };   // 0x009A8FD5
struct cGridMap2A8_009A903E { ~cGridMap2A8_009A903E(); uint8_t d[0xC]; };   // 0x00671290
struct cGridRowsA_009A903E { cGridRowsA_009A903E(); ~cGridRowsA_009A903E(); uint8_t d[0xC]; };   // 0x009AB80B (ctor 0x009AB992)
struct cGridRowsB_009A903E { ~cGridRowsB_009A903E(); uint8_t d[0xC]; };   // 0x009AB822
struct cGridMatrixA_009A903E
{
	cGridMatrixA_009A903E();   // 0x009ABB63
	~cGridMatrixA_009A903E() { Reset(); }
	bool Reset();         // 0x009AB9AB
	void ClearRows_009A903E();     // 0x009AB5C1
	cGridRowsA_009A903E rows;
	int32_t cellCount;
	int32_t rowMin, rowMax, colMin, colMax;
	bool fixed;
};
struct cGridMatrixB_009A903E
{
	~cGridMatrixB_009A903E() { Reset(); }
	bool Reset();         // 0x009AB9C5
	void ClearRows_009A903E();     // 0x009AB5EA
	cGridRowsB_009A903E rows;
	int32_t cellCount;
	int32_t rowMin, rowMax, colMin, colMax;
	bool fixed;
};

class cIGZCtlA_009A903E : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};

// (the nine-word cell format a grid keeps as its default: the font first)
struct cCellFormat_009A903E
{
	cIGZUnknown *font;
	uint32_t rest[8];
};

class __declspec(novtable) cIGZWinGrid_009A903E : public cIGZUnknown
{
public:
	virtual bool Initialize() = 0;   // 3
	virtual void Slot04() = 0;   // 4
	virtual cIGZWin * AsIGZWin() = 0;   // 5
	virtual bool Slot06() = 0;   // 6
	virtual void SetGridArea_009A903E(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;   // 7
	virtual bool GetGridArea_009A903E(cRZRect *out) = 0;   // 8
	virtual bool GetCellArea_009A903E(cRZRect *out) = 0;   // 9
	virtual void SetFlagBits_009A903E(uint32_t flag) = 0;   // 10
	virtual void SetFlags_009A903E(uint32_t flags) = 0;   // 11
	virtual void ClearFlag_009A903E(uint32_t flag) = 0;   // 12
	virtual bool IsFlagSet_009A903E(uint32_t flag) = 0;   // 13
	virtual uint32_t GetFlags_009A903E() = 0;   // 14
	virtual void SetDefaultFont_009A903E(cIGZFont *font) = 0;   // 15
	virtual cIGZFont * GetDefaultFont_009A903E() = 0;   // 16
	virtual bool SetDefaultFontColor_009A903E(uint32_t color, uint32_t index) = 0;   // 17
	virtual bool GetDefaultFontColor_009A903E(uint32_t *color, uint32_t index) = 0;   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 20
	virtual bool SetDefaultTextWrapping_009A903E(bool wrap) = 0;   // 21
	virtual bool GetDefaultTextWrapping_009A903E() = 0;   // 22
	virtual bool GetGutters_009A903E(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 23
	virtual bool SetGutters_009A903E(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 24
	virtual bool GetCellGutters_009A903E(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 25
	virtual bool SetCellGutters_009A903E(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 26
	virtual void SetOutlineUse_009A903E(bool use, uint32_t color) = 0;   // 27
	virtual void Slot28() = 0;   // 28
	virtual int32_t PauseRecalculations_009A903E(bool pause) = 0;   // 29
	virtual bool Slot30_009A903E(int32_t columns, int32_t selectionRule, bool flag) = 0;   // 30
	virtual bool ScrollCellsVertically_009A903E(int32_t amount) = 0;   // 31
	virtual bool ScrollCellsHorizontally_009A903E(int32_t amount) = 0;   // 32
	virtual bool ScrollPagesVertically_009A903E(int32_t pages) = 0;   // 33
	virtual bool ScrollPagesHorizontally_009A903E(int32_t pages) = 0;   // 34
	virtual bool ScrollToColumn_009A903E(int32_t x) = 0;   // 35
	virtual bool ScrollToRow_009A903E(int32_t y) = 0;   // 36
	virtual bool ScrollToCell_009A903E(int32_t column, int32_t row) = 0;   // 37
	virtual bool GetSelectionRules_009A903E(int32_t *a, int32_t *b) = 0;   // 38
	virtual bool SetSelectionRules_009A903E(int32_t a, int32_t b) = 0;   // 39
	virtual uint32_t GetSelectionCount_009A903E() = 0;   // 40
	virtual bool Slot41_009A903E(int32_t *cells, int32_t *count) = 0;   // 41
	virtual bool Slot42_009A903E(int32_t *column, int32_t *row) = 0;   // 42
	virtual bool Slot43_009A903E(int32_t a, int32_t b) = 0;   // 43
	virtual bool Slot44_009A903E(int32_t a, int32_t b, int32_t c) = 0;   // 44
	virtual bool Slot45_009A903E(int32_t a, int32_t b) = 0;   // 45
	virtual bool Slot46() = 0;   // 46
	virtual bool EnableFixedRanges_009A903E(bool columns, bool rows) = 0;   // 47
	virtual bool SetCellLimits_009A903E(int32_t columns, int32_t rows) = 0;   // 48
	virtual bool GetCellLimits_009A903E(int32_t *columns, int32_t *rows) = 0;   // 49
	virtual bool Slot50(cRZRect *out) = 0;   // 50
	virtual bool GetCellVisibleRange_009A903E(cRZRect *range) = 0;   // 51
	virtual bool IsColumnWithinBounds_009A903E(int32_t column) = 0;   // 52
	virtual bool IsRowWithinBounds_009A903E(int32_t row) = 0;   // 53
	virtual bool IsCellWithinBounds_009A903E(int32_t column, int32_t row) = 0;   // 54
	virtual bool GetMostRecentlyAddedCell_009A903E(int32_t *column, int32_t *row) = 0;   // 55
	virtual bool SetBackgroundColor_009A903E(uint32_t color) = 0;   // 56
	virtual bool SetBackgroundBitmap_009A903E(cIGZUnknown *bitmap) = 0;   // 57
	virtual bool SetGridColors_009A903E(uint32_t a, uint32_t b) = 0;   // 58
	virtual void Slot59_009A903E() = 0;   // 59
	virtual bool SetDefaultTextAlignment_009A903E(int32_t alignment) = 0;   // 60
	virtual bool Slot61_009A903E(int32_t first, int32_t count, bool value) = 0;   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value) = 0;   // 62
	virtual void Slot63() = 0;   // 63
	virtual void SetDefaultColumnWidth_009A903E(int32_t width) = 0;   // 64
	virtual bool Slot65_009A903E(int32_t first, int32_t count, int32_t value) = 0;   // 65
	virtual void SetDefaultRowHeight_009A903E(int32_t height) = 0;   // 66
	virtual bool Slot67_009A903E(int32_t first, int32_t count, int32_t value) = 0;   // 67
	virtual void Slot68_009A903E() = 0;   // 68
	virtual void Slot69_009A903E() = 0;   // 69
	virtual int32_t GetColumnWidth_009A903E(int32_t first, int32_t count) = 0;   // 70
	virtual int32_t GetRowHeight_009A903E(int32_t first, int32_t count) = 0;   // 71
	virtual bool Slot72_009A903E(int32_t index, cRZRect *out) = 0;   // 72
	virtual bool Slot73_009A903E(int32_t index, cRZRect *out) = 0;   // 73
	virtual bool EnableHeaders_009A903E(bool columns, bool rows) = 0;   // 74
	virtual bool GetHeaderSizes_009A903E(int32_t *a, int32_t *b) = 0;   // 75
	virtual bool SetHeaderSizes_009A903E(int32_t a, int32_t b) = 0;   // 76
	virtual bool SetHeadingFormat_009A903E(const cCellFormat_009A903E *format) = 0;   // 77
	virtual bool GetColumnHeading_009A903E(int32_t index, cIGZString *out) = 0;   // 78
	virtual bool SetColumnHeading_009A903E(int32_t index, cIGZString *text) = 0;   // 79
	virtual bool GetRowHeading_009A903E(int32_t index, cIGZString *out) = 0;   // 80
	virtual bool SetRowHeading_009A903E(int32_t index, cIGZString *text) = 0;   // 81
	virtual bool ClearAllRowHeadings_009A903E() = 0;   // 82
	virtual bool ClearAllColumnHeadings_009A903E() = 0;   // 83
	virtual void Slot84_009A903E() = 0;   // 84
	virtual void Slot85_009A903E() = 0;   // 85
	virtual void Slot86_009A903E() = 0;   // 86
	virtual bool Slot87_009A903E(int32_t a, int32_t b) = 0;   // 87
	virtual bool Slot88_009A903E(int32_t a, int32_t b) = 0;   // 88
	virtual bool Slot89_009A903E(int32_t a, int32_t b, int32_t c) = 0;   // 89
	virtual void Slot90_009A903E() = 0;   // 90
	virtual void Slot91_009A903E() = 0;   // 91
	virtual void Slot92_009A903E() = 0;   // 92
	virtual void Slot93_009A903E() = 0;   // 93
	virtual void Slot94_009A903E() = 0;   // 94
	virtual bool Slot95_009A903E(int32_t a, int32_t b, uint32_t *out) = 0;   // 95
	virtual bool Slot96_009A903E(int32_t a, int32_t b) = 0;   // 96
	virtual bool Slot97_009A903E(int32_t x, int32_t y, int32_t w, int32_t h) = 0;   // 97
	virtual bool Slot98_009A903E() = 0;   // 98
	virtual void Slot99_009A903E() = 0;   // 99
	virtual void Slot100() = 0;   // 100
	virtual void Slot101_009A903E() = 0;   // 101
	virtual void Slot102_009A903E() = 0;   // 102
	virtual void Slot103_009A903E() = 0;   // 103
	virtual bool IsCellVisible_009A903E(int32_t column, int32_t row) = 0;   // 104
	virtual bool MakeCellVisible_009A903E(int32_t column, int32_t row) = 0;   // 105
	virtual bool Slot106_009A903E(int32_t a, int32_t b, cRZRect *out) = 0;   // 106
	virtual bool GetFirstVisibleCell_009A903E(int32_t *column, int32_t *row) = 0;   // 107
	virtual bool SetFirstVisibleCell_009A903E(int32_t column, int32_t row) = 0;   // 108
	virtual bool GetVisibleColumnAndRowCount_009A903E(float *columns, float *rows) = 0;   // 109
	virtual bool Slot110_009A903E(int32_t x, int32_t z, int32_t *kind, int32_t *cell) = 0;   // 110
	virtual void Slot111_009A903E() = 0;   // 111
	virtual void Slot112_009A903E() = 0;   // 112
	virtual bool Slot113_009A903E(int32_t a, int32_t b, uint32_t *out) = 0;   // 113
	virtual void Slot114_009A903E() = 0;   // 114
	virtual bool Slot115_009A903E(int32_t a, int32_t b, uint32_t *out) = 0;   // 115
	virtual void Slot116_009A903E() = 0;   // 116
	virtual void Slot117_009A903E() = 0;   // 117
	virtual void Slot118_009A903E() = 0;   // 118
	virtual bool Slot119_009A903E(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 119
	virtual cIGZUnknown * GetCellExtraData_009A903E(int32_t column, int32_t row) = 0;   // 120
	virtual bool Slot121_009A903E(int32_t key, int32_t value) = 0;   // 121
	virtual int32_t Slot122_009A903E(int32_t key) = 0;   // 122
	virtual bool Slot123_009A903E(int32_t key, int32_t value) = 0;   // 123
	virtual int32_t Slot124_009A903E(int32_t key) = 0;   // 124
	virtual bool SetExtraData_009A903E(void *data) = 0;   // 125
	virtual void * GetExtraData_009A903E() = 0;   // 126
	virtual bool GetCellExtraDataObject_009A903E(int32_t column, int32_t row, uint32_t iid, void **out) = 0;   // 127
	virtual bool Slot128_009A903E(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 128
	virtual bool GetExtraDataObject_009A903E(uint32_t iid, void **out) = 0;   // 129
	virtual bool SetExtraDataObject_009A903E(cIGZUnknown *object) = 0;   // 130
	virtual void Slot131_009A903E() = 0;   // 131
	virtual void Slot132_009A903E() = 0;   // 132
	virtual void Slot133_009A903E() = 0;   // 133
	virtual bool SetOwnerDrawNotification_009A903E(cIGZUnknown *buffer) = 0;   // 134
	virtual bool GetBufferToDrawTo_009A903E(cIGZBuffer **buffer, cRZRect *rect) = 0;   // 135
	virtual bool SetScrollBarImageVertical_009A903E(cIGZUnknown *image, const cRZRect *area) = 0;   // 136
	virtual bool SetScrollBarImageHorizontal_009A903E(cIGZUnknown *image, const cRZRect *area) = 0;   // 137
	virtual bool SetSoundID_009A903E(int32_t index, uint32_t soundID) = 0;   // 138
	virtual bool MakeDropDown_009A903E() = 0;   // 139
	virtual bool GetMatrixData_009A903E(void **matrix) = 0;   // 140
	virtual bool Slot141_009A903E(int32_t index) = 0;   // 141
};

class cGZWinGrid_009A903E : public cIGZWinGrid_009A903E, public cGZWin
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
	virtual ~cGZWinGrid_009A903E();
	virtual bool Initialize();   // 3
	virtual void Slot04();   // 4
	virtual cIGZWin * AsIGZWin();   // 5
	virtual bool Slot06();   // 6
	virtual void SetGridArea_009A903E(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 7
	virtual bool GetGridArea_009A903E(cRZRect *out);   // 8
	virtual bool GetCellArea_009A903E(cRZRect *out);   // 9
	virtual void SetFlagBits_009A903E(uint32_t flag);   // 10
	virtual void SetFlags_009A903E(uint32_t flags);   // 11
	virtual void ClearFlag_009A903E(uint32_t flag);   // 12
	virtual bool IsFlagSet_009A903E(uint32_t flag);   // 13
	virtual uint32_t GetFlags_009A903E();   // 14
	virtual void SetDefaultFont_009A903E(cIGZFont *font);   // 15
	virtual cIGZFont * GetDefaultFont_009A903E();   // 16
	virtual bool SetDefaultFontColor_009A903E(uint32_t color, uint32_t index);   // 17
	virtual bool GetDefaultFontColor_009A903E(uint32_t *color, uint32_t index);   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count);   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count);   // 20
	virtual bool SetDefaultTextWrapping_009A903E(bool wrap);   // 21
	virtual bool GetDefaultTextWrapping_009A903E();   // 22
	virtual bool GetGutters_009A903E(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 23
	virtual bool SetGutters_009A903E(int32_t a, int32_t b, int32_t c, int32_t d);   // 24
	virtual bool GetCellGutters_009A903E(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 25
	virtual bool SetCellGutters_009A903E(int32_t a, int32_t b, int32_t c, int32_t d);   // 26
	virtual void SetOutlineUse_009A903E(bool use, uint32_t color);   // 27
	virtual void Slot28();   // 28
	virtual int32_t PauseRecalculations_009A903E(bool pause);   // 29
	virtual bool Slot30_009A903E(int32_t columns, int32_t selectionRule, bool flag);   // 30
	virtual bool ScrollCellsVertically_009A903E(int32_t amount);   // 31
	virtual bool ScrollCellsHorizontally_009A903E(int32_t amount);   // 32
	virtual bool ScrollPagesVertically_009A903E(int32_t pages);   // 33
	virtual bool ScrollPagesHorizontally_009A903E(int32_t pages);   // 34
	virtual bool ScrollToColumn_009A903E(int32_t x);   // 35
	virtual bool ScrollToRow_009A903E(int32_t y);   // 36
	virtual bool ScrollToCell_009A903E(int32_t column, int32_t row);   // 37
	virtual bool GetSelectionRules_009A903E(int32_t *a, int32_t *b);   // 38
	virtual bool SetSelectionRules_009A903E(int32_t a, int32_t b);   // 39
	virtual uint32_t GetSelectionCount_009A903E();   // 40
	virtual bool Slot41_009A903E(int32_t *cells, int32_t *count);   // 41
	virtual bool Slot42_009A903E(int32_t *column, int32_t *row);   // 42
	virtual bool Slot43_009A903E(int32_t a, int32_t b);   // 43
	virtual bool Slot44_009A903E(int32_t a, int32_t b, int32_t c);   // 44
	virtual bool Slot45_009A903E(int32_t a, int32_t b);   // 45
	virtual bool Slot46();   // 46
	virtual bool EnableFixedRanges_009A903E(bool columns, bool rows);   // 47
	virtual bool SetCellLimits_009A903E(int32_t columns, int32_t rows);   // 48
	virtual bool GetCellLimits_009A903E(int32_t *columns, int32_t *rows);   // 49
	virtual bool Slot50(cRZRect *out);   // 50
	virtual bool GetCellVisibleRange_009A903E(cRZRect *range);   // 51
	virtual bool IsColumnWithinBounds_009A903E(int32_t column);   // 52
	virtual bool IsRowWithinBounds_009A903E(int32_t row);   // 53
	virtual bool IsCellWithinBounds_009A903E(int32_t column, int32_t row);   // 54
	virtual bool GetMostRecentlyAddedCell_009A903E(int32_t *column, int32_t *row);   // 55
	virtual bool SetBackgroundColor_009A903E(uint32_t color);   // 56
	virtual bool SetBackgroundBitmap_009A903E(cIGZUnknown *bitmap);   // 57
	virtual bool SetGridColors_009A903E(uint32_t a, uint32_t b);   // 58
	virtual void Slot59_009A903E();   // 59
	virtual bool SetDefaultTextAlignment_009A903E(int32_t alignment);   // 60
	virtual bool Slot61_009A903E(int32_t first, int32_t count, bool value);   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value);   // 62
	virtual void Slot63();   // 63
	virtual void SetDefaultColumnWidth_009A903E(int32_t width);   // 64
	virtual bool Slot65_009A903E(int32_t first, int32_t count, int32_t value);   // 65
	virtual void SetDefaultRowHeight_009A903E(int32_t height);   // 66
	virtual bool Slot67_009A903E(int32_t first, int32_t count, int32_t value);   // 67
	virtual void Slot68_009A903E();   // 68
	virtual void Slot69_009A903E();   // 69
	virtual int32_t GetColumnWidth_009A903E(int32_t first, int32_t count);   // 70
	virtual int32_t GetRowHeight_009A903E(int32_t first, int32_t count);   // 71
	virtual bool Slot72_009A903E(int32_t index, cRZRect *out);   // 72
	virtual bool Slot73_009A903E(int32_t index, cRZRect *out);   // 73
	virtual bool EnableHeaders_009A903E(bool columns, bool rows);   // 74
	virtual bool GetHeaderSizes_009A903E(int32_t *a, int32_t *b);   // 75
	virtual bool SetHeaderSizes_009A903E(int32_t a, int32_t b);   // 76
	virtual bool SetHeadingFormat_009A903E(const cCellFormat_009A903E *format);   // 77
	virtual bool GetColumnHeading_009A903E(int32_t index, cIGZString *out);   // 78
	virtual bool SetColumnHeading_009A903E(int32_t index, cIGZString *text);   // 79
	virtual bool GetRowHeading_009A903E(int32_t index, cIGZString *out);   // 80
	virtual bool SetRowHeading_009A903E(int32_t index, cIGZString *text);   // 81
	virtual bool ClearAllRowHeadings_009A903E();   // 82
	virtual bool ClearAllColumnHeadings_009A903E();   // 83
	virtual void Slot84_009A903E();   // 84
	virtual void Slot85_009A903E();   // 85
	virtual void Slot86_009A903E();   // 86
	virtual bool Slot87_009A903E(int32_t a, int32_t b);   // 87
	virtual bool Slot88_009A903E(int32_t a, int32_t b);   // 88
	virtual bool Slot89_009A903E(int32_t a, int32_t b, int32_t c);   // 89
	virtual void Slot90_009A903E();   // 90
	virtual void Slot91_009A903E();   // 91
	virtual void Slot92_009A903E();   // 92
	virtual void Slot93_009A903E();   // 93
	virtual void Slot94_009A903E();   // 94
	virtual bool Slot95_009A903E(int32_t a, int32_t b, uint32_t *out);   // 95
	virtual bool Slot96_009A903E(int32_t a, int32_t b);   // 96
	virtual bool Slot97_009A903E(int32_t x, int32_t y, int32_t w, int32_t h);   // 97
	virtual bool Slot98_009A903E();   // 98
	virtual void Slot99_009A903E();   // 99
	virtual void Slot100();   // 100
	virtual void Slot101_009A903E();   // 101
	virtual void Slot102_009A903E();   // 102
	virtual void Slot103_009A903E();   // 103
	virtual bool IsCellVisible_009A903E(int32_t column, int32_t row);   // 104
	virtual bool MakeCellVisible_009A903E(int32_t column, int32_t row);   // 105
	virtual bool Slot106_009A903E(int32_t a, int32_t b, cRZRect *out);   // 106
	virtual bool GetFirstVisibleCell_009A903E(int32_t *column, int32_t *row);   // 107
	virtual bool SetFirstVisibleCell_009A903E(int32_t column, int32_t row);   // 108
	virtual bool GetVisibleColumnAndRowCount_009A903E(float *columns, float *rows);   // 109
	virtual bool Slot110_009A903E(int32_t x, int32_t z, int32_t *kind, int32_t *cell);   // 110
	virtual void Slot111_009A903E();   // 111
	virtual void Slot112_009A903E();   // 112
	virtual bool Slot113_009A903E(int32_t a, int32_t b, uint32_t *out);   // 113
	virtual void Slot114_009A903E();   // 114
	virtual bool Slot115_009A903E(int32_t a, int32_t b, uint32_t *out);   // 115
	virtual void Slot116_009A903E();   // 116
	virtual void Slot117_009A903E();   // 117
	virtual void Slot118_009A903E();   // 118
	virtual bool Slot119_009A903E(int32_t a, int32_t b, cIGZUnknown *object);   // 119
	virtual cIGZUnknown * GetCellExtraData_009A903E(int32_t column, int32_t row);   // 120
	virtual bool Slot121_009A903E(int32_t key, int32_t value);   // 121
	virtual int32_t Slot122_009A903E(int32_t key);   // 122
	virtual bool Slot123_009A903E(int32_t key, int32_t value);   // 123
	virtual int32_t Slot124_009A903E(int32_t key);   // 124
	virtual bool SetExtraData_009A903E(void *data);   // 125
	virtual void * GetExtraData_009A903E();   // 126
	virtual bool GetCellExtraDataObject_009A903E(int32_t column, int32_t row, uint32_t iid, void **out);   // 127
	virtual bool Slot128_009A903E(int32_t a, int32_t b, cIGZUnknown *object);   // 128
	virtual bool GetExtraDataObject_009A903E(uint32_t iid, void **out);   // 129
	virtual bool SetExtraDataObject_009A903E(cIGZUnknown *object);   // 130
	virtual void Slot131_009A903E();   // 131
	virtual void Slot132_009A903E();   // 132
	virtual void Slot133_009A903E();   // 133
	virtual bool SetOwnerDrawNotification_009A903E(cIGZUnknown *buffer);   // 134
	virtual bool GetBufferToDrawTo_009A903E(cIGZBuffer **buffer, cRZRect *rect);   // 135
	virtual bool SetScrollBarImageVertical_009A903E(cIGZUnknown *image, const cRZRect *area);   // 136
	virtual bool SetScrollBarImageHorizontal_009A903E(cIGZUnknown *image, const cRZRect *area);   // 137
	virtual bool SetSoundID_009A903E(int32_t index, uint32_t soundID);   // 138
	virtual bool MakeDropDown_009A903E();   // 139
	virtual bool GetMatrixData_009A903E(void **matrix);   // 140
	virtual bool Slot141_009A903E(int32_t index);   // 141
	bool Method9ABAEF_009A903E();   // 0x009ABAEF
	bool Method9A82C6_009A903E();   // 0x009A82C6
	bool Method9A6FD7_009A903E(int32_t vertical, int32_t horizontal);   // 0x009A6FD7
	void Method9A5CEE_009A903E();   // 0x009A5CEE
	bool Method9A71FD_009A903E();
	bool Method9A7405_009A903E();
	void Method9A85B6_009A903E(uint32_t key, uint32_t modifiers);   // 0x009A85B6
	bool Method9A7178_009A903E(bool vertical, bool horizontal);   // 0x009A7178
	bool Method9AAB01_009A903E(int32_t a, int32_t b, void *p, bool flag);   // 0x009AAB01
	void Method9AEE63_009A903E();   // 0x009AEE63
	int32_t Method9AD684_009A903E(int32_t index);   // 0x009AD684
	int32_t Method9AE387_009A903E(int32_t index);   // 0x009AE387
	void Finalize_009A903E();   // 0x009A5CD7
	void RequestRedraw_009A903E();   // 0x009A5FAA
	void ScrollPageVertically_009A903E(bool backward);   // 0x009A5F23
	void ScrollPageHorizontally_009A903E(bool backward);   // 0x009A5F48
	bool Method9AE282_009A903E(int32_t a, int32_t b, int32_t mode);   // 0x009AE282
	bool Method9AE2EF_009A903E(int32_t a, int32_t b, int32_t mode);   // 0x009AE2EF
	void Method9ADE44_009A903E(int32_t col, int32_t a, int32_t b, int32_t mode);   // 0x009ADE44

protected:
	cBitFlags_009A903E flags;   // +0xDC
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
	cMember170_009A903E m170;   // +0x170
	cMember194_009A903E m194;   // +0x194
	int32_t defaultTextAlignment;   // +0x198
	cGridMatrixA_009A903E m19C;   // +0x19C
	cGridMatrixA_009A903E m1C0;   // +0x1C0
	cGridMatrixB_009A903E m1E4;   // +0x1E4
	cIGZFont * defaultFont;   // +0x208
	uint32_t fontColors[6];   // +0x20C
	uint8_t pad224[8];
	cGridSet22C_009A903E set22C;   // +0x22C
	int32_t lastKind;   // +0x238
	int32_t lastCellA;   // +0x23C
	int32_t lastCellB;   // +0x240
	int32_t lastKind2;   // +0x244
	int32_t lastCell2A;   // +0x248
	int32_t lastCell2B;   // +0x24C
	cGridSet25X_009A903E set250;   // +0x250
	cGridSet25X_009A903E set25C;   // +0x25C
	cIGZUnknown * extraObject;   // +0x268
	cIGZUnknown * scrollBarV;   // +0x26C
	cIGZUnknown * scrollBarH;   // +0x270
	cIGZUnknown * scrollImageV;   // +0x274
	cIGZUnknown * scrollImageH;   // +0x278
	cRZRect scrollAreaV;   // +0x27C
	cRZRect scrollAreaH;   // +0x28C
	uint32_t soundIDs[3];   // +0x29C
	cGridMap2A8_009A903E m2A8;   // +0x2A8
	cGridMap2A8_009A903E m2B4;   // +0x2B4
	cCellFormat_009A903E cellFormat;   // +0x2C0
};
#pragma code_seg()
struct cGridSelNode_009A903E
{
	cGridSelNode_009A903E *next;
	cGridSelNode_009A903E *prev;
	int32_t column;
	int32_t row;
};
struct cGridSelList_009A903E
{
	cGridSelNode_009A903E *head;
	bool empty() const { return head->next == head; }
	cGridSelNode_009A903E &front() { return *head->next; }
	void Unknown9A841F_009A903E();   // 0x009A841F
	void Unknown89408D_009A903E(int32_t *cell);   // 0x0089408D
};


// (the tree the grid keeps as a set: its header node and the increment helper
// the original calls; each is a function of its own)
struct cH8RbNode_009A903E;
cH8RbNode_009A903E *Unknown40D4C0_009A903E(cH8RbNode_009A903E *node);   // 0x0040D4C0
struct cH8It_009A903E
{
	cH8RbNode_009A903E *node;
	cH8It_009A903E() {}
	cH8It_009A903E(cH8RbNode_009A903E *n) : node(n) {}
	cH8It_009A903E &operator++() { node = Unknown40D4C0_009A903E(node); return *this; }
	bool operator==(const cH8It_009A903E &o) const { return node == o.node; }
	bool operator!=(const cH8It_009A903E &o) const { return node != o.node; }
	cH8RbNode_009A903E *operator->() const { return node; }
};
struct cH8Map_009A903E
{
	int32_t compare;
	cH8RbNode_009A903E *header;   // +0x04
	int32_t count;       // +0x08
	bool empty() const { return count == 0; }
	cH8It_009A903E begin() const;
	cH8It_009A903E end() const { return cH8It_009A903E(header); }
};
struct cH8RbNode_009A903E
{
	int32_t color;
	cH8RbNode_009A903E *parent;
	cH8RbNode_009A903E *left;
	cH8RbNode_009A903E *right;
	int32_t key;      // +0x10
	cH8Map_009A903E sub;       // +0x14
};
inline cH8It_009A903E cH8Map_009A903E::begin() const { return cH8It_009A903E(header->left); }
struct cH8Set_009A903E
{
	cH8RbNode_009A903E *header;
	int32_t Count_009A903E(int32_t lo1, int32_t hi1, int32_t lo2, int32_t hi2);   // 0x009A9280
	cH8It_009A903E end() const { return cH8It_009A903E(header); }
};
struct cH8Iter_009A903E
{
	cH8Set_009A903E *tree;
	cH8It_009A903E outer;
	cH8It_009A903E inner;
	cH8Iter_009A903E *Advance();   // 0x009A903E
};
#pragma code_seg(".text$009A903E")
cH8Iter_009A903E *cH8Iter_009A903E::Advance()
{
	++inner;
	if (inner != outer->sub.end())
		return this;
	for (++outer; outer != tree->end(); ++outer)
	{
		cH8Map_009A903E &m = outer->sub;
		if (!m.empty())
		{
			inner = m.begin();
			break;
		}
	}
	return this;
}
#pragma code_seg()

// submitted: noratheexplora
