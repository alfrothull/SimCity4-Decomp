// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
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

// ---- cGZWinFileBrowser_009A1163 (name from the Mac build symbols; interface ID
// 0x3AA52E64 = cIGZWinFileBrowser_009A1163): a file-chooser window. Like cGZWinBtn the
// interface is the FIRST base (cIGZWinFileBrowser_009A1163 at +0, cGZWin at +4, own
// members from +0xDC). cGZWin overrides are compiled with `this` at +4; the
// interface side is named after the Mac symbols where the code agrees with
// them (inferred), else numbered by vtable slot.

// (a cRZString seen from outside: vptr, then the std::string's start/finish)
struct cRZStringView_009A1163
{
	void *vptr;
	const char *start;
	const char *finish;
};

// (the interface's selection record, filled by slot 90)
struct cGZFileBrowserSelection_009A1163
{
	uint32_t a;
	uint32_t b;
	cIGZString *c;
	cIGZString *d;
	cIGZString *e;
};

// (a vector of 12-byte entries, seen by its start and finish)
struct cFilterSetVector_009A1163
{
	uint32_t start, finish, end;
	int32_t Count_009A1163() const { return ((int32_t)(finish - start)) / 12; }
};

// (one column of the file list: 12 bytes)
struct cFileListColumn_009A1163
{
	uint8_t visible;
	int32_t order;
	int32_t width;
};

// (the text settings of one field: 0x24 bytes; constructor 0x009A5BF2)
struct cFileBrowserField_009A1163
{
	cIGZFont *font;
	uint32_t colors[6];
	uint8_t flag;
	uint8_t alignment;
	uint8_t pad[6];
};

