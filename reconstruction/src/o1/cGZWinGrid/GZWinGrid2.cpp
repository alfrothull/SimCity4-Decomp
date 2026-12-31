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
struct cGridRowsA { ~cGridRowsA(); uint8_t d[0xC]; };   // 0x009AB80B
struct cGridRowsB { ~cGridRowsB(); uint8_t d[0xC]; };   // 0x009AB822
struct cGridMatrixA
{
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
	virtual bool Slot44(int32_t a, int32_t b, int32_t c) = 0;   // 44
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
	virtual void Slot84() = 0;   // 84
	virtual void Slot85() = 0;   // 85
	virtual void Slot86() = 0;   // 86
	virtual bool Slot87(int32_t a, int32_t b) = 0;   // 87
	virtual bool Slot88(int32_t a, int32_t b) = 0;   // 88
	virtual bool Slot89(int32_t a, int32_t b, int32_t c) = 0;   // 89
	virtual void Slot90() = 0;   // 90
	virtual void Slot91() = 0;   // 91
	virtual void Slot92() = 0;   // 92
	virtual void Slot93() = 0;   // 93
	virtual void Slot94() = 0;   // 94
	virtual bool Slot95(int32_t a, int32_t b, uint32_t *out) = 0;   // 95
	virtual bool Slot96(int32_t a, int32_t b) = 0;   // 96
	virtual bool Slot97(int32_t x, int32_t y, int32_t w, int32_t h) = 0;   // 97
	virtual bool Slot98() = 0;   // 98
	virtual void Slot99() = 0;   // 99
	virtual void Slot100() = 0;   // 100
	virtual void Slot101() = 0;   // 101
	virtual void Slot102() = 0;   // 102
	virtual void Slot103() = 0;   // 103
	virtual bool IsCellVisible(int32_t column, int32_t row) = 0;   // 104
	virtual bool MakeCellVisible(int32_t column, int32_t row) = 0;   // 105
	virtual bool Slot106(int32_t a, int32_t b, cRZRect *out) = 0;   // 106
	virtual bool GetFirstVisibleCell(int32_t *column, int32_t *row) = 0;   // 107
	virtual bool SetFirstVisibleCell(int32_t column, int32_t row) = 0;   // 108
	virtual bool GetVisibleColumnAndRowCount(float *columns, float *rows) = 0;   // 109
	virtual bool Slot110(int32_t x, int32_t z, int32_t *kind, int32_t *cell) = 0;   // 110
	virtual void Slot111() = 0;   // 111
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
	virtual void Slot133() = 0;   // 133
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
	virtual bool Slot44(int32_t a, int32_t b, int32_t c);   // 44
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
	virtual void Slot84();   // 84
	virtual void Slot85();   // 85
	virtual void Slot86();   // 86
	virtual bool Slot87(int32_t a, int32_t b);   // 87
	virtual bool Slot88(int32_t a, int32_t b);   // 88
	virtual bool Slot89(int32_t a, int32_t b, int32_t c);   // 89
	virtual void Slot90();   // 90
	virtual void Slot91();   // 91
	virtual void Slot92();   // 92
	virtual void Slot93();   // 93
	virtual void Slot94();   // 94
	virtual bool Slot95(int32_t a, int32_t b, uint32_t *out);   // 95
	virtual bool Slot96(int32_t a, int32_t b);   // 96
	virtual bool Slot97(int32_t x, int32_t y, int32_t w, int32_t h);   // 97
	virtual bool Slot98();   // 98
	virtual void Slot99();   // 99
	virtual void Slot100();   // 100
	virtual void Slot101();   // 101
	virtual void Slot102();   // 102
	virtual void Slot103();   // 103
	virtual bool IsCellVisible(int32_t column, int32_t row);   // 104
	virtual bool MakeCellVisible(int32_t column, int32_t row);   // 105
	virtual bool Slot106(int32_t a, int32_t b, cRZRect *out);   // 106
	virtual bool GetFirstVisibleCell(int32_t *column, int32_t *row);   // 107
	virtual bool SetFirstVisibleCell(int32_t column, int32_t row);   // 108
	virtual bool GetVisibleColumnAndRowCount(float *columns, float *rows);   // 109
	virtual bool Slot110(int32_t x, int32_t z, int32_t *kind, int32_t *cell);   // 110
	virtual void Slot111();   // 111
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
	virtual void Slot133();   // 133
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
	void Method9AAB01(int32_t a, int32_t b, void *p, int32_t flag);   // 0x009AAB01
	void Method9AEE63();   // 0x009AEE63
	int32_t Method9AD684(int32_t index);   // 0x009AD684
	int32_t Method9AE387(int32_t index);   // 0x009AE387
	void Finalize();   // 0x009A5CD7
	void RequestRedraw();   // 0x009A5FAA
	void ScrollPageVertically(bool backward);   // 0x009A5F23
	void ScrollPageHorizontally(bool backward);   // 0x009A5F48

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

// (helpers the slots below only call: the maps inside the grid, at offsets of
// its object; each is a plain member function of the original)
struct cGridCellMap
{
	int32_t GetCellRange(int32_t colLo, int32_t colHi, int32_t rowLo, int32_t rowHi, void *buffer);   // 0x009A92DB
	void Method9AB5EA();   // 0x009AB5EA
	uint8_t map[0xC];
	int32_t cellCount;
	bool Lookup(int32_t a, int32_t b, void *out);   // 0x009A9BD7
	bool Insert(int32_t a, int32_t b, void *format, int32_t flag);   // 0x009AC02F
	bool Method9AB6B4(int32_t a, int32_t b, void *out);   // 0x009AB6B4
	int32_t Method9A91D4(int32_t *p);   // 0x009A91D4
	int32_t Method9A917D(int32_t *p);   // 0x009A917D
	int32_t Method9A9225(int32_t *p);   // 0x009A9225
	int32_t Method9A91A6(int32_t *p);   // 0x009A91A6
};
struct cGridHeadingMap
{
	cIGZString *Lookup(int32_t *key);   // 0x00671F80
	void Clear();                             // 0x0066F8A0
};
struct cGridIndexMap
{
	int32_t &Lookup(int32_t *key);   // 0x0096A7B0
};
struct cGridCellEntry
{
	int32_t type;
	int32_t pad4[2];
	uint32_t value;
	uint32_t pad10;
	cIGZUnknown *extra;
};
struct cGridListNode
{
	cGridListNode *next;
};

#define GRID_AT(type, offset) (reinterpret_cast<type *>(reinterpret_cast<char *>(this) + (offset)))


// (the format of one grid row/column/cell: 0x28 bytes, constructor 0x009A5BF2
// for the 0x24-byte base, 0x009A5C36 for this one)
struct cGridFormatBase
{
	__declspec(noinline) cGridFormatBase();   // 0x009A5BF2
	int32_t field0;
	int32_t colors[6];
	uint8_t f1C; bool f1D; uint8_t f1E, f1F;
	int32_t f20;
};
struct cGridFormat : public cGridFormatBase
{
	cGridFormat();   // 0x009A5C36
	cGridFormat(const cGridFormat &src);   // 0x009A5C4A
	int16_t w24, w26;
};


class cIGZScrollImage : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void *GetRect() = 0;   // slot 12
};
class cIGZScrollBarB : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual void SetImage(void *area, cIGZUnknown *image, int32_t flag) = 0;   // slot 17
};


