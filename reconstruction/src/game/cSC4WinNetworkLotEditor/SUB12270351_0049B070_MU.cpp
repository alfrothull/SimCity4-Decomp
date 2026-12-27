// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
// cRZString: the framework's cIGZString implementation over an STLport string.
// Layout (from the inline constructors in game code): cIGZString vptr
// (vtable 0x00A80810), the string at +4, the reference count at +0x10.
#include <string.h>
#include <algorithm>
#include <string>
#include <vector>
// cIGZString: the GZCOM string interface (method order as in Scion; MSVC lays
// out each overload group in reverse).
#include "gzcom.h"
#include "cRZAutoRefCount.h"

// codegen-only: copies of cIGZString.h (novtable added: no interface vtable store in the inlined constructor)
// and cRZString.h; with the plain interface rel is 0.009 instead of 0.004.
class __declspec(novtable) cIGZString : public cIGZUnknown
{
public:
	virtual void FromChar(const char *otherStr) = 0;
	virtual void FromChar(const char *otherStr, uint32_t length) = 0;
	virtual const char *ToChar() const = 0;
	virtual const char *Data() const = 0;
	virtual uint32_t Strlen() const = 0;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const = 0;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual cIGZString &operator=(const cIGZString &other) = 0;
	virtual void Copy(const cIGZString &src) = 0;
	virtual void Resize(uint32_t newLength) = 0;
	virtual cIGZString &Append(const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Append(const cIGZString &src) = 0;
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Erase(uint32_t position, uint32_t length) = 0;
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual void Sprintf(const char *format, ...) = 0;
};

class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}  // expanded at every string of the function
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1)
		: std::string(src, position, count), refCount(0) {}   // inline (ix1, 26 Nov): out-of-line COMDAT copy at 0x408BE0
	// (inline, with an inline operator=: the original's temporaries built
	// from const char * drop the destructor's vptr store, which only an
	// inline body lets cl do; the game-code copies at 0x408480 and
	// 0x4D7ED0 are out-of-line copies of these)
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src);   // 0x00408B90
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src);
	virtual ~cRZString() {}

	void MakeLower();

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};

