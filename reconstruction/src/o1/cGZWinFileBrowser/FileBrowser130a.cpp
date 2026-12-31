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
#include <vector>
#include "cRZAutoRefCount.h"

#include <string>
#include "cIGZString.h"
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
#include "cRZVariant.h"
#include "models/RZSysServPtr.h"
#include "cIGZCOM.h"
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

// ---- cGZWinFileBrowser (name from the Mac build symbols; interface ID
// 0x3AA52E64 = cIGZWinFileBrowser): a file-chooser window. Like cGZWinBtn the
// interface is the FIRST base (cIGZWinFileBrowser at +0, cGZWin at +4, own
// members from +0xDC). cGZWin overrides are compiled with `this` at +4; the
// interface side is named after the Mac symbols where the code agrees with
// them (inferred), else numbered by vtable slot.

// (a cRZString seen from outside: vptr, then the std::string's start/finish)
struct cRZStringView
{
	void *vptr;
	const char *start;
	const char *finish;
};

// (the interface's selection record, filled by slot 90)
struct cGZFileBrowserSelection
{
	uint32_t a;
	uint32_t b;
	cIGZString *c;
	cIGZString *d;
	cIGZString *e;
};

// (a vector of 12-byte entries, seen by its start and finish)
struct cFilterSetVector
{
	uint32_t start, finish, end;
	int32_t Count() const { return ((int32_t)(finish - start)) / 12; }
};

// (one column of the file list: 12 bytes)
struct cFileListColumn
{
	uint8_t visible;
	int32_t order;
	int32_t width;
};

// (the text settings of one field: 0x24 bytes; constructor 0x009A5BF2)
struct cFileBrowserField
{
	cIGZFont *font;
	uint32_t colors[6];
	uint8_t flag;
	uint8_t alignment;
	uint8_t pad[6];
};

