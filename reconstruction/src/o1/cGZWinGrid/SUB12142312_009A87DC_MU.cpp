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

// ---- cGZWinGrid_009A87DC (name from the Mac build symbols; interface ID 0xDAA6B9BE =
// cIGZWinGrid_009A87DC): a scrollable table of cells. Like cGZWinBtn the interface is the
// FIRST base (cIGZWinGrid_009A87DC at +0, cGZWin at +4, own members from +0xDC). cGZWin
// overrides are compiled with `this` at +4. Interface slots are numbered; the
// ones the code makes clear carry the Mac symbol names (inferred).

struct cBitFlags_009A87DC
{
	uint32_t value;
	operator uint32_t() const { return value; }
	cBitFlags_009A87DC &operator=(uint32_t v) { value = v; return *this; }
	void Toggle_009A87DC(uint32_t bit) { value = (value & bit) ? (value & ~bit) : (value | bit); }
};

// (members with destructors, as the grid's destructor shows them; each
// destructor is a function of its own)
struct cMember170_009A87DC { ~cMember170_009A87DC(); uint8_t d[0x1C]; int32_t selectionRule; int32_t maxSelection; };   // 0x00A6D837
struct cSelCell_009A87DC { int32_t col, row; };
struct cSelNode_009A87DC { cSelNode_009A87DC *next; cSelNode_009A87DC *prev; cSelCell_009A87DC cell; };
struct cSelIter_009A87DC
{
	cSelNode_009A87DC *node;
	cSelIter_009A87DC(cSelNode_009A87DC *n) : node(n) {}
	cSelIter_009A87DC(const cSelIter_009A87DC &o) : node(o.node) {}
	cSelNode_009A87DC *operator->() const { return node; }
	bool operator!=(const cSelIter_009A87DC &o) const { return node != o.node; }
	cSelIter_009A87DC &operator++() { node = node->next; return *this; }
	cSelIter_009A87DC operator++(int) { cSelIter_009A87DC t = *this; node = node->next; return t; }
};
struct cMember194_009A87DC;
struct cMember194_009A87DC
{
	~cMember194_009A87DC();   // 0x0096EDBC
	cSelNode_009A87DC *head;
	cSelIter_009A87DC begin() { return cSelIter_009A87DC(head->next); }
	cSelIter_009A87DC end() { return cSelIter_009A87DC(head); }
	int32_t size();
	void push_back(const cSelCell_009A87DC &cell);   // 0x0089408D
	cSelIter_009A87DC erase(cSelIter_009A87DC it);   // 0x00949259
	bool empty() const { return head->next == head; }
	cSelCell_009A87DC &front() { return *&begin()->cell; }
};
__forceinline int32_t SelDistance_009A87DC(cSelIter_009A87DC first, cSelIter_009A87DC last) { int32_t n = 0; while (first != last) { ++first; ++n; } return n; }
__forceinline int32_t cMember194_009A87DC::size() { return SelDistance_009A87DC(begin(), end()); }
   // 0x0096EDBC
struct cGridSet22C_009A87DC { ~cGridSet22C_009A87DC(); uint8_t d[0xC]; };   // 0x009A8FBE
struct cGridSet25X_009A87DC { ~cGridSet25X_009A87DC(); uint8_t d[0xC]; };   // 0x009A8FD5
struct cGridMap2A8_009A87DC { ~cGridMap2A8_009A87DC(); uint8_t d[0xC]; };   // 0x00671290
struct cGridRowsA_009A87DC { cGridRowsA_009A87DC(); ~cGridRowsA_009A87DC(); uint8_t d[0xC]; };   // 0x009AB80B (ctor 0x009AB992)
struct cGridRowsB_009A87DC { ~cGridRowsB_009A87DC(); uint8_t d[0xC]; };   // 0x009AB822
struct cGridMatrixA_009A87DC
{
	cGridMatrixA_009A87DC();   // 0x009ABB63
	~cGridMatrixA_009A87DC() { Reset(); }
	bool Reset();         // 0x009AB9AB
	void ClearRows_009A87DC();     // 0x009AB5C1
	cGridRowsA_009A87DC rows;
	int32_t cellCount;
	int32_t rowMin, rowMax, colMin, colMax;
	bool fixed;
};
struct cGridMatrixB_009A87DC
{
	~cGridMatrixB_009A87DC() { Reset(); }
	bool Reset();         // 0x009AB9C5
	void ClearRows_009A87DC();     // 0x009AB5EA
	cGridRowsB_009A87DC rows;
	int32_t cellCount;
	int32_t rowMin, rowMax, colMin, colMax;
	bool fixed;
};

class cIGZCtlA_009A87DC : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};

// (the nine-word cell format a grid keeps as its default: the font first)
struct cCellFormat_009A87DC
{
	cIGZUnknown *font;
	uint32_t rest[8];
};