// (the selection: a list of (column, row) pairs at +0x194)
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

class cIGZGridSound : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0;
	virtual bool Play(cIGZUnknown *sound) = 0;   // slot 8
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0;
	virtual bool Create(int32_t a, uint32_t iid, cIGZUnknown **outPtr, uint32_t id, uint32_t b, uint32_t c, uint32_t d) = 0;   // slot 13
};
cIGZGridSound *RZGetBtnSound();   // 0x00913C9E

struct cColorSlot
{
	int32_t v;
	cColorSlot &operator=(int32_t x) { v = x; return *this; }
};

// (the font service: slot 5 looks a font up by ID)
class cIGZFontSvc : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZFont *GetFont(uint32_t id) = 0;   // slot 5
};
cIGZFontSvc *RZGetFontSvc();   // 0x00913C72

class cIGZScrollBarC : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual void SetPosition(int32_t position) = 0;   // slot 5
	virtual void Unused06() = 0;
	virtual void SetRange(int32_t minimum, int32_t maximum) = 0;   // slot 7
	virtual void Unused08() = 0; virtual void Unused09() = 0; virtual void Unused10() = 0;
	virtual void Unused11() = 0; virtual void Unused12() = 0; virtual void Unused13() = 0;
	virtual void Unused14() = 0;
	virtual void SetThumb(int32_t position, int32_t size) = 0;   // slot 15
};