class __declspec(novtable) cIGZWinFileBrowser : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;                                     // 3
	virtual void EndDialog(uint32_t code) = 0;                           // 4
	virtual void SetFlagBits(uint32_t flag) = 0;                         // 5
	virtual void SetFlagsAll(uint32_t flags) = 0;                        // 6
	virtual void ClearFlagBits(uint32_t flag) = 0;                       // 7
	virtual bool IsFlagBitSet(uint32_t flag) = 0;                        // 8
	virtual uint32_t GetFlagBits() = 0;                                  // 9
	virtual cIGZWin *GetChildControl(uint32_t id) = 0;                   // 10
	virtual void EnableChildControl(uint32_t id, bool enable) = 0;       // 11
	virtual void SetIconBuffer(uint32_t index, cIGZBuffer *buffer) = 0;      // 12
	virtual void SetButtonBuffer(uint32_t index, cIGZBuffer *buffer) = 0;    // 13
	virtual bool GetDirectoryTextA(cIGZString *out) = 0;                 // 14 (same code as 16)
	virtual bool Slot15(cIGZString *path) = 0;                           // 15 (ChangeDirectory?)
	virtual bool GetDirectoryTextB(cIGZString *out) = 0;                 // 16
	virtual bool SetCurrentDirectoryLocation(cIGZString *path) = 0;      // 17
	virtual bool Slot18(cGZFileBrowserSelection *out) = 0;                                 // 18
	virtual bool Slot19(uint32_t a) = 0;                                 // 19
	virtual bool Slot20(uint32_t index, cIGZString *name, cIGZUnknown **object, uint32_t *value, uint32_t filterIndex) = 0;   // 20
	virtual bool Slot21(cIGZString *name, cIGZUnknown *object, uint32_t value, uint32_t filterIndex) = 0;   // 21
	virtual bool Slot22(cIGZString *name, uint32_t filterIndex) = 0;                     // 22
	virtual bool Slot23(cIGZString *name, uint32_t filterIndex) = 0;                     // 23
	virtual bool Slot24(uint32_t value, uint32_t filterIndex) = 0;                     // 24
	virtual bool Refresh() = 0;                                          // 25
	virtual bool SetCurrentFilterSet(uint32_t index) = 0;                // 26
	virtual bool GetDefaultSelection(uint32_t *id, cIGZString *a, cIGZString *b) = 0;   // 27
	virtual bool SetDefaultSelection(uint32_t id, cIGZString *a, cIGZString *b) = 0;    // 28
	virtual bool SetNewDirectoryName(cIGZString *name) = 0;              // 29
	virtual void Slot30() = 0;                                           // 30
	virtual bool Slot31(cIGZString *path) = 0;                                 // 31
	virtual void Slot32() = 0;                                           // 32
	virtual bool Slot33(cIGZString *path) = 0;                                 // 33
	virtual bool GetFileSort(uint32_t *column, uint32_t *direction) = 0;      // 34
	virtual bool SetFileSort(uint32_t column, uint32_t direction) = 0;        // 35
	virtual bool GetDirectorySort(uint32_t *direction) = 0;              // 36
	virtual bool SetDirectorySort(uint32_t direction) = 0;               // 37
	virtual bool GetFileListLayout3(uint32_t *a, uint32_t *b, uint32_t *c) = 0;   // 38
	virtual bool GetFileListLayout2(uint32_t *order, uint32_t *count) = 0;        // 39
	virtual bool SetFileListLayout3(uint32_t a, uint32_t b, uint32_t c) = 0;      // 40
	virtual bool SetFileListLayout2(uint32_t *order, uint32_t count) = 0;         // 41
	virtual cIGZFont *GetNameFieldFont() = 0;                            // 42
	virtual uint32_t GetNameFieldColors(int32_t index) = 0;              // 43
	virtual int32_t GetNameFieldAlignment() = 0;                         // 44
	virtual bool SetNameFieldFont(cIGZFont *font) = 0;                   // 45
	virtual bool SetNameFieldColors(int32_t index, uint32_t color) = 0;  // 46
	virtual bool SetNameFieldAlignment(int8_t alignment) = 0;            // 47
	virtual cIGZFont *GetTypeFieldFont() = 0;                            // 48
	virtual uint32_t GetTypeFieldColors(int32_t index) = 0;              // 49
	virtual int32_t GetTypeFieldAlignment() = 0;                         // 50
	virtual bool SetTypeFieldFont(cIGZFont *font) = 0;                   // 51
	virtual bool SetTypeFieldColors(int32_t index, uint32_t color) = 0;  // 52
	virtual bool SetTypeFieldAlignment(int8_t alignment) = 0;            // 53
	virtual cIGZFont *GetDriveFieldFont() = 0;                           // 54
	virtual uint32_t GetDriveFieldColors(int32_t index) = 0;             // 55
	virtual int32_t GetDriveFieldAlignment() = 0;                        // 56
	virtual bool SetDriveFieldFont(cIGZFont *font) = 0;                  // 57
	virtual bool SetDriveFieldColors(int32_t index, uint32_t color) = 0; // 58
	virtual bool SetDriveFieldAlignment(int8_t alignment) = 0;           // 59
	virtual uint32_t GetIconColumnWidth() = 0;                           // 60
	virtual bool SetIconColumnWidth(uint32_t width) = 0;                 // 61
	virtual uint32_t GetTypeColumnWidth() = 0;                           // 62
	virtual bool SetTypeColumnWidth(uint32_t width) = 0;                 // 63
	virtual uint32_t GetRowHeight() = 0;                                 // 64
	virtual bool SetRowHeight(uint32_t height) = 0;                      // 65
	virtual bool GetLineGrid(bool *enabled, uint32_t *color) = 0;        // 66
	virtual bool SetLineGrid(bool enabled, uint32_t color) = 0;          // 67
	virtual bool GetColumnGrid(bool *enabled, uint32_t *color) = 0;      // 68
	virtual bool SetColumnGrid(bool enabled, uint32_t color) = 0;        // 69
	virtual bool GetHighlightColor(uint32_t *a, uint32_t *b) = 0;        // 70
	virtual bool SetHighlightColor(uint32_t a, uint32_t b) = 0;          // 71
	virtual bool GetGutters(uint32_t *a, uint32_t *b, uint32_t *c) = 0;  // 72
	virtual bool SetGutters(uint32_t a, uint32_t b, uint32_t c) = 0;     // 73
	virtual cIGZFont *GetDefaultFont() = 0;                              // 74
	virtual bool SetDefaultFont(cIGZFont *font) = 0;                     // 75
	virtual bool GetParentDirectoryText(cIGZString *out) = 0;            // 76
	virtual bool SetParentDirectoryText(cIGZString *text) = 0;           // 77
	virtual bool GetOutlineUse() = 0;                                    // 78
	virtual bool SetOutlineUse(bool use) = 0;                            // 79
	virtual uint32_t GetDriveListSize() = 0;                             // 80
	virtual bool SetDriveListSize(uint32_t size) = 0;                    // 81
	virtual uint32_t GetBackgroundColor() = 0;                           // 82
	virtual bool SetBackgroundColor(uint32_t color) = 0;                 // 83
	virtual cIGZBuffer *GetBackgroundImage() = 0;                        // 84
	virtual bool SetBackgroundImage(cIGZBuffer *image) = 0;              // 85
	virtual bool GetBackgroundTransparent() = 0;                         // 86
	virtual void SetBackgroundTransparent(bool transparent) = 0;         // 87
	virtual bool Slot88() = 0;                                           // 88 (thunk to GZPaint)
	virtual void FinalRelease() = 0;                                     // 89
	virtual bool GetSelectionInternal(cGZFileBrowserSelection *out) = 0; // 90
	virtual bool Slot91() = 0;                                           // 91
	virtual void Slot92() = 0;                                           // 92
	virtual bool Slot93() = 0;                                           // 93
	virtual void Slot94() = 0;                                           // 94
	virtual bool Slot95() = 0;                                           // 95
	virtual void Slot96() = 0;                                           // 96
	virtual void Slot97() = 0;                                           // 97
	virtual void Slot98() = 0;                                           // 98
	virtual bool Slot99() = 0;                                           // 99
	virtual bool Slot100(uint32_t a) = 0;                                // 100
	virtual bool Slot101(uint32_t a) = 0;                                // 101
	virtual bool Slot102(uint32_t a) = 0;                                // 102
	virtual bool Slot103(uint32_t a) = 0;                                // 103
	virtual bool Slot104() = 0;                                          // 104
	virtual bool Slot105() = 0;                                          // 105
	virtual bool LayoutControls() = 0;                                   // 106
};

