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

// ---- cGZWinFileBrowser_009A330C (name from the Mac build symbols; interface ID
// 0x3AA52E64 = cIGZWinFileBrowser_009A330C): a file-chooser window. Like cGZWinBtn the
// interface is the FIRST base (cIGZWinFileBrowser_009A330C at +0, cGZWin at +4, own
// members from +0xDC). cGZWin overrides are compiled with `this` at +4; the
// interface side is named after the Mac symbols where the code agrees with
// them (inferred), else numbered by vtable slot.

// (a cRZString seen from outside: vptr, then the std::string's start/finish)
struct cRZStringView_009A330C
{
	void *vptr;
	const char *start;
	const char *finish;
};

// (the interface's selection record, filled by slot 90)
struct cGZFileBrowserSelection_009A330C
{
	uint32_t a;
	uint32_t b;
	cIGZString *c;
	cIGZString *d;
	cIGZString *e;
};

// (a vector of 12-byte entries, seen by its start and finish)
struct cFilterSetVector_009A330C
{
	uint32_t start, finish, end;
	int32_t Count_009A330C() const { return ((int32_t)(finish - start)) / 12; }
};

// (one column of the file list: 12 bytes)
struct cFileListColumn_009A330C
{
	uint8_t visible;
	int32_t order;
	int32_t width;
};

// (the text settings of one field: 0x24 bytes; constructor 0x009A5BF2)
struct cFileBrowserField_009A330C
{
	cIGZFont *font;
	uint32_t colors[6];
	uint8_t flag;
	uint8_t alignment;
	uint8_t pad[6];
};