class cIGZWin
{
public:
	virtual void vfn_0x00_0049B070(); virtual void vfn_0x04_0049B070();
	virtual uint32_t Release();   // +0x08
	virtual void vfn_0x0C_0049B070(); virtual void vfn_0x10_0049B070();
	virtual bool Shutdown();   // +0x14
	virtual void vfn_0x18_0049B070(); virtual void vfn_0x1C_0049B070(); virtual void vfn_0x20_0049B070(); virtual void vfn_0x24_0049B070();
	virtual void vfn_0x28_0049B070(); virtual void vfn_0x2C_0049B070(); virtual void vfn_0x30_0049B070(); virtual void vfn_0x34_0049B070();
	virtual void vfn_0x38_0049B070(); virtual void vfn_0x3C_0049B070(); virtual void vfn_0x40_0049B070(); virtual void vfn_0x44_0049B070();
	virtual void vfn_0x48_0049B070(); virtual void vfn_0x4C_0049B070(); virtual void vfn_0x50_0049B070(); virtual void vfn_0x54_0049B070();
	virtual void vfn_0x58_0049B070(); virtual void vfn_0x5C_0049B070(); virtual void vfn_0x60_0049B070(); virtual void vfn_0x64_0049B070();
	virtual void vfn_0x68_0049B070(); virtual void vfn_0x6C_0049B070(); virtual void vfn_0x70_0049B070(); virtual void vfn_0x74_0049B070();
	virtual void vfn_0x78_0049B070(); virtual void vfn_0x7C_0049B070(); virtual void vfn_0x80_0049B070(); virtual void vfn_0x84_0049B070();
	virtual void vfn_0x88_0049B070(); virtual void vfn_0x8C_0049B070();
	virtual bool GetChildAs(uint32_t id, uint32_t iid, void **object);   // +0x90
	virtual bool GetChildAsRecursive(uint32_t id, uint32_t iid, void **object);   // +0x94
	virtual void vfn_0x98_0049B070(); virtual void vfn_0x9C_0049B070(); virtual void vfn_0xA0_0049B070();
	virtual int GetW();   // +0xA4
	virtual int GetH();   // +0xA8
	virtual int GetL();   // +0xAC
	virtual int GetT();   // +0xB0
	virtual void vfn_0xB4_0049B070(); virtual void vfn_0xB8_0049B070(); virtual void vfn_0xBC_0049B070(); virtual void vfn_0xC0_0049B070();
	virtual void vfn_0xC4_0049B070(); virtual void vfn_0xC8_0049B070(); virtual void vfn_0xCC_0049B070(); virtual void vfn_0xD0_0049B070();
	virtual void vfn_0xD4_0049B070(); virtual void vfn_0xD8_0049B070(); virtual void vfn_0xDC_0049B070();
	virtual void GZWinMoveTo(int x, int y);   // +0xE0
};
class cIGZWinBtn_0049B070
{
public:
	virtual void vfn_0x00_0049B070(); virtual void vfn_0x04_0049B070();
	virtual uint32_t Release();   // +0x08
	virtual cIGZWin *AsIGZWin();   // +0x0C
	virtual void vfn_0x10_0049B070(); virtual void vfn_0x14_0049B070(); virtual void vfn_0x18_0049B070(); virtual void vfn_0x1C_0049B070();
	virtual void vfn_0x20_0049B070();
	virtual void SetChecked(bool on);   // +0x24
	virtual bool IsChecked();   // +0x28
	virtual void vfn_0x2C_0049B070(); virtual void vfn_0x30_0049B070(); virtual void vfn_0x34_0049B070(); virtual void vfn_0x38_0049B070();
	virtual void vfn_0x3C_0049B070(); virtual void vfn_0x40_0049B070(); virtual void vfn_0x44_0049B070(); virtual void vfn_0x48_0049B070();
	virtual void vfn_0x4C_0049B070(); virtual void vfn_0x50_0049B070(); virtual void vfn_0x54_0049B070(); virtual void vfn_0x58_0049B070();
	virtual void vfn_0x5C_0049B070(); virtual void vfn_0x60_0049B070(); virtual void vfn_0x64_0049B070(); virtual void vfn_0x68_0049B070();
	virtual void vfn_0x6C_0049B070(); virtual void vfn_0x70_0049B070(); virtual void vfn_0x74_0049B070(); virtual void vfn_0x78_0049B070();
	virtual void vfn_0x7C_0049B070(); virtual void vfn_0x80_0049B070(); virtual void vfn_0x84_0049B070(); virtual void vfn_0x88_0049B070();
	virtual void vfn_0x8C_0049B070(); virtual void vfn_0x90_0049B070(); virtual void vfn_0x94_0049B070(); virtual void vfn_0x98_0049B070();
	virtual void vfn_0x9C_0049B070(); virtual void vfn_0xA0_0049B070(); virtual void vfn_0xA4_0049B070(); virtual void vfn_0xA8_0049B070();
	virtual void vfn_0xAC_0049B070(); virtual void vfn_0xB0_0049B070(); virtual void vfn_0xB4_0049B070(); virtual void vfn_0xB8_0049B070();
	virtual void vfn_0xBC_0049B070(); virtual void vfn_0xC0_0049B070();
	virtual void SetCaption(const cIGZString &caption);   // +0xC4
};
class cIGZWinSpinner_0049B070
{
public:
	virtual void vfn_0x00_0049B070(); virtual void vfn_0x04_0049B070(); virtual void vfn_0x08_0049B070(); virtual void vfn_0x0C_0049B070();
	virtual void vfn_0x10_0049B070(); virtual void vfn_0x14_0049B070();
	virtual void SetSpinnerFlag(uint32_t flag, bool on);   // +0x18
	virtual void vfn_0x1C_0049B070();
	virtual int GetValue();   // +0x20
	virtual void SetValue(int value);   // +0x24
};
class cIGZWinOptGrp_0049B070
{
public:
	virtual void vfn_0x00_0049B070(); virtual void vfn_0x04_0049B070();
	virtual uint32_t Release();   // +0x08
	virtual void vfn_0x0C_0049B070(); virtual void vfn_0x10_0049B070(); virtual void vfn_0x14_0049B070(); virtual void vfn_0x18_0049B070();
	virtual void vfn_0x1C_0049B070(); virtual void vfn_0x20_0049B070(); virtual void vfn_0x24_0049B070(); virtual void vfn_0x28_0049B070();
	virtual void vfn_0x2C_0049B070(); virtual void vfn_0x30_0049B070();
	virtual int GetValue();   // +0x34
	virtual void SetValue(int value);   // +0x38
};
struct cGridCell_0049B070 { int column, row; };
class cIGZWinGrid_0049B070
{
public:
	virtual void vfn_0x00_0049B070(); virtual void vfn_0x04_0049B070();
	virtual uint32_t Release();   // +0x08
	virtual void vfn_0x0C_0049B070(); virtual void vfn_0x10_0049B070(); virtual void vfn_0x14_0049B070(); virtual void vfn_0x18_0049B070();
	virtual void vfn_0x1C_0049B070(); virtual void vfn_0x20_0049B070(); virtual void vfn_0x24_0049B070(); virtual void vfn_0x28_0049B070();
	virtual void vfn_0x2C_0049B070(); virtual void vfn_0x30_0049B070(); virtual void vfn_0x34_0049B070(); virtual void vfn_0x38_0049B070();
	virtual void vfn_0x3C_0049B070(); virtual void vfn_0x40_0049B070(); virtual void vfn_0x44_0049B070(); virtual void vfn_0x48_0049B070();
	virtual void vfn_0x4C_0049B070(); virtual void vfn_0x50_0049B070(); virtual void vfn_0x54_0049B070(); virtual void vfn_0x58_0049B070();
	virtual void vfn_0x5C_0049B070(); virtual void vfn_0x60_0049B070(); virtual void vfn_0x64_0049B070(); virtual void vfn_0x68_0049B070();
	virtual void vfn_0x6C_0049B070(); virtual void vfn_0x70_0049B070(); virtual void vfn_0x74_0049B070();
	virtual void ActLikeAListbox(int count, int width, int flags);   // +0x78
	virtual void vfn_0x7C_0049B070(); virtual void vfn_0x80_0049B070(); virtual void vfn_0x84_0049B070(); virtual void vfn_0x88_0049B070();
	virtual void vfn_0x8C_0049B070(); virtual void vfn_0x90_0049B070(); virtual void vfn_0x94_0049B070(); virtual void vfn_0x98_0049B070();
	virtual void vfn_0x9C_0049B070(); virtual void vfn_0xA0_0049B070();
	virtual void GetSelection(cGridCell_0049B070 *cells, int &count);   // +0xA4
	virtual void vfn_0xA8_0049B070(); virtual void vfn_0xAC_0049B070();
	virtual void AddCellToSelection(int column, int row, bool on);   // +0xB0
	virtual void vfn_0xB4_0049B070();
	virtual void ClearSelection();   // +0xB8
	virtual void vfn_0xBC_0049B070(); virtual void vfn_0xC0_0049B070(); virtual void vfn_0xC4_0049B070(); virtual void vfn_0xC8_0049B070();
	virtual void vfn_0xCC_0049B070(); virtual void vfn_0xD0_0049B070(); virtual void vfn_0xD4_0049B070(); virtual void vfn_0xD8_0049B070();
	virtual void vfn_0xDC_0049B070(); virtual void vfn_0xE0_0049B070(); virtual void vfn_0xE4_0049B070(); virtual void vfn_0xE8_0049B070();
	virtual void vfn_0xEC_0049B070(); virtual void vfn_0xF0_0049B070(); virtual void vfn_0xF4_0049B070(); virtual void vfn_0xF8_0049B070();
	virtual void vfn_0xFC_0049B070(); virtual void vfn_0x100_0049B070(); virtual void vfn_0x104_0049B070(); virtual void vfn_0x108_0049B070();
	virtual void vfn_0x10C_0049B070(); virtual void vfn_0x110_0049B070(); virtual void vfn_0x114_0049B070(); virtual void vfn_0x118_0049B070();
	virtual void vfn_0x11C_0049B070(); virtual void vfn_0x120_0049B070(); virtual void vfn_0x124_0049B070(); virtual void vfn_0x128_0049B070();
	virtual void vfn_0x12C_0049B070(); virtual void vfn_0x130_0049B070(); virtual void vfn_0x134_0049B070(); virtual void vfn_0x138_0049B070();
	virtual void vfn_0x13C_0049B070(); virtual void vfn_0x140_0049B070(); virtual void vfn_0x144_0049B070(); virtual void vfn_0x148_0049B070();
	virtual void vfn_0x14C_0049B070(); virtual void vfn_0x150_0049B070(); virtual void vfn_0x154_0049B070(); virtual void vfn_0x158_0049B070();
	virtual void vfn_0x15C_0049B070(); virtual void vfn_0x160_0049B070(); virtual void vfn_0x164_0049B070(); virtual void vfn_0x168_0049B070();
	virtual void vfn_0x16C_0049B070(); virtual void vfn_0x170_0049B070(); virtual void vfn_0x174_0049B070(); virtual void vfn_0x178_0049B070();
	virtual void vfn_0x17C_0049B070(); virtual void vfn_0x180_0049B070(); virtual void vfn_0x184_0049B070(); virtual void vfn_0x188_0049B070();
	virtual void vfn_0x18C_0049B070(); virtual void vfn_0x190_0049B070(); virtual void vfn_0x194_0049B070(); virtual void vfn_0x198_0049B070();
	virtual void vfn_0x19C_0049B070(); virtual void vfn_0x1A0_0049B070(); virtual void vfn_0x1A4_0049B070(); virtual void vfn_0x1A8_0049B070();
	virtual void vfn_0x1AC_0049B070(); virtual void vfn_0x1B0_0049B070(); virtual void vfn_0x1B4_0049B070(); virtual void vfn_0x1B8_0049B070();
	virtual void vfn_0x1BC_0049B070();
	virtual void SetCellTextValue(int column, int row, const char *text, uint32_t length, int kind, int data);   // +0x1C0
};
class cModalWindowHost_0049B070
{
public:
	virtual void vfn_0x00_0049B070(); virtual void vfn_0x04_0049B070(); virtual void vfn_0x08_0049B070(); virtual void vfn_0x0C_0049B070();
	virtual void vfn_0x10_0049B070(); virtual void vfn_0x14_0049B070();
	virtual void EndModal(cIGZWin *window);   // +0x18
	virtual void vfn_0x1C_0049B070(); virtual void vfn_0x20_0049B070(); virtual void vfn_0x24_0049B070();
	virtual void BeginModal(cIGZWin *window, bool on);   // +0x28
};
extern cModalWindowHost_0049B070 *gModalWindowHost_0049B070;  // 0xB43CE0
class cIGZWinMgr
{
public:
	virtual void vfn_0x00_0049B070(); virtual void vfn_0x04_0049B070(); virtual void vfn_0x08_0049B070(); virtual void vfn_0x0C_0049B070();
	virtual void vfn_0x10_0049B070(); virtual void vfn_0x14_0049B070(); virtual void vfn_0x18_0049B070(); virtual void vfn_0x1C_0049B070();
	virtual void vfn_0x20_0049B070(); virtual void vfn_0x24_0049B070(); virtual void vfn_0x28_0049B070(); virtual void vfn_0x2C_0049B070();
	virtual void vfn_0x30_0049B070(); virtual void vfn_0x34_0049B070(); virtual void vfn_0x38_0049B070(); virtual void vfn_0x3C_0049B070();
	virtual void vfn_0x40_0049B070(); virtual void vfn_0x44_0049B070(); virtual void vfn_0x48_0049B070(); virtual void vfn_0x4C_0049B070();
	virtual void vfn_0x50_0049B070(); virtual void vfn_0x54_0049B070(); virtual void vfn_0x58_0049B070(); virtual void vfn_0x5C_0049B070();
	virtual void vfn_0x60_0049B070(); virtual void vfn_0x64_0049B070(); virtual void vfn_0x68_0049B070(); virtual void vfn_0x6C_0049B070();
	virtual void vfn_0x70_0049B070(); virtual void vfn_0x74_0049B070(); virtual void vfn_0x78_0049B070(); virtual void vfn_0x7C_0049B070();
	virtual void vfn_0x80_0049B070(); virtual void vfn_0x84_0049B070(); virtual void vfn_0x88_0049B070(); virtual void vfn_0x8C_0049B070();
	virtual void vfn_0x90_0049B070();
	virtual void GZSetFocus(void *target);   // +0x94
	virtual void vfn_0x98_0049B070(); virtual void vfn_0x9C_0049B070(); virtual void vfn_0xA0_0049B070();
	virtual uint32_t DoModalWin(cIGZWin *window);   // +0xA4
};

