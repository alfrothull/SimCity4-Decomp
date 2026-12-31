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
#include "models/RZSysServPtr.h"
#include "cIGZFont.h"
#include "cIGZWinBtn.h"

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

// ---- cGZWinFileBrowser_0099EE91 (name from the Mac build symbols; interface ID
// 0x3AA52E64 = cIGZWinFileBrowser_0099EE91): a file-chooser window. Like cGZWinBtn the
// interface is the FIRST base (cIGZWinFileBrowser_0099EE91 at +0, cGZWin at +4, own
// members from +0xDC). cGZWin overrides are compiled with `this` at +4; the
// interface side is named after the Mac symbols where the code agrees with
// them (inferred), else numbered by vtable slot.

// (a cRZString seen from outside: vptr, then the std::string's start/finish)
struct cRZStringView_0099EE91
{
	void *vptr;
	const char *start;
	const char *finish;
};

// (the interface's selection record, filled by slot 90)
struct cGZFileBrowserSelection_0099EE91
{
	uint32_t a;
	uint32_t b;
	cIGZString *c;
	cIGZString *d;
	cIGZString *e;
};

// (a vector of 12-byte entries, seen by its start and finish)
struct cFilterSetVector_0099EE91
{
	uint32_t start, finish, end;
	int32_t Count_0099EE91() const { return ((int32_t)(finish - start)) / 12; }
};

// (one column of the file list: 12 bytes)
struct cFileListColumn_0099EE91
{
	uint8_t visible;
	int32_t order;
	int32_t width;
};

// (the text settings of one field: 0x24 bytes; constructor 0x009A5BF2)
struct cFileBrowserField_0099EE91
{
	cIGZFont *font;
	uint32_t colors[6];
	uint8_t flag;
	uint8_t alignment;
	uint8_t pad[6];
};