class __declspec(novtable) cIGZWinFileBrowser_009A1163 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;                                     // 3
	virtual void EndDialog_009A1163(uint32_t code) = 0;                           // 4
	virtual void SetFlagBits_009A1163(uint32_t flag) = 0;                         // 5
	virtual void SetFlagsAll_009A1163(uint32_t flags) = 0;                        // 6
	virtual void ClearFlagBits_009A1163(uint32_t flag) = 0;                       // 7
	virtual bool IsFlagBitSet_009A1163(uint32_t flag) = 0;                        // 8
	virtual uint32_t GetFlagBits_009A1163() = 0;                                  // 9
	virtual cIGZWin *GetChildControl_009A1163(uint32_t id) = 0;                   // 10
	virtual void EnableChildControl_009A1163(uint32_t id, bool enable) = 0;       // 11
	virtual void SetIconBuffer_009A1163(uint32_t index, cIGZBuffer *buffer) = 0;      // 12
	virtual void SetButtonBuffer_009A1163(uint32_t index, cIGZBuffer *buffer) = 0;    // 13
	virtual bool GetDirectoryTextA_009A1163(cIGZString *out) = 0;                 // 14 (same code as 16)
	virtual bool Slot15(cIGZString *path) = 0;                           // 15 (ChangeDirectory?)
	virtual bool GetDirectoryTextB_009A1163(cIGZString *out) = 0;                 // 16
	virtual bool SetCurrentDirectoryLocation_009A1163(cIGZString *path) = 0;      // 17
	virtual bool Slot18(cGZFileBrowserSelection_009A1163 *out) = 0;                                 // 18
	virtual bool Slot19(uint32_t a) = 0;                                 // 19
	virtual bool Slot20(uint32_t index, cIGZString *name, cIGZUnknown **object, uint32_t *value, uint32_t filterIndex) = 0;   // 20
	virtual bool Slot21(cIGZString *name, cIGZUnknown *object, uint32_t value, uint32_t filterIndex) = 0;   // 21
	virtual bool Slot22(cIGZString *name, uint32_t filterIndex) = 0;                     // 22
	virtual bool Slot23(cIGZString *name, uint32_t filterIndex) = 0;                     // 23
	virtual bool Slot24(uint32_t value, uint32_t filterIndex) = 0;                     // 24
	virtual bool Refresh_009A1163() = 0;                                          // 25
	virtual bool SetCurrentFilterSet_009A1163(uint32_t index) = 0;                // 26
	virtual bool GetDefaultSelection_009A1163(uint32_t *id, cIGZString *a, cIGZString *b) = 0;   // 27
	virtual bool SetDefaultSelection_009A1163(uint32_t id, cIGZString *a, cIGZString *b) = 0;    // 28
	virtual bool SetNewDirectoryName_009A1163(cIGZString *name) = 0;              // 29
	virtual void Slot30_009A1163() = 0;                                           // 30
	virtual bool Slot31(cIGZString *path) = 0;                                 // 31
	virtual void Slot32() = 0;                                           // 32
	virtual bool Slot33(cIGZString *path) = 0;                                 // 33
	virtual bool GetFileSort_009A1163(uint32_t *column, uint32_t *direction) = 0;      // 34
	virtual bool SetFileSort_009A1163(uint32_t column, uint32_t direction) = 0;        // 35
	virtual bool GetDirectorySort_009A1163(uint32_t *direction) = 0;              // 36
	virtual bool SetDirectorySort_009A1163(uint32_t direction) = 0;               // 37
	virtual bool GetFileListLayout3_009A1163(uint32_t *a, uint32_t *b, uint32_t *c) = 0;   // 38
	virtual bool GetFileListLayout2_009A1163(uint32_t *order, uint32_t *count) = 0;        // 39
	virtual bool SetFileListLayout3_009A1163(uint32_t a, uint32_t b, uint32_t c) = 0;      // 40
	virtual bool SetFileListLayout2_009A1163(uint32_t *order, uint32_t count) = 0;         // 41
	virtual cIGZFont *GetNameFieldFont_009A1163() = 0;                            // 42
	virtual uint32_t GetNameFieldColors_009A1163(int32_t index) = 0;              // 43
	virtual int32_t GetNameFieldAlignment_009A1163() = 0;                         // 44
	virtual bool SetNameFieldFont_009A1163(cIGZFont *font) = 0;                   // 45
	virtual bool SetNameFieldColors_009A1163(int32_t index, uint32_t color) = 0;  // 46
	virtual bool SetNameFieldAlignment_009A1163(int8_t alignment) = 0;            // 47
	virtual cIGZFont *GetTypeFieldFont_009A1163() = 0;                            // 48
	virtual uint32_t GetTypeFieldColors_009A1163(int32_t index) = 0;              // 49
	virtual int32_t GetTypeFieldAlignment_009A1163() = 0;                         // 50
	virtual bool SetTypeFieldFont_009A1163(cIGZFont *font) = 0;                   // 51
	virtual bool SetTypeFieldColors_009A1163(int32_t index, uint32_t color) = 0;  // 52
	virtual bool SetTypeFieldAlignment_009A1163(int8_t alignment) = 0;            // 53
	virtual cIGZFont *GetDriveFieldFont_009A1163() = 0;                           // 54
	virtual uint32_t GetDriveFieldColors_009A1163(int32_t index) = 0;             // 55
	virtual int32_t GetDriveFieldAlignment_009A1163() = 0;                        // 56
	virtual bool SetDriveFieldFont_009A1163(cIGZFont *font) = 0;                  // 57
	virtual bool SetDriveFieldColors_009A1163(int32_t index, uint32_t color) = 0; // 58
	virtual bool SetDriveFieldAlignment_009A1163(int8_t alignment) = 0;           // 59
	virtual uint32_t GetIconColumnWidth_009A1163() = 0;                           // 60
	virtual bool SetIconColumnWidth_009A1163(uint32_t width) = 0;                 // 61
	virtual uint32_t GetTypeColumnWidth_009A1163() = 0;                           // 62
	virtual bool SetTypeColumnWidth_009A1163(uint32_t width) = 0;                 // 63
	virtual uint32_t GetRowHeight_009A1163() = 0;                                 // 64
	virtual bool SetRowHeight_009A1163(uint32_t height) = 0;                      // 65
	virtual bool GetLineGrid_009A1163(bool *enabled, uint32_t *color) = 0;        // 66
	virtual bool SetLineGrid_009A1163(bool enabled, uint32_t color) = 0;          // 67
	virtual bool GetColumnGrid_009A1163(bool *enabled, uint32_t *color) = 0;      // 68
	virtual bool SetColumnGrid_009A1163(bool enabled, uint32_t color) = 0;        // 69
	virtual bool GetHighlightColor_009A1163(uint32_t *a, uint32_t *b) = 0;        // 70
	virtual bool SetHighlightColor_009A1163(uint32_t a, uint32_t b) = 0;          // 71
	virtual bool GetGutters_009A1163(uint32_t *a, uint32_t *b, uint32_t *c) = 0;  // 72
	virtual bool SetGutters_009A1163(uint32_t a, uint32_t b, uint32_t c) = 0;     // 73
	virtual cIGZFont *GetDefaultFont_009A1163() = 0;                              // 74
	virtual bool SetDefaultFont_009A1163(cIGZFont *font) = 0;                     // 75
	virtual bool GetParentDirectoryText_009A1163(cIGZString *out) = 0;            // 76
	virtual bool SetParentDirectoryText_009A1163(cIGZString *text) = 0;           // 77
	virtual bool GetOutlineUse_009A1163() = 0;                                    // 78
	virtual bool SetOutlineUse_009A1163(bool use) = 0;                            // 79
	virtual uint32_t GetDriveListSize_009A1163() = 0;                             // 80
	virtual bool SetDriveListSize_009A1163(uint32_t size) = 0;                    // 81
	virtual uint32_t GetBackgroundColor_009A1163() = 0;                           // 82
	virtual bool SetBackgroundColor_009A1163(uint32_t color) = 0;                 // 83
	virtual cIGZBuffer *GetBackgroundImage_009A1163() = 0;                        // 84
	virtual bool SetBackgroundImage_009A1163(cIGZBuffer *image) = 0;              // 85
	virtual bool GetBackgroundTransparent_009A1163() = 0;                         // 86
	virtual void SetBackgroundTransparent_009A1163(bool transparent) = 0;         // 87
	virtual bool Slot88_009A1163() = 0;                                           // 88 (thunk to GZPaint)
	virtual void FinalRelease_009A1163() = 0;                                     // 89
	virtual bool GetSelectionInternal_009A1163(cGZFileBrowserSelection_009A1163 *out) = 0; // 90
	virtual bool Slot91_009A1163() = 0;                                           // 91
	virtual void Slot92_009A1163() = 0;                                           // 92
	virtual bool Slot93_009A1163() = 0;                                           // 93
	virtual void Slot94_009A1163() = 0;                                           // 94
	virtual bool Slot95_009A1163() = 0;                                           // 95
	virtual void Slot96_009A1163() = 0;                                           // 96
	virtual void Slot97_009A1163() = 0;                                           // 97
	virtual void Slot98_009A1163() = 0;                                           // 98
	virtual bool Slot99_009A1163() = 0;                                           // 99
	virtual bool Slot100(uint32_t a) = 0;                                // 100
	virtual bool Slot101_009A1163(uint32_t a) = 0;                                // 101
	virtual bool Slot102_009A1163(uint32_t a) = 0;                                // 102
	virtual bool Slot103_009A1163(uint32_t a) = 0;                                // 103
	virtual bool Slot104_009A1163() = 0;                                          // 104
	virtual bool Slot105_009A1163() = 0;                                          // 105
	virtual bool LayoutControls_009A1163() = 0;                                   // 106
};