struct cAllocTemp { cAllocTemp() {} };
void __cdecl RZSTLFree(void *p);   // 0x0090CF63
struct cPtrVec
{
	uint32_t *start, *finish, *end;
	cPtrVec() : start(0), finish(0), end(0) {}
	~cPtrVec() { if (start) RZSTLFree(start); }
};
struct cControls
{
	__forceinline cControls() { p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0; p[7] = 0; p[8] = 0; p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; }
	cIGZUnknown *&operator[](int i) { return p[i]; }
	cIGZUnknown *p[13];
};
struct cGutters3
{
	__forceinline cGutters3() { v[0] = 0; v[1] = 0; v[2] = 0; }
	uint32_t &operator[](int i) { return v[i]; }
	uint32_t v[3];
};
struct cFilterSetVec2 { cFilterSetVec2() : start(0), finish(0), end(0) {} uint32_t start, finish, end; ~cFilterSetVec2(); };   // 0x009965EE
struct cStr20 { uint8_t d[0x14]; };
struct cVec148 { cVec148() : a(0), b(0), c(0) {} cStr20 *a, *b, *c; ~cVec148(); void Resize(uint32_t n);   /* 0x005C87A0 */ int32_t Count() const { return b - a; } };
struct cDriveEntry;
struct cList158 { cList158(const cAllocTemp &a = cAllocTemp()); uint32_t a; ~cList158(); void PushBack(cDriveEntry *const &e);   /* 0x008F6E80 */ };   // ctor 0x0093F7EB
struct cBrowserStringM
{
	cBrowserStringM() { Construct(); }
	uint8_t data[0x14];
	void Construct();   // 0x00578390
};
struct cBrowserEntryB
{
	cBrowserEntryB();    // 0x009A1F3C
	~cBrowserEntryB();   // 0x009A1F5B
	uint32_t a, b;
	cBrowserStringM s1, s2, s3;
};
struct cFileBrowserFieldM
{
	cFileBrowserFieldM();   // 0x009A5BF2
	cIGZFont *font;
	uint32_t colors[6];
	uint8_t flag;
	uint8_t alignment;
	uint8_t pad[6];
};
struct cBrowserEntryC
{
	cBrowserEntryC();    // 0x009A1F0F
	uint32_t a;
	cIGZUnknown *b;
	cBrowserStringM s1;   // +0x8
	void *Destroy(uint32_t flag);   // 0x009A2E07 (the scalar deleting destructor)
};
typedef unsigned int u32;
struct cFSV2 : std::vector<std::vector<u32> >
{
	void Resize1(size_t n);   // 0x009A5A8A
};
struct cU32Vec { u32 *s, *f, *e; u32 *Erase(u32 *it); /* 0x008D3333 */ void PushBack(const u32 &x); /* 0x008FF785 (framework copy of vector<u32>::push_back) */ };
class cGZWinFileBrowser : public cIGZWinFileBrowser, public cGZWin
{
public:
	cGZWinFileBrowser();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual uint32_t SetFlag(uint32_t flag, bool value);
	virtual bool GZPaint();
	virtual ~cGZWinFileBrowser();
	virtual cIGZWin *AsIGZWin();
	virtual void EndDialog(uint32_t code);
	virtual void SetFlagBits(uint32_t flag);
	virtual void SetFlagsAll(uint32_t flags);
	virtual void ClearFlagBits(uint32_t flag);
	virtual bool IsFlagBitSet(uint32_t flag);
	virtual uint32_t GetFlagBits();
	virtual cIGZWin *GetChildControl(uint32_t id);
	virtual void EnableChildControl(uint32_t id, bool enable);
	virtual void SetIconBuffer(uint32_t index, cIGZBuffer *buffer);
	virtual void SetButtonBuffer(uint32_t index, cIGZBuffer *buffer);
	virtual bool GetDirectoryTextA(cIGZString *out);
	virtual bool Slot15(cIGZString *path);
	virtual bool GetDirectoryTextB(cIGZString *out);
	virtual bool SetCurrentDirectoryLocation(cIGZString *path);
	virtual bool Slot18(cGZFileBrowserSelection *out);
	virtual bool Slot19(uint32_t a);
	virtual bool Slot20(uint32_t index, cIGZString *name, cIGZUnknown **object, uint32_t *value, uint32_t filterIndex);
	virtual bool Slot21(cIGZString *name, cIGZUnknown *object, uint32_t value, uint32_t filterIndex);
	virtual bool Slot22(cIGZString *name, uint32_t filterIndex);
	virtual bool Slot23(cIGZString *name, uint32_t filterIndex);
	virtual bool Slot24(uint32_t value, uint32_t filterIndex);
	virtual bool Refresh();
	virtual bool SetCurrentFilterSet(uint32_t index);
	virtual bool GetDefaultSelection(uint32_t *id, cIGZString *a, cIGZString *b);
	virtual bool SetDefaultSelection(uint32_t id, cIGZString *a, cIGZString *b);
	virtual bool SetNewDirectoryName(cIGZString *name);
	virtual void Slot30();
	virtual bool Slot31(cIGZString *path);
	virtual void Slot32();
	virtual bool Slot33(cIGZString *path);
	virtual bool GetFileSort(uint32_t *column, uint32_t *direction);
	virtual bool SetFileSort(uint32_t column, uint32_t direction);
	virtual bool GetDirectorySort(uint32_t *direction);
	virtual bool SetDirectorySort(uint32_t direction);
	virtual bool GetFileListLayout3(uint32_t *a, uint32_t *b, uint32_t *c);
	virtual bool GetFileListLayout2(uint32_t *order, uint32_t *count);
	virtual bool SetFileListLayout3(uint32_t a, uint32_t b, uint32_t c);
	virtual bool SetFileListLayout2(uint32_t *order, uint32_t count);
	virtual cIGZFont *GetNameFieldFont();
	virtual uint32_t GetNameFieldColors(int32_t index);
	virtual int32_t GetNameFieldAlignment();
	virtual bool SetNameFieldFont(cIGZFont *font);
	virtual bool SetNameFieldColors(int32_t index, uint32_t color);
	virtual bool SetNameFieldAlignment(int8_t alignment);
	virtual cIGZFont *GetTypeFieldFont();
	virtual uint32_t GetTypeFieldColors(int32_t index);
	virtual int32_t GetTypeFieldAlignment();
	virtual bool SetTypeFieldFont(cIGZFont *font);
	virtual bool SetTypeFieldColors(int32_t index, uint32_t color);
	virtual bool SetTypeFieldAlignment(int8_t alignment);
	virtual cIGZFont *GetDriveFieldFont();
	virtual uint32_t GetDriveFieldColors(int32_t index);
	virtual int32_t GetDriveFieldAlignment();
	virtual bool SetDriveFieldFont(cIGZFont *font);
	virtual bool SetDriveFieldColors(int32_t index, uint32_t color);
	virtual bool SetDriveFieldAlignment(int8_t alignment);
	virtual uint32_t GetIconColumnWidth();
	virtual bool SetIconColumnWidth(uint32_t width);
	virtual uint32_t GetTypeColumnWidth();
	virtual bool SetTypeColumnWidth(uint32_t width);
	virtual uint32_t GetRowHeight();
	virtual bool SetRowHeight(uint32_t height);
	virtual bool GetLineGrid(bool *enabled, uint32_t *color);
	virtual bool SetLineGrid(bool enabled, uint32_t color);
	virtual bool GetColumnGrid(bool *enabled, uint32_t *color);
	virtual bool SetColumnGrid(bool enabled, uint32_t color);
	virtual bool GetHighlightColor(uint32_t *a, uint32_t *b);
	virtual bool SetHighlightColor(uint32_t a, uint32_t b);
	virtual bool GetGutters(uint32_t *a, uint32_t *b, uint32_t *c);
	virtual bool SetGutters(uint32_t a, uint32_t b, uint32_t c);
	virtual cIGZFont *GetDefaultFont();
	virtual bool SetDefaultFont(cIGZFont *font);
	virtual bool GetParentDirectoryText(cIGZString *out);
	virtual bool SetParentDirectoryText(cIGZString *text);
	virtual bool GetOutlineUse();
	virtual bool SetOutlineUse(bool use);
	virtual uint32_t GetDriveListSize();
	virtual bool SetDriveListSize(uint32_t size);
	virtual uint32_t GetBackgroundColor();
	virtual bool SetBackgroundColor(uint32_t color);
	virtual cIGZBuffer *GetBackgroundImage();
	virtual bool SetBackgroundImage(cIGZBuffer *image);
	virtual bool GetBackgroundTransparent();
	virtual void SetBackgroundTransparent(bool transparent);
	virtual bool Slot88();
	virtual void FinalRelease();
	virtual bool GetSelectionInternal(cGZFileBrowserSelection *out);
	virtual bool Slot91();
	virtual void Slot92();
	virtual bool Slot93();
	virtual void Slot94();
	virtual bool Slot95();
	virtual void Slot96();
	virtual void Slot97();
	virtual void Slot98();
	virtual bool Slot99();
	virtual bool Slot100(uint32_t a);
	virtual bool Slot101(uint32_t a);
	virtual bool Slot102(uint32_t a);
	virtual bool Slot103(uint32_t a);
	virtual bool Slot104();
	virtual bool Slot105();
	virtual bool LayoutControls();
	bool ClearFilterSets();   // 0x009A35F9
	void SelectFirstDrive();   // 0x009A32AB
	bool GoToParentDirectory();   // 0x009A2BC4
	bool ActivateEntry(uint32_t index);   // 0x009A3447
	int32_t FindRowByText(cRZString *text);   // 0x009A2CCF
	bool LoadIconSlot(uint32_t index);   // 0x009A0EAD
	bool CreateDefaultImage(uint32_t index, cIGZUnknown **out);   // 0x009A1163
	bool MakeButtonImage(cIGZBuffer **out);   // 0x009A0FEE
	void PaintIconPlaceholder(uint32_t index, cIGZBuffer *surf, cRZRect *rect);   // 0x0099EF11

protected:
	cPtrVec entries;                       // +0xDC
	cControls controls;                    // +0xE8 .. +0x11C
	uint8_t controlEnabled[13];            // +0x11C
	uint8_t pad129[3];
	uint32_t fileSortColumn;               // +0x12C
	uint32_t fileSortDirection;            // +0x130
	uint32_t directorySort;                // +0x134
	void *compareFn;                       // +0x138
	cFilterSetVec2 filterSets;             // +0x13C (a vector of 12-byte entries)
	cVec148 vec148;                        // +0x148
	uint32_t currentFilterSet;             // +0x154
	cList158 list158;                      // +0x158 (std::list)
	uint8_t byte15C;                       // +0x15C
	uint8_t pad15D[3];
	uint32_t dialogFlags;                  // +0x160
	uint32_t gutter0, gutter1, gutter2;    // +0x164
	cBrowserStringM currentDirectory;      // +0x170
	cBrowserStringM string184;             // +0x184
	uint32_t selectionId;                  // +0x198
	uint32_t unknown19C;                   // +0x19C
	cBrowserStringM defaultSelection;      // +0x1A0
	cRZString parentDirectoryText;         // +0x1B4
	cRZString newDirectoryName;            // +0x1C8
	cFileListColumn columns[6];            // +0x1DC
	uint32_t rowHeight;                    // +0x224
	uint32_t columnCount;                  // +0x228
	uint32_t unknown22C;                   // +0x22C
	uint32_t driveListSize;                // +0x230
	uint32_t unknown234;                   // +0x234
	cFileBrowserFieldM field0, field1, field2, field3;   // +0x238 (name, type, ?, drive)
	cIGZFont *defaultFont;                 // +0x2C8
	cIGZBuffer *iconBuffers[7];            // +0x2CC
	uint32_t unknown2E8;                   // +0x2E8
	uint32_t unknown2EC;                   // +0x2EC
	cIGZBuffer *buttonBuffers[4];          // +0x2F0
	uint32_t lineGridColor;                // +0x300 (0x40000000: off)
	uint32_t columnGridColor;              // +0x304
	bool outlineUse;                    // +0x308
	uint8_t bgOpaque;                 // +0x309
	uint8_t pad30A[2];
	uint32_t bgColor;                      // +0x30C
	cIGZBuffer *bgImage;                   // +0x310
	uint32_t unknown314;                   // +0x314
	uint32_t unknown318;                   // +0x318
	uint8_t layoutDirty;                   // +0x31C
	uint8_t pad31D[3];
	cBrowserEntryB selected;               // +0x320
};