struct cResourceKey_0049B070 { uint32_t type, group, instance; cResourceKey_0049B070(uint32_t t, uint32_t g, uint32_t i) : type(t), group(g), instance(i) {} };
extern cIGZWin *gUIParent_0049B070;                                                    // 0xB43DC8
cIGZWin *CreateDialog_0049B070(const cResourceKey_0049B070 &key, cIGZWin *parent, uint32_t windowID);  // 0x005F9390
extern const char *gNetworkNames_0049B070[16];                                          // 0xB094E8

// Four virtuals, 0x6C bytes: integrated constructor 0x00499E00
class cSC4NetworkLotConfiguration_0049B070 : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();             // +0x0C
	char pad_0x04[0x28];
	uint8_t connections[4];          // +0x2C
	uint8_t variant;                 // +0x30
	char pad_0x31[3];
	std::vector<bool> networks;      // +0x34
	std::vector<bool> wealths;       // +0x48
	float minSlope, maxSlope;        // +0x5C
	uint8_t edges;                   // +0x64
	uint8_t stages;                  // +0x65
};

// Bases and members as in the integrated constructor 0x00499E00: vtables at 0, +0xD8 and +0x128, four smart
// pointers from +0x1E8 on.
class cSC4LotEditorWindow_0049B070
{
public:
	virtual void vfn_0x00_0049B070();
	cIGZWinMgr *mWindowManager;          // +0x04
	char pad_0x08[0xd0];
};
class cSC4LotEditorSecondBase_0049B070        // +0xD8
{
public:
	virtual void vfn_0x00_0049B070();
	char pad_0x04[0x4c];
};
class cSC4LotEditorWinProc_0049B070           // +0x128
{
public:
	virtual void vfn_0x00_0049B070();
	char pad_0x04[0xbc];
};
class cSC4WinLotConfigurationEditor_0049B070 : public cSC4LotEditorWindow_0049B070, public cSC4LotEditorSecondBase_0049B070, public cSC4LotEditorWinProc_0049B070
{
public:
	void SetChanged_0049B070(bool changed);   // 0x00480590
};
class cSC4WinNetworkLotEditor_0049B070 : public cSC4WinLotConfigurationEditor_0049B070
{
public:
	void DoNetworkCompatibilitiesUI();

private:
	cRZAutoRefCount<cIGZUnknown> field_0x1E8;
	cRZAutoRefCount<cSC4NetworkLotConfiguration_0049B070> mData;  // +0x1EC, read through operator-> (member addresses fold as for this)
	cRZAutoRefCount<cIGZUnknown> field_0x1F0;
	cRZAutoRefCount<cIGZUnknown> field_0x1F4;
};