struct cAllocTemp_009A1163 { cAllocTemp_009A1163() {} };
void __cdecl RZSTLFree_009A1163(void *p);   // 0x0090CF63
struct cPtrVec_009A1163
{
	uint32_t *start, *finish, *end;
	cPtrVec_009A1163() : start(0), finish(0), end(0) {}
	~cPtrVec_009A1163() { if (start) RZSTLFree_009A1163(start); }
};
struct cControls_009A1163
{
	__forceinline cControls_009A1163() { p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0; p[7] = 0; p[8] = 0; p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; }
	cIGZUnknown *&operator[](int i) { return p[i]; }
	cIGZUnknown *p[13];
};
struct cGutters3_009A1163
{
	__forceinline cGutters3_009A1163() { v[0] = 0; v[1] = 0; v[2] = 0; }
	uint32_t &operator[](int i) { return v[i]; }
	uint32_t v[3];
};
struct cFilterSetVec2_009A1163 { cFilterSetVec2_009A1163() : start(0), finish(0), end(0) {} uint32_t start, finish, end; ~cFilterSetVec2_009A1163(); };   // 0x009965EE
struct cStr20_009A1163 { uint8_t d[0x14]; };
struct cVec148_009A1163 { cVec148_009A1163() : a(0), b(0), c(0) {} cStr20_009A1163 *a, *b, *c; ~cVec148_009A1163(); void Resize(uint32_t n);   /* 0x005C87A0 */ int32_t Count_009A1163() const { return b - a; } };
struct cDriveEntry_009A1163;
struct cList158_009A1163 { cList158_009A1163(const cAllocTemp_009A1163 &a = cAllocTemp_009A1163()); uint32_t a; ~cList158_009A1163(); void PushBack_009A1163(cDriveEntry_009A1163 *const &e);   /* 0x008F6E80 */ };   // ctor 0x0093F7EB
struct cBrowserStringM_009A1163
{
	cBrowserStringM_009A1163() { Construct(); }
	uint8_t data[0x14];
	void Construct();   // 0x00578390
};
struct cBrowserEntryB_009A1163
{
	cBrowserEntryB_009A1163();    // 0x009A1F3C
	~cBrowserEntryB_009A1163();   // 0x009A1F5B
	uint32_t a, b;
	cBrowserStringM_009A1163 s1, s2, s3;
};
struct cFileBrowserFieldM_009A1163
{
	cFileBrowserFieldM_009A1163();   // 0x009A5BF2
	cIGZFont *font;
	uint32_t colors[6];
	uint8_t flag;
	uint8_t alignment;
	uint8_t pad[6];
};
struct cBrowserEntryC_009A1163
{
	cBrowserEntryC_009A1163();    // 0x009A1F0F
	uint32_t a;
	cIGZUnknown *b;
	cBrowserStringM_009A1163 s1;   // +0x8
	void *Destroy(uint32_t flag);   // 0x009A2E07 (the scalar deleting destructor)
};
typedef unsigned int u32_009A1163;
struct cFSV2_009A1163 : std::vector<std::vector<u32_009A1163> >
{
	void Resize1_009A1163(size_t n);   // 0x009A5A8A
};
struct cU32Vec_009A1163 { u32_009A1163 *s, *f, *e; u32_009A1163 *Erase(u32_009A1163 *it); /* 0x008D3333 */ void PushBack_009A1163(const u32_009A1163 &x); /* 0x008FF785 (framework copy of vector<u32_009A1163>::push_back) */ };
class cGZWinFileBrowser_009A1163 : public cIGZWinFileBrowser_009A1163, public cGZWin
{
public:
	cGZWinFileBrowser_009A1163();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual uint32_t SetFlag(uint32_t flag, bool value);
	virtual bool GZPaint();
	virtual ~cGZWinFileBrowser_009A1163();
	virtual cIGZWin *AsIGZWin();
	virtual void EndDialog_009A1163(uint32_t code);
	virtual void SetFlagBits_009A1163(uint32_t flag);
	virtual void SetFlagsAll_009A1163(uint32_t flags);
	virtual void ClearFlagBits_009A1163(uint32_t flag);
	virtual bool IsFlagBitSet_009A1163(uint32_t flag);
	virtual uint32_t GetFlagBits_009A1163();
	virtual cIGZWin *GetChildControl_009A1163(uint32_t id);
	virtual void EnableChildControl_009A1163(uint32_t id, bool enable);
	virtual void SetIconBuffer_009A1163(uint32_t index, cIGZBuffer *buffer);
	virtual void SetButtonBuffer_009A1163(uint32_t index, cIGZBuffer *buffer);
	virtual bool GetDirectoryTextA_009A1163(cIGZString *out);
	virtual bool Slot15(cIGZString *path);
	virtual bool GetDirectoryTextB_009A1163(cIGZString *out);
	virtual bool SetCurrentDirectoryLocation_009A1163(cIGZString *path);
	virtual bool Slot18(cGZFileBrowserSelection_009A1163 *out);
	virtual bool Slot19(uint32_t a);
	virtual bool Slot20(uint32_t index, cIGZString *name, cIGZUnknown **object, uint32_t *value, uint32_t filterIndex);
	virtual bool Slot21(cIGZString *name, cIGZUnknown *object, uint32_t value, uint32_t filterIndex);
	virtual bool Slot22(cIGZString *name, uint32_t filterIndex);
	virtual bool Slot23(cIGZString *name, uint32_t filterIndex);
	virtual bool Slot24(uint32_t value, uint32_t filterIndex);
	virtual bool Refresh_009A1163();
	virtual bool SetCurrentFilterSet_009A1163(uint32_t index);
	virtual bool GetDefaultSelection_009A1163(uint32_t *id, cIGZString *a, cIGZString *b);
	virtual bool SetDefaultSelection_009A1163(uint32_t id, cIGZString *a, cIGZString *b);
	virtual bool SetNewDirectoryName_009A1163(cIGZString *name);
	virtual void Slot30_009A1163();
	virtual bool Slot31(cIGZString *path);
	virtual void Slot32();
	virtual bool Slot33(cIGZString *path);
	virtual bool GetFileSort_009A1163(uint32_t *column, uint32_t *direction);
	virtual bool SetFileSort_009A1163(uint32_t column, uint32_t direction);
	virtual bool GetDirectorySort_009A1163(uint32_t *direction);
	virtual bool SetDirectorySort_009A1163(uint32_t direction);
	virtual bool GetFileListLayout3_009A1163(uint32_t *a, uint32_t *b, uint32_t *c);
	virtual bool GetFileListLayout2_009A1163(uint32_t *order, uint32_t *count);
	virtual bool SetFileListLayout3_009A1163(uint32_t a, uint32_t b, uint32_t c);
	virtual bool SetFileListLayout2_009A1163(uint32_t *order, uint32_t count);
	virtual cIGZFont *GetNameFieldFont_009A1163();
	virtual uint32_t GetNameFieldColors_009A1163(int32_t index);
	virtual int32_t GetNameFieldAlignment_009A1163();
	virtual bool SetNameFieldFont_009A1163(cIGZFont *font);
	virtual bool SetNameFieldColors_009A1163(int32_t index, uint32_t color);
	virtual bool SetNameFieldAlignment_009A1163(int8_t alignment);
	virtual cIGZFont *GetTypeFieldFont_009A1163();
	virtual uint32_t GetTypeFieldColors_009A1163(int32_t index);
	virtual int32_t GetTypeFieldAlignment_009A1163();
	virtual bool SetTypeFieldFont_009A1163(cIGZFont *font);
	virtual bool SetTypeFieldColors_009A1163(int32_t index, uint32_t color);
	virtual bool SetTypeFieldAlignment_009A1163(int8_t alignment);
	virtual cIGZFont *GetDriveFieldFont_009A1163();
	virtual uint32_t GetDriveFieldColors_009A1163(int32_t index);
	virtual int32_t GetDriveFieldAlignment_009A1163();
	virtual bool SetDriveFieldFont_009A1163(cIGZFont *font);
	virtual bool SetDriveFieldColors_009A1163(int32_t index, uint32_t color);
	virtual bool SetDriveFieldAlignment_009A1163(int8_t alignment);
	virtual uint32_t GetIconColumnWidth_009A1163();
	virtual bool SetIconColumnWidth_009A1163(uint32_t width);
	virtual uint32_t GetTypeColumnWidth_009A1163();
	virtual bool SetTypeColumnWidth_009A1163(uint32_t width);
	virtual uint32_t GetRowHeight_009A1163();
	virtual bool SetRowHeight_009A1163(uint32_t height);
	virtual bool GetLineGrid_009A1163(bool *enabled, uint32_t *color);
	virtual bool SetLineGrid_009A1163(bool enabled, uint32_t color);
	virtual bool GetColumnGrid_009A1163(bool *enabled, uint32_t *color);
	virtual bool SetColumnGrid_009A1163(bool enabled, uint32_t color);
	virtual bool GetHighlightColor_009A1163(uint32_t *a, uint32_t *b);
	virtual bool SetHighlightColor_009A1163(uint32_t a, uint32_t b);
	virtual bool GetGutters_009A1163(uint32_t *a, uint32_t *b, uint32_t *c);
	virtual bool SetGutters_009A1163(uint32_t a, uint32_t b, uint32_t c);
	virtual cIGZFont *GetDefaultFont_009A1163();
	virtual bool SetDefaultFont_009A1163(cIGZFont *font);
	virtual bool GetParentDirectoryText_009A1163(cIGZString *out);
	virtual bool SetParentDirectoryText_009A1163(cIGZString *text);
	virtual bool GetOutlineUse_009A1163();
	virtual bool SetOutlineUse_009A1163(bool use);
	virtual uint32_t GetDriveListSize_009A1163();
	virtual bool SetDriveListSize_009A1163(uint32_t size);
	virtual uint32_t GetBackgroundColor_009A1163();
	virtual bool SetBackgroundColor_009A1163(uint32_t color);
	virtual cIGZBuffer *GetBackgroundImage_009A1163();
	virtual bool SetBackgroundImage_009A1163(cIGZBuffer *image);
	virtual bool GetBackgroundTransparent_009A1163();
	virtual void SetBackgroundTransparent_009A1163(bool transparent);
	virtual bool Slot88_009A1163();
	virtual void FinalRelease_009A1163();
	virtual bool GetSelectionInternal_009A1163(cGZFileBrowserSelection_009A1163 *out);
	virtual bool Slot91_009A1163();
	virtual void Slot92_009A1163();
	virtual bool Slot93_009A1163();
	virtual void Slot94_009A1163();
	virtual bool Slot95_009A1163();
	virtual void Slot96_009A1163();
	virtual void Slot97_009A1163();
	virtual void Slot98_009A1163();
	virtual bool Slot99_009A1163();
	virtual bool Slot100(uint32_t a);
	virtual bool Slot101_009A1163(uint32_t a);
	virtual bool Slot102_009A1163(uint32_t a);
	virtual bool Slot103_009A1163(uint32_t a);
	virtual bool Slot104_009A1163();
	virtual bool Slot105_009A1163();
	virtual bool LayoutControls_009A1163();
	bool ClearFilterSets_009A1163();   // 0x009A35F9
	void SelectFirstDrive_009A1163();   // 0x009A32AB
	bool GoToParentDirectory_009A1163();   // 0x009A2BC4
	bool ActivateEntry_009A1163(uint32_t index);   // 0x009A3447
	int32_t FindRowByText_009A1163(cRZString *text);   // 0x009A2CCF
	bool LoadIconSlot_009A1163(uint32_t index);   // 0x009A0EAD
	bool CreateDefaultImage(uint32_t index, cIGZUnknown **out);   // 0x009A1163
	bool MakeButtonImage_009A1163(cIGZBuffer **out);   // 0x009A0FEE
	void PaintIconPlaceholder_009A1163(uint32_t index, cIGZBuffer *surf, cRZRect *rect);   // 0x0099EF11

protected:
	cPtrVec_009A1163 entries;                       // +0xDC
	cControls_009A1163 controls;                    // +0xE8 .. +0x11C
	uint8_t controlEnabled[13];            // +0x11C
	uint8_t pad129[3];
	uint32_t fileSortColumn;               // +0x12C
	uint32_t fileSortDirection;            // +0x130
	uint32_t directorySort;                // +0x134
	void *compareFn;                       // +0x138
	cFilterSetVec2_009A1163 filterSets;             // +0x13C (a vector of 12-byte entries)
	cVec148_009A1163 vec148;                        // +0x148
	uint32_t currentFilterSet;             // +0x154
	cList158_009A1163 list158;                      // +0x158 (std::list)
	uint8_t byte15C;                       // +0x15C
	uint8_t pad15D[3];
	uint32_t dialogFlags;                  // +0x160
	uint32_t gutter0, gutter1, gutter2;    // +0x164
	cBrowserStringM_009A1163 currentDirectory;      // +0x170
	cBrowserStringM_009A1163 string184;             // +0x184
	uint32_t selectionId;                  // +0x198
	uint32_t unknown19C;                   // +0x19C
	cBrowserStringM_009A1163 defaultSelection;      // +0x1A0
	cRZString parentDirectoryText;         // +0x1B4
	cRZString newDirectoryName;            // +0x1C8
	cFileListColumn_009A1163 columns[6];            // +0x1DC
	uint32_t rowHeight;                    // +0x224
	uint32_t columnCount;                  // +0x228
	uint32_t unknown22C;                   // +0x22C
	uint32_t driveListSize;                // +0x230
	uint32_t unknown234;                   // +0x234
	cFileBrowserFieldM_009A1163 field0, field1, field2, field3;   // +0x238 (name, type, ?, drive)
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
	cBrowserEntryB_009A1163 selected;               // +0x320
};