class __declspec(novtable) cIGZWinFileBrowser_009A330C : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;                                     // 3
	virtual void EndDialog_009A330C(uint32_t code) = 0;                           // 4
	virtual void SetFlagBits_009A330C(uint32_t flag) = 0;                         // 5
	virtual void SetFlagsAll_009A330C(uint32_t flags) = 0;                        // 6
	virtual void ClearFlagBits_009A330C(uint32_t flag) = 0;                       // 7
	virtual bool IsFlagBitSet_009A330C(uint32_t flag) = 0;                        // 8
	virtual uint32_t GetFlagBits_009A330C() = 0;                                  // 9
	virtual cIGZWin *GetChildControl_009A330C(uint32_t id) = 0;                   // 10
	virtual void EnableChildControl_009A330C(uint32_t id, bool enable) = 0;       // 11
	virtual void SetIconBuffer_009A330C(uint32_t index, cIGZBuffer *buffer) = 0;      // 12
	virtual void SetButtonBuffer_009A330C(uint32_t index, cIGZBuffer *buffer) = 0;    // 13
	virtual bool GetDirectoryTextA_009A330C(cIGZString *out) = 0;                 // 14 (same code as 16)
	virtual bool Slot15(cIGZString *path) = 0;                           // 15 (ChangeDirectory?)
	virtual bool GetDirectoryTextB_009A330C(cIGZString *out) = 0;                 // 16
	virtual bool SetCurrentDirectoryLocation_009A330C(cIGZString *path) = 0;      // 17
	virtual bool Slot18(cGZFileBrowserSelection_009A330C *out) = 0;                                 // 18
	virtual bool Slot19(uint32_t a) = 0;                                 // 19
	virtual bool Slot20(uint32_t index, cIGZString *name, cIGZUnknown **object, uint32_t *value, uint32_t filterIndex) = 0;   // 20
	virtual bool Slot21(cIGZString *name, cIGZUnknown *object, uint32_t value, uint32_t filterIndex) = 0;   // 21
	virtual bool Slot22(cIGZString *name, uint32_t filterIndex) = 0;                     // 22
	virtual bool Slot23(cIGZString *name, uint32_t filterIndex) = 0;                     // 23
	virtual bool Slot24(uint32_t value, uint32_t filterIndex) = 0;                     // 24
	virtual bool Refresh_009A330C() = 0;                                          // 25
	virtual bool SetCurrentFilterSet_009A330C(uint32_t index) = 0;                // 26
	virtual bool GetDefaultSelection_009A330C(uint32_t *id, cIGZString *a, cIGZString *b) = 0;   // 27
	virtual bool SetDefaultSelection_009A330C(uint32_t id, cIGZString *a, cIGZString *b) = 0;    // 28
	virtual bool SetNewDirectoryName_009A330C(cIGZString *name) = 0;              // 29
	virtual void Slot30_009A330C() = 0;                                           // 30
	virtual bool Slot31(cIGZString *path) = 0;                                 // 31
	virtual void Slot32() = 0;                                           // 32
	virtual bool Slot33(cIGZString *path) = 0;                                 // 33
	virtual bool GetFileSort_009A330C(uint32_t *column, uint32_t *direction) = 0;      // 34
	virtual bool SetFileSort_009A330C(uint32_t column, uint32_t direction) = 0;        // 35
	virtual bool GetDirectorySort_009A330C(uint32_t *direction) = 0;              // 36
	virtual bool SetDirectorySort_009A330C(uint32_t direction) = 0;               // 37
	virtual bool GetFileListLayout3_009A330C(uint32_t *a, uint32_t *b, uint32_t *c) = 0;   // 38
	virtual bool GetFileListLayout2_009A330C(uint32_t *order, uint32_t *count) = 0;        // 39
	virtual bool SetFileListLayout3_009A330C(uint32_t a, uint32_t b, uint32_t c) = 0;      // 40
	virtual bool SetFileListLayout2_009A330C(uint32_t *order, uint32_t count) = 0;         // 41
	virtual cIGZFont *GetNameFieldFont_009A330C() = 0;                            // 42
	virtual uint32_t GetNameFieldColors_009A330C(int32_t index) = 0;              // 43
	virtual int32_t GetNameFieldAlignment_009A330C() = 0;                         // 44
	virtual bool SetNameFieldFont_009A330C(cIGZFont *font) = 0;                   // 45
	virtual bool SetNameFieldColors_009A330C(int32_t index, uint32_t color) = 0;  // 46
	virtual bool SetNameFieldAlignment_009A330C(int8_t alignment) = 0;            // 47
	virtual cIGZFont *GetTypeFieldFont_009A330C() = 0;                            // 48
	virtual uint32_t GetTypeFieldColors_009A330C(int32_t index) = 0;              // 49
	virtual int32_t GetTypeFieldAlignment_009A330C() = 0;                         // 50
	virtual bool SetTypeFieldFont_009A330C(cIGZFont *font) = 0;                   // 51
	virtual bool SetTypeFieldColors_009A330C(int32_t index, uint32_t color) = 0;  // 52
	virtual bool SetTypeFieldAlignment_009A330C(int8_t alignment) = 0;            // 53
	virtual cIGZFont *GetDriveFieldFont_009A330C() = 0;                           // 54
	virtual uint32_t GetDriveFieldColors_009A330C(int32_t index) = 0;             // 55
	virtual int32_t GetDriveFieldAlignment_009A330C() = 0;                        // 56
	virtual bool SetDriveFieldFont_009A330C(cIGZFont *font) = 0;                  // 57
	virtual bool SetDriveFieldColors_009A330C(int32_t index, uint32_t color) = 0; // 58
	virtual bool SetDriveFieldAlignment_009A330C(int8_t alignment) = 0;           // 59
	virtual uint32_t GetIconColumnWidth_009A330C() = 0;                           // 60
	virtual bool SetIconColumnWidth_009A330C(uint32_t width) = 0;                 // 61
	virtual uint32_t GetTypeColumnWidth_009A330C() = 0;                           // 62
	virtual bool SetTypeColumnWidth_009A330C(uint32_t width) = 0;                 // 63
	virtual uint32_t GetRowHeight_009A330C() = 0;                                 // 64
	virtual bool SetRowHeight_009A330C(uint32_t height) = 0;                      // 65
	virtual bool GetLineGrid_009A330C(bool *enabled, uint32_t *color) = 0;        // 66
	virtual bool SetLineGrid_009A330C(bool enabled, uint32_t color) = 0;          // 67
	virtual bool GetColumnGrid_009A330C(bool *enabled, uint32_t *color) = 0;      // 68
	virtual bool SetColumnGrid_009A330C(bool enabled, uint32_t color) = 0;        // 69
	virtual bool GetHighlightColor_009A330C(uint32_t *a, uint32_t *b) = 0;        // 70
	virtual bool SetHighlightColor_009A330C(uint32_t a, uint32_t b) = 0;          // 71
	virtual bool GetGutters_009A330C(uint32_t *a, uint32_t *b, uint32_t *c) = 0;  // 72
	virtual bool SetGutters_009A330C(uint32_t a, uint32_t b, uint32_t c) = 0;     // 73
	virtual cIGZFont *GetDefaultFont_009A330C() = 0;                              // 74
	virtual bool SetDefaultFont_009A330C(cIGZFont *font) = 0;                     // 75
	virtual bool GetParentDirectoryText_009A330C(cIGZString *out) = 0;            // 76
	virtual bool SetParentDirectoryText_009A330C(cIGZString *text) = 0;           // 77
	virtual bool GetOutlineUse_009A330C() = 0;                                    // 78
	virtual bool SetOutlineUse_009A330C(bool use) = 0;                            // 79
	virtual uint32_t GetDriveListSize_009A330C() = 0;                             // 80
	virtual bool SetDriveListSize_009A330C(uint32_t size) = 0;                    // 81
	virtual uint32_t GetBackgroundColor_009A330C() = 0;                           // 82
	virtual bool SetBackgroundColor_009A330C(uint32_t color) = 0;                 // 83
	virtual cIGZBuffer *GetBackgroundImage_009A330C() = 0;                        // 84
	virtual bool SetBackgroundImage_009A330C(cIGZBuffer *image) = 0;              // 85
	virtual bool GetBackgroundTransparent_009A330C() = 0;                         // 86
	virtual void SetBackgroundTransparent_009A330C(bool transparent) = 0;         // 87
	virtual bool Slot88_009A330C() = 0;                                           // 88 (thunk to GZPaint)
	virtual void FinalRelease_009A330C() = 0;                                     // 89
	virtual bool GetSelectionInternal_009A330C(cGZFileBrowserSelection_009A330C *out) = 0; // 90
	virtual void Slot91_009A330C() = 0;                                           // 91
	virtual void Slot92_009A330C() = 0;                                           // 92
	virtual bool Slot93() = 0;                                           // 93
	virtual void Slot94_009A330C() = 0;                                           // 94
	virtual bool Slot95_009A330C() = 0;                                           // 95
	virtual void Slot96_009A330C() = 0;                                           // 96
	virtual void Slot97_009A330C() = 0;                                           // 97
	virtual void Slot98_009A330C() = 0;                                           // 98
	virtual bool Slot99_009A330C() = 0;                                           // 99
	virtual bool Slot100(uint32_t a) = 0;                                // 100
	virtual bool Slot101_009A330C(uint32_t a) = 0;                                // 101
	virtual bool Slot102_009A330C(uint32_t a) = 0;                                // 102
	virtual bool Slot103_009A330C(uint32_t a) = 0;                                // 103
	virtual bool Slot104_009A330C() = 0;                                          // 104
	virtual bool Slot105_009A330C() = 0;                                          // 105
	virtual bool LayoutControls_009A330C() = 0;                                   // 106
};