#pragma code_seg(".text$009A71FD")
bool cGZWinGrid::Method9A71FD()
{
	cRZRect r(-1, -1, -1, -1);
	int32_t big = 0x7FFFFFFF;
	if (scrollBarV && visibleRows > 0.0f)
	{
		int32_t n = rowLimit;
		if ((n != -1 && n != 0) || !(flags & 0x10000))
		{
			int32_t total = n;
			if (!(flags & 0x10000))
			{
				Slot50(&r);
				total = r.bottom + 1;
			}
			int32_t pos = total - (int32_t)visibleRows;
			if (pos < 0)
				pos = 0;
			(static_cast<cIGZScrollBarC *>(scrollBarV))->SetRange(0, pos);
			(static_cast<cIGZScrollBarC *>(scrollBarV))->SetThumb(pos, (int32_t)((float)total / visibleRows + 1.0f));
		}
		else
		{
			(static_cast<cIGZScrollBarC *>(scrollBarV))->SetRange(0, (int32_t)visibleRows);
			(static_cast<cIGZScrollBarC *>(scrollBarV))->SetThumb(big, big);
		}
		(static_cast<cIGZScrollBarC *>(scrollBarV))->SetPosition(scrollY);
	}
	if (scrollBarH && visibleColumns != 0.0f)
	{
		int32_t n = columnLimit;
		if ((n != -1 && n != 0) || !(flags & 0x8000))
		{
			int32_t total = n;
			if (!(flags & 0x8000))
			{
				if (r.left == -1)
					Slot50(&r);
				total = r.right + 1;
			}
			int32_t pos = total - (int32_t)visibleColumns;
			if (pos < 0)
				pos = 0;
			(static_cast<cIGZScrollBarC *>(scrollBarH))->SetRange(0, pos);
			(static_cast<cIGZScrollBarC *>(scrollBarH))->SetThumb(pos, (int32_t)((float)total / visibleColumns + 1.0f));
		}
		else
		{
			(static_cast<cIGZScrollBarC *>(scrollBarH))->SetRange(0, (int32_t)visibleColumns);
			(static_cast<cIGZScrollBarC *>(scrollBarH))->SetThumb(big, big);
		}
		(static_cast<cIGZScrollBarC *>(scrollBarH))->SetPosition(scrollX);
	}
	return true;
}
#pragma code_seg()