#pragma code_seg(".text$0049B070")
void cSC4WinNetworkLotEditor_0049B070::DoNetworkCompatibilitiesUI()
{
	cResourceKey_0049B070 key(0, 0x96a006b0, 0x49d55c68);
	// The parent is a local of its own, as in the matched dialogs of the lot editor (0x0047CC30, 0x00480D10): at
	// 0x0049B085 the key's address goes to eax while ecx still holds this, which is copied only afterwards.
	// With the global written as the argument, this is copied first and the address goes to ecx.
	cIGZWin *parent = gUIParent_0049B070;
	cIGZWin *dialog = CreateDialog_0049B070(key, parent, 0x49d55c68);
	if (!dialog)
		return;

	cIGZWinBtn_0049B070 *button = 0;
	cIGZWinGrid_0049B070 *networkList = 0;
	cIGZWinGrid_0049B070 *wealthList = 0;
	cIGZWinSpinner_0049B070 *variantSpinner = 0;
	cIGZWinSpinner_0049B070 *minSpinner = 0;
	cIGZWinSpinner_0049B070 *maxSpinner = 0;
	cIGZWinBtn_0049B070 *edgeButton = 0;
	cIGZWinOptGrp_0049B070 *stageOptions = 0;
	int left, top, width, height;
	for (int row = 0; row < 4; ++row)
	{
		for (int column = 0; column < 4; ++column)
		{
			if (dialog->GetChildAsRecursive(0x49d56570 + row * 4 + column, 0x8810, (void **)&button))
			{
				if (row == 0 && column == 0)
				{
					left = button->AsIGZWin()->GetL();
					top = button->AsIGZWin()->GetT();
					width = button->AsIGZWin()->GetW();
					height = button->AsIGZWin()->GetH();
				}
				else
					button->AsIGZWin()->GZWinMoveTo(left + width * column, top + height * row);
				cRZString caption;
				caption.Sprintf("%d:%d", column, row);
				button->SetCaption(caption);
				button->SetChecked((mData->connections[row] & (1 << column)) != 0);
				button->Release();
			}
		}
	}
	for (int edge = 0; edge < 4; ++edge)
	{
		if (dialog->GetChildAsRecursive(0x8c3bd6d9 + edge, 0x8810, (void **)&edgeButton))
		{
			edgeButton->SetChecked((mData->edges & (1 << edge)) != 0);
			edgeButton->Release();
		}
	}
	if (dialog->GetChildAsRecursive(0x2c3e4529, 0xa1336cc0, (void **)&stageOptions))
	{
		stageOptions->SetValue(mData->stages + 1);
		stageOptions->Release();
	}
	if (dialog->GetChildAs(0xaa81ba76, 0x612ce0c3, (void **)&variantSpinner))
	{
		variantSpinner->SetValue(mData->variant);
		variantSpinner->SetSpinnerFlag(0x4000, false);
	}
	if (dialog->GetChildAs(0x49405340, 0xdaa6b9be, (void **)&networkList))
	{
		int row = 0;
		cRZString number;
		cRZString name;
		networkList->ActLikeAListbox(2, 32, 0);
		networkList->ClearSelection();
		for (int i = 0; i < 16; ++i)
		{
			number.Sprintf("%d", i);
			name = gNetworkNames_0049B070[i];
			networkList->SetCellTextValue(0, row, number.data(), number.size(), 1, 0);
			networkList->SetCellTextValue(1, row, name.data(), name.size(), 1, 0);
			++row;
			if (mData->networks[i])
				networkList->AddCellToSelection(0, row - 1, true);
		}
	}
	if (dialog->GetChildAs(0x49405342, 0xdaa6b9be, (void **)&wealthList))
	{
		cRZString number;
		cRZString name;
		wealthList->ActLikeAListbox(2, 32, 0);
		wealthList->ClearSelection();
		number.Sprintf("%d", 0);
		name = "No Wealth";
		wealthList->SetCellTextValue(0, 0, number.data(), number.size(), 1, 0);
		wealthList->SetCellTextValue(1, 0, name.data(), name.size(), 1, 0);
		if (mData->wealths[0])
			wealthList->AddCellToSelection(0, 0, true);
		number.Sprintf("%d", 1);
		name = "Low Wealth";
		wealthList->SetCellTextValue(0, 1, number.data(), number.size(), 1, 0);
		wealthList->SetCellTextValue(1, 1, name.data(), name.size(), 1, 0);
		if (mData->wealths[1])
			wealthList->AddCellToSelection(0, 1, true);
		number.Sprintf("%d", 2);
		name = "Medium Wealth";
		wealthList->SetCellTextValue(0, 2, number.data(), number.size(), 1, 0);
		wealthList->SetCellTextValue(1, 2, name.data(), name.size(), 1, 0);
		if (mData->wealths[2])
			wealthList->AddCellToSelection(0, 2, true);
		number.Sprintf("%d", 3);
		name = "High Wealth";
		wealthList->SetCellTextValue(0, 3, number.data(), number.size(), 1, 0);
		wealthList->SetCellTextValue(1, 3, name.data(), name.size(), 1, 0);
		if (mData->wealths[3])
			wealthList->AddCellToSelection(0, 3, true);
	}
	if (dialog->GetChildAs(0xaa11986e, 0x612ce0c3, (void **)&minSpinner))
	{
		minSpinner->SetValue((int)mData->minSlope);
		minSpinner->SetSpinnerFlag(0x4000, false);
	}
	if (dialog->GetChildAs(0xaa11986f, 0x612ce0c3, (void **)&maxSpinner))
	{
		maxSpinner->SetValue((int)mData->maxSlope);
		maxSpinner->SetSpinnerFlag(0x4000, false);
	}

	gModalWindowHost_0049B070->BeginModal(dialog, true);
	uint32_t result = mWindowManager->DoModalWin(dialog);
	gModalWindowHost_0049B070->EndModal(dialog);
	mWindowManager->GZSetFocus(this);
	if (result == 0x42b7c356)
	{
		int count = 0;  // the binary stores 0 in this slot before the loops (0x0049BA34) and 32 before each GetSelection
		for (int row = 0; row < 4; ++row)
		{
			mData->connections[row] = 0;
			for (int column = 0; column < 4; ++column)
			{
				if (dialog->GetChildAsRecursive(0x49d56570 + row * 4 + column, 0x8810, (void **)&button))
				{
					if (button->IsChecked())
						mData->connections[row] |= 1 << column;
					button->Release();
				}
			}
		}
		mData->variant = variantSpinner->GetValue();

		cGridCell_0049B070 cells[32];
		count = 32;
		networkList->GetSelection(cells, count);
		std::fill(mData->networks.begin(), mData->networks.end(), false);
		for (int i = 0; i < count; ++i)
			mData->networks[cells[i].row] = true;
		count = 32;
		wealthList->GetSelection(cells, count);
		std::fill(mData->wealths.begin(), mData->wealths.end(), false);
		for (int i = 0; i < count; ++i)
			mData->wealths[cells[i].row] = true;

		mData->minSlope = (float)minSpinner->GetValue();
		mData->maxSlope = (float)maxSpinner->GetValue();
		mData->edges = 0;
		for (int edge = 0; edge < 4; ++edge)
		{
			if (dialog->GetChildAsRecursive(0x8c3bd6d9 + edge, 0x8810, (void **)&edgeButton))
			{
				if (edgeButton->IsChecked())
					mData->edges |= 1 << edge;
				edgeButton->Release();
			}
		}
		if (dialog->GetChildAsRecursive(0x2c3e4529, 0xa1336cc0, (void **)&stageOptions))
		{
			mData->stages = stageOptions->GetValue() - 1;
			stageOptions->Release();
		}
		SetChanged_0049B070(true);
	}
	if (networkList)
	{
		networkList->Release();
		networkList = 0;
	}
	if (wealthList)
	{
		wealthList->Release();
		wealthList = 0;
	}
	dialog->Shutdown();
	dialog->Release();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
