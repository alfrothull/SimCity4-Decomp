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

// ---- cGZWinFileBrowser_009A473F (name from the Mac build symbols; interface ID
// 0x3AA52E64 = cIGZWinFileBrowser_009A473F): a file-chooser window. Like cGZWinBtn the
// interface is the FIRST base (cIGZWinFileBrowser_009A473F at +0, cGZWin at +4, own
// members from +0xDC). cGZWin overrides are compiled with `this` at +4; the
// interface side is named after the Mac symbols where the code agrees with
// them (inferred), else numbered by vtable slot.

// (a cRZString seen from outside: vptr, then the std::string's start/finish)
struct cRZStringView_009A473F
{
	void *vptr;
	const char *start;
	const char *finish;
};

// (the interface's selection record, filled by slot 90)
struct cGZFileBrowserSelection_009A473F
{
	uint32_t a;
	uint32_t b;
	cIGZString *c;
	cIGZString *d;
	cIGZString *e;
};

// (a vector of 12-byte entries, seen by its start and finish)
struct cFilterSetVector_009A473F
{
	uint32_t start, finish, end;
	int32_t Count_009A473F() const { return ((int32_t)(finish - start)) / 12; }
};

// (one column of the file list: 12 bytes)
struct cFileListColumn_009A473F
{
	uint8_t visible;
	int32_t order;
	int32_t width;
};

// (the text settings of one field: 0x24 bytes; constructor 0x009A5BF2)
struct cFileBrowserField_009A473F
{
	cIGZFont *font;
	uint32_t colors[6];
	uint8_t flag;
	uint8_t alignment;
	uint8_t pad[6];
};