#define BARWIN(m) (static_cast<cIGZCtlA *>(m)->AsIGZWin())
#pragma code_seg(".text$009A79E6")
bool cGZWinGrid::GZOnMouseMove(int32_t x, int32_t z, uint32_t mouseFlags)
{
	if (IsMouseCaptured() && IsFlagSet(0x40000))
	{
		if (!IsPointInWindowWindowCoordinates(x, z))
			return true;
		cIGZWin *bar;
		if (scrollBarV)
		{
			int32_t px = x;
			int32_t pz = z;
			bar = BARWIN(scrollBarV);
			WindowToWindowCoordinates(bar, px, pz);
			if (px >= 0 && pz >= 0 && px < bar->GetW() && pz < bar->GetH())
			{
				winMgr->GZSetCapture(bar);
				cGZMessage msg;
				msg.type = 0xD;
				msg.data1 = px;
				msg.data2 = pz;
				msg.data3 = mouseFlags;
				bool result = bar->DoMessage(msg);
				CaptureMouse();
				return result;
			}
		}
		if (scrollBarH)
		{
			int32_t px = x;
			int32_t pz = z;
			bar = BARWIN(scrollBarH);
			WindowToWindowCoordinates(bar, px, pz);
			if (px >= 0 && pz >= 0 && px < bar->GetW() && pz < bar->GetH())
			{
				winMgr->GZSetCapture(bar);
				cGZMessage msg;
				msg.type = 0xD;
				msg.data1 = px;
				msg.data2 = pz;
				msg.data3 = mouseFlags;
				bool result = bar->DoMessage(msg);
				CaptureMouse();
				return result;
			}
		}
		int32_t kind;
		int32_t cell[2];
		if (!Slot110(x, z, &kind, cell))
			return true;
		if (kind == 5)
		{
			if (lastKind != 5 || cell[0] != lastCellA || cell[1] != lastCellB)
			{
				Slot46();
				Slot44(cell[0], cell[1], 1);
			}
			lastCellA = cell[0];
			lastCellB = cell[1];
			lastKind = 5;
		}
		return true;
	}
	int32_t kind;
	int32_t cell[2];
	if (!Slot110(x, z, &kind, cell))
		return true;
	if (kind == 2 || kind == 3 || kind == 5)
	{
		if (kind != lastKind2 || cell[0] != lastCell2A || cell[1] != lastCell2B)
		{
			struct { int32_t kind, a, b; } info;
			info.kind = kind;
			info.a = cell[0];
			info.b = cell[1];
			cGZMessage m;
			m.type = 0x9A1552D6;
			m.data1 = (uint32_t)static_cast<cIGZWinGrid *>(this);
			m.data2 = (uint32_t)&info;
			m.data3 = 0;
			SendMsg(notificationTarget, m);
		}
	}
	lastKind2 = kind;
	lastCell2A = cell[0];
	lastCell2B = cell[1];
	return true;
}
#pragma code_seg()

#pragma code_seg(".text$009ABAEF")
bool cGZWinGrid::Method9ABAEF()
{
	int32_t *buffer = static_cast<int32_t *>(::operator new(*GRID_AT(int32_t, 0x1F0) * 12));
	cGridCellMap *matrix = GRID_AT(cGridCellMap, 0x1E4);
	int32_t count = matrix->GetCellRange(0, 0x7FFFFFFF, 0, 0x7FFFFFFF, buffer);
	for (int32_t i = 0; i < count; ++i)
		Method9AAB01(buffer[i * 3], buffer[i * 3 + 1], reinterpret_cast<void *>(buffer[i * 3 + 2]), 1);
	::operator delete(buffer);
	matrix->Method9AB5EA();
	matrix->cellCount = 0;
	return true;
}
#pragma code_seg()

__forceinline void ReleaseAndClear(cIGZUnknown *&p)
{
	if (p)
	{
		p->Release();
		p = 0;
	}
}
#pragma code_seg(".text$009ABED4")
void cGZWinGrid::Slot04()
{
	Method9ABAEF();
	ReleaseAndClear(bitmap164);
	ReleaseAndClear(buffer168);
	ReleaseAndClear(*GRID_AT(cIGZUnknown *, 0x208));
	ReleaseAndClear(*GRID_AT(cIGZUnknown *, 0x2C0));
	ReleaseAndClear(scrollBarV);
	ReleaseAndClear(scrollBarH);
	ReleaseAndClear(scrollImageV);
	ReleaseAndClear(scrollImageH);
	cGZWin::Shutdown();
}
#pragma code_seg()

#pragma code_seg(".text$009AB9AB")
bool cGridMatrixA::Reset()
{
	if (fixed)
	{
		ClearRows();
		cellCount = 0;
		fixed = false;
	}
	return true;
}
#pragma code_seg(".text$009AB9C5")
bool cGridMatrixB::Reset()
{
	if (fixed)
	{
		ClearRows();
		cellCount = 0;
		fixed = false;
	}
	return true;
}
#pragma code_seg(".text$009ABF83")
cGZWinGrid::~cGZWinGrid()
{
	Slot04();
}
#pragma code_seg()

#pragma code_seg(".text$009A5F1E")
bool cGZWinGrid::GZOnCharacter(uint8_t character)
{
	return cGZWin::GZOnCharacter(character);
}
#pragma code_seg()