struct cAllocTemp_009A330C { cAllocTemp_009A330C() {} };
void __cdecl RZSTLFree_009A330C(void *p);   // 0x0090CF63
struct cPtrVec_009A330C
{
	uint32_t *start, *finish, *end;
	cPtrVec_009A330C() : start(0), finish(0), end(0) {}
	~cPtrVec_009A330C() { if (start) RZSTLFree_009A330C(start); }
};
struct cControls_009A330C
{
	__forceinline cControls_009A330C() { p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0; p[7] = 0; p[8] = 0; p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; }
	cIGZUnknown *&operator[](int i) { return p[i]; }
	cIGZUnknown *p[13];
};
struct cGutters3_009A330C
{
	__forceinline cGutters3_009A330C() { v[0] = 0; v[1] = 0; v[2] = 0; }
	uint32_t &operator[](int i) { return v[i]; }
	uint32_t v[3];
};
struct cFilterSetVec2_009A330C { cFilterSetVec2_009A330C() : start(0), finish(0), end(0) {} uint32_t start, finish, end; ~cFilterSetVec2_009A330C(); };   // 0x009965EE
struct cStr20_009A330C { uint8_t d[0x14]; };
struct cVec148_009A330C { cVec148_009A330C() : a(0), b(0), c(0) {} cStr20_009A330C *a, *b, *c; ~cVec148_009A330C(); void Resize(uint32_t n);   /* 0x005C87A0 */ int32_t Count_009A330C() const { return b - a; } };
struct cDriveEntry_009A330C;
struct cList158_009A330C { cList158_009A330C(const cAllocTemp_009A330C &a = cAllocTemp_009A330C()); uint32_t a; ~cList158_009A330C(); void PushBack_009A330C(cDriveEntry_009A330C *const &e);   /* 0x008F6E80 */ };   // ctor 0x0093F7EB
struct cBrowserStringM_009A330C
{
	cBrowserStringM_009A330C() { Construct(); }
	uint8_t data[0x14];
	void Construct();   // 0x00578390
};
struct cBrowserEntryB_009A330C
{
	cBrowserEntryB_009A330C();    // 0x009A1F3C
	~cBrowserEntryB_009A330C();   // 0x009A1F5B
	uint32_t a, b;
	cBrowserStringM_009A330C s1, s2, s3;
};
struct cFileBrowserFieldM_009A330C
{
	cFileBrowserFieldM_009A330C();   // 0x009A5BF2
	cIGZFont *font;
	uint32_t colors[6];
	uint8_t flag;
	uint8_t alignment;
	uint8_t pad[6];
};
struct cBrowserEntryC_009A330C
{
	cBrowserEntryC_009A330C();    // 0x009A1F0F
	uint32_t a;
	cIGZUnknown *b;
	cBrowserStringM_009A330C s1;   // +0x8
	void *Destroy(uint32_t flag);   // 0x009A2E07 (the scalar deleting destructor)
};
typedef unsigned int u32_009A330C;
struct cFSV2_009A330C : std::vector<std::vector<u32_009A330C> >
{
	void Resize1_009A330C(size_t n);   // 0x009A5A8A
};
struct cU32Vec_009A330C { u32_009A330C *s, *f, *e; u32_009A330C *Erase(u32_009A330C *it); /* 0x008D3333 */ void PushBack_009A330C(const u32_009A330C &x); /* 0x008FF785 (framework copy of vector<u32_009A330C>::push_back) */ };
class cGZWinFileBrowser_009A330C : public cIGZWinFileBrowser_009A330C, public cGZWin
{
public:
	cGZWinFileBrowser_009A330C();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual uint32_t SetFlag(uint32_t flag, bool value);
	virtual bool GZPaint();
	virtual ~cGZWinFileBrowser_009A330C();
	virtual cIGZWin *AsIGZWin();
	virtual void EndDialog_009A330C(uint32_t code);
	virtual void SetFlagBits_009A330C(uint32_t flag);
	virtual void SetFlagsAll_009A330C(uint32_t flags);
	virtual void ClearFlagBits_009A330C(uint32_t flag);
	virtual bool IsFlagBitSet_009A330C(uint32_t flag);
	virtual uint32_t GetFlagBits_009A330C();
	virtual cIGZWin *GetChildControl_009A330C(uint32_t id);
	virtual void EnableChildControl_009A330C(uint32_t id, bool enable);
	virtual void SetIconBuffer_009A330C(uint32_t index, cIGZBuffer *buffer);
	virtual void SetButtonBuffer_009A330C(uint32_t index, cIGZBuffer *buffer);
	virtual bool GetDirectoryTextA_009A330C(cIGZString *out);
	virtual bool Slot15(cIGZString *path);
	virtual bool GetDirectoryTextB_009A330C(cIGZString *out);
	virtual bool SetCurrentDirectoryLocation_009A330C(cIGZString *path);
	virtual bool Slot18(cGZFileBrowserSelection_009A330C *out);
	virtual bool Slot19(uint32_t a);
	virtual bool Slot20(uint32_t index, cIGZString *name, cIGZUnknown **object, uint32_t *value, uint32_t filterIndex);
	virtual bool Slot21(cIGZString *name, cIGZUnknown *object, uint32_t value, uint32_t filterIndex);
	virtual bool Slot22(cIGZString *name, uint32_t filterIndex);
	virtual bool Slot23(cIGZString *name, uint32_t filterIndex);
	virtual bool Slot24(uint32_t value, uint32_t filterIndex);
	virtual bool Refresh_009A330C();
	virtual bool SetCurrentFilterSet_009A330C(uint32_t index);
	virtual bool GetDefaultSelection_009A330C(uint32_t *id, cIGZString *a, cIGZString *b);
	virtual bool SetDefaultSelection_009A330C(uint32_t id, cIGZString *a, cIGZString *b);
	virtual bool SetNewDirectoryName_009A330C(cIGZString *name);
	virtual void Slot30_009A330C();
	virtual bool Slot31(cIGZString *path);
	virtual void Slot32();
	virtual bool Slot33(cIGZString *path);
	virtual bool GetFileSort_009A330C(uint32_t *column, uint32_t *direction);
	virtual bool SetFileSort_009A330C(uint32_t column, uint32_t direction);
	virtual bool GetDirectorySort_009A330C(uint32_t *direction);
	virtual bool SetDirectorySort_009A330C(uint32_t direction);
	virtual bool GetFileListLayout3_009A330C(uint32_t *a, uint32_t *b, uint32_t *c);
	virtual bool GetFileListLayout2_009A330C(uint32_t *order, uint32_t *count);
	virtual bool SetFileListLayout3_009A330C(uint32_t a, uint32_t b, uint32_t c);
	virtual bool SetFileListLayout2_009A330C(uint32_t *order, uint32_t count);
	virtual cIGZFont *GetNameFieldFont_009A330C();
	virtual uint32_t GetNameFieldColors_009A330C(int32_t index);
	virtual int32_t GetNameFieldAlignment_009A330C();
	virtual bool SetNameFieldFont_009A330C(cIGZFont *font);
	virtual bool SetNameFieldColors_009A330C(int32_t index, uint32_t color);
	virtual bool SetNameFieldAlignment_009A330C(int8_t alignment);
	virtual cIGZFont *GetTypeFieldFont_009A330C();
	virtual uint32_t GetTypeFieldColors_009A330C(int32_t index);
	virtual int32_t GetTypeFieldAlignment_009A330C();
	virtual bool SetTypeFieldFont_009A330C(cIGZFont *font);
	virtual bool SetTypeFieldColors_009A330C(int32_t index, uint32_t color);
	virtual bool SetTypeFieldAlignment_009A330C(int8_t alignment);
	virtual cIGZFont *GetDriveFieldFont_009A330C();
	virtual uint32_t GetDriveFieldColors_009A330C(int32_t index);
	virtual int32_t GetDriveFieldAlignment_009A330C();
	virtual bool SetDriveFieldFont_009A330C(cIGZFont *font);
	virtual bool SetDriveFieldColors_009A330C(int32_t index, uint32_t color);
	virtual bool SetDriveFieldAlignment_009A330C(int8_t alignment);
	virtual uint32_t GetIconColumnWidth_009A330C();
	virtual bool SetIconColumnWidth_009A330C(uint32_t width);
	virtual uint32_t GetTypeColumnWidth_009A330C();
	virtual bool SetTypeColumnWidth_009A330C(uint32_t width);
	virtual uint32_t GetRowHeight_009A330C();
	virtual bool SetRowHeight_009A330C(uint32_t height);
	virtual bool GetLineGrid_009A330C(bool *enabled, uint32_t *color);
	virtual bool SetLineGrid_009A330C(bool enabled, uint32_t color);
	virtual bool GetColumnGrid_009A330C(bool *enabled, uint32_t *color);
	virtual bool SetColumnGrid_009A330C(bool enabled, uint32_t color);
	virtual bool GetHighlightColor_009A330C(uint32_t *a, uint32_t *b);
	virtual bool SetHighlightColor_009A330C(uint32_t a, uint32_t b);
	virtual bool GetGutters_009A330C(uint32_t *a, uint32_t *b, uint32_t *c);
	virtual bool SetGutters_009A330C(uint32_t a, uint32_t b, uint32_t c);
	virtual cIGZFont *GetDefaultFont_009A330C();
	virtual bool SetDefaultFont_009A330C(cIGZFont *font);
	virtual bool GetParentDirectoryText_009A330C(cIGZString *out);
	virtual bool SetParentDirectoryText_009A330C(cIGZString *text);
	virtual bool GetOutlineUse_009A330C();
	virtual bool SetOutlineUse_009A330C(bool use);
	virtual uint32_t GetDriveListSize_009A330C();
	virtual bool SetDriveListSize_009A330C(uint32_t size);
	virtual uint32_t GetBackgroundColor_009A330C();
	virtual bool SetBackgroundColor_009A330C(uint32_t color);
	virtual cIGZBuffer *GetBackgroundImage_009A330C();
	virtual bool SetBackgroundImage_009A330C(cIGZBuffer *image);
	virtual bool GetBackgroundTransparent_009A330C();
	virtual void SetBackgroundTransparent_009A330C(bool transparent);
	virtual bool Slot88_009A330C();
	virtual void FinalRelease_009A330C();
	virtual bool GetSelectionInternal_009A330C(cGZFileBrowserSelection_009A330C *out);
	virtual void Slot91_009A330C();
	virtual void Slot92_009A330C();
	virtual bool Slot93();
	virtual void Slot94_009A330C();
	virtual bool Slot95_009A330C();
	virtual void Slot96_009A330C();
	virtual void Slot97_009A330C();
	virtual void Slot98_009A330C();
	virtual bool Slot99_009A330C();
	virtual bool Slot100(uint32_t a);
	virtual bool Slot101_009A330C(uint32_t a);
	virtual bool Slot102_009A330C(uint32_t a);
	virtual bool Slot103_009A330C(uint32_t a);
	virtual bool Slot104_009A330C();
	virtual bool Slot105_009A330C();
	virtual bool LayoutControls_009A330C();
	bool ClearFilterSets_009A330C();   // 0x009A35F9
	void SelectFirstDrive_009A330C();   // 0x009A32AB
	bool GoToParentDirectory_009A330C();   // 0x009A2BC4
	bool ActivateEntry_009A330C(uint32_t index);   // 0x009A3447
	int32_t FindRowByText_009A330C(cRZString *text);   // 0x009A2CCF
	bool LoadIconSlot_009A330C(uint32_t index);   // 0x009A0EAD
	bool MakeButtonImage_009A330C(cIGZBuffer **out);   // 0x009A0FEE
	void PaintIconPlaceholder_009A330C(uint32_t index, cIGZBuffer *surf, cRZRect *rect);   // 0x0099EF11

protected:
	cPtrVec_009A330C entries;                       // +0xDC
	cControls_009A330C controls;                    // +0xE8 .. +0x11C
	uint8_t controlEnabled[13];            // +0x11C
	uint8_t pad129[3];
	uint32_t fileSortColumn;               // +0x12C
	uint32_t fileSortDirection;            // +0x130
	uint32_t directorySort;                // +0x134
	void *compareFn;                       // +0x138
	cFilterSetVec2_009A330C filterSets;             // +0x13C (a vector of 12-byte entries)
	cVec148_009A330C vec148;                        // +0x148
	uint32_t currentFilterSet;             // +0x154
	std::list<cDriveEntry_009A330C *> list158;                      // +0x158 (std::list)
	uint8_t byte15C;                       // +0x15C
	uint8_t pad15D[3];
	uint32_t dialogFlags;                  // +0x160
	uint32_t gutter0, gutter1, gutter2;    // +0x164
	cBrowserStringM_009A330C currentDirectory;      // +0x170
	cBrowserStringM_009A330C string184;             // +0x184
	uint32_t selectionId;                  // +0x198
	uint32_t unknown19C;                   // +0x19C
	cBrowserStringM_009A330C defaultSelection;      // +0x1A0
	cRZString parentDirectoryText;         // +0x1B4
	cRZString newDirectoryName;            // +0x1C8
	cFileListColumn_009A330C columns[6];            // +0x1DC
	uint32_t rowHeight;                    // +0x224
	uint32_t columnCount;                  // +0x228
	uint32_t unknown22C;                   // +0x22C
	uint32_t driveListSize;                // +0x230
	uint32_t unknown234;                   // +0x234
	cFileBrowserFieldM_009A330C field0, field1, field2, field3;   // +0x238 (name, type, ?, drive)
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
	cBrowserEntryB_009A330C selected;               // +0x320
};