class __declspec(novtable) cIGZWinFileBrowser_0099EE91 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;                                     // 3
	virtual void EndDialog_0099EE91(uint32_t code) = 0;                           // 4
	virtual void SetFlagBits_0099EE91(uint32_t flag) = 0;                         // 5
	virtual void SetFlagsAll_0099EE91(uint32_t flags) = 0;                        // 6
	virtual void ClearFlagBits_0099EE91(uint32_t flag) = 0;                       // 7
	virtual bool IsFlagBitSet_0099EE91(uint32_t flag) = 0;                        // 8
	virtual uint32_t GetFlagBits_0099EE91() = 0;                                  // 9
	virtual cIGZWin *GetChildControl_0099EE91(uint32_t id) = 0;                   // 10
	virtual void EnableChildControl_0099EE91(uint32_t id, bool enable) = 0;       // 11
	virtual void SetIconBuffer_0099EE91(uint32_t index, cIGZBuffer *buffer) = 0;      // 12
	virtual void SetButtonBuffer(uint32_t index, cIGZBuffer *buffer) = 0;    // 13
	virtual bool GetDirectoryTextA_0099EE91(cIGZString *out) = 0;                 // 14 (same code as 16)
	virtual bool Slot15(cIGZString *path) = 0;                           // 15 (ChangeDirectory?)
	virtual bool GetDirectoryTextB_0099EE91(cIGZString *out) = 0;                 // 16
	virtual bool SetCurrentDirectoryLocation_0099EE91(cIGZString *path) = 0;      // 17
	virtual bool Slot18(uint32_t a) = 0;                                 // 18
	virtual bool Slot19(uint32_t a) = 0;                                 // 19
	virtual bool Slot20(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) = 0;   // 20
	virtual bool Slot21(uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;   // 21
	virtual bool Slot22(uint32_t a, uint32_t b) = 0;                     // 22
	virtual bool Slot23(uint32_t a, uint32_t b) = 0;                     // 23
	virtual bool Slot24(uint32_t a, uint32_t b) = 0;                     // 24
	virtual bool Refresh_0099EE91() = 0;                                          // 25
	virtual bool SetCurrentFilterSet_0099EE91(uint32_t index) = 0;                // 26
	virtual bool GetDefaultSelection_0099EE91(uint32_t *id, cIGZString *a, cIGZString *b) = 0;   // 27
	virtual bool SetDefaultSelection_0099EE91(uint32_t id, cIGZString *a, cIGZString *b) = 0;    // 28
	virtual bool SetNewDirectoryName_0099EE91(cIGZString *name) = 0;              // 29
	virtual void Slot30_0099EE91() = 0;                                           // 30
	virtual bool Slot31(cIGZString *path) = 0;                                 // 31
	virtual void Slot32() = 0;                                           // 32
	virtual bool Slot33(cIGZString *path) = 0;                                 // 33
	virtual bool GetFileSort_0099EE91(uint32_t *column, uint32_t *direction) = 0;      // 34
	virtual bool SetFileSort_0099EE91(uint32_t column, uint32_t direction) = 0;        // 35
	virtual bool GetDirectorySort_0099EE91(uint32_t *direction) = 0;              // 36
	virtual bool SetDirectorySort_0099EE91(uint32_t direction) = 0;               // 37
	virtual bool GetFileListLayout3_0099EE91(uint32_t *a, uint32_t *b, uint32_t *c) = 0;   // 38
	virtual bool GetFileListLayout2_0099EE91(uint32_t *order, uint32_t *count) = 0;        // 39
	virtual bool SetFileListLayout3_0099EE91(uint32_t a, uint32_t b, uint32_t c) = 0;      // 40
	virtual bool SetFileListLayout2_0099EE91(uint32_t *order, uint32_t count) = 0;         // 41
	virtual cIGZFont *GetNameFieldFont_0099EE91() = 0;                            // 42
	virtual uint32_t GetNameFieldColors_0099EE91(int32_t index) = 0;              // 43
	virtual int32_t GetNameFieldAlignment_0099EE91() = 0;                         // 44
	virtual bool SetNameFieldFont_0099EE91(cIGZFont *font) = 0;                   // 45
	virtual bool SetNameFieldColors_0099EE91(int32_t index, uint32_t color) = 0;  // 46
	virtual bool SetNameFieldAlignment_0099EE91(int8_t alignment) = 0;            // 47
	virtual cIGZFont *GetTypeFieldFont_0099EE91() = 0;                            // 48
	virtual uint32_t GetTypeFieldColors_0099EE91(int32_t index) = 0;              // 49
	virtual int32_t GetTypeFieldAlignment_0099EE91() = 0;                         // 50
	virtual bool SetTypeFieldFont_0099EE91(cIGZFont *font) = 0;                   // 51
	virtual bool SetTypeFieldColors_0099EE91(int32_t index, uint32_t color) = 0;  // 52
	virtual bool SetTypeFieldAlignment_0099EE91(int8_t alignment) = 0;            // 53
	virtual cIGZFont *GetDriveFieldFont_0099EE91() = 0;                           // 54
	virtual uint32_t GetDriveFieldColors_0099EE91(int32_t index) = 0;             // 55
	virtual int32_t GetDriveFieldAlignment_0099EE91() = 0;                        // 56
	virtual bool SetDriveFieldFont_0099EE91(cIGZFont *font) = 0;                  // 57
	virtual bool SetDriveFieldColors_0099EE91(int32_t index, uint32_t color) = 0; // 58
	virtual bool SetDriveFieldAlignment_0099EE91(int8_t alignment) = 0;           // 59
	virtual uint32_t GetIconColumnWidth_0099EE91() = 0;                           // 60
	virtual bool SetIconColumnWidth_0099EE91(uint32_t width) = 0;                 // 61
	virtual uint32_t GetTypeColumnWidth_0099EE91() = 0;                           // 62
	virtual bool SetTypeColumnWidth_0099EE91(uint32_t width) = 0;                 // 63
	virtual uint32_t GetRowHeight_0099EE91() = 0;                                 // 64
	virtual bool SetRowHeight_0099EE91(uint32_t height) = 0;                      // 65
	virtual bool GetLineGrid_0099EE91(bool *enabled, uint32_t *color) = 0;        // 66
	virtual bool SetLineGrid_0099EE91(bool enabled, uint32_t color) = 0;          // 67
	virtual bool GetColumnGrid_0099EE91(bool *enabled, uint32_t *color) = 0;      // 68
	virtual bool SetColumnGrid_0099EE91(bool enabled, uint32_t color) = 0;        // 69
	virtual bool GetHighlightColor_0099EE91(uint32_t *a, uint32_t *b) = 0;        // 70
	virtual bool SetHighlightColor_0099EE91(uint32_t a, uint32_t b) = 0;          // 71
	virtual bool GetGutters_0099EE91(uint32_t *a, uint32_t *b, uint32_t *c) = 0;  // 72
	virtual bool SetGutters_0099EE91(uint32_t a, uint32_t b, uint32_t c) = 0;     // 73
	virtual cIGZFont *GetDefaultFont_0099EE91() = 0;                              // 74
	virtual bool SetDefaultFont_0099EE91(cIGZFont *font) = 0;                     // 75
	virtual bool GetParentDirectoryText_0099EE91(cIGZString *out) = 0;            // 76
	virtual bool SetParentDirectoryText_0099EE91(cIGZString *text) = 0;           // 77
	virtual bool GetOutlineUse_0099EE91() = 0;                                    // 78
	virtual bool SetOutlineUse_0099EE91(bool use) = 0;                            // 79
	virtual uint32_t GetDriveListSize_0099EE91() = 0;                             // 80
	virtual bool SetDriveListSize_0099EE91(uint32_t size) = 0;                    // 81
	virtual uint32_t GetBackgroundColor_0099EE91() = 0;                           // 82
	virtual bool SetBackgroundColor_0099EE91(uint32_t color) = 0;                 // 83
	virtual cIGZBuffer *GetBackgroundImage_0099EE91() = 0;                        // 84
	virtual bool SetBackgroundImage_0099EE91(cIGZBuffer *image) = 0;              // 85
	virtual bool GetBackgroundTransparent_0099EE91() = 0;                         // 86
	virtual void SetBackgroundTransparent_0099EE91(bool transparent) = 0;         // 87
	virtual bool Slot88_0099EE91() = 0;                                           // 88 (thunk to GZPaint)
	virtual void FinalRelease_0099EE91() = 0;                                     // 89
	virtual bool GetSelectionInternal_0099EE91(cGZFileBrowserSelection_0099EE91 *out) = 0; // 90
	virtual void Slot91_0099EE91() = 0;                                           // 91
	virtual void Slot92_0099EE91() = 0;                                           // 92
	virtual void Slot93_0099EE91() = 0;                                           // 93
	virtual void Slot94_0099EE91() = 0;                                           // 94
	virtual bool Slot95_0099EE91() = 0;                                           // 95
	virtual void Slot96_0099EE91() = 0;                                           // 96
	virtual void Slot97_0099EE91() = 0;                                           // 97
	virtual void Slot98_0099EE91() = 0;                                           // 98
	virtual bool Slot99_0099EE91() = 0;                                           // 99
	virtual bool Slot100(uint32_t a) = 0;                                // 100
	virtual bool Slot101_0099EE91(uint32_t a) = 0;                                // 101
	virtual bool Slot102_0099EE91(uint32_t a) = 0;                                // 102
	virtual bool Slot103_0099EE91(uint32_t a) = 0;                                // 103
	virtual void Slot104_0099EE91() = 0;                                          // 104
	virtual void Slot105_0099EE91() = 0;                                          // 105
	virtual bool LayoutControls_0099EE91() = 0;                                   // 106
};

