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

// ---- cGZWinGrid (name from the Mac build symbols; interface ID 0xDAA6B9BE =
// cIGZWinGrid): a scrollable table of cells. Like cGZWinBtn the interface is the
// FIRST base (cIGZWinGrid at +0, cGZWin at +4, own members from +0xDC). cGZWin
// overrides are compiled with `this` at +4. Interface slots are numbered; the
// ones the code makes clear carry the Mac symbol names (inferred).

struct cBitFlags
{
	uint32_t value;
	operator uint32_t() const { return value; }
	cBitFlags &operator=(uint32_t v) { value = v; return *this; }
	void Toggle(uint32_t bit) { value = (value & bit) ? (value & ~bit) : (value | bit); }
};

// (members with destructors, as the grid's destructor shows them; each
// destructor is a function of its own)
struct cMember170 { ~cMember170(); uint8_t d[0x24]; };   // 0x00A6D837
struct cMember194 { ~cMember194(); uint8_t d[4]; };   // 0x0096EDBC
struct cGridSet22C { ~cGridSet22C(); uint8_t d[0xC]; };   // 0x009A8FBE
struct cGridSet25X { ~cGridSet25X(); uint8_t d[0xC]; };   // 0x009A8FD5
struct cGridMap2A8 { ~cGridMap2A8(); uint8_t d[0xC]; };   // 0x00671290
struct cGridRowsA { cGridRowsA(); ~cGridRowsA(); uint8_t d[0xC]; };   // 0x009AB80B (ctor 0x009AB992)
struct cGridRowsB { ~cGridRowsB(); uint8_t d[0xC]; };   // 0x009AB822
struct cGridMatrixA
{
	cGridMatrixA();   // 0x009ABB63
	~cGridMatrixA() { Reset(); }
	bool Reset();         // 0x009AB9AB
	void ClearRows();     // 0x009AB5C1
	cGridRowsA rows;
	int32_t cellCount;
	int32_t rowMin, rowMax, colMin, colMax;
	bool fixed;
};
struct cGridMatrixB
{
	~cGridMatrixB() { Reset(); }
	bool Reset();         // 0x009AB9C5
	void ClearRows();     // 0x009AB5EA
	cGridRowsB rows;
	int32_t cellCount;
	int32_t rowMin, rowMax, colMin, colMax;
	bool fixed;
};

class cIGZCtlA : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};

// (the nine-word cell format a grid keeps as its default: the font first)
struct cCellFormat
{
	cIGZUnknown *font;
	uint32_t rest[8];
};