// (the window manager's slot 9: posts a message by type; used by EndDialog_009A1163)
class cIGZWinMgrPost_009A1163 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void PostTyped_009A1163(uint32_t type, cIGZWin *win, uint32_t data) = 0;   // slot 9
};

// (controls: AsIGZWin sits at slot 3 for most, at slot 5 for the list controls)
class cIGZCtlA_009A1163 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};
class cIGZCtlB_009A1163 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZWin *AsIGZWin() = 0;   // slot 5
};
class cIGZCtlBtn_009A1163 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual bool SetBuffer_009A1163(cIGZBuffer *image) = 0;   // slot 17
};
class cIGZStringN_009A1163 : public cIGZUnknown
{
public:
	virtual void FromCharN_009A1163(const char *text, uint32_t length) = 0;   // slot 3
};

template <int N> struct Idx_009A1163 {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_009A1163<N>) = 0; };
template <> struct Fill<0> {};
struct cIGZProbe46_009A1163 : Fill<0xb8 / 4> { virtual void m46_009A1163() = 0; };
struct cIGZProbe30_009A1163 : Fill<0x78 / 4> { virtual uint32_t m30_009A1163() = 0; };
struct cIGZProbe5Win_009A1163 : Fill<0x14 / 4> { virtual cIGZUnknown *m5_009A1163() = 0; };
struct cIGZProbeA8_009A1163 : Fill<0xa8 / 4> { virtual void ma8_009A1163(uint32_t *a, uint32_t *b) = 0; };
struct cIGZProbe27_009A1163 : Fill<0x6c / 4> { virtual void m27_009A1163(cIGZString *s, uint32_t i) = 0; };
cIGZCOM *GZCOM();   // 0x0090DDF1
struct cIGZNameLookup_009A1163 : Fill<0x14 / 4> { virtual cIGZFont *FindFont_009A1163(uint32_t id) = 0; virtual void m6_009A1163() = 0; virtual void *Find(uint32_t id) = 0; };   // slots 5 and 7
struct cIGZSurfBlit_009A1163 : Fill<0x74 / 4> { virtual void BlitFrom_009A1163(void *src, cRZRect *srcRect, cRZRect *dstRect, uint32_t z) = 0; };   // slot 29
cIGZNameLookup_009A1163 *GetNameTable_009A1163();   // 0x00913C72