// (the window manager's slot 9: posts a message by type; used by EndDialog)
class cIGZWinMgrPost : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void PostTyped(uint32_t type, cIGZWin *win, uint32_t data) = 0;   // slot 9
};

// (controls: AsIGZWin sits at slot 3 for most, at slot 5 for the list controls)
class cIGZCtlA : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};
class cIGZCtlB : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZWin *AsIGZWin() = 0;   // slot 5
};
class cIGZCtlBtn : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual bool SetBuffer(cIGZBuffer *image) = 0;   // slot 17
};
class cIGZStringN : public cIGZUnknown
{
public:
	virtual void FromCharN(const char *text, uint32_t length) = 0;   // slot 3
};

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};
struct cIGZProbe46 : Fill<0xb8 / 4> { virtual void m46() = 0; };
struct cIGZProbe30 : Fill<0x78 / 4> { virtual uint32_t m30() = 0; };
struct cIGZProbe5Win : Fill<0x14 / 4> { virtual cIGZUnknown *m5() = 0; };
struct cIGZProbeA8 : Fill<0xa8 / 4> { virtual void ma8(uint32_t *a, uint32_t *b) = 0; };
struct cIGZProbe27 : Fill<0x6c / 4> { virtual void m27(cIGZString *s, uint32_t i) = 0; };
cIGZCOM *GZCOM();   // 0x0090DDF1
struct cIGZNameLookup : Fill<0x14 / 4> { virtual cIGZFont *FindFont(uint32_t id) = 0; virtual void m6() = 0; virtual void *Find(uint32_t id) = 0; };   // slots 5 and 7
struct cIGZSurfBlit : Fill<0x74 / 4> { virtual void BlitFrom(void *src, cRZRect *srcRect, cRZRect *dstRect, uint32_t z) = 0; };   // slot 29
cIGZNameLookup *GetNameTable();   // 0x00913C72