class cIGZWinFileBrowser_009A473F : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;                                     // 3
	virtual void EndDialog_009A473F(uint32_t code) = 0;                           // 4
	virtual void SetFlagBits_009A473F(uint32_t flag) = 0;                         // 5
	virtual void SetFlagsAll_009A473F(uint32_t flags) = 0;                        // 6
	virtual void ClearFlagBits_009A473F(uint32_t flag) = 0;                       // 7
	virtual bool IsFlagBitSet_009A473F(uint32_t flag) = 0;                        // 8
	virtual uint32_t GetFlagBits_009A473F() = 0;                                  // 9
	virtual cIGZWin *GetChildControl_009A473F(uint32_t id) = 0;                   // 10
	virtual void EnableChildControl_009A473F(uint32_t id, bool enable) = 0;       // 11
	virtual void SetIconBuffer_009A473F(uint32_t index, cIGZBuffer *buffer) = 0;      // 12
	virtual void SetButtonBuffer_009A473F(uint32_t index, cIGZBuffer *buffer) = 0;    // 13
	virtual bool GetDirectoryTextA_009A473F(cIGZString *out) = 0;                 // 14 (same code as 16)
	virtual bool Slot15(cIGZString *path) = 0;                           // 15 (ChangeDirectory?)
	virtual bool GetDirectoryTextB_009A473F(cIGZString *out) = 0;                 // 16
	virtual bool SetCurrentDirectoryLocation_009A473F(cIGZString *path) = 0;      // 17
	virtual bool Slot18(cGZFileBrowserSelection_009A473F *out) = 0;                                 // 18
	virtual bool Slot19(uint32_t a) = 0;                                 // 19
	virtual bool Slot20(uint32_t index, cIGZString *name, cIGZUnknown **object, uint32_t *value, uint32_t filterIndex) = 0;   // 20
	virtual bool Slot21(cIGZString *name, cIGZUnknown *object, uint32_t value, uint32_t filterIndex) = 0;   // 21
	virtual bool Slot22(cIGZString *name, uint32_t filterIndex) = 0;                     // 22
	virtual bool Slot23(cIGZString *name, uint32_t filterIndex) = 0;                     // 23
	virtual bool Slot24(uint32_t value, uint32_t filterIndex) = 0;                     // 24
	virtual bool Refresh_009A473F() = 0;                                          // 25
	virtual bool SetCurrentFilterSet_009A473F(uint32_t index) = 0;                // 26
	virtual bool GetDefaultSelection_009A473F(uint32_t *id, cIGZString *a, cIGZString *b) = 0;   // 27
	virtual bool SetDefaultSelection_009A473F(uint32_t id, cIGZString *a, cIGZString *b) = 0;    // 28
	virtual bool SetNewDirectoryName_009A473F(cIGZString *name) = 0;              // 29
	virtual void Slot30_009A473F() = 0;                                           // 30
	virtual bool Slot31(cIGZString *path) = 0;                                 // 31
	virtual void Slot32() = 0;                                           // 32
	virtual bool Slot33(cIGZString *path) = 0;                                 // 33
	virtual bool GetFileSort_009A473F(uint32_t *column, uint32_t *direction) = 0;      // 34
	virtual bool SetFileSort_009A473F(uint32_t column, uint32_t direction) = 0;        // 35
	virtual bool GetDirectorySort_009A473F(uint32_t *direction) = 0;              // 36
	virtual bool SetDirectorySort_009A473F(uint32_t direction) = 0;               // 37
	virtual bool GetFileListLayout3_009A473F(uint32_t *a, uint32_t *b, uint32_t *c) = 0;   // 38
	virtual bool GetFileListLayout2_009A473F(uint32_t *order, uint32_t *count) = 0;        // 39
	virtual bool SetFileListLayout3_009A473F(uint32_t a, uint32_t b, uint32_t c) = 0;      // 40
	virtual bool SetFileListLayout2_009A473F(uint32_t *order, uint32_t count) = 0;         // 41
	virtual cIGZFont *GetNameFieldFont_009A473F() = 0;                            // 42
	virtual uint32_t GetNameFieldColors_009A473F(int32_t index) = 0;              // 43
	virtual int32_t GetNameFieldAlignment_009A473F() = 0;                         // 44
	virtual bool SetNameFieldFont_009A473F(cIGZFont *font) = 0;                   // 45
	virtual bool SetNameFieldColors_009A473F(int32_t index, uint32_t color) = 0;  // 46
	virtual bool SetNameFieldAlignment_009A473F(int8_t alignment) = 0;            // 47
	virtual cIGZFont *GetTypeFieldFont_009A473F() = 0;                            // 48
	virtual uint32_t GetTypeFieldColors_009A473F(int32_t index) = 0;              // 49
	virtual int32_t GetTypeFieldAlignment_009A473F() = 0;                         // 50
	virtual bool SetTypeFieldFont_009A473F(cIGZFont *font) = 0;                   // 51
	virtual bool SetTypeFieldColors_009A473F(int32_t index, uint32_t color) = 0;  // 52
	virtual bool SetTypeFieldAlignment_009A473F(int8_t alignment) = 0;            // 53
	virtual cIGZFont *GetDriveFieldFont_009A473F() = 0;                           // 54
	virtual uint32_t GetDriveFieldColors_009A473F(int32_t index) = 0;             // 55
	virtual int32_t GetDriveFieldAlignment_009A473F() = 0;                        // 56
	virtual bool SetDriveFieldFont_009A473F(cIGZFont *font) = 0;                  // 57
	virtual bool SetDriveFieldColors_009A473F(int32_t index, uint32_t color) = 0; // 58
	virtual bool SetDriveFieldAlignment_009A473F(int8_t alignment) = 0;           // 59
	virtual uint32_t GetIconColumnWidth_009A473F() = 0;                           // 60
	virtual bool SetIconColumnWidth_009A473F(uint32_t width) = 0;                 // 61
	virtual uint32_t GetTypeColumnWidth_009A473F() = 0;                           // 62
	virtual bool SetTypeColumnWidth_009A473F(uint32_t width) = 0;                 // 63
	virtual uint32_t GetRowHeight_009A473F() = 0;                                 // 64
	virtual bool SetRowHeight_009A473F(uint32_t height) = 0;                      // 65
	virtual bool GetLineGrid_009A473F(bool *enabled, uint32_t *color) = 0;        // 66
	virtual bool SetLineGrid_009A473F(bool enabled, uint32_t color) = 0;          // 67
	virtual bool GetColumnGrid_009A473F(bool *enabled, uint32_t *color) = 0;      // 68
	virtual bool SetColumnGrid_009A473F(bool enabled, uint32_t color) = 0;        // 69
	virtual bool GetHighlightColor_009A473F(uint32_t *a, uint32_t *b) = 0;        // 70
	virtual bool SetHighlightColor_009A473F(uint32_t a, uint32_t b) = 0;          // 71
	virtual bool GetGutters_009A473F(uint32_t *a, uint32_t *b, uint32_t *c) = 0;  // 72
	virtual bool SetGutters_009A473F(uint32_t a, uint32_t b, uint32_t c) = 0;     // 73
	virtual cIGZFont *GetDefaultFont_009A473F() = 0;                              // 74
	virtual bool SetDefaultFont_009A473F(cIGZFont *font) = 0;                     // 75
	virtual bool GetParentDirectoryText_009A473F(cIGZString *out) = 0;            // 76
	virtual bool SetParentDirectoryText_009A473F(cIGZString *text) = 0;           // 77
	virtual bool GetOutlineUse_009A473F() = 0;                                    // 78
	virtual bool SetOutlineUse_009A473F(bool use) = 0;                            // 79
	virtual uint32_t GetDriveListSize_009A473F() = 0;                             // 80
	virtual bool SetDriveListSize_009A473F(uint32_t size) = 0;                    // 81
	virtual uint32_t GetBackgroundColor_009A473F() = 0;                           // 82
	virtual bool SetBackgroundColor_009A473F(uint32_t color) = 0;                 // 83
	virtual cIGZBuffer *GetBackgroundImage_009A473F() = 0;                        // 84
	virtual bool SetBackgroundImage_009A473F(cIGZBuffer *image) = 0;              // 85
	virtual bool GetBackgroundTransparent_009A473F() = 0;                         // 86
	virtual void SetBackgroundTransparent_009A473F(bool transparent) = 0;         // 87
	virtual bool Slot88_009A473F() = 0;                                           // 88 (thunk to GZPaint)
	virtual void FinalRelease_009A473F() = 0;                                     // 89
	virtual bool GetSelectionInternal_009A473F(cGZFileBrowserSelection_009A473F *out) = 0; // 90
	virtual bool Slot91_009A473F() = 0;                                           // 91
	virtual void Slot92_009A473F() = 0;                                           // 92
	virtual bool Slot93_009A473F() = 0;                                           // 93
	virtual void Slot94_009A473F() = 0;                                           // 94
	virtual bool Slot95_009A473F() = 0;                                           // 95
	virtual void Slot96_009A473F() = 0;                                           // 96
	virtual void Slot97_009A473F() = 0;                                           // 97
	virtual bool Slot98() = 0;                                           // 98
	virtual bool Slot99_009A473F() = 0;                                           // 99
	virtual bool Slot100(uint32_t a) = 0;                                // 100
	virtual bool Slot101_009A473F(uint32_t a) = 0;                                // 101
	virtual bool Slot102_009A473F(uint32_t a) = 0;                                // 102
	virtual bool Slot103_009A473F(uint32_t a) = 0;                                // 103
	virtual bool Slot104_009A473F() = 0;                                          // 104
	virtual bool Slot105_009A473F() = 0;                                          // 105
	virtual bool LayoutControls_009A473F() = 0;                                   // 106
};