struct cIGZSurfFill_009A1163 : Fill<0x48 / 4> { virtual void FillRect2(uint32_t color, cRZRect *rect) = 0; };   // slot 18
struct cIGZSurfLine_009A1163 : Fill<0x70 / 4> { virtual void Line2_009A1163(int32_t x1, int32_t y1, int32_t x2, int32_t y2, uint32_t color, uint32_t z) = 0; };   // slot 28

struct cIGZSurfFill19_009A1163 : Fill<0x4c / 4> { virtual void FillRect4_009A1163(uint32_t color, int32_t x1, int32_t y1, int32_t x2, int32_t y2, uint32_t z) = 0; };   // slot 19
#define SURF (*reinterpret_cast<cIGZBuffer **>(out))
#define LN_009A1163(a, b, c, d, col) reinterpret_cast<cIGZSurfLine_009A1163 *>(SURF)->Line2_009A1163(a, b, c, d, col, 1)
#define FR_009A1163(col, a, b, c, d) reinterpret_cast<cIGZSurfFill19_009A1163 *>(SURF)->FillRect4_009A1163(col, a, b, c, d, 0)
#pragma code_seg(".text$009A1163")
bool cGZWinFileBrowser_009A1163::CreateDefaultImage(uint32_t index, cIGZUnknown **out)
{
    bool result = false;
    if (!GZCOM()->GetClassObject(0xC470D325, 0x20732180, (void **)out))
    {
        cIGZGraphicSystem *gs = RZGetGraphicSystem();
        if (gs)
        {
            gs->CreateBuffer(reinterpret_cast<cIGZBuffer **>(out));
        }
    }
    if (SURF)
    {
        if (SURF->Init(0x54, 0x16, cGZBufferColorType(3)))
        {
            uint32_t gray = MakeFillColor(0x7D, 0x7D, 0x7D);
            uint32_t light = MakeFillColor(0xAA, 0xAA, 0xAA);
            uint32_t key = MakeFillColor(0xFF, 0, 0xFF);
            uint32_t white = MakeFillColor(0xFF, 0xFF, 0xFF);
            uint32_t dark = MakeFillColor(0x64, 0x64, 0x64);
            cRZRect r(0, 0, 0x54, 0x16);
            if (SURF->Lock(0x8001))
            {
                reinterpret_cast<cIGZSurfFill_009A1163 *>(SURF)->FillRect2(key, &r);
                SURF->Unlock(0x8001);
            }
            SURF->SetTransparency(key);
            if (SURF->Lock(0x8004))
            {
                LN_009A1163(0x3F, 0, 0x3F, 0x14, white);
                LN_009A1163(0x40, 0, 0x52, 0, white);
                LN_009A1163(0x3F, 0x15, 0x53, 0x15, dark);
                LN_009A1163(0x53, 0, 0x53, 0x14, dark);
                SURF->Unlock(0x8004);
            }
            switch (index)
            {
                case 2:
                {
                    if (SURF->Lock(0x8001))
                    {
                        FR_009A1163(light, 4, 7, 0x11, 0x10);
                        SURF->Unlock(0x8001);
                    }
                    if (SURF->Lock(0x8004))
                    {
                        LN_009A1163(3, 6, 0x10, 6, gray);
                        LN_009A1163(3, 6, 3, 0x10, gray);
                        LN_009A1163(3, 0x10, 0x11, 0x10, gray);
                        LN_009A1163(0x11, 7, 0x11, 0x10, gray);
                        LN_009A1163(8, 8, 8, 0xD, gray);
                        LN_009A1163(9, 0xD, 0xD, 0xD, gray);
                        LN_009A1163(7, 9, 9, 9, gray);
                        LN_009A1163(6, 0xA, 0xA, 0xA, gray);
                        LN_009A1163(5, 5, 9, 5, light);
                        LN_009A1163(4, 5, 4, 6, gray);
                        LN_009A1163(0xA, 5, 0xA, 6, gray);
                        LN_009A1163(5, 4, 9, 4, gray);
                        SURF->Unlock(0x8004);
                    }
                    uint32_t black = MakeFillColor(0, 0, 0);
                    uint32_t yellow = MakeFillColor(0xFF, 0xF8, 0x90);
                    int32_t x = 4;
                    for (int n = 4; n; --n)
                    {
                        x += 0x15;
                        if (SURF->Lock(0x8001))
                        {
                            FR_009A1163(yellow, x, 7, x + 0xD, 0x10);
                            SURF->Unlock(0x8001);
                        }
                        if (SURF->Lock(0x8004))
                        {
                            LN_009A1163(x - 1, 6, x + 0xC, 6, black);
                            LN_009A1163(x - 1, 6, x - 1, 0x10, black);
                            LN_009A1163(x - 1, 0x10, x + 0xD, 0x10, black);
                            LN_009A1163(x + 0xD, 7, x + 0xD, 0x10, black);
                            LN_009A1163(x + 4, 8, x + 4, 0xD, black);
                            LN_009A1163(x + 5, 0xD, x + 9, 0xD, black);
                            LN_009A1163(x + 3, 9, x + 5, 9, black);
                            LN_009A1163(x + 2, 0xA, x + 6, 0xA, black);
                            LN_009A1163(x + 1, 5, x + 5, 5, yellow);
                            LN_009A1163(x, 5, x, 6, black);
                            LN_009A1163(x + 6, 5, x + 6, 6, black);
                            LN_009A1163(x + 1, 4, x + 5, 4, black);
                            SURF->Unlock(0x8004);
                        }
                    }
                }
                break;
                case 3:
                {
                    if (SURF->Lock(0x8001))
                    {
                        FR_009A1163(light, 4, 9, 0xE, 0x10);
                        SURF->Unlock(0x8001);
                    }
                    if (SURF->Lock(0x8004))
                    {
                        LN_009A1163(3, 8, 0xD, 8, gray);
                        LN_009A1163(3, 9, 3, 0x10, gray);
                        LN_009A1163(4, 0x10, 0xE, 0x10, gray);
                        LN_009A1163(0xE, 9, 0xE, 0xF, gray);
                        LN_009A1163(5, 7, 8, 7, light);
                        LN_009A1163(4, 7, 4, 8, gray);
                        LN_009A1163(5, 6, 8, 6, gray);
                        LN_009A1163(9, 7, 9, 8, gray);
                        LN_009A1163(0xD, 7, 0xB, 5, gray);
                        LN_009A1163(0xE, 6, 0xE, 6, gray);
                        LN_009A1163(0xE, 4, 0xE, 4, gray);
                        LN_009A1163(0xE, 2, 0xE, 2, gray);
                        LN_009A1163(0xF, 7, 0x11, 5, gray);
                        LN_009A1163(0x10, 8, 0x10, 8, gray);
                        LN_009A1163(0x12, 8, 0x12, 8, gray);
                        LN_009A1163(0xF, 9, 0x11, 0xB, gray);
                        SURF->Unlock(0x8004);
                    }
                    uint32_t black = MakeFillColor(0, 0, 0);
                    uint32_t yellow = MakeFillColor(0xFF, 0xF8, 0x90);
                    int32_t x = 3;
                    for (int n = 4; n; n--)
                    {
                        x += 0x15;
                        if (SURF->Lock(0x8001))
                        {
                            FR_009A1163(yellow, x + 1, 9, x + 0xB, 0x10);
                            SURF->Unlock(0x8001);
                        }
                        if (SURF->Lock(0x8004))
                        {
                            LN_009A1163(x, 8, x + 0xA, 8, black);
                            LN_009A1163(x, 9, x, 0x10, black);
                            LN_009A1163(x + 1, 0x10, x + 0xB, 0x10, black);
                            LN_009A1163(x + 0xB, 9, x + 0xB, 0xF, black);
                            LN_009A1163(x + 2, 7, x + 5, 7, yellow);
                            LN_009A1163(x + 1, 7, x + 1, 8, black);
                            LN_009A1163(x + 2, 6, x + 5, 6, black);
                            LN_009A1163(x + 6, 7, x + 6, 8, black);
                            LN_009A1163(x + 0xA, 7, x + 8, 5, black);
                            LN_009A1163(x + 0xB, 6, x + 0xB, 6, black);
                            LN_009A1163(x + 0xB, 4, x + 0xB, 4, black);
                            LN_009A1163(x + 0xB, 2, x + 0xB, 2, black);
                            LN_009A1163(x + 0xC, 7, x + 0xE, 5, black);
                            LN_009A1163(x + 0xD, 8, x + 0xD, 8, black);
                            LN_009A1163(x + 0xF, 8, x + 0xF, 8, black);
                            LN_009A1163(x + 0xC, 9, x + 0xE, 0xB, black);
                            SURF->Unlock(0x8004);
                        }
                    }
                }
                break;
            }
            result = true;
        }
        else
        {
            SURF->Release();
            SURF = 0;
        }
    }
    return result;
}
#pragma code_seg()

// submitted: ploppable-llama; model claude-opus-5-5