class cGZWinFileBrowser_0099EE91 : public cIGZWinFileBrowser_0099EE91, public cGZWin
{
public:
	cGZWinFileBrowser_0099EE91();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual uint32_t SetFlag(uint32_t flag, bool value);
	virtual bool GZPaint();
	virtual ~cGZWinFileBrowser_0099EE91();
	virtual cIGZWin *AsIGZWin();
	virtual void EndDialog_0099EE91(uint32_t code);
	virtual void SetFlagBits_0099EE91(uint32_t flag);
	virtual void SetFlagsAll_0099EE91(uint32_t flags);
	virtual void ClearFlagBits_0099EE91(uint32_t flag);
	virtual bool IsFlagBitSet_0099EE91(uint32_t flag);
	virtual uint32_t GetFlagBits_0099EE91();
	virtual cIGZWin *GetChildControl_0099EE91(uint32_t id);
	virtual void EnableChildControl_0099EE91(uint32_t id, bool enable);
	virtual void SetIconBuffer_0099EE91(uint32_t index, cIGZBuffer *buffer);
	virtual void SetButtonBuffer(uint32_t index, cIGZBuffer *buffer);
	virtual bool GetDirectoryTextA_0099EE91(cIGZString *out);
	virtual bool Slot15(cIGZString *path);
	virtual bool GetDirectoryTextB_0099EE91(cIGZString *out);
	virtual bool SetCurrentDirectoryLocation_0099EE91(cIGZString *path);
	virtual bool Slot18(uint32_t a);
	virtual bool Slot19(uint32_t a);
	virtual bool Slot20(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);
	virtual bool Slot21(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
	virtual bool Slot22(uint32_t a, uint32_t b);
	virtual bool Slot23(uint32_t a, uint32_t b);
	virtual bool Slot24(uint32_t a, uint32_t b);
	virtual bool Refresh_0099EE91();
	virtual bool SetCurrentFilterSet_0099EE91(uint32_t index);
	virtual bool GetDefaultSelection_0099EE91(uint32_t *id, cIGZString *a, cIGZString *b);
	virtual bool SetDefaultSelection_0099EE91(uint32_t id, cIGZString *a, cIGZString *b);
	virtual bool SetNewDirectoryName_0099EE91(cIGZString *name);
	virtual void Slot30_0099EE91();
	virtual bool Slot31(cIGZString *path);
	virtual void Slot32();
	virtual bool Slot33(cIGZString *path);
	virtual bool GetFileSort_0099EE91(uint32_t *column, uint32_t *direction);
	virtual bool SetFileSort_0099EE91(uint32_t column, uint32_t direction);
	virtual bool GetDirectorySort_0099EE91(uint32_t *direction);
	virtual bool SetDirectorySort_0099EE91(uint32_t direction);
	virtual bool GetFileListLayout3_0099EE91(uint32_t *a, uint32_t *b, uint32_t *c);
	virtual bool GetFileListLayout2_0099EE91(uint32_t *order, uint32_t *count);
	virtual bool SetFileListLayout3_0099EE91(uint32_t a, uint32_t b, uint32_t c);
	virtual bool SetFileListLayout2_0099EE91(uint32_t *order, uint32_t count);
	virtual cIGZFont *GetNameFieldFont_0099EE91();
	virtual uint32_t GetNameFieldColors_0099EE91(int32_t index);
	virtual int32_t GetNameFieldAlignment_0099EE91();
	virtual bool SetNameFieldFont_0099EE91(cIGZFont *font);
	virtual bool SetNameFieldColors_0099EE91(int32_t index, uint32_t color);
	virtual bool SetNameFieldAlignment_0099EE91(int8_t alignment);
	virtual cIGZFont *GetTypeFieldFont_0099EE91();
	virtual uint32_t GetTypeFieldColors_0099EE91(int32_t index);
	virtual int32_t GetTypeFieldAlignment_0099EE91();
	virtual bool SetTypeFieldFont_0099EE91(cIGZFont *font);
	virtual bool SetTypeFieldColors_0099EE91(int32_t index, uint32_t color);
	virtual bool SetTypeFieldAlignment_0099EE91(int8_t alignment);
	virtual cIGZFont *GetDriveFieldFont_0099EE91();
	virtual uint32_t GetDriveFieldColors_0099EE91(int32_t index);
	virtual int32_t GetDriveFieldAlignment_0099EE91();
	virtual bool SetDriveFieldFont_0099EE91(cIGZFont *font);
	virtual bool SetDriveFieldColors_0099EE91(int32_t index, uint32_t color);
	virtual bool SetDriveFieldAlignment_0099EE91(int8_t alignment);
	virtual uint32_t GetIconColumnWidth_0099EE91();
	virtual bool SetIconColumnWidth_0099EE91(uint32_t width);
	virtual uint32_t GetTypeColumnWidth_0099EE91();
	virtual bool SetTypeColumnWidth_0099EE91(uint32_t width);
	virtual uint32_t GetRowHeight_0099EE91();
	virtual bool SetRowHeight_0099EE91(uint32_t height);
	virtual bool GetLineGrid_0099EE91(bool *enabled, uint32_t *color);
	virtual bool SetLineGrid_0099EE91(bool enabled, uint32_t color);
	virtual bool GetColumnGrid_0099EE91(bool *enabled, uint32_t *color);
	virtual bool SetColumnGrid_0099EE91(bool enabled, uint32_t color);
	virtual bool GetHighlightColor_0099EE91(uint32_t *a, uint32_t *b);
	virtual bool SetHighlightColor_0099EE91(uint32_t a, uint32_t b);
	virtual bool GetGutters_0099EE91(uint32_t *a, uint32_t *b, uint32_t *c);
	virtual bool SetGutters_0099EE91(uint32_t a, uint32_t b, uint32_t c);
	virtual cIGZFont *GetDefaultFont_0099EE91();
	virtual bool SetDefaultFont_0099EE91(cIGZFont *font);
	virtual bool GetParentDirectoryText_0099EE91(cIGZString *out);
	virtual bool SetParentDirectoryText_0099EE91(cIGZString *text);
	virtual bool GetOutlineUse_0099EE91();
	virtual bool SetOutlineUse_0099EE91(bool use);
	virtual uint32_t GetDriveListSize_0099EE91();
	virtual bool SetDriveListSize_0099EE91(uint32_t size);
	virtual uint32_t GetBackgroundColor_0099EE91();
	virtual bool SetBackgroundColor_0099EE91(uint32_t color);
	virtual cIGZBuffer *GetBackgroundImage_0099EE91();
	virtual bool SetBackgroundImage_0099EE91(cIGZBuffer *image);
	virtual bool GetBackgroundTransparent_0099EE91();
	virtual void SetBackgroundTransparent_0099EE91(bool transparent);
	virtual bool Slot88_0099EE91();
	virtual void FinalRelease_0099EE91();
	virtual bool GetSelectionInternal_0099EE91(cGZFileBrowserSelection_0099EE91 *out);
	virtual void Slot91_0099EE91();
	virtual void Slot92_0099EE91();
	virtual void Slot93_0099EE91();
	virtual void Slot94_0099EE91();
	virtual bool Slot95_0099EE91();
	virtual void Slot96_0099EE91();
	virtual void Slot97_0099EE91();
	virtual void Slot98_0099EE91();
	virtual bool Slot99_0099EE91();
	virtual bool Slot100(uint32_t a);
	virtual bool Slot101_0099EE91(uint32_t a);
	virtual bool Slot102_0099EE91(uint32_t a);
	virtual bool Slot103_0099EE91(uint32_t a);
	virtual void Slot104_0099EE91();
	virtual void Slot105_0099EE91();
	virtual bool LayoutControls_0099EE91();

protected:
	uint32_t *listStart;                   // +0xDC (start, finish, end of a vector freed with RZSTLFree)
	uint32_t *listFinish;                  // +0xE0
	uint32_t *listEnd;                     // +0xE4
	cIGZUnknown *controlE8[3];             // +0xE8
	cIGZWinBtn * buttonF4;   // +0xF4
	cIGZWinBtn * buttonF8;   // +0xF8
	cIGZUnknown *controlFC[3];             // +0xFC
	cIGZWinBtn * button108;  // +0x108
	cIGZWinBtn * button10C;  // +0x10C
	cIGZUnknown *control110[3];            // +0x110
	bool controlEnabled[13];            // +0x11C
	uint8_t pad129[3];
	uint32_t fileSortColumn;               // +0x12C
	uint32_t fileSortDirection;            // +0x130
	uint32_t directorySort;                // +0x134
	void *compareFn;                       // +0x138
	cFilterSetVector_0099EE91 filterSets;           // +0x13C (a vector of 12-byte entries)
	uint32_t vec148[3];                    // +0x148
	uint32_t currentFilterSet;             // +0x154
	uint32_t list158;                      // +0x158 (std::list)
	uint8_t byte15C;                       // +0x15C
	uint8_t pad15D[3];
	uint32_t dialogFlags;                  // +0x160
	uint32_t gutters[3];                   // +0x164
	cRZString currentDirectory;            // +0x170
	cRZString string184;                   // +0x184
	uint32_t selectionId;                  // +0x198
	uint32_t unknown19C;                   // +0x19C
	cRZString defaultSelection;            // +0x1A0
	cRZString parentDirectoryText;         // +0x1B4
	cRZString newDirectoryName;            // +0x1C8
	cFileListColumn_0099EE91 columns[6];            // +0x1DC
	uint32_t rowHeight;                    // +0x224
	uint32_t columnCount;                  // +0x228
	uint32_t unknown22C;                   // +0x22C
	uint32_t driveListSize;                // +0x230
	uint32_t unknown234;                   // +0x234
	cFileBrowserField_0099EE91 fields[4];           // +0x238 (name, type, ?, drive)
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
	uint32_t object320[2];                 // +0x320
	cRZString selection328;                // +0x328
	cRZString selection33C;                // +0x33C
	cRZString selection350;                // +0x350
};

// (the window manager's slot 9: posts a message by type; used by EndDialog_0099EE91)
class cIGZWinMgrPost_0099EE91 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void PostTyped_0099EE91(uint32_t type, cIGZWin *win, uint32_t data) = 0;   // slot 9
};

#pragma code_seg(".text$0099EE91")
void cGZWinFileBrowser_0099EE91::SetButtonBuffer(uint32_t index, cIGZBuffer *buffer)
{
	if (index < 4)
	{
		if (buffer != buttonBuffers[index])
		{
			if (buffer)
				buffer->AddRef();
			if (buttonBuffers[index])
				buttonBuffers[index]->Release();
			buttonBuffers[index] = buffer;
			if (index == 0)
			{
				if (button108)
					button108->SetBuffer(buffer);
			}
			else if (index == 1)
			{
				if (button10C)
					button10C->SetBuffer(buffer);
			}
			else if (index == 2)
			{
				if (buttonF4)
					buttonF4->SetBuffer(buffer);
			}
			else if (index == 3)
			{
				if (buttonF8)
					buttonF8->SetBuffer(buffer);
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