struct cAllocTemp_009A473F { cAllocTemp_009A473F() {} };
void __cdecl RZSTLFree_009A473F(void *p);   // 0x0090CF63
struct cPtrVec_009A473F
{
	uint32_t *start, *finish, *end;
	cPtrVec_009A473F() : start(0), finish(0), end(0) {}
	~cPtrVec_009A473F() { if (start) RZSTLFree_009A473F(start); }
};
struct cControls_009A473F
{
	inline cControls_009A473F() { p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0; p[7] = 0; p[8] = 0; p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; }
	cIGZUnknown *&operator[](int i) { return p[i]; }
	cIGZUnknown *p[13];
};
struct cGutters3_009A473F
{
	inline cGutters3_009A473F() { v[0] = 0; v[1] = 0; v[2] = 0; }
	uint32_t &operator[](int i) { return v[i]; }
	uint32_t v[3];
};
struct cFilterSetVec2_009A473F { cFilterSetVec2_009A473F() : start(0), finish(0), end(0) {} uint32_t start, finish, end; ~cFilterSetVec2_009A473F(); };   // 0x009965EE
struct cStr20_009A473F { uint8_t d[0x14]; };
struct cVec148_009A473F { cVec148_009A473F() : a(0), b(0), c(0) {} cStr20_009A473F *a, *b, *c; ~cVec148_009A473F(); void Resize(uint32_t n);   /* 0x005C87A0 */ int32_t Count_009A473F() const { return b - a; } };
struct cBrowserStringM_009A473F
{
	cBrowserStringM_009A473F() { Construct(); }
	uint8_t data[0x14];
	void Construct();   // 0x00578390
};
struct cBrowserEntryB_009A473F
{
	cBrowserEntryB_009A473F();    // 0x009A1F3C
	~cBrowserEntryB_009A473F();   // 0x009A1F5B
	uint32_t a, b;
	cBrowserStringM_009A473F s1, s2, s3;
};
struct cFileBrowserFieldM_009A473F
{
	cFileBrowserFieldM_009A473F();   // 0x009A5BF2
	cIGZFont *font;
	uint32_t colors[6];
	uint8_t flag;
	uint8_t alignment;
	uint8_t pad[6];
};
struct cBrowserEntryC_009A473F
{
	cBrowserEntryC_009A473F();    // 0x009A1F0F
	uint32_t a;
	cIGZUnknown *b;
	cBrowserStringM_009A473F s1;   // +0x8
	void *Destroy(uint32_t flag);   // 0x009A2E07 (the scalar deleting destructor)
};
typedef unsigned int u32_009A473F;
struct cFSV2_009A473F : std::vector<std::vector<u32_009A473F> >
{
	void Resize1_009A473F(size_t n);   // 0x009A5A8A
};
struct cU32Vec_009A473F { u32_009A473F *s, *f, *e; u32_009A473F *Erase(u32_009A473F *it); /* 0x008D3333 */ void PushBack_009A473F(const u32_009A473F &x); /* 0x008FF785 (framework copy of vector<u32_009A473F>::push_back) */ };
// a row of the drive drop-down: a special directory or a drive, indented under its parent
struct cDriveEntry_009A473F
{
	cRZString name;
	uint32_t type;
	void *icon;
	uint32_t indent;
};
template <class B, int N> struct IdxB_009A473F {};
template <class B, int N> struct FillB_009A473F : FillB_009A473F<B, N - 1> { virtual void f(IdxB_009A473F<B, N>); };
template <class B> struct FillB_009A473F<B, 0> : B {};
struct cUnk0_009A473F : cIGZUnknown { virtual bool QueryInterface(uint32_t iid, void **p); virtual uint32_t AddRef(); virtual uint32_t Release(); };
struct cWinP_41_009A473F : FillB_009A473F<cUnk0_009A473F, 38> { virtual int32_t GetW(); };   // slot 41
struct cWinP_43_009A473F : FillB_009A473F<cWinP_41_009A473F, 1> { virtual int32_t GetL(); };   // slot 43
struct cWinP_46_009A473F : FillB_009A473F<cWinP_43_009A473F, 2> { virtual int32_t GetB(); };   // slot 46
struct cWinP_51_009A473F : FillB_009A473F<cWinP_46_009A473F, 4> { virtual void SetW(int32_t w); };   // slot 51
struct cWinP_52_009A473F : cWinP_51_009A473F { virtual void SetH(int32_t h); };   // slot 52
struct cWinP_54_009A473F : FillB_009A473F<cWinP_52_009A473F, 1> { virtual void SetAreaRect(const cRZRect *r); };   // slot 54
struct cWinP_56_009A473F : FillB_009A473F<cWinP_54_009A473F, 1> { virtual void GZWinMoveTo(int32_t x, int32_t z); };   // slot 56
struct cWinP_009A473F : FillB_009A473F<cWinP_56_009A473F, 7> { virtual void SetID(uint32_t id); };   // slot 64
struct cGridP_5_009A473F : FillB_009A473F<cUnk0_009A473F, 2> { virtual cWinP_009A473F *AsWin(); };   // slot 5
struct cGridP_6_009A473F : cGridP_5_009A473F { virtual void m6(); };   // slot 6
struct cGridP_10_009A473F : FillB_009A473F<cGridP_6_009A473F, 3> { virtual void m10(uint32_t a); };   // slot 10
struct cGridP_12_009A473F : FillB_009A473F<cGridP_10_009A473F, 1> { virtual void m12(uint32_t a); };   // slot 12
struct cGridP_15_009A473F : FillB_009A473F<cGridP_12_009A473F, 2> { virtual void SetFont(cIGZFont *f); };   // slot 15
struct cGridP_17_009A473F : FillB_009A473F<cGridP_15_009A473F, 1> { virtual void m17_009A473F(uint32_t color, uint32_t flag); };   // slot 17
struct cGridP_24_009A473F : FillB_009A473F<cGridP_17_009A473F, 6> { virtual void m24(uint32_t a, uint32_t b, uint32_t c, uint32_t d); };   // slot 24
struct cGridP_27_009A473F : FillB_009A473F<cGridP_24_009A473F, 2> { virtual void m27(unsigned char outline, uint32_t color); };   // slot 27
struct cGridP_30_009A473F : FillB_009A473F<cGridP_27_009A473F, 2> { virtual void m30(uint32_t a, uint32_t b, uint32_t c); };   // slot 30
struct cGridP_36_009A473F : FillB_009A473F<cGridP_30_009A473F, 5> { virtual void m36(uint32_t a); };   // slot 36
struct cGridP_43_009A473F : FillB_009A473F<cGridP_36_009A473F, 6> { virtual void m43(uint32_t a, uint32_t b); };   // slot 43
struct cGridP_46_009A473F : FillB_009A473F<cGridP_43_009A473F, 2> { virtual void m46_009A473F(); };   // slot 46
struct cGridP_56_009A473F : FillB_009A473F<cGridP_46_009A473F, 9> { virtual void m56(uint32_t color); };   // slot 56
struct cGridP_58_009A473F : FillB_009A473F<cGridP_56_009A473F, 1> { virtual void m58(uint32_t a, uint32_t b); };   // slot 58
struct cGridP_65_009A473F : FillB_009A473F<cGridP_58_009A473F, 6> { virtual void m65(uint32_t a, uint32_t b, uint32_t c); };   // slot 65
struct cGridP_67_009A473F : FillB_009A473F<cGridP_65_009A473F, 1> { virtual void m67(uint32_t a, uint32_t b, uint32_t c); };   // slot 67
struct cGridP_85_009A473F : FillB_009A473F<cGridP_67_009A473F, 17> { virtual void m85(int32_t a, int32_t b, void *p); };   // slot 85
struct cGridP_104_009A473F : FillB_009A473F<cGridP_85_009A473F, 18> { virtual bool m104(uint32_t a, uint32_t b); };   // slot 104
struct cGridP_112_009A473F : FillB_009A473F<cGridP_104_009A473F, 7> { virtual void m112(uint32_t a, uint32_t b, const char *s, uint32_t len, uint32_t c, uint32_t d); };   // slot 112
struct cGridP_114_009A473F : FillB_009A473F<cGridP_112_009A473F, 1> { virtual void m114(uint32_t a, uint32_t b, void *icon, uint32_t c); };   // slot 114
struct cIGZWinGrid_009A473F : FillB_009A473F<cGridP_114_009A473F, 24> { virtual void m139(); };   // slot 139
struct cF160Grid_009A473F : cIGZWinGrid_009A473F
{
	cF160Grid_009A473F(uint32_t f);   // 0x009ABC95
	uint8_t pad[0x2e8 - 4];
};
class cGZWinFileBrowser_009A473F : public cIGZWinFileBrowser_009A473F, public cGZWin
{
public:
	cGZWinFileBrowser_009A473F();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual uint32_t SetFlag(uint32_t flag, bool value);
	virtual bool GZPaint();
	virtual ~cGZWinFileBrowser_009A473F();
	virtual cIGZWin *AsIGZWin();
	virtual void EndDialog_009A473F(uint32_t code);
	virtual void SetFlagBits_009A473F(uint32_t flag);
	virtual void SetFlagsAll_009A473F(uint32_t flags);
	virtual void ClearFlagBits_009A473F(uint32_t flag);
	virtual bool IsFlagBitSet_009A473F(uint32_t flag);
	virtual uint32_t GetFlagBits_009A473F();
	virtual cIGZWin *GetChildControl_009A473F(uint32_t id);
	virtual void EnableChildControl_009A473F(uint32_t id, bool enable);
	virtual void SetIconBuffer_009A473F(uint32_t index, cIGZBuffer *buffer);
	virtual void SetButtonBuffer_009A473F(uint32_t index, cIGZBuffer *buffer);
	virtual bool GetDirectoryTextA_009A473F(cIGZString *out);
	virtual bool Slot15(cIGZString *path);
	virtual bool GetDirectoryTextB_009A473F(cIGZString *out);
	virtual bool SetCurrentDirectoryLocation_009A473F(cIGZString *path);
	virtual bool Slot18(cGZFileBrowserSelection_009A473F *out);
	virtual bool Slot19(uint32_t a);
	virtual bool Slot20(uint32_t index, cIGZString *name, cIGZUnknown **object, uint32_t *value, uint32_t filterIndex);
	virtual bool Slot21(cIGZString *name, cIGZUnknown *object, uint32_t value, uint32_t filterIndex);
	virtual bool Slot22(cIGZString *name, uint32_t filterIndex);
	virtual bool Slot23(cIGZString *name, uint32_t filterIndex);
	virtual bool Slot24(uint32_t value, uint32_t filterIndex);
	virtual bool Refresh_009A473F();
	virtual bool SetCurrentFilterSet_009A473F(uint32_t index);
	virtual bool GetDefaultSelection_009A473F(uint32_t *id, cIGZString *a, cIGZString *b);
	virtual bool SetDefaultSelection_009A473F(uint32_t id, cIGZString *a, cIGZString *b);
	virtual bool SetNewDirectoryName_009A473F(cIGZString *name);
	virtual void Slot30_009A473F();
	virtual bool Slot31(cIGZString *path);
	virtual void Slot32();
	virtual bool Slot33(cIGZString *path);
	virtual bool GetFileSort_009A473F(uint32_t *column, uint32_t *direction);
	virtual bool SetFileSort_009A473F(uint32_t column, uint32_t direction);
	virtual bool GetDirectorySort_009A473F(uint32_t *direction);
	virtual bool SetDirectorySort_009A473F(uint32_t direction);
	virtual bool GetFileListLayout3_009A473F(uint32_t *a, uint32_t *b, uint32_t *c);
	virtual bool GetFileListLayout2_009A473F(uint32_t *order, uint32_t *count);
	virtual bool SetFileListLayout3_009A473F(uint32_t a, uint32_t b, uint32_t c);
	virtual bool SetFileListLayout2_009A473F(uint32_t *order, uint32_t count);
	virtual cIGZFont *GetNameFieldFont_009A473F();
	virtual uint32_t GetNameFieldColors_009A473F(int32_t index);
	virtual int32_t GetNameFieldAlignment_009A473F();
	virtual bool SetNameFieldFont_009A473F(cIGZFont *font);
	virtual bool SetNameFieldColors_009A473F(int32_t index, uint32_t color);
	virtual bool SetNameFieldAlignment_009A473F(int8_t alignment);
	virtual cIGZFont *GetTypeFieldFont_009A473F();
	virtual uint32_t GetTypeFieldColors_009A473F(int32_t index);
	virtual int32_t GetTypeFieldAlignment_009A473F();
	virtual bool SetTypeFieldFont_009A473F(cIGZFont *font);
	virtual bool SetTypeFieldColors_009A473F(int32_t index, uint32_t color);
	virtual bool SetTypeFieldAlignment_009A473F(int8_t alignment);
	virtual cIGZFont *GetDriveFieldFont_009A473F();
	virtual uint32_t GetDriveFieldColors_009A473F(int32_t index);
	virtual int32_t GetDriveFieldAlignment_009A473F();
	virtual bool SetDriveFieldFont_009A473F(cIGZFont *font);
	virtual bool SetDriveFieldColors_009A473F(int32_t index, uint32_t color);
	virtual bool SetDriveFieldAlignment_009A473F(int8_t alignment);
	virtual uint32_t GetIconColumnWidth_009A473F();
	virtual bool SetIconColumnWidth_009A473F(uint32_t width);
	virtual uint32_t GetTypeColumnWidth_009A473F();
	virtual bool SetTypeColumnWidth_009A473F(uint32_t width);
	virtual uint32_t GetRowHeight_009A473F();
	virtual bool SetRowHeight_009A473F(uint32_t height);
	virtual bool GetLineGrid_009A473F(bool *enabled, uint32_t *color);
	virtual bool SetLineGrid_009A473F(bool enabled, uint32_t color);
	virtual bool GetColumnGrid_009A473F(bool *enabled, uint32_t *color);
	virtual bool SetColumnGrid_009A473F(bool enabled, uint32_t color);
	virtual bool GetHighlightColor_009A473F(uint32_t *a, uint32_t *b);
	virtual bool SetHighlightColor_009A473F(uint32_t a, uint32_t b);
	virtual bool GetGutters_009A473F(uint32_t *a, uint32_t *b, uint32_t *c);
	virtual bool SetGutters_009A473F(uint32_t a, uint32_t b, uint32_t c);
	virtual cIGZFont *GetDefaultFont_009A473F();
	virtual bool SetDefaultFont_009A473F(cIGZFont *font);
	virtual bool GetParentDirectoryText_009A473F(cIGZString *out);
	virtual bool SetParentDirectoryText_009A473F(cIGZString *text);
	virtual bool GetOutlineUse_009A473F();
	virtual bool SetOutlineUse_009A473F(bool use);
	virtual uint32_t GetDriveListSize_009A473F();
	virtual bool SetDriveListSize_009A473F(uint32_t size);
	virtual uint32_t GetBackgroundColor_009A473F();
	virtual bool SetBackgroundColor_009A473F(uint32_t color);
	virtual cIGZBuffer *GetBackgroundImage_009A473F();
	virtual bool SetBackgroundImage_009A473F(cIGZBuffer *image);
	virtual bool GetBackgroundTransparent_009A473F();
	virtual void SetBackgroundTransparent_009A473F(bool transparent);
	virtual bool Slot88_009A473F();
	virtual void FinalRelease_009A473F();
	virtual bool GetSelectionInternal_009A473F(cGZFileBrowserSelection_009A473F *out);
	virtual bool Slot91_009A473F();
	virtual void Slot92_009A473F();
	virtual bool Slot93_009A473F();
	virtual void Slot94_009A473F();
	virtual bool Slot95_009A473F();
	virtual void Slot96_009A473F();
	virtual void Slot97_009A473F();
	virtual bool Slot98();
	virtual bool Slot99_009A473F();
	virtual bool Slot100(uint32_t a);
	virtual bool Slot101_009A473F(uint32_t a);
	virtual bool Slot102_009A473F(uint32_t a);
	virtual bool Slot103_009A473F(uint32_t a);
	virtual bool Slot104_009A473F();
	virtual bool Slot105_009A473F();
	virtual bool LayoutControls_009A473F();
	bool ClearFilterSets_009A473F();   // 0x009A35F9
	void SelectFirstDrive_009A473F();   // 0x009A32AB
	bool GoToParentDirectory_009A473F();   // 0x009A2BC4
	bool ActivateEntry_009A473F(uint32_t index);   // 0x009A3447
	int32_t FindRowByText_009A473F(cRZString *text);   // 0x009A2CCF
	bool LoadIconSlot_009A473F(uint32_t index);   // 0x009A0EAD
	bool CreateDefaultImage_009A473F(uint32_t index, cIGZUnknown **out);   // 0x009A1163
	bool MakeButtonImage_009A473F(cIGZBuffer **out);   // 0x009A0FEE
	void PaintIconPlaceholder_009A473F(uint32_t index, cIGZBuffer *surf, cRZRect *rect);   // 0x0099EF11

protected:
	cPtrVec_009A473F entries;                       // +0xDC
	cIGZWinGrid_009A473F *driveCombo;                    // +0xE8 (the closed drive list: one row)
	cIGZWinGrid_009A473F *driveGrid;                     // +0xEC (the dropped-down drive list)
	cIGZWinGrid_009A473F *fileControls[11];              // +0xF0 .. +0x11C
	uint8_t controlEnabled[13];            // +0x11C
	uint8_t pad129[3];
	uint32_t fileSortColumn;               // +0x12C
	uint32_t fileSortDirection;            // +0x130
	uint32_t directorySort;                // +0x134
	void *compareFn;                       // +0x138
	cFilterSetVec2_009A473F filterSets;             // +0x13C (a vector of 12-byte entries)
	cVec148_009A473F vec148;                        // +0x148
	uint32_t currentFilterSet;             // +0x154
	std::list<cDriveEntry_009A473F *> driveList;    // +0x158
	uint8_t byte15C;                       // +0x15C
	uint8_t pad15D[3];
	uint32_t dialogFlags;                  // +0x160
	uint32_t gutter0, gutter1, gutter2;    // +0x164
	cBrowserStringM_009A473F currentDirectory;      // +0x170
	cBrowserStringM_009A473F string184;             // +0x184
	uint32_t selectionId;                  // +0x198
	uint32_t unknown19C;                   // +0x19C
	cBrowserStringM_009A473F defaultSelection;      // +0x1A0
	cRZString parentDirectoryText;         // +0x1B4
	cRZString newDirectoryName;            // +0x1C8
	cFileListColumn_009A473F columns[6];            // +0x1DC
	uint32_t rowHeight;                    // +0x224
	uint32_t columnCount;                  // +0x228
	uint32_t unknown22C;                   // +0x22C
	uint32_t driveListSize;                // +0x230
	uint32_t unknown234;                   // +0x234
	cFileBrowserFieldM_009A473F field0, field1, field2, field3;   // +0x238 (name, type, ?, drive)
	cIGZFont *defaultFont;                 // +0x2C8
	cIGZBuffer *iconBuffers[7];            // +0x2CC
	uint32_t unknown2E8;                   // +0x2E8
	uint32_t unknown2EC;                   // +0x2EC
	cIGZBuffer *buttonBuffers[4];          // +0x2F0
	uint32_t lineGridColor;                // +0x300 (0x40000000: off)
	uint32_t columnGridColor;              // +0x304
	uint8_t outlineUse;                  // +0x308
	uint8_t bgOpaque;                 // +0x309
	uint8_t pad30A[2];
	uint32_t bgColor;                      // +0x30C
	cIGZBuffer *bgImage;                   // +0x310
	uint32_t unknown314;                   // +0x314
	uint32_t unknown318;                   // +0x318
	uint8_t layoutDirty;                   // +0x31C
	uint8_t pad31D[3];
	cBrowserEntryB_009A473F selected;               // +0x320
};
cIGZCOM *GZCOM();   // 0x0090DDF1
void __cdecl FitTextToWidth_009A473F(cRZString &str, int32_t maxWidth, cIGZFont *font);   // 0x009A3B67