class __declspec(novtable) cIGZWinGrid_009A87DC : public cIGZUnknown
{
public:
	virtual bool Initialize() = 0;   // 3
	virtual void Slot04() = 0;   // 4
	virtual cIGZWin * AsIGZWin() = 0;   // 5
	virtual bool Slot06() = 0;   // 6
	virtual void SetGridArea_009A87DC(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;   // 7
	virtual bool GetGridArea_009A87DC(cRZRect *out) = 0;   // 8
	virtual bool GetCellArea_009A87DC(cRZRect *out) = 0;   // 9
	virtual void SetFlagBits_009A87DC(uint32_t flag) = 0;   // 10
	virtual void SetFlags_009A87DC(uint32_t flags) = 0;   // 11
	virtual void ClearFlag_009A87DC(uint32_t flag) = 0;   // 12
	virtual bool IsFlagSet_009A87DC(uint32_t flag) = 0;   // 13
	virtual uint32_t GetFlags_009A87DC() = 0;   // 14
	virtual void SetDefaultFont_009A87DC(cIGZFont *font) = 0;   // 15
	virtual cIGZFont * GetDefaultFont_009A87DC() = 0;   // 16
	virtual bool SetDefaultFontColor_009A87DC(uint32_t color, uint32_t index) = 0;   // 17
	virtual bool GetDefaultFontColor_009A87DC(uint32_t *color, uint32_t index) = 0;   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count) = 0;   // 20
	virtual bool SetDefaultTextWrapping_009A87DC(bool wrap) = 0;   // 21
	virtual bool GetDefaultTextWrapping_009A87DC() = 0;   // 22
	virtual bool GetGutters_009A87DC(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 23
	virtual bool SetGutters_009A87DC(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 24
	virtual bool GetCellGutters_009A87DC(int32_t *a, int32_t *b, int32_t *c, int32_t *d) = 0;   // 25
	virtual bool SetCellGutters_009A87DC(int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 26
	virtual void SetOutlineUse_009A87DC(bool use, uint32_t color) = 0;   // 27
	virtual void Slot28() = 0;   // 28
	virtual int32_t PauseRecalculations_009A87DC(bool pause) = 0;   // 29
	virtual bool Slot30_009A87DC(int32_t columns, int32_t selectionRule, bool flag) = 0;   // 30
	virtual bool ScrollCellsVertically_009A87DC(int32_t amount) = 0;   // 31
	virtual bool ScrollCellsHorizontally_009A87DC(int32_t amount) = 0;   // 32
	virtual bool ScrollPagesVertically_009A87DC(int32_t pages) = 0;   // 33
	virtual bool ScrollPagesHorizontally_009A87DC(int32_t pages) = 0;   // 34
	virtual bool ScrollToColumn_009A87DC(int32_t x) = 0;   // 35
	virtual bool ScrollToRow_009A87DC(int32_t y) = 0;   // 36
	virtual bool ScrollToCell_009A87DC(int32_t column, int32_t row) = 0;   // 37
	virtual bool GetSelectionRules_009A87DC(int32_t *a, int32_t *b) = 0;   // 38
	virtual bool SetSelectionRules_009A87DC(int32_t a, int32_t b) = 0;   // 39
	virtual uint32_t GetSelectionCount_009A87DC() = 0;   // 40
	virtual bool Slot41_009A87DC(int32_t *cells, int32_t *count) = 0;   // 41
	virtual bool Slot42(int32_t *column, int32_t *row) = 0;   // 42
	virtual bool Slot43_009A87DC(int32_t a, int32_t b) = 0;   // 43
	virtual bool Slot44_009A87DC(int32_t a, int32_t b, bool c) = 0;   // 44
	virtual bool Slot45_009A87DC(int32_t a, int32_t b) = 0;   // 45
	virtual bool Slot46() = 0;   // 46
	virtual bool EnableFixedRanges_009A87DC(bool columns, bool rows) = 0;   // 47
	virtual bool SetCellLimits_009A87DC(int32_t columns, int32_t rows) = 0;   // 48
	virtual bool GetCellLimits_009A87DC(int32_t *columns, int32_t *rows) = 0;   // 49
	virtual bool Slot50(cRZRect *out) = 0;   // 50
	virtual bool GetCellVisibleRange_009A87DC(cRZRect *range) = 0;   // 51
	virtual bool IsColumnWithinBounds_009A87DC(int32_t column) = 0;   // 52
	virtual bool IsRowWithinBounds_009A87DC(int32_t row) = 0;   // 53
	virtual bool IsCellWithinBounds_009A87DC(int32_t column, int32_t row) = 0;   // 54
	virtual bool GetMostRecentlyAddedCell_009A87DC(int32_t *column, int32_t *row) = 0;   // 55
	virtual bool SetBackgroundColor_009A87DC(uint32_t color) = 0;   // 56
	virtual bool SetBackgroundBitmap_009A87DC(cIGZUnknown *bitmap) = 0;   // 57
	virtual bool SetGridColors_009A87DC(uint32_t a, uint32_t b) = 0;   // 58
	virtual void Slot59_009A87DC() = 0;   // 59
	virtual bool SetDefaultTextAlignment_009A87DC(int32_t alignment) = 0;   // 60
	virtual bool Slot61_009A87DC(int32_t first, int32_t count, bool value) = 0;   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value) = 0;   // 62
	virtual void Slot63() = 0;   // 63
	virtual void SetDefaultColumnWidth_009A87DC(int32_t width) = 0;   // 64
	virtual bool Slot65_009A87DC(int32_t first, int32_t count, int32_t value) = 0;   // 65
	virtual void SetDefaultRowHeight_009A87DC(int32_t height) = 0;   // 66
	virtual bool Slot67_009A87DC(int32_t first, int32_t count, int32_t value) = 0;   // 67
	virtual void Slot68_009A87DC() = 0;   // 68
	virtual void Slot69_009A87DC() = 0;   // 69
	virtual int32_t GetColumnWidth_009A87DC(int32_t first, int32_t count) = 0;   // 70
	virtual int32_t GetRowHeight_009A87DC(int32_t first, int32_t count) = 0;   // 71
	virtual bool Slot72_009A87DC(int32_t index, cRZRect *out) = 0;   // 72
	virtual bool Slot73_009A87DC(int32_t index, cRZRect *out) = 0;   // 73
	virtual bool EnableHeaders_009A87DC(bool columns, bool rows) = 0;   // 74
	virtual bool GetHeaderSizes_009A87DC(int32_t *a, int32_t *b) = 0;   // 75
	virtual bool SetHeaderSizes_009A87DC(int32_t a, int32_t b) = 0;   // 76
	virtual bool SetHeadingFormat_009A87DC(const cCellFormat_009A87DC *format) = 0;   // 77
	virtual bool GetColumnHeading_009A87DC(int32_t index, cIGZString *out) = 0;   // 78
	virtual bool SetColumnHeading_009A87DC(int32_t index, cIGZString *text) = 0;   // 79
	virtual bool GetRowHeading_009A87DC(int32_t index, cIGZString *out) = 0;   // 80
	virtual bool SetRowHeading_009A87DC(int32_t index, cIGZString *text) = 0;   // 81
	virtual bool ClearAllRowHeadings_009A87DC() = 0;   // 82
	virtual bool ClearAllColumnHeadings_009A87DC() = 0;   // 83
	virtual bool Slot84_009A87DC(int32_t a, int32_t b, cCellFormat_009A87DC *out) = 0;   // 84
	virtual void Slot85_009A87DC() = 0;   // 85
	virtual bool Slot86_009A87DC(int32_t a, int32_t b) = 0;   // 86
	virtual bool Slot87_009A87DC(int32_t a, int32_t b) = 0;   // 87
	virtual bool Slot88_009A87DC(int32_t a, int32_t b) = 0;   // 88
	virtual bool Slot89_009A87DC(int32_t a, int32_t b, int32_t c) = 0;   // 89
	virtual bool Slot90_009A87DC(int32_t a, int32_t b, cIGZUnknown *font) = 0;   // 90
	virtual bool Slot91_009A87DC(int32_t a, int32_t b, int32_t idx, int32_t value) = 0;   // 91
	virtual void Slot92_009A87DC() = 0;   // 92
	virtual void Slot93_009A87DC() = 0;   // 93
	virtual void Slot94_009A87DC() = 0;   // 94
	virtual bool Slot95_009A87DC(int32_t a, int32_t b, uint32_t *out) = 0;   // 95
	virtual bool Slot96_009A87DC(int32_t a, int32_t b) = 0;   // 96
	virtual bool Slot97_009A87DC(int32_t x, int32_t y, int32_t w, int32_t h) = 0;   // 97
	virtual bool Slot98_009A87DC() = 0;   // 98
	virtual void Slot99_009A87DC() = 0;   // 99
	virtual bool Slot100(int32_t first, int32_t count, int32_t mode) = 0;   // 100
	virtual bool Slot101_009A87DC(int32_t first, int32_t count, int32_t mode) = 0;   // 101
	virtual void Slot102_009A87DC() = 0;   // 102
	virtual void Slot103_009A87DC() = 0;   // 103
	virtual bool IsCellVisible_009A87DC(int32_t column, int32_t row) = 0;   // 104
	virtual bool MakeCellVisible_009A87DC(int32_t column, int32_t row) = 0;   // 105
	virtual bool Slot106_009A87DC(int32_t a, int32_t b, cRZRect *out) = 0;   // 106
	virtual bool GetFirstVisibleCell_009A87DC(int32_t *column, int32_t *row) = 0;   // 107
	virtual bool SetFirstVisibleCell_009A87DC(int32_t column, int32_t row) = 0;   // 108
	virtual bool GetVisibleColumnAndRowCount_009A87DC(float *columns, float *rows) = 0;   // 109
	virtual bool Slot110_009A87DC(int32_t x, int32_t z, int32_t *kind, int32_t *cell) = 0;   // 110
	virtual bool Slot111_009A87DC(int32_t a, int32_t b, cIGZString *out) = 0;   // 111
	virtual void Slot112_009A87DC() = 0;   // 112
	virtual bool Slot113_009A87DC(int32_t a, int32_t b, uint32_t *out) = 0;   // 113
	virtual void Slot114_009A87DC() = 0;   // 114
	virtual bool Slot115_009A87DC(int32_t a, int32_t b, uint32_t *out) = 0;   // 115
	virtual void Slot116_009A87DC() = 0;   // 116
	virtual void Slot117_009A87DC() = 0;   // 117
	virtual void Slot118_009A87DC() = 0;   // 118
	virtual bool Slot119_009A87DC(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 119
	virtual cIGZUnknown * GetCellExtraData_009A87DC(int32_t column, int32_t row) = 0;   // 120
	virtual bool Slot121_009A87DC(int32_t key, int32_t value) = 0;   // 121
	virtual int32_t Slot122_009A87DC(int32_t key) = 0;   // 122
	virtual bool Slot123_009A87DC(int32_t key, int32_t value) = 0;   // 123
	virtual int32_t Slot124_009A87DC(int32_t key) = 0;   // 124
	virtual bool SetExtraData_009A87DC(void *data) = 0;   // 125
	virtual void * GetExtraData_009A87DC() = 0;   // 126
	virtual bool GetCellExtraDataObject_009A87DC(int32_t column, int32_t row, uint32_t iid, void **out) = 0;   // 127
	virtual bool Slot128_009A87DC(int32_t a, int32_t b, cIGZUnknown *object) = 0;   // 128
	virtual bool GetExtraDataObject_009A87DC(uint32_t iid, void **out) = 0;   // 129
	virtual bool SetExtraDataObject_009A87DC(cIGZUnknown *object) = 0;   // 130
	virtual void Slot131_009A87DC() = 0;   // 131
	virtual void Slot132_009A87DC() = 0;   // 132
	virtual bool Slot133_009A87DC(const char *s, int32_t len, int32_t a, int32_t b, int32_t c, int32_t d, int32_t *outA, int32_t *outB, bool exact) = 0;   // 133
	virtual bool SetOwnerDrawNotification_009A87DC(cIGZUnknown *buffer) = 0;   // 134
	virtual bool GetBufferToDrawTo_009A87DC(cIGZBuffer **buffer, cRZRect *rect) = 0;   // 135
	virtual bool SetScrollBarImageVertical_009A87DC(cIGZUnknown *image, const cRZRect *area) = 0;   // 136
	virtual bool SetScrollBarImageHorizontal_009A87DC(cIGZUnknown *image, const cRZRect *area) = 0;   // 137
	virtual bool SetSoundID_009A87DC(int32_t index, uint32_t soundID) = 0;   // 138
	virtual bool MakeDropDown_009A87DC() = 0;   // 139
	virtual bool GetMatrixData_009A87DC(void **matrix) = 0;   // 140
	virtual bool Slot141_009A87DC(int32_t index) = 0;   // 141
};

class cGZWinGrid_009A87DC : public cIGZWinGrid_009A87DC, public cGZWin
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
	virtual ~cGZWinGrid_009A87DC();
	virtual bool Initialize();   // 3
	virtual void Slot04();   // 4
	virtual cIGZWin * AsIGZWin();   // 5
	virtual bool Slot06();   // 6
	virtual void SetGridArea_009A87DC(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 7
	virtual bool GetGridArea_009A87DC(cRZRect *out);   // 8
	virtual bool GetCellArea_009A87DC(cRZRect *out);   // 9
	virtual void SetFlagBits_009A87DC(uint32_t flag);   // 10
	virtual void SetFlags_009A87DC(uint32_t flags);   // 11
	virtual void ClearFlag_009A87DC(uint32_t flag);   // 12
	virtual bool IsFlagSet_009A87DC(uint32_t flag);   // 13
	virtual uint32_t GetFlags_009A87DC();   // 14
	virtual void SetDefaultFont_009A87DC(cIGZFont *font);   // 15
	virtual cIGZFont * GetDefaultFont_009A87DC();   // 16
	virtual bool SetDefaultFontColor_009A87DC(uint32_t color, uint32_t index);   // 17
	virtual bool GetDefaultFontColor_009A87DC(uint32_t *color, uint32_t index);   // 18
	virtual bool Slot19(int32_t value, uint32_t index, int32_t first, int32_t count);   // 19
	virtual bool Slot20(int32_t value, uint32_t index, int32_t first, int32_t count);   // 20
	virtual bool SetDefaultTextWrapping_009A87DC(bool wrap);   // 21
	virtual bool GetDefaultTextWrapping_009A87DC();   // 22
	virtual bool GetGutters_009A87DC(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 23
	virtual bool SetGutters_009A87DC(int32_t a, int32_t b, int32_t c, int32_t d);   // 24
	virtual bool GetCellGutters_009A87DC(int32_t *a, int32_t *b, int32_t *c, int32_t *d);   // 25
	virtual bool SetCellGutters_009A87DC(int32_t a, int32_t b, int32_t c, int32_t d);   // 26
	virtual void SetOutlineUse_009A87DC(bool use, uint32_t color);   // 27
	virtual void Slot28();   // 28
	virtual int32_t PauseRecalculations_009A87DC(bool pause);   // 29
	virtual bool Slot30_009A87DC(int32_t columns, int32_t selectionRule, bool flag);   // 30
	virtual bool ScrollCellsVertically_009A87DC(int32_t amount);   // 31
	virtual bool ScrollCellsHorizontally_009A87DC(int32_t amount);   // 32
	virtual bool ScrollPagesVertically_009A87DC(int32_t pages);   // 33
	virtual bool ScrollPagesHorizontally_009A87DC(int32_t pages);   // 34
	virtual bool ScrollToColumn_009A87DC(int32_t x);   // 35
	virtual bool ScrollToRow_009A87DC(int32_t y);   // 36
	virtual bool ScrollToCell_009A87DC(int32_t column, int32_t row);   // 37
	virtual bool GetSelectionRules_009A87DC(int32_t *a, int32_t *b);   // 38
	virtual bool SetSelectionRules_009A87DC(int32_t a, int32_t b);   // 39
	virtual uint32_t GetSelectionCount_009A87DC();   // 40
	virtual bool Slot41_009A87DC(int32_t *cells, int32_t *count);   // 41
	virtual bool Slot42(int32_t *column, int32_t *row);   // 42
	virtual bool Slot43_009A87DC(int32_t a, int32_t b);   // 43
	virtual bool Slot44_009A87DC(int32_t a, int32_t b, bool c);   // 44
	virtual bool Slot45_009A87DC(int32_t a, int32_t b);   // 45
	virtual bool Slot46();   // 46
	virtual bool EnableFixedRanges_009A87DC(bool columns, bool rows);   // 47
	virtual bool SetCellLimits_009A87DC(int32_t columns, int32_t rows);   // 48
	virtual bool GetCellLimits_009A87DC(int32_t *columns, int32_t *rows);   // 49
	virtual bool Slot50(cRZRect *out);   // 50
	virtual bool GetCellVisibleRange_009A87DC(cRZRect *range);   // 51
	virtual bool IsColumnWithinBounds_009A87DC(int32_t column);   // 52
	virtual bool IsRowWithinBounds_009A87DC(int32_t row);   // 53
	virtual bool IsCellWithinBounds_009A87DC(int32_t column, int32_t row);   // 54
	virtual bool GetMostRecentlyAddedCell_009A87DC(int32_t *column, int32_t *row);   // 55
	virtual bool SetBackgroundColor_009A87DC(uint32_t color);   // 56
	virtual bool SetBackgroundBitmap_009A87DC(cIGZUnknown *bitmap);   // 57
	virtual bool SetGridColors_009A87DC(uint32_t a, uint32_t b);   // 58
	virtual void Slot59_009A87DC();   // 59
	virtual bool SetDefaultTextAlignment_009A87DC(int32_t alignment);   // 60
	virtual bool Slot61_009A87DC(int32_t first, int32_t count, bool value);   // 61
	virtual bool Slot62(int32_t first, int32_t count, bool value);   // 62
	virtual void Slot63();   // 63
	virtual void SetDefaultColumnWidth_009A87DC(int32_t width);   // 64
	virtual bool Slot65_009A87DC(int32_t first, int32_t count, int32_t value);   // 65
	virtual void SetDefaultRowHeight_009A87DC(int32_t height);   // 66
	virtual bool Slot67_009A87DC(int32_t first, int32_t count, int32_t value);   // 67
	virtual void Slot68_009A87DC();   // 68
	virtual void Slot69_009A87DC();   // 69
	virtual int32_t GetColumnWidth_009A87DC(int32_t first, int32_t count);   // 70
	virtual int32_t GetRowHeight_009A87DC(int32_t first, int32_t count);   // 71
	virtual bool Slot72_009A87DC(int32_t index, cRZRect *out);   // 72
	virtual bool Slot73_009A87DC(int32_t index, cRZRect *out);   // 73
	virtual bool EnableHeaders_009A87DC(bool columns, bool rows);   // 74
	virtual bool GetHeaderSizes_009A87DC(int32_t *a, int32_t *b);   // 75
	virtual bool SetHeaderSizes_009A87DC(int32_t a, int32_t b);   // 76
	virtual bool SetHeadingFormat_009A87DC(const cCellFormat_009A87DC *format);   // 77
	virtual bool GetColumnHeading_009A87DC(int32_t index, cIGZString *out);   // 78
	virtual bool SetColumnHeading_009A87DC(int32_t index, cIGZString *text);   // 79
	virtual bool GetRowHeading_009A87DC(int32_t index, cIGZString *out);   // 80
	virtual bool SetRowHeading_009A87DC(int32_t index, cIGZString *text);   // 81
	virtual bool ClearAllRowHeadings_009A87DC();   // 82
	virtual bool ClearAllColumnHeadings_009A87DC();   // 83
	virtual bool Slot84_009A87DC(int32_t a, int32_t b, cCellFormat_009A87DC *out);   // 84
	virtual void Slot85_009A87DC();   // 85
	virtual bool Slot86_009A87DC(int32_t a, int32_t b);   // 86
	virtual bool Slot87_009A87DC(int32_t a, int32_t b);   // 87
	virtual bool Slot88_009A87DC(int32_t a, int32_t b);   // 88
	virtual bool Slot89_009A87DC(int32_t a, int32_t b, int32_t c);   // 89
	virtual bool Slot90_009A87DC(int32_t a, int32_t b, cIGZUnknown *font);   // 90
	virtual bool Slot91_009A87DC(int32_t a, int32_t b, int32_t idx, int32_t value);   // 91
	virtual void Slot92_009A87DC();   // 92
	virtual void Slot93_009A87DC();   // 93
	virtual void Slot94_009A87DC();   // 94
	virtual bool Slot95_009A87DC(int32_t a, int32_t b, uint32_t *out);   // 95
	virtual bool Slot96_009A87DC(int32_t a, int32_t b);   // 96
	virtual bool Slot97_009A87DC(int32_t x, int32_t y, int32_t w, int32_t h);   // 97
	virtual bool Slot98_009A87DC();   // 98
	virtual void Slot99_009A87DC();   // 99
	virtual bool Slot100(int32_t first, int32_t count, int32_t mode);   // 100
	virtual bool Slot101_009A87DC(int32_t first, int32_t count, int32_t mode);   // 101
	virtual void Slot102_009A87DC();   // 102
	virtual void Slot103_009A87DC();   // 103
	virtual bool IsCellVisible_009A87DC(int32_t column, int32_t row);   // 104
	virtual bool MakeCellVisible_009A87DC(int32_t column, int32_t row);   // 105
	virtual bool Slot106_009A87DC(int32_t a, int32_t b, cRZRect *out);   // 106
	virtual bool GetFirstVisibleCell_009A87DC(int32_t *column, int32_t *row);   // 107
	virtual bool SetFirstVisibleCell_009A87DC(int32_t column, int32_t row);   // 108
	virtual bool GetVisibleColumnAndRowCount_009A87DC(float *columns, float *rows);   // 109
	virtual bool Slot110_009A87DC(int32_t x, int32_t z, int32_t *kind, int32_t *cell);   // 110
	virtual bool Slot111_009A87DC(int32_t a, int32_t b, cIGZString *out);   // 111
	virtual void Slot112_009A87DC();   // 112
	virtual bool Slot113_009A87DC(int32_t a, int32_t b, uint32_t *out);   // 113
	virtual void Slot114_009A87DC();   // 114
	virtual bool Slot115_009A87DC(int32_t a, int32_t b, uint32_t *out);   // 115
	virtual void Slot116_009A87DC();   // 116
	virtual void Slot117_009A87DC();   // 117
	virtual void Slot118_009A87DC();   // 118
	virtual bool Slot119_009A87DC(int32_t a, int32_t b, cIGZUnknown *object);   // 119
	virtual cIGZUnknown * GetCellExtraData_009A87DC(int32_t column, int32_t row);   // 120
	virtual bool Slot121_009A87DC(int32_t key, int32_t value);   // 121
	virtual int32_t Slot122_009A87DC(int32_t key);   // 122
	virtual bool Slot123_009A87DC(int32_t key, int32_t value);   // 123
	virtual int32_t Slot124_009A87DC(int32_t key);   // 124
	virtual bool SetExtraData_009A87DC(void *data);   // 125
	virtual void * GetExtraData_009A87DC();   // 126
	virtual bool GetCellExtraDataObject_009A87DC(int32_t column, int32_t row, uint32_t iid, void **out);   // 127
	virtual bool Slot128_009A87DC(int32_t a, int32_t b, cIGZUnknown *object);   // 128
	virtual bool GetExtraDataObject_009A87DC(uint32_t iid, void **out);   // 129
	virtual bool SetExtraDataObject_009A87DC(cIGZUnknown *object);   // 130
	virtual void Slot131_009A87DC();   // 131
	virtual void Slot132_009A87DC();   // 132
	virtual bool Slot133_009A87DC(const char *s, int32_t len, int32_t a, int32_t b, int32_t c, int32_t d, int32_t *outA, int32_t *outB, bool exact);   // 133
	virtual bool SetOwnerDrawNotification_009A87DC(cIGZUnknown *buffer);   // 134
	virtual bool GetBufferToDrawTo_009A87DC(cIGZBuffer **buffer, cRZRect *rect);   // 135
	virtual bool SetScrollBarImageVertical_009A87DC(cIGZUnknown *image, const cRZRect *area);   // 136
	virtual bool SetScrollBarImageHorizontal_009A87DC(cIGZUnknown *image, const cRZRect *area);   // 137
	virtual bool SetSoundID_009A87DC(int32_t index, uint32_t soundID);   // 138
	virtual bool MakeDropDown_009A87DC();   // 139
	virtual bool GetMatrixData_009A87DC(void **matrix);   // 140
	virtual bool Slot141_009A87DC(int32_t index);   // 141
	bool Method9ABAEF_009A87DC();   // 0x009ABAEF
	bool Method9A82C6_009A87DC();   // 0x009A82C6
	bool Method9A6FD7_009A87DC(int32_t vertical, int32_t horizontal);   // 0x009A6FD7
	void Method9A5CEE_009A87DC();   // 0x009A5CEE
	bool Method9A71FD_009A87DC();
	bool Method9A7405_009A87DC();
	void Method9A85B6_009A87DC(uint32_t key, uint32_t modifiers);   // 0x009A85B6
	bool Method9A7178_009A87DC(bool vertical, bool horizontal);   // 0x009A7178
	bool Method9AAB01_009A87DC(int32_t a, int32_t b, void *p, bool flag);   // 0x009AAB01
	void Method9AEE63_009A87DC();   // 0x009AEE63
	void Method9ACD43_009A87DC(int32_t first, int32_t count, int32_t value);   // 0x009ACD43
	void Method9ACC5A_009A87DC(int32_t first, int32_t count, int32_t value);   // 0x009ACC5A
	int32_t Method9AD684_009A87DC(int32_t index);   // 0x009AD684
	int32_t Method9AE387_009A87DC(int32_t index);   // 0x009AE387
	void Finalize_009A87DC();   // 0x009A5CD7
	void RequestRedraw_009A87DC();   // 0x009A5FAA
	void ScrollPageVertically_009A87DC(bool backward);   // 0x009A5F23
	void ScrollPageHorizontally_009A87DC(bool backward);   // 0x009A5F48
	bool Method9AE282_009A87DC(int32_t a, int32_t b, int32_t mode);   // 0x009AE282
	bool Method9AE2EF_009A87DC(int32_t a, int32_t b, int32_t mode);   // 0x009AE2EF
	void Method9ADE44_009A87DC(int32_t col, int32_t a, int32_t b, int32_t mode);   // 0x009ADE44

protected:
	cBitFlags_009A87DC flags;   // +0xDC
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
	cMember170_009A87DC m170;   // +0x170
	cMember194_009A87DC m194;   // +0x194
	int32_t defaultTextAlignment;   // +0x198
	cGridMatrixA_009A87DC m19C;   // +0x19C
	cGridMatrixA_009A87DC m1C0;   // +0x1C0
	cGridMatrixB_009A87DC m1E4;   // +0x1E4
	cIGZFont * defaultFont;   // +0x208
	uint32_t fontColors[6];   // +0x20C
	uint8_t pad224[8];
	cGridSet22C_009A87DC set22C;   // +0x22C
	int32_t lastKind;   // +0x238
	int32_t lastCellA;   // +0x23C
	int32_t lastCellB;   // +0x240
	int32_t lastKind2;   // +0x244
	int32_t lastCell2A;   // +0x248
	int32_t lastCell2B;   // +0x24C
	cGridSet25X_009A87DC set250;   // +0x250
	cGridSet25X_009A87DC set25C;   // +0x25C
	cIGZUnknown * extraObject;   // +0x268
	cIGZUnknown * scrollBarV;   // +0x26C
	cIGZUnknown * scrollBarH;   // +0x270
	cIGZUnknown * scrollImageV;   // +0x274
	cIGZUnknown * scrollImageH;   // +0x278
	cRZRect scrollAreaV;   // +0x27C
	cRZRect scrollAreaH;   // +0x28C
	uint32_t soundIDs[3];   // +0x29C
	cGridMap2A8_009A87DC m2A8;   // +0x2A8
	cGridMap2A8_009A87DC m2B4;   // +0x2B4
	cCellFormat_009A87DC cellFormat;   // +0x2C0
};
#pragma code_seg()
struct cGridSelNode_009A87DC
{
	cGridSelNode_009A87DC *next;
	cGridSelNode_009A87DC *prev;
	int32_t column;
	int32_t row;
};
struct cGridSelList_009A87DC
{
	cGridSelNode_009A87DC *head;
	bool empty() const { return head->next == head; }
	cGridSelNode_009A87DC &front() { return *head->next; }
	void Unknown9A841F_009A87DC();   // 0x009A841F
	void Unknown89408D_009A87DC(int32_t *cell);   // 0x0089408D
};
struct cF121Node_009A87DC
{
	int32_t color;
	cF121Node_009A87DC *parent;
	cF121Node_009A87DC *left;
	cF121Node_009A87DC *right;
	int32_t pad10;
	int32_t key;
	cF121Node_009A87DC *sub;
	int32_t flag;
};
struct cF121Str_009A87DC { char *start; char *finish; char *endCap; uint32_t size() const { return finish - start; } uint32_t find(const char *s, uint32_t pos, uint32_t n) const; };
struct cF121StrObj_009A87DC { uint8_t pad[4]; cF121Str_009A87DC str; };
struct cF121TextCell_009A87DC { int32_t kind; int32_t x; int32_t y; cF121StrObj_009A87DC *obj; };
struct cF121Iter_009A87DC
{
	void *tree;
	cF121Node_009A87DC *outer;
	cF121Node_009A87DC *inner;
	bool Equals_009A87DC(cF121Iter_009A87DC *other);   // 0x0095BC74
	cF121Iter_009A87DC *Advance();   // 0x009A903E
};
struct cF121Mat_009A87DC { void Begin_009A87DC(cF121Iter_009A87DC *out); };   // 0x009A935D
struct cF121Ent_009A87DC
{
	int32_t kind, b, a;
	cIGZUnknown *obj;
	int32_t p, q, r;
	cF121Ent_009A87DC(int32_t k, int32_t bb, int32_t aa, cIGZUnknown *o, int32_t x, int32_t y);   // 0x009A5C6F
};
struct cF121It_009A87DC { void *p; cF121It_009A87DC(void *x) : p(x) {} cF121It_009A87DC(const cF121It_009A87DC &o) : p(o.p) {} };
struct cF121Set_009A87DC
{
	void *header;
	void *Find(const cF121Ent_009A87DC *e);   // 0x009A851A
	void Erase(cF121It_009A87DC it);   // 0x00927CF8
};
struct cF121Win_009A87DC
{
	virtual void v0_009A87DC(); virtual void v1_009A87DC(); virtual void v2_009A87DC(); virtual void v3(); virtual void v4();
	virtual void v5_009A87DC(); virtual void v6_009A87DC(); virtual void v7_009A87DC(); virtual void v8_009A87DC(); virtual void v9_009A87DC();
	virtual void v10_009A87DC(); virtual void v11_009A87DC(); virtual void v12_009A87DC(); virtual void v13_009A87DC(); virtual void v14_009A87DC();
	virtual void Slot15(cIGZUnknown *obj);
};
struct cF121Grid_009A87DC
{
	void Method9A9837_009A87DC(int32_t a, int32_t b, cIGZUnknown *obj);   // 0x009A9837
};
struct cF121LNode_009A87DC { cF121LNode_009A87DC *next; cF121LNode_009A87DC *prev; int32_t col; int32_t row; };
struct cF121LIt_009A87DC { cF121LNode_009A87DC *p; cF121LIt_009A87DC(cF121LNode_009A87DC *x) : p(x) {} cF121LIt_009A87DC(const cF121LIt_009A87DC &o) : p(o.p) {} };
struct cF121List_009A87DC
{
	cF121LNode_009A87DC *head;
	void PushBack_009A87DC(int32_t *cell);   // 0x0089408D
	__forceinline int32_t Size() { int32_t n = 0; for (cF121LNode_009A87DC *p = head->next; p != head; p = p->next) ++n; return n; }
	__forceinline cF121LIt_009A87DC Begin_009A87DC() { return cF121LIt_009A87DC(head->next); }
	cF121LIt_009A87DC Erase(cF121LIt_009A87DC it);   // 0x00949259
};
template<int N> struct F121Idx_009A87DC {};
template<int N> struct F121Fill_009A87DC : F121Fill_009A87DC<N - 1> { virtual void f(F121Idx_009A87DC<N>) = 0; };
template<> struct F121Fill_009A87DC<0> {};
struct cF121Fmt_009A87DC
{
	void *font;
	int32_t f4, f8, fC, f10, f14, f18;
	uint8_t b1C, b1D, b1E, b1F;
	int32_t f20;
	__forceinline void Merge_009A87DC(const cF121Fmt_009A87DC *o)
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
struct cF121FmtSrc_009A87DC
{
	cF121Fmt_009A87DC *Get(int32_t a, int32_t b);
};
struct cF121Dummy_009A87DC { bool GetFormat_009A87DC(int32_t a, int32_t b, cF121Fmt_009A87DC *out); };
struct cF121GridV_009A87DC : F121Fill_009A87DC<87>
{
	virtual bool S87_009A87DC(int32_t a, cF121Fmt_009A87DC **out) = 0;
	virtual bool S88_009A87DC(int32_t a, cF121Fmt_009A87DC **out) = 0;
};
struct cF121Map_009A87DC { bool InsertCell_009A87DC(int32_t a, int32_t b, void *p, void *q); bool Lookup(int32_t a, int32_t b, void *out); bool RemoveCell_009A87DC(int32_t a, int32_t b, void *p); int32_t Count_009A87DC(int32_t a, int32_t b, int32_t c, int32_t d); int32_t GetCellRange_009A87DC(int32_t a, int32_t b, int32_t c, int32_t d, void *buf); void RemoveColumn_009A87DC(int32_t first, int32_t count); void RemoveRow_009A87DC(int32_t first, int32_t count); };
struct cF121Ent3_009A87DC { int32_t a, b; void *p; };
struct cF121S45_009A87DC : F121Fill_009A87DC<45> { virtual void S45_009A87DC(cIGZString *s) = 0; };
struct cF121Cell_009A87DC { int32_t kind; uint8_t pad[8]; union { cIGZUnknown *obj; cF121StrObj_009A87DC *sobj; }; };
struct cF121StrI_009A87DC : F121Fill_009A87DC<3> { virtual void FromCharLen_009A87DC(const char *s, uint32_t len) = 0; };
struct cF121Cell2_009A87DC { int32_t kind; uint8_t pad[8]; cIGZUnknown *obj; cIGZUnknown **slot10; };
void F121Free9A5C20_009A87DC(void *p);   // 0x009A5C20
struct cF121Pool_009A87DC { void *Allocate(); };   // 0x005A6290
extern cF121Pool_009A87DC gF121FmtPool_009A87DC;   // 0x00B17BEC
extern cF121Pool_009A87DC gF121EntryPool_009A87DC;   // 0x00B17C0C
struct cF121Fmt0_009A87DC
{
	cIGZUnknown *font;
	int32_t colors[6];
	uint8_t b1C, b1D, b1E, b1F;
	int32_t f20;
	cF121Fmt0_009A87DC();   // 0x009A5BF2
	static void *operator new(size_t) { return gF121FmtPool_009A87DC.Allocate(); }
};
struct cF121Entry_009A87DC
{
	cF121Entry_009A87DC() { w0 = 0; w1 = 0; w2 = 0; w3 = 0; fmt = 0; extra = 0; w6 = 0; }
	static void *operator new(size_t) { return gF121EntryPool_009A87DC.Allocate(); }
	int32_t w0, w1, w2, w3;
	cF121Fmt0_009A87DC *fmt;
	cIGZUnknown *extra;
	int32_t w6;
};
struct cF121Cell3_009A87DC { int32_t kind; uint8_t pad[8]; cIGZUnknown *obj; cF121Fmt0_009A87DC *fmt; };
#pragma code_seg(".text$009A87DC")
bool cGZWinGrid_009A87DC::Slot42(int32_t *column, int32_t *row)
{
	if (!m194.empty())
	{
		*column = m194.begin()->cell.col;
		*row = m194.begin()->cell.row;
		return true;
	}
	return false;
}
#pragma code_seg()


#pragma code_seg()
#pragma code_seg()
// submitted: noratheexplora