struct cIGZSurfFill : Fill<0x48 / 4> { virtual void FillRect2(uint32_t color, cRZRect *rect) = 0; };   // slot 18
struct cIGZSurfLine : Fill<0x70 / 4> { virtual void Line2(int32_t x1, int32_t y1, int32_t x2, int32_t y2, uint32_t color, uint32_t z) = 0; };   // slot 28

bool RZIsPathSeparator(int c);   // 0x005F8FE0
struct cBrowserEntryA2
{
	uint32_t id;
	uint32_t b, c;
	cRZString name;
};
struct cStrV
{
	cStrV(const cRZString &src, uint32_t pos, uint32_t n);   // 0x00408BE0 (the game-code cRZString copy constructor)
	void *vptr;
	std::string s;
	uint32_t rc;
};
struct cBStr : cRZString
{
	cBStr &Assign(const cRZString *src);   // 0x00424380 (the game-code copy of operator=)
};
struct cStdStrOpsQ
{
	void *Append(const std::string *s);   // 0x00408C20
	void PushBack(char c);   // 0x00417A70
};
struct cIGZProbe49 : Fill<0xc4 / 4> { virtual void m49(const char *s, uint32_t len, uint32_t z) = 0; };
#define SEL1 reinterpret_cast<cBStr &>(selected.s1)
#define SEL2 reinterpret_cast<cBStr &>(selected.s2)
#define SEL3 reinterpret_cast<cBStr &>(selected.s3)
#pragma code_seg(".text$009A367F")
bool cGZWinFileBrowser::Slot102(uint32_t index)
{
	cBrowserEntryA2 *e = reinterpret_cast<cBrowserEntryA2 *>(entries.start[index]);
	if (e)
	{
	switch (e->id)
	{
	case 0xBAA88501:
		{
			cStrV tmp(e->name, 0, (uint32_t)-1);
			if (tmp.s.empty() || !RZIsPathSeparator(tmp.s[tmp.s.size() - 1]))
				reinterpret_cast<cStdStrOpsQ *>(&tmp.s)->PushBack(0x5C);
			selected.a = 0;
			selected.b = 0;
			SEL2.Assign(reinterpret_cast<cRZString *>(&currentDirectory));
			SEL3.Assign(reinterpret_cast<cRZString *>(&tmp));
			SEL1.Assign(reinterpret_cast<cRZString *>(&currentDirectory));
			reinterpret_cast<cStdStrOpsQ *>(reinterpret_cast<char *>(&selected.s1) + 4)->Append(&tmp.s);
		}
		break;
	case 0xBAA88502:
		{
			cStrV tmp(e->name, 0, (uint32_t)-1);
			if (tmp.s.empty() || !RZIsPathSeparator(tmp.s[tmp.s.size() - 1]))
				reinterpret_cast<cStdStrOpsQ *>(&tmp.s)->PushBack(0x5C);
			selected.a = 1;
			selected.b = 0;
			SEL2.Assign(reinterpret_cast<cRZString *>(&currentDirectory));
			SEL3.Assign(reinterpret_cast<cRZString *>(&tmp));
			SEL1.Assign(reinterpret_cast<cRZString *>(&currentDirectory));
			reinterpret_cast<cStdStrOpsQ *>(reinterpret_cast<char *>(&selected.s1) + 4)->Append(&tmp.s);
		}
		break;
	case 0xBAA88503:
	case 0xBAA88513:
		{
		selected.a = 2;
		selected.b = e->b;
		SEL2.Assign(reinterpret_cast<cRZString *>(&currentDirectory));
		cBStr *s3 = reinterpret_cast<cBStr *>(&selected.s3);
		s3->Assign(&e->name);
		SEL1.Assign(reinterpret_cast<cRZString *>(&currentDirectory));
		reinterpret_cast<cStdStrOpsQ *>(reinterpret_cast<char *>(&selected.s1) + 4)->Append(reinterpret_cast<cBStr *>(&selected.s3));
		if (controls[6])
			reinterpret_cast<cIGZProbe49 *>(controls[6])->m49(reinterpret_cast<cBStr *>(&selected.s3)->data(), reinterpret_cast<cBStr *>(&selected.s3)->size(), 0);
		}
		break;
	default:
		goto fail;
	}
	unknown22C = index;
	cGZFileBrowserSelection sel;
	GetSelectionInternal(&sel);
	cGZMessage m;
	m.data1 = GetID();
	m.data3 = 0;
	m.type = 0x7ABE7203;
	m.data2 = (uint32_t)&sel;
	SendMsg(notificationTarget, m);
	return true;
	}
fail:
	return false;
}
#pragma code_seg()
#pragma code_seg(".text$009A3867")
bool cGZWinFileBrowser::Slot103(uint32_t index)
{
	cBrowserEntryA2 *e = reinterpret_cast<cBrowserEntryA2 *>(entries.start[index]);
	if (e)
	{
	switch (e->id)
	{
	case 0xBAA88501:
		{
			cStrV tmp(e->name, 0, (uint32_t)-1);
			if (tmp.s.empty() || !RZIsPathSeparator(tmp.s[tmp.s.size() - 1]))
				reinterpret_cast<cStdStrOpsQ *>(&tmp.s)->PushBack(0x5C);
			selected.a = 0;
			selected.b = 0;
			SEL2.Assign(reinterpret_cast<cRZString *>(&currentDirectory));
			SEL3.Assign(reinterpret_cast<cRZString *>(&tmp));
			SEL1.Assign(reinterpret_cast<cRZString *>(&currentDirectory));
			reinterpret_cast<cStdStrOpsQ *>(reinterpret_cast<char *>(&selected.s1) + 4)->Append(&tmp.s);
		}
		break;
	case 0xBAA88502:
		{
			cStrV tmp(e->name, 0, (uint32_t)-1);
			if (tmp.s.empty() || !RZIsPathSeparator(tmp.s[tmp.s.size() - 1]))
				reinterpret_cast<cStdStrOpsQ *>(&tmp.s)->PushBack(0x5C);
			selected.a = 1;
			selected.b = 0;
			SEL2.Assign(reinterpret_cast<cRZString *>(&currentDirectory));
			SEL3.Assign(reinterpret_cast<cRZString *>(&tmp));
			SEL1.Assign(reinterpret_cast<cRZString *>(&currentDirectory));
			reinterpret_cast<cStdStrOpsQ *>(reinterpret_cast<char *>(&selected.s1) + 4)->Append(&tmp.s);
		}
		break;
	case 0xBAA88503:
	case 0xBAA88513:
		{
		selected.a = 2;
		selected.b = e->b;
		SEL2.Assign(reinterpret_cast<cRZString *>(&currentDirectory));
		cBStr *s3 = reinterpret_cast<cBStr *>(&selected.s3);
		s3->Assign(&e->name);
		SEL1.Assign(reinterpret_cast<cRZString *>(&currentDirectory));
		reinterpret_cast<cStdStrOpsQ *>(reinterpret_cast<char *>(&selected.s1) + 4)->Append(reinterpret_cast<cBStr *>(&selected.s3));
		}
		break;
	default:
		goto fail;
	}
	cGZFileBrowserSelection sel;
	GetSelectionInternal(&sel);
	cGZMessage m;
	m.data1 = GetID();
	m.type = 0x7ABE7204;
	m.data3 = 0;
	m.data2 = (uint32_t)&sel;
	SendMsg(notificationTarget, m);
	return true;
	}
fail:
	return false;
}
#pragma code_seg()