class __declspec(novtable) cIGZWinGrid : public cIGZUnknown
{
public:
	virtual bool Initialize() = 0;   // 3
	virtual void Slot04() = 0;   // 4
	virtual cIGZWin * AsIGZWin() = 0;   // 5
	virtual bool Slot06() = 0;   // 6
	virtual void SetGridArea(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;   // 7
	virtual bool GetGridArea(cRZRect *out) = 0;   // 8
	virtual bool GetCellArea(cRZRect *out) = 0;   // 9
	virtual void SetFlagBits(uint32_t flag) = 0;   // 10
	virtual void SetFlags(uint32_t flags) = 0;   // 11
	virtual void ClearFlag(uint32_t flag) = 0;   // 12
	virtual bool IsFlagSet(uint32_t flag) = 0;   // 13
	virtual uint32_t GetFlags() = 0;   // 14
	virtual void SetDefaultFont(cIGZFont *font) = 0;   // 15
	virtual cIGZFont * GetDefaultFont() = 0;   // 16
	virtual bool SetDefaultFontColor(uint32_t color, uint32_t index) = 0;   // 17
	virtual bool GetDefaultFontColor(uint32_t *color, uint32_t index) = 0;   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 20
	virtual bool SetDefaultTextWrapping(bool wrap) = 0;   // 21
	virtual bool GetDefaultTextWrapping() = 0;   // 22
	virtual bool GetGutters(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 23
	virtual bool SetGutters(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 24
	virtual bool GetCellGutters(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 25
	virtual bool SetCellGutters(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 26
	virtual void SetOutlineUse(bool use, uint32_t color) = 0;   // 27
	virtual void Slot28() = 0;   // 28
	virtual int32_t PauseRecalculations(bool pause) = 0;   // 29
	virtual bool Slot30(int32_t columns, int32_t selectionRule, bool flag) = 0;   // 30
	virtual bool ScrollCellsVertically(int32_t amount) = 0;   // 31
	virtual bool ScrollCellsHorizontally(int32_t amount) = 0;   // 32
	virtual bool ScrollPagesVertically(int32_t pages) = 0;   // 33
	virtual bool ScrollPagesHorizontally(int32_t pages) = 0;   // 34
	virtual bool ScrollToColumn(int32_t x) = 0;   // 35
	virtual bool ScrollToRow(int32_t y) = 0;   // 36
	virtual bool ScrollToCell(int32_t column, int32_t row) = 0;   // 37
	virtual bool GetSelectionRules(int32_t *a, int32_t *b) = 0;   // 38
	virtual bool SetSelectionRules(int32_t a, int32_t b) = 0;   // 39
	virtual uint32_t GetSelectionCount() = 0;   // 40
	virtual bool Slot41(int32_t *cells, int32_t *count) = 0;   // 41
	virtual bool Slot42(int32_t *column, int32_t *row) = 0;   // 42
	virtual bool Slot43(int32_t a, int32_t b) = 0;   // 43
	virtual bool Slot44(int32_t a, int32_t b, bool c) = 0;   // 44
	virtual bool Slot45(int32_t a, int32_t b) = 0;   // 45
	virtual bool Slot46() = 0;   // 46
	virtual bool EnableFixedRanges(bool columns, bool rows) = 0;   // 47
	virtual bool SetCellLimits(int32_t columns, int32_t rows) = 0;   // 48
	virtual bool GetCellLimits(int32_t *columns, int32_t *rows) = 0;   // 49
	virtual bool Slot50(cRZRect *out) = 0;   // 50
	virtual bool GetCellVisibleRange(cRZRect *range) = 0;   // 51
	virtual bool IsColumnWithinBounds(int32_t column) = 0;   // 52
	virtual bool IsRowWithinBounds(int32_t row) = 0;   // 53
	virtual bool IsCellWithinBounds(int32_t column, int32_t row) = 0;   // 54
	virtual bool GetMostRecentlyAddedCell(int32_t *column, int32_t *row) = 0;   // 55
	virtual bool SetBackgroundColor(uint32_t color) = 0;   // 56
	virtual bool SetBackgroundBitmap(cIGZUnknown *bitmap) = 0;   // 57
	virtual bool SetGridColors(uint32_t a, uint32_t b) = 0;   // 58
	virtual void Slot59() = 0;   // 59
	virtual bool SetDefaultTextAlignment(int32_t alignment) = 0;   // 60
	virtual bool Slot61(int32_t first, int32_t count, bool value) = 0;   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value) = 0;   // 62
	virtual void Slot63() = 0;   // 63
	virtual void SetDefaultColumnWidth(int32_t width) = 0;   // 64
	virtual bool Slot65(int32_t first, int32_t count, int32_t value) = 0;   // 65
	virtual void SetDefaultRowHeight(int32_t height) = 0;   // 66
	virtual bool Slot67(int32_t first, int32_t count, int32_t value) = 0;   // 67
	virtual void Slot68() = 0;   // 68
	virtual void Slot69() = 0;   // 69
	virtual int32_t GetColumnWidth(int32_t first, int32_t count) = 0;   // 70
	virtual int32_t GetRowHeight(int32_t first, int32_t count) = 0;   // 71
	virtual bool Slot72(int32_t index, cRZRect *out) = 0;   // 72
	virtual bool Slot73(int32_t index, cRZRect *out) = 0;   // 73
	virtual bool EnableHeaders(bool columns, bool rows) = 0;   // 74
	virtual bool GetHeaderSizes(int32_t *a, int32_t *b) = 0;   // 75
	virtual bool SetHeaderSizes(int32_t a, int32_t b) = 0;   // 76
	virtual bool SetHeadingFormat(const cCellFormat *format) = 0;   // 77
	virtual bool GetColumnHeading(int32_t index, cIGZString *out) = 0;   // 78
	virtual bool SetColumnHeading(int32_t index, cIGZString *text) = 0;   // 79
	virtual bool GetRowHeading(int32_t index, cIGZString *out) = 0;   // 80
	virtual bool SetRowHeading(int32_t index, cIGZString *text) = 0;   // 81
	virtual bool ClearAllRowHeadings() = 0;   // 82
	virtual bool ClearAllColumnHeadings() = 0;   // 83
	virtual bool Slot84(int32_t a, int32_t b, cCellFormat *out) = 0;   // 84
	virtual void Slot85() = 0;   // 85
	virtual bool Slot86(int32_t a, int32_t b) = 0;   // 86
	virtual bool Slot87(int32_t a, int32_t b) = 0;   // 87
	virtual bool Slot88(int32_t a, int32_t b) = 0;   // 88
	virtual bool Slot89(int32_t a, int32_t b, int32_t c) = 0;   // 89
	virtual bool Slot90(int32_t a, int32_t b, cIGZUnknown *font) = 0;   // 90
	virtual bool Slot91(int32_t a, int32_t b, int32_t idx, int32_t value) = 0;   // 91
	virtual void Slot92() = 0;   // 92
	virtual void Slot93() = 0;   // 93
	virtual void Slot94() = 0;   // 94
	virtual bool Slot95(int32_t a, int32_t b, uint32_t *out) = 0;   // 95
	virtual bool Slot96(int32_t a, int32_t b) = 0;   // 96
	virtual bool Slot97(int32_t x, int32_t y, int32_t w, int32_t h) = 0;   // 97
	virtual bool Slot98() = 0;   // 98
	virtual void Slot99() = 0;   // 99
	virtual bool Slot100(int32_t first, int32_t count, int32_t mode) = 0;   // 100
	virtual bool Slot101(int32_t first, int32_t count, int32_t mode) = 0;   // 101
	virtual void Slot102() = 0;   // 102
	virtual void Slot103() = 0;   // 103
	virtual bool IsCellVisible(int32_t column, int32_t row) = 0;   // 104
	virtual bool MakeCellVisible(int32_t column, int32_t row) = 0;   // 105
	virtual bool Slot106(int32_t a, int32_t b, cRZRect *out) = 0;   // 106
	virtual bool GetFirstVisibleCell(int32_t *column, int32_t *row) = 0;   // 107
	virtual bool SetFirstVisibleCell(int32_t column, int32_t row) = 0;   // 108
	virtual bool GetVisibleColumnAndRowCount(float *columns, float *rows) = 0;   // 109
	virtual bool Slot110(int32_t x, int32_t z, int32_t *kind, int32_t *cell) = 0;   // 110
	virtual bool Slot111(int32_t a, int32_t b, cIGZString *out) = 0;   // 111
	virtual void Slot112() = 0;   // 112
	virtual bool Slot113(int32_t a, int32_t b, uint32_t *out) = 0;   // 113
	virtual void Slot114() = 0;   // 114
	virtual bool Slot115(int32_t a, int32_t b, uint32_t *out) = 0;   // 115
	virtual void Slot116() = 0;   // 116
	virtual void Slot117() = 0;   // 117
	virtual void Slot118() = 0;   // 118
	virtual bool Slot119(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 119
	virtual cIGZUnknown * GetCellExtraData(int32_t column, int32_t row) = 0;   // 120
	virtual bool Slot121(int32_t key, int32_t value) = 0;   // 121
	virtual int32_t Slot122(int32_t key) = 0;   // 122
	virtual bool Slot123(int32_t key, int32_t value) = 0;   // 123
	virtual int32_t Slot124(int32_t key) = 0;   // 124
	virtual bool SetExtraData(void *data) = 0;   // 125
	virtual void * GetExtraData() = 0;   // 126
	virtual bool GetCellExtraDataObject(int32_t column, int32_t row, uint32_t iid, void **out) = 0;   // 127
	virtual bool Slot128(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 128
	virtual bool GetExtraDataObject(uint32_t iid, void **out) = 0;   // 129
	virtual bool SetExtraDataObject(cIGZUnknown *object) = 0;   // 130
	virtual void Slot131() = 0;   // 131
	virtual void Slot132() = 0;   // 132
	virtual bool Slot133(const char *s, int32_t len, int32_t a, int32_t b, int32_t c, int32_t d, int32_t *outA, int32_t *outB, bool exact) = 0;   // 133
	virtual bool SetOwnerDrawNotification(cIGZUnknown *buffer) = 0;   // 134
	virtual bool GetBufferToDrawTo(cIGZBuffer **buffer, cRZRect *rect) = 0;   // 135
	virtual bool SetScrollBarImageVertical(cIGZUnknown *image, const cRZRect *area) = 0;   // 136
	virtual bool SetScrollBarImageHorizontal(cIGZUnknown *image, const cRZRect *area) = 0;   // 137
	virtual bool SetSoundID(int32_t index, uint32_t soundID) = 0;   // 138
	virtual bool MakeDropDown() = 0;   // 139
	virtual bool GetMatrixData(void **matrix) = 0;   // 140
	virtual bool Slot141(int32_t index) = 0;   // 141
};

class cGZWinGrid : public cIGZWinGrid, public cGZWin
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
	virtual ~cGZWinGrid();
	virtual bool Initialize();   // 3
	virtual void Slot04();   // 4
	virtual cIGZWin * AsIGZWin();   // 5
	virtual bool Slot06();   // 6
	virtual void SetGridArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 7
	virtual bool GetGridArea(cRZRect *out);   // 8
	virtual bool GetCellArea(cRZRect *out);   // 9
	virtual void SetFlagBits(uint32_t flag);   // 10
	virtual void SetFlags(uint32_t flags);   // 11
	virtual void ClearFlag(uint32_t flag);   // 12
	virtual bool IsFlagSet(uint32_t flag);   // 13
	virtual uint32_t GetFlags();   // 14
	virtual void SetDefaultFont(cIGZFont *font);   // 15
	virtual cIGZFont * GetDefaultFont();   // 16
	virtual bool SetDefaultFontColor(uint32_t color, uint32_t index);   // 17
	virtual bool GetDefaultFontColor(uint32_t *color, uint32_t index);   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count);   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count);   // 20
	virtual bool SetDefaultTextWrapping(bool wrap);   // 21
	virtual bool GetDefaultTextWrapping();   // 22
	virtual bool GetGutters(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 23
	virtual bool SetGutters(int32_t a, int32_t b, int32_t c, int32_t d);   // 24
	virtual bool GetCellGutters(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 25
	virtual bool SetCellGutters(int32_t a, int32_t b, int32_t c, int32_t d);   // 26
	virtual void SetOutlineUse(bool use, uint32_t color);   // 27
	virtual void Slot28();   // 28
	virtual int32_t PauseRecalculations(bool pause);   // 29
	virtual bool Slot30(int32_t columns, int32_t selectionRule, bool flag);   // 30
	virtual bool ScrollCellsVertically(int32_t amount);   // 31
	virtual bool ScrollCellsHorizontally(int32_t amount);   // 32
	virtual bool ScrollPagesVertically(int32_t pages);   // 33
	virtual bool ScrollPagesHorizontally(int32_t pages);   // 34
	virtual bool ScrollToColumn(int32_t x);   // 35
	virtual bool ScrollToRow(int32_t y);   // 36
	virtual bool ScrollToCell(int32_t column, int32_t row);   // 37
	virtual bool GetSelectionRules(int32_t *a, int32_t *b);   // 38
	virtual bool SetSelectionRules(int32_t a, int32_t b);   // 39
	virtual uint32_t GetSelectionCount();   // 40
	virtual bool Slot41(int32_t *cells, int32_t *count);   // 41
	virtual bool Slot42(int32_t *column, int32_t *row);   // 42
	virtual bool Slot43(int32_t a, int32_t b);   // 43
	virtual bool Slot44(int32_t a, int32_t b, bool c);   // 44
	virtual bool Slot45(int32_t a, int32_t b);   // 45
	virtual bool Slot46();   // 46
	virtual bool EnableFixedRanges(bool columns, bool rows);   // 47
	virtual bool SetCellLimits(int32_t columns, int32_t rows);   // 48
	virtual bool GetCellLimits(int32_t *columns, int32_t *rows);   // 49
	virtual bool Slot50(cRZRect *out);   // 50
	virtual bool GetCellVisibleRange(cRZRect *range);   // 51
	virtual bool IsColumnWithinBounds(int32_t column);   // 52
	virtual bool IsRowWithinBounds(int32_t row);   // 53
	virtual bool IsCellWithinBounds(int32_t column, int32_t row);   // 54
	virtual bool GetMostRecentlyAddedCell(int32_t *column, int32_t *row);   // 55
	virtual bool SetBackgroundColor(uint32_t color);   // 56
	virtual bool SetBackgroundBitmap(cIGZUnknown *bitmap);   // 57
	virtual bool SetGridColors(uint32_t a, uint32_t b);   // 58
	virtual void Slot59();   // 59
	virtual bool SetDefaultTextAlignment(int32_t alignment);   // 60
	virtual bool Slot61(int32_t first, int32_t count, bool value);   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value);   // 62
	virtual void Slot63();   // 63
	virtual void SetDefaultColumnWidth(int32_t width);   // 64
	virtual bool Slot65(int32_t first, int32_t count, int32_t value);   // 65
	virtual void SetDefaultRowHeight(int32_t height);   // 66
	virtual bool Slot67(int32_t first, int32_t count, int32_t value);   // 67
	virtual void Slot68();   // 68
	virtual void Slot69();   // 69
	virtual int32_t GetColumnWidth(int32_t first, int32_t count);   // 70
	virtual int32_t GetRowHeight(int32_t first, int32_t count);   // 71
	virtual bool Slot72(int32_t index, cRZRect *out);   // 72
	virtual bool Slot73(int32_t index, cRZRect *out);   // 73
	virtual bool EnableHeaders(bool columns, bool rows);   // 74
	virtual bool GetHeaderSizes(int32_t *a, int32_t *b);   // 75
	virtual bool SetHeaderSizes(int32_t a, int32_t b);   // 76
	virtual bool SetHeadingFormat(const cCellFormat *format);   // 77
	virtual bool GetColumnHeading(int32_t index, cIGZString *out);   // 78
	virtual bool SetColumnHeading(int32_t index, cIGZString *text);   // 79
	virtual bool GetRowHeading(int32_t index, cIGZString *out);   // 80
	virtual bool SetRowHeading(int32_t index, cIGZString *text);   // 81
	virtual bool ClearAllRowHeadings();   // 82
	virtual bool ClearAllColumnHeadings();   // 83
	virtual bool Slot84(int32_t a, int32_t b, cCellFormat *out);   // 84
	virtual void Slot85();   // 85
	virtual bool Slot86(int32_t a, int32_t b);   // 86
	virtual bool Slot87(int32_t a, int32_t b);   // 87
	virtual bool Slot88(int32_t a, int32_t b);   // 88
	virtual bool Slot89(int32_t a, int32_t b, int32_t c);   // 89
	virtual bool Slot90(int32_t a, int32_t b, cIGZUnknown *font);   // 90
	virtual bool Slot91(int32_t a, int32_t b, int32_t idx, int32_t value);   // 91
	virtual void Slot92();   // 92
	virtual void Slot93();   // 93
	virtual void Slot94();   // 94
	virtual bool Slot95(int32_t a, int32_t b, uint32_t *out);   // 95
	virtual bool Slot96(int32_t a, int32_t b);   // 96
	virtual bool Slot97(int32_t x, int32_t y, int32_t w, int32_t h);   // 97
	virtual bool Slot98();   // 98
	virtual void Slot99();   // 99
	virtual bool Slot100(int32_t first, int32_t count, int32_t mode);   // 100
	virtual bool Slot101(int32_t first, int32_t count, int32_t mode);   // 101
	virtual void Slot102();   // 102
	virtual void Slot103();   // 103
	virtual bool IsCellVisible(int32_t column, int32_t row);   // 104
	virtual bool MakeCellVisible(int32_t column, int32_t row);   // 105
	virtual bool Slot106(int32_t a, int32_t b, cRZRect *out);   // 106
	virtual bool GetFirstVisibleCell(int32_t *column, int32_t *row);   // 107
	virtual bool SetFirstVisibleCell(int32_t column, int32_t row);   // 108
	virtual bool GetVisibleColumnAndRowCount(float *columns, float *rows);   // 109
	virtual bool Slot110(int32_t x, int32_t z, int32_t *kind, int32_t *cell);   // 110
	virtual bool Slot111(int32_t a, int32_t b, cIGZString *out);   // 111
	virtual void Slot112();   // 112
	virtual bool Slot113(int32_t a, int32_t b, uint32_t *out);   // 113
	virtual void Slot114();   // 114
	virtual bool Slot115(int32_t a, int32_t b, uint32_t *out);   // 115
	virtual void Slot116();   // 116
	virtual void Slot117();   // 117
	virtual void Slot118();   // 118
	virtual bool Slot119(int32_t a, int32_t b, cIGZUnknown *object);   // 119
	virtual cIGZUnknown * GetCellExtraData(int32_t column, int32_t row);   // 120
	virtual bool Slot121(int32_t key, int32_t value);   // 121
	virtual int32_t Slot122(int32_t key);   // 122
	virtual bool Slot123(int32_t key, int32_t value);   // 123
	virtual int32_t Slot124(int32_t key);   // 124
	virtual bool SetExtraData(void *data);   // 125
	virtual void * GetExtraData();   // 126
	virtual bool GetCellExtraDataObject(int32_t column, int32_t row, uint32_t iid, void **out);   // 127
	virtual bool Slot128(int32_t a, int32_t b, cIGZUnknown *object);   // 128
	virtual bool GetExtraDataObject(uint32_t iid, void **out);   // 129
	virtual bool SetExtraDataObject(cIGZUnknown *object);   // 130
	virtual void Slot131();   // 131
	virtual void Slot132();   // 132
	virtual bool Slot133(const char *s, int32_t len, int32_t a, int32_t b, int32_t c, int32_t d, int32_t *outA, int32_t *outB, bool exact);   // 133
	virtual bool SetOwnerDrawNotification(cIGZUnknown *buffer);   // 134
	virtual bool GetBufferToDrawTo(cIGZBuffer **buffer, cRZRect *rect);   // 135
	virtual bool SetScrollBarImageVertical(cIGZUnknown *image, const cRZRect *area);   // 136
	virtual bool SetScrollBarImageHorizontal(cIGZUnknown *image, const cRZRect *area);   // 137
	virtual bool SetSoundID(int32_t index, uint32_t soundID);   // 138
	virtual bool MakeDropDown();   // 139
	virtual bool GetMatrixData(void **matrix);   // 140
	virtual bool Slot141(int32_t index);   // 141
	bool Method9ABAEF();   // 0x009ABAEF
	bool Method9A82C6();   // 0x009A82C6
	bool Method9A6FD7(int32_t vertical, int32_t horizontal);   // 0x009A6FD7
	void Method9A5CEE();   // 0x009A5CEE
	bool Method9A71FD();
	bool Method9A7405();
	void Method9A85B6(uint32_t key, uint32_t modifiers);   // 0x009A85B6
	bool Method9A7178(bool vertical, bool horizontal);   // 0x009A7178
	bool Method9AAB01(int32_t a, int32_t b, void *p, bool flag);   // 0x009AAB01
	void Method9AEE63();   // 0x009AEE63
	void Method9ACD43(int32_t first, int32_t count, int32_t value);   // 0x009ACD43
	void Method9ACC5A(int32_t first, int32_t count, int32_t value);   // 0x009ACC5A
	int32_t Method9AD684(int32_t index);   // 0x009AD684
	int32_t Method9AE387(int32_t index);   // 0x009AE387
	void Finalize();   // 0x009A5CD7
	void RequestRedraw();   // 0x009A5FAA
	void ScrollPageVertically(bool backward);   // 0x009A5F23
	void ScrollPageHorizontally(bool backward);   // 0x009A5F48
	bool Method9AE282(int32_t a, int32_t b, int32_t mode);   // 0x009AE282
	bool Method9AE2EF(int32_t a, int32_t b, int32_t mode);   // 0x009AE2EF
	void Method9ADE44(int32_t col, int32_t a, int32_t b, int32_t mode);   // 0x009ADE44

protected:
	cBitFlags flags;   // +0xDC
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
	cMember170 m170;   // +0x170
	cMember194 m194;   // +0x194
	int32_t defaultTextAlignment;   // +0x198
	cGridMatrixA m19C;   // +0x19C
	cGridMatrixA m1C0;   // +0x1C0
	cGridMatrixB m1E4;   // +0x1E4
	cIGZFont * defaultFont;   // +0x208
	uint32_t fontColors[6];   // +0x20C
	uint8_t pad224[8];
	cGridSet22C set22C;   // +0x22C
	int32_t lastKind;   // +0x238
	int32_t lastCellA;   // +0x23C
	int32_t lastCellB;   // +0x240
	int32_t lastKind2;   // +0x244
	int32_t lastCell2A;   // +0x248
	int32_t lastCell2B;   // +0x24C
	cGridSet25X set250;   // +0x250
	cGridSet25X set25C;   // +0x25C
	cIGZUnknown * extraObject;   // +0x268
	cIGZUnknown * scrollBarV;   // +0x26C
	cIGZUnknown * scrollBarH;   // +0x270
	cIGZUnknown * scrollImageV;   // +0x274
	cIGZUnknown * scrollImageH;   // +0x278
	cRZRect scrollAreaV;   // +0x27C
	cRZRect scrollAreaH;   // +0x28C
	uint32_t soundIDs[3];   // +0x29C
	cGridMap2A8 m2A8;   // +0x2A8
	cGridMap2A8 m2B4;   // +0x2B4
	cCellFormat cellFormat;   // +0x2C0
};
#pragma code_seg()
struct cGridSelNode
{
	cGridSelNode *next;
	cGridSelNode *prev;
	int32_t column;
	int32_t row;
};
struct cGridSelList
{
	cGridSelNode *head;
	bool empty() const { return head->next == head; }
	cGridSelNode &front() { return *head->next; }
	void Unknown9A841F();   // 0x009A841F
	void Unknown89408D(int32_t *cell);   // 0x0089408D
};
struct cF121Node
{
	int32_t color;
	cF121Node *parent;
	cF121Node *left;
	cF121Node *right;
	int32_t pad10;
	int32_t key;
	cF121Node *sub;
	int32_t flag;
};
struct cF121Str { char *start; char *finish; char *endCap; uint32_t size() const { return finish - start; } uint32_t find(const char *s, uint32_t pos, uint32_t n) const; };
struct cF121StrObj { uint8_t pad[4]; cF121Str str; };
struct cF121TextCell { int32_t kind; int32_t x; int32_t y; cF121StrObj *obj; };
struct cF121Iter
{
	void *tree;
	cF121Node *outer;
	cF121Node *inner;
	bool Equals(cF121Iter *other);   // 0x0095BC74
	cF121Iter *Advance();   // 0x009A903E
};
struct cF121Mat { void Begin(cF121Iter *out); };   // 0x009A935D
struct cF121Ent
{
	int32_t kind, b, a;
	cIGZUnknown *obj;
	int32_t p, q, r;
	cF121Ent(int32_t k, int32_t bb, int32_t aa, cIGZUnknown *o, int32_t x, int32_t y);   // 0x009A5C6F
};
struct cF121It { void *p; cF121It(void *x) : p(x) {} cF121It(const cF121It &o) : p(o.p) {} };
struct cF121Set
{
	void *header;
	void *Find(const cF121Ent *e);   // 0x009A851A
	void Erase(cF121It it);   // 0x00927CF8
};
struct cF121Win
{
	virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
	virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
	virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
	virtual void Slot15(cIGZUnknown *obj);
};
struct cF121Grid
{
	void Method9A9837(int32_t a, int32_t b, cIGZUnknown *obj);   // 0x009A9837
};
struct cF121LNode { cF121LNode *next; cF121LNode *prev; int32_t col; int32_t row; };
struct cF121LIt { cF121LNode *p; cF121LIt(cF121LNode *x) : p(x) {} cF121LIt(const cF121LIt &o) : p(o.p) {} };
struct cF121List
{
	cF121LNode *head;
	void PushBack(int32_t *cell);   // 0x0089408D
	__forceinline int32_t Size() { int32_t n = 0; for (cF121LNode *p = head->next; p != head; p = p->next) ++n; return n; }
	__forceinline cF121LIt Begin() { return cF121LIt(head->next); }
	cF121LIt Erase(cF121LIt it);   // 0x00949259
};
template<int N> struct F121Idx {};
template<int N> struct F121Fill : F121Fill<N - 1> { virtual void f(F121Idx<N>) = 0; };
template<> struct F121Fill<0> {};
struct cF121Fmt
{
	void *font;
	int32_t f4, f8, fC, f10, f14, f18;
	uint8_t b1C, b1D, b1E, b1F;
	int32_t f20;
	__forceinline void Merge(const cF121Fmt *o)
	{
		if (o->font)
			font = o->font;
		if (o->f4 != 0x40000000)
			f4 = o->f4;
		if (o->f8 != 0x40000000)
			f8 = o->f8;
		if (o->f14 != 0x40000000)
			f14 = o->f14;
		if (o->f18 != 0x40000000)
			f18 = o->f18;
		if (o->fC != 0x40000000)
			fC = o->fC;
		if (o->f10 != 0x40000000)
			f10 = o->f10;
		if (o->b1C != 0xFF)
			b1C = o->b1C;
		if (o->b1D)
			b1D = o->b1D;
		if (o->b1E)
			b1E = o->b1E;
		if (o->b1F)
			b1F = o->b1F;
		if (o->f20 != 0x40000000)
			f20 = o->f20;
	}
};
struct cF121FmtSrc
{
	cF121Fmt *Get(int32_t a, int32_t b);
};
struct cF121Dummy { bool GetFormat(int32_t a, int32_t b, cF121Fmt *out); };
struct cF121GridV : F121Fill<87>
{
	virtual bool S87(int32_t a, cF121Fmt **out) = 0;
	virtual bool S88(int32_t a, cF121Fmt **out) = 0;
};
struct cF121Map { bool InsertCell(int32_t a, int32_t b, void *p, void *q); bool Lookup(int32_t a, int32_t b, void *out); bool RemoveCell(int32_t a, int32_t b, void *p); int32_t Count(int32_t a, int32_t b, int32_t c, int32_t d); int32_t GetCellRange(int32_t a, int32_t b, int32_t c, int32_t d, void *buf); void RemoveColumn(int32_t first, int32_t count); void RemoveRow(int32_t first, int32_t count); };
struct cF121Ent3 { int32_t a, b; void *p; };
struct cF121S45 : F121Fill<45> { virtual void S45(cIGZString *s) = 0; };
struct cF121Cell { int32_t kind; uint8_t pad[8]; union { cIGZUnknown *obj; cF121StrObj *sobj; }; };
struct cF121StrI : F121Fill<3> { virtual void FromCharLen(const char *s, uint32_t len) = 0; };
struct cF121Cell2 { int32_t kind; uint8_t pad[8]; cIGZUnknown *obj; cIGZUnknown **slot10; };
void F121Free9A5C20(void *p);   // 0x009A5C20
struct cF121Pool { void *Allocate(); };   // 0x005A6290
extern cF121Pool gF121FmtPool;   // 0x00B17BEC
extern cF121Pool gF121EntryPool;   // 0x00B17C0C
struct cF121Fmt0
{
	cIGZUnknown *font;
	int32_t colors[6];
	uint8_t b1C, b1D, b1E, b1F;
	int32_t f20;
	cF121Fmt0();   // 0x009A5BF2
	static void *operator new(size_t) { return gF121FmtPool.Allocate(); }
};
struct cF121Entry
{
	cF121Entry() { w0 = 0; w1 = 0; w2 = 0; w3 = 0; fmt = 0; extra = 0; w6 = 0; }
	static void *operator new(size_t) { return gF121EntryPool.Allocate(); }
	int32_t w0, w1, w2, w3;
	cF121Fmt0 *fmt;
	cIGZUnknown *extra;
	int32_t w6;
};
struct cF121Cell3 { int32_t kind; uint8_t pad[8]; cIGZUnknown *obj; cF121Fmt0 *fmt; };
#pragma code_seg(".text$009A9892")
bool cGZWinGrid::Slot133(const char *s, int32_t len, int32_t a, int32_t b, int32_t c, int32_t d, int32_t *outA, int32_t *outB, bool exact)
{
	if (s)
	{
		if (len == -1 || len == 0)
			len = (int32_t)strlen(s);
		cF121Iter it;
		reinterpret_cast<cF121Mat *>(&m1E4)->Begin(&it);
		cF121Iter end;
		end.tree = &m1E4;
		end.outer = *(cF121Node **)&m1E4;
		end.inner = 0;
		int32_t inf = 0x7FFFFFFF;
		for (; !it.Equals(&end); it.Advance())
		{
			cF121TextCell *cell = *(cF121TextCell **)((char *)it.inner + 0x18);
			if (cell && cell->x >= a && (b == inf || cell->x < a + b)
				&& cell->y >= c && (d == inf || cell->y < c + d)
				&& cell->kind == 2)
			{
				cF121StrObj *obj = cell->obj;
				if (obj && (!exact || obj->str.finish - obj->str.start == len))
				{
					cF121Str *str = &obj->str;
					if (str->find(s, 0, len) < (uint32_t)(str->finish - str->start))
					{
						*outA = cell->x;
						*outB = cell->y;
						return true;
					}
				}
			}
		}
	}
	return false;
}
#pragma code_seg()
#pragma code_seg(".text$009A9837")
void cF121Grid::Method9A9837(int32_t a, int32_t b, cIGZUnknown *obj)
{
	cF121Ent key(1, b, a, obj, 0, 0);
	cF121Set *set = (cF121Set *)((char *)this + 0x22C);
	void *it = set->Find(&key);
	if (it != set->header)
	{
		cF121It h(it);
		set->Erase(h);
		((cF121Win *)((char *)this + 4))->Slot15(obj);
		obj->Release();
	}
}
#pragma code_seg()
#pragma code_seg(".text$009AA5CE")
bool cGZWinGrid::Slot84(int32_t a, int32_t b, cCellFormat *outFmt)
{
	cF121Fmt *out = (cF121Fmt *)outFmt;
	void *cellp = 0;
	cF121Fmt *p = 0;
	*out = *(cF121Fmt *)((char *)this + 0x208);
	cF121GridV *v = (cF121GridV *)this;
	if (v->S88(b, &p) && p)
	{
		out->Merge(p);
		p = 0;
	}
	if (v->S87(a, &p) && p)
	{
		out->Merge(p);
		p = 0;
	}
	if (((cF121Map *)((char *)this + 0x1E4))->Lookup(a, b, &cellp) && cellp)
	{
		cF121Fmt *q = *(cF121Fmt **)((char *)*(void **)cellp + 0x10);
		if (q)
			out->Merge(q);
	}
	return true;
}
#pragma code_seg()
#pragma code_seg(".text$009AE5AC")
bool cGZWinGrid::Slot100(int32_t first, int32_t count, int32_t mode)
{
	if (mode == 0)
		mode = 2;
	if (mode != 2 && mode != 4 && mode != 1)
		mode = 1;
	if (count >= 0)
	{
	if (count > 0)
	{
		cF121Map *map = (cF121Map *)((char *)this + 0x1E4);
		int32_t n = map->Count(first, first + count - 1, 0, 0x7FFFFFFF);
		cF121Ent3 *buf = (cF121Ent3 *)operator new(n * 12);
		int32_t got = map->GetCellRange(first, first + count - 1, 0, 0x7FFFFFFF, buf);
		for (int32_t i = 0; i < got; ++i)
		{
			Method9AAB01(buf[i].a, buf[i].b, buf[i].p, true);
			buf[i].p = 0;
		}
		operator delete(buf);
		map->RemoveColumn(first, count);
		switch (mode)
		{
		case 1:
			Method9ACD43(first, 1, -1);
			break;
		case 2:
			Method9ACD43(first, 0x7FFFFFFF, -1);
			break;
		case 4:
			Method9ACD43(0, first + 1, -1);
			break;
		}
		if (mode == 2 || mode == 4)
			Method9AE2EF(first, -count, mode);
		layoutDirty = 1;
		RequestRedraw();
	}
	return true;
	}
	return false;
}
#pragma code_seg(".text$009AE6DF")
bool cGZWinGrid::Slot101(int32_t first, int32_t count, int32_t mode)
{
	if (mode == 0)
		mode = 3;
	if (mode != 3 && mode != 5 && mode != 1)
		mode = 1;
	if (count >= 0)
	{
	if (count > 0)
	{
		cF121Map *map = (cF121Map *)((char *)this + 0x1E4);
		int32_t n = map->Count(0, 0x7FFFFFFF, first, first + count - 1);
		cF121Ent3 *buf = (cF121Ent3 *)operator new(n * 12);
		int32_t got = map->GetCellRange(0, 0x7FFFFFFF, first, first + count - 1, buf);
		for (int32_t i = 0; i < got; ++i)
		{
			Method9AAB01(buf[i].a, buf[i].b, buf[i].p, true);
			buf[i].p = 0;
		}
		operator delete(buf);
		map->RemoveRow(first, count);
		switch (mode)
		{
		case 1:
			Method9ACC5A(first, 1, -1);
			break;
		case 3:
			Method9ACC5A(first, 0x7FFFFFFF, -1);
			break;
		case 5:
			Method9ACC5A(0, first + 1, -1);
			break;
		}
		if (mode == 3 || mode == 5)
			Method9AE282(first, -count, mode);
		layoutDirty = 1;
		RequestRedraw();
	}
	return true;
	}
	return false;
}
#pragma code_seg()