// (the window manager's slot 9: posts a message by type; used by EndDialog_009A330C)
class cIGZWinMgrPost_009A330C : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void PostTyped_009A330C(uint32_t type, cIGZWin *win, uint32_t data) = 0;   // slot 9
};

// (controls: AsIGZWin sits at slot 3 for most, at slot 5 for the list controls)
class cIGZCtlA_009A330C : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};
class cIGZCtlB_009A330C : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZWin *AsIGZWin() = 0;   // slot 5
};
class cIGZCtlBtn_009A330C : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual bool SetBuffer_009A330C(cIGZBuffer *image) = 0;   // slot 17
};
class cIGZStringN_009A330C : public cIGZUnknown
{
public:
	virtual void FromCharN_009A330C(const char *text, uint32_t length) = 0;   // slot 3
};

template <int N> struct Idx_009A330C {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_009A330C<N>) = 0; };
template <> struct Fill<0> {};
struct cIGZProbe46_009A330C : Fill<0xb8 / 4> { virtual void m46_009A330C() = 0; };
struct cIGZProbe30_009A330C : Fill<0x78 / 4> { virtual uint32_t m30_009A330C() = 0; };
struct cIGZProbe5Win_009A330C : Fill<0x14 / 4> { virtual cIGZUnknown *m5_009A330C() = 0; };
struct cIGZProbeA8_009A330C : Fill<0xa8 / 4> { virtual void ma8_009A330C(uint32_t *a, uint32_t *b) = 0; };
struct cIGZProbe27_009A330C : Fill<0x6c / 4> { virtual void m27_009A330C(cIGZString *s, uint32_t i) = 0; };
cIGZCOM *GZCOM();   // 0x0090DDF1
struct cIGZNameLookup_009A330C : Fill<0x1c / 4> { virtual void *Find(uint32_t id) = 0; };   // slot 7
struct cIGZSurfBlit_009A330C : Fill<0x74 / 4> { virtual void BlitFrom_009A330C(void *src, cRZRect *srcRect, cRZRect *dstRect, uint32_t z) = 0; };   // slot 29
cIGZNameLookup_009A330C *GetNameTable_009A330C();   // 0x00913C72