#pragma code_seg(".text$009A473F")
bool cGZWinFileBrowser_009A473F::Slot98()
{
	if (!GZCOM()->GetClassObject(0xDAA6B9BF, 0xDAA6B9BE, reinterpret_cast<void **>(&driveGrid)))
	{
		driveGrid = new cF160Grid_009A473F(0x19BFF);
		driveGrid->AddRef();
	}
	bool tooMany;
	uint32_t visibleRows;
	if (driveList.size() > driveListSize)
	{
		tooMany = true;
		visibleRows = driveListSize;
	}
	else
	{
		tooMany = false;
		visibleRows = driveList.size();
	}
	driveGrid->AsWin()->SetID(0xBAA55D51);
	driveGrid->m30(unknown234 + 8, 1, 0);
	if (defaultFont)
		driveGrid->SetFont(defaultFont);
	driveGrid->m58(0x40000000, 0x40000000);
	driveGrid->m56(MakeFillColor(0xFF, 0xFF, 0xFF));
	driveGrid->m24(1, 1, 1, 1);
	driveGrid->m27(outlineUse, 0);
	driveGrid->m12(0x800);
	driveGrid->m12(2);
	driveGrid->m10(0x20000);
	driveGrid->m10(0x80000);
	driveGrid->AsWin()->SetH(rowHeight * visibleRows + 2);
	driveGrid->AsWin()->SetW(driveCombo->AsWin()->GetW());
	driveGrid->AsWin()->GZWinMoveTo(driveCombo->AsWin()->GetL(), driveCombo->AsWin()->GetB() - 1);
	driveGrid->m65(0, unknown234, static_cast<uint32_t>(columns[0].width) * 9 / 16);
	driveGrid->m65(unknown234, 1, 300);
	uint32_t row = 0;
	std::list<cDriveEntry_009A473F *>::iterator it = driveList.begin();
	std::list<cDriveEntry_009A473F *>::iterator end = driveList.end();
	while (it != end)
	{
		cDriveEntry_009A473F *entry = *it;
		driveGrid->m85(-1, row, &field3);
		if (entry->icon)
		{
			driveGrid->m114(entry->indent, row, entry->icon, 1);
			driveGrid->m85(entry->indent, row, &field2);
		}
		int32_t maxWidth = driveGrid->AsWin()->GetW() - ((entry->indent + 1) * columns[0].width + 2);
		if (tooMany)
			maxWidth -= unknown314;
		cRZString text(entry->name);
		if (field3.font)
			FitTextToWidth_009A473F(text, maxWidth, field3.font);
		else
			FitTextToWidth_009A473F(text, maxWidth, defaultFont);
		driveGrid->m112(entry->indent + 2, row, text.data(), text.size(), 1, 0);
		++row;
		++it;
	}
	driveGrid->m67(0, driveList.size(), rowHeight);
	ChildAdd(reinterpret_cast<cIGZWin *>(driveGrid->AsWin()));
	driveGrid->m36(0);
	driveGrid->m43(0, unknown19C);
	driveGrid->m6();
	if (!driveGrid->m104(0, unknown19C))
		driveGrid->m36(unknown19C - visibleRows + 1);
	winMgr->GZSetFocus(reinterpret_cast<cIGZWin *>(driveGrid->AsWin()));
	driveGrid->m139();
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// fixes-bug: the last window call was GZWinMoveTo(GetL(), GetB() - 1) with two arguments, the draft nested the calls and passed one argument each
