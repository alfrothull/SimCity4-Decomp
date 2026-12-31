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
	virtual bool Slot18(uint32_t a) = 0;                                 // 18
	virtual bool Slot19(uint32_t a) = 0;                                 // 19
	virtual bool Slot20(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) = 0;   // 20
	virtual bool Slot21(uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;   // 21
	virtual bool Slot22(uint32_t a, uint32_t b) = 0;                     // 22
	virtual bool Slot23(uint32_t a, uint32_t b) = 0;                     // 23
	virtual bool Slot24(uint32_t a, uint32_t b) = 0;                     // 24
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
	virtual void Slot91() = 0;                                           // 91
	virtual void Slot92() = 0;                                           // 92
	virtual void Slot93() = 0;                                           // 93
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
	virtual void Slot104() = 0;                                          // 104
	virtual void Slot105() = 0;                                          // 105
	virtual bool LayoutControls() = 0;                                   // 106
};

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
	virtual bool Slot18(uint32_t a);
	virtual bool Slot19(uint32_t a);
	virtual bool Slot20(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);
	virtual bool Slot21(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
	virtual bool Slot22(uint32_t a, uint32_t b);
	virtual bool Slot23(uint32_t a, uint32_t b);
	virtual bool Slot24(uint32_t a, uint32_t b);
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
	virtual void Slot91();
	virtual void Slot92();
	virtual void Slot93();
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
	virtual void Slot104();
	virtual void Slot105();
	virtual bool LayoutControls();

protected:
	uint32_t *listStart;                   // +0xDC (start, finish, end of a vector freed with RZSTLFree)
	uint32_t *listFinish;                  // +0xE0
	uint32_t *listEnd;                     // +0xE4
	cIGZUnknown *controls[13];             // +0xE8 .. +0x11C
	bool controlEnabled[13];            // +0x11C
	uint8_t pad129[3];
	uint32_t fileSortColumn;               // +0x12C
	uint32_t fileSortDirection;            // +0x130
	uint32_t directorySort;                // +0x134
	void *compareFn;                       // +0x138
	cFilterSetVector filterSets;           // +0x13C (a vector of 12-byte entries)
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
	cFileListColumn columns[6];            // +0x1DC
	uint32_t rowHeight;                    // +0x224
	uint32_t columnCount;                  // +0x228
	uint32_t unknown22C;                   // +0x22C
	uint32_t driveListSize;                // +0x230
	uint32_t unknown234;                   // +0x234
	cFileBrowserField fields[4];           // +0x238 (name, type, ?, drive)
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

__forceinline void ReleaseSlot171(cIGZUnknown **pp)
{
	if (*pp)
	{
		(*pp)->Release();
		*pp = NULL;
	}
}

#pragma code_seg(".text$0099EC98")
bool cGZWinFileBrowser::Shutdown()
{
	Slot104();
	Slot105();
	LayoutControls();
	ReleaseSlot171(&controls[0]);
	ReleaseSlot171(&controls[1]);
	ReleaseSlot171(&controls[2]);
	ReleaseSlot171(&controls[3]);
	ReleaseSlot171(&controls[4]);
	ReleaseSlot171(&controls[5]);
	ReleaseSlot171(&controls[6]);
	ReleaseSlot171(&controls[7]);
	ReleaseSlot171(&controls[8]);
	ReleaseSlot171(&controls[9]);
	ReleaseSlot171(&controls[10]);
	ReleaseSlot171(&controls[11]);
	ReleaseSlot171(&controls[12]);
	ReleaseSlot171((cIGZUnknown **)&defaultFont);
	for (int i = 0; i < 7; i++)
		ReleaseSlot171((cIGZUnknown **)&iconBuffers[i]);
	for (int i = 0; i < 4; i++)
		ReleaseSlot171((cIGZUnknown **)&buttonBuffers[i]);
	ReleaseSlot171((cIGZUnknown **)&bgImage);
	ReleaseSlot171((cIGZUnknown **)&fields[0].font);
	ReleaseSlot171((cIGZUnknown **)&fields[1].font);
	ReleaseSlot171((cIGZUnknown **)&fields[3].font);
	return cGZWin::Shutdown();
}
#pragma code_seg()

#pragma code_seg(".text$0099FDE6")
void cGZWinFileBrowser::EnableChildControl(uint32_t id, bool enable)
{
	id -= 0xBAA55D50;
	if (id < 13 && controlEnabled[id] != enable)
	{
		controlEnabled[id] = enable;
		if (!enable)
		{
			switch (id)
			{
			case 0:
				if (controls[0])
				{
					ChildRemove(static_cast<cIGZCtlB *>(controls[0])->AsIGZWin());
					controls[0]->Release();
					controls[0] = NULL;
				}
				break;
			case 2:
				if (controls[2])
				{
					ChildRemove(static_cast<cIGZCtlA *>(controls[2])->AsIGZWin());
					controls[2]->Release();
					controls[2] = NULL;
				}
				break;
			case 3:
				if (controls[3])
				{
					ChildRemove(static_cast<cIGZCtlA *>(controls[3])->AsIGZWin());
					controls[3]->Release();
					controls[3] = NULL;
				}
				break;
			case 4:
				if (controls[4])
				{
					ChildRemove(static_cast<cIGZCtlA *>(controls[4])->AsIGZWin());
					controls[4]->Release();
					controls[4] = NULL;
				}
				break;
			case 6:
				if (controls[6])
				{
					ChildRemove(static_cast<cIGZCtlB *>(controls[6])->AsIGZWin());
					controls[6]->Release();
					controls[6] = NULL;
				}
				break;
			case 7:
				if (controls[7])
				{
					ChildRemove(static_cast<cIGZCtlA *>(controls[7])->AsIGZWin());
					controls[7]->Release();
					controls[7] = NULL;
				}
				break;
			case 8:
				if (controls[8])
				{
					ChildRemove(static_cast<cIGZCtlA *>(controls[8])->AsIGZWin());
					controls[8]->Release();
					controls[8] = NULL;
				}
				break;
			case 9:
				if (controls[9])
				{
					ChildRemove(static_cast<cIGZCtlA *>(controls[9])->AsIGZWin());
					controls[9]->Release();
					controls[9] = NULL;
				}
				break;
			case 10:
				if (controls[10])
				{
					ChildRemove(static_cast<cIGZCtlA *>(controls[10])->AsIGZWin());
					controls[10]->Release();
					controls[10] = NULL;
				}
				break;
			case 11:
				if (controls[11])
				{
					ChildRemove(static_cast<cIGZCtlA *>(controls[11])->AsIGZWin());
					controls[11]->Release();
					controls[11] = NULL;
				}
				break;
			case 12:
				if (controls[12])
				{
					ChildRemove(static_cast<cIGZCtlA *>(controls[12])->AsIGZWin());
					controls[12]->Release();
					controls[12] = NULL;
				}
				break;
			}
		}
	}
}
#pragma code_seg()