struct cIGZSurfFill_009A330C : Fill<0x48 / 4> { virtual void FillRect2_009A330C(uint32_t color, cRZRect *rect) = 0; };   // slot 18
struct cIGZSurfLine_009A330C : Fill<0x70 / 4> { virtual void Line2_009A330C(int32_t x1, int32_t y1, int32_t x2, int32_t y2, uint32_t color, uint32_t z) = 0; };   // slot 28

bool RZIsPathSeparator_009A330C(int c);   // 0x005F8FE0
struct cDriveEntry_009A330C
{
	cDriveEntry_009A330C();   // 0x009A1F25
	cRZString name;
	uint32_t type;
	cIGZBuffer *icon;
	uint32_t extra;
};
class cRZDirectory_009A330C
{
public:
	cRZDirectory_009A330C(const cRZString &path, bool a, bool b, bool c);   // 0x0091BD31
	~cRZDirectory_009A330C();   // 0x0091B2F7
	uint8_t data[0x34];
};
// The kinds EnumDrives_009A330C reports. The type and its names are inferred: with std::list<uint32_t> the list
// ctor/dtor calls bind to other copies (0x0093F7EB, 0x0096EDBC), so the element is a distinct 4-byte type.
enum eDriveKind_009A330C
{
	kDriveKind1 = 1,
	kDriveKind2 = 2,
	kDriveKind3 = 3,
	kDriveKind5 = 5
};
void __cdecl EnumDrives_009A330C(std::list<cRZString> *names, std::list<eDriveKind_009A330C> *types);   // 0x0091B585 (name inferred)

#pragma code_seg(".text$009A330C")
bool cGZWinFileBrowser_009A330C::Slot93()
{
	cRZDirectory_009A330C dir(cRZString(), false, false, false);
	std::list<cRZString> names;
	std::list<eDriveKind_009A330C> types;
	EnumDrives_009A330C(&names, &types);
	std::list<cRZString>::iterator name = names.begin();
	std::list<cRZString>::iterator end = names.end();
	std::list<eDriveKind_009A330C>::iterator type = types.begin();
	for (; name != end; ++name, ++type)
	{
		cDriveEntry_009A330C *entry = new cDriveEntry_009A330C;
		switch (*type)
		{
		case kDriveKind1:
			entry->type = 0;
			entry->icon = iconBuffers[3];
			entry->extra = 0;
			break;
		case kDriveKind2:
			entry->type = 1;
			entry->icon = iconBuffers[6];
			entry->extra = 0;
			break;
		case kDriveKind3:
			entry->type = 2;
			entry->icon = iconBuffers[5];
			entry->extra = 0;
			break;
		case kDriveKind5:
			entry->type = 3;
			entry->icon = iconBuffers[4];
			entry->extra = 0;
			break;
		default:
			entry->type = 4;
			entry->icon = iconBuffers[3];
			entry->extra = 0;
			break;
		}
		const cRZString &text = *name;
		if (text.size() >= 2)
		{
			entry->name.assign(text.begin(), text.begin() + 2);
			list158.push_back(entry);
		}
	}
	return true;
}
#pragma code_seg()


// submitted: noratheexplora; model Claude Opus 5.6
