// codegen-only: no vtable store for the string interfaces (define and novtable), both plain forms were tested in this file
#define GZ_UNKNOWN_NOVTABLE
#include <string>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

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
	cRZString() : refCount(0) {}   // (game code inlines it)
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1);
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src) : std::string(src.Data(), src.Strlen()), refCount(0) {}
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src) : std::string(src), refCount(0) {}
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	virtual ~cRZString() {}

	void MakeLower();
	cRZString Mid(uint32_t position, uint32_t count) const;   // 0x0090EA57
	bool BeginsWith(const char *prefix, uint32_t length);   // 0x0090E443
	cRZString SplitToken(const char *delimiters);   // 0x0090E98C (d16)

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

class cSC4TutorialTask_004439F0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004439F0(); virtual void vfn_0x10_004439F0(); virtual void vfn_0x14(); virtual void vfn_0x18_004439F0(); virtual void vfn_0x1c_004439F0(); 
	virtual cIGZString *GetText();   // +0x20
	virtual void vfn_0x24_004439F0(); virtual void vfn_0x28_004439F0(); virtual void vfn_0x2c_004439F0(); virtual void vfn_0x30(); virtual void vfn_0x34_004439F0(); 
	virtual void Reset();            // +0x38
	virtual void vfn_0x3c(); virtual void vfn_0x40_004439F0(); virtual void vfn_0x44_004439F0(); virtual void vfn_0x48_004439F0(); virtual void vfn_0x4c_004439F0(); virtual void vfn_0x50_004439F0(); virtual void vfn_0x54_004439F0(); 
	virtual uint32_t GetPictureID(); // +0x58
};
class cIGZWin;
class cIGZWinGen_004439F0 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();   // +0x0c
};
class cIGZWin : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004439F0();
	virtual void vfn_0x10_004439F0(); virtual void vfn_0x14(); virtual void vfn_0x18_004439F0(); virtual void vfn_0x1c_004439F0(); virtual void vfn_0x20(); virtual void vfn_0x24_004439F0(); virtual void vfn_0x28_004439F0(); virtual void vfn_0x2c_004439F0(); virtual void vfn_0x30(); virtual void vfn_0x34_004439F0(); virtual void vfn_0x38_004439F0(); virtual void vfn_0x3c(); virtual void vfn_0x40_004439F0(); virtual void vfn_0x44_004439F0(); virtual void vfn_0x48_004439F0(); virtual void vfn_0x4c_004439F0(); virtual void vfn_0x50_004439F0(); virtual void vfn_0x54_004439F0(); virtual void vfn_0x58_004439F0(); virtual void vfn_0x5c_004439F0(); virtual void vfn_0x60_004439F0(); virtual void vfn_0x64_004439F0(); virtual void vfn_0x68_004439F0(); virtual void vfn_0x6c_004439F0(); virtual void vfn_0x70_004439F0(); virtual void vfn_0x74_004439F0(); virtual void vfn_0x78_004439F0(); virtual void vfn_0x7c_004439F0(); virtual void vfn_0x80_004439F0(); virtual void vfn_0x84_004439F0(); virtual void vfn_0x88_004439F0(); virtual void vfn_0x8c_004439F0(); virtual void vfn_0x90_004439F0(); virtual void vfn_0x94_004439F0(); virtual void vfn_0x98_004439F0(); virtual void vfn_0x9c_004439F0(); virtual void vfn_0xa0_004439F0(); 
	virtual int GetW();                 // +0xa4
	virtual void vfn_0xa8_004439F0(); virtual void vfn_0xac_004439F0(); virtual void vfn_0xb0_004439F0(); virtual void vfn_0xb4_004439F0(); virtual void vfn_0xb8_004439F0(); virtual void vfn_0xbc_004439F0(); virtual void vfn_0xc0_004439F0(); virtual void vfn_0xc4_004439F0(); virtual void vfn_0xc8_004439F0(); virtual void vfn_0xcc_004439F0(); virtual void vfn_0xd0_004439F0(); virtual void vfn_0xd4_004439F0(); virtual void vfn_0xd8_004439F0(); virtual void vfn_0xdc_004439F0(); 
	virtual bool GZWinMoveTo(int x, int y);   // +0xe0
};
class cISC4HTMLText_004439F0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004439F0(); virtual void vfn_0x10_004439F0(); virtual void vfn_0x14(); virtual void vfn_0x18_004439F0(); virtual void vfn_0x1c_004439F0(); virtual void vfn_0x20(); virtual void vfn_0x24_004439F0(); virtual void vfn_0x28_004439F0(); virtual void vfn_0x2c_004439F0(); virtual void vfn_0x30(); virtual void vfn_0x34_004439F0(); virtual void vfn_0x38_004439F0(); virtual void vfn_0x3c(); virtual void vfn_0x40_004439F0(); virtual void vfn_0x44_004439F0(); virtual void vfn_0x48_004439F0(); virtual void vfn_0x4c_004439F0(); virtual void vfn_0x50_004439F0(); virtual void vfn_0x54_004439F0(); 
	virtual bool SetText(const std::string &text, const char *source);   // +0x58
};
class cISC4Simulator_004439F0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004439F0(); virtual void vfn_0x10_004439F0(); virtual void vfn_0x14(); virtual void vfn_0x18_004439F0(); virtual void vfn_0x1c_004439F0(); virtual void vfn_0x20(); virtual void vfn_0x24_004439F0(); virtual void vfn_0x28_004439F0(); virtual void vfn_0x2c_004439F0(); 
	virtual void vfn_0x30();
	virtual void vfn_0x34_004439F0(); virtual void vfn_0x38_004439F0(); 
	virtual bool vfn_0x3c();
};
extern cISC4Simulator_004439F0 *gService_00B43D5C_004439F0;
class cISC4View3DWin_004439F0 : public cIGZUnknown   // +0x0c as cIGZWin
{
public:
	virtual cIGZWin *AsIGZWin();   // +0x0c
	virtual void vfn_0x10_004439F0(); virtual void vfn_0x14(); virtual void vfn_0x18_004439F0(); virtual void vfn_0x1c_004439F0(); 
	virtual void vfn_0x20(uint32_t id);
};
extern cISC4View3DWin_004439F0 *gView3DWin_004439F0;   // 0x00B43DC4
class cISC424HourClock_004439F0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004439F0(); virtual void vfn_0x10_004439F0();
	virtual void vfn_0x14(int value);
};
extern cISC424HourClock_004439F0 *gService_00B43DBC_004439F0;
extern const char gText_00B213E4_004439F0[];   // zero-initialised data, type unknown

struct cGZPoint_004439F0 { int x, y; cGZPoint_004439F0() {} cGZPoint_004439F0(int x_, int y_) : x(x_), y(y_) {} };

class cSC4TutorialUIWinProc_004439F0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004439F0(); virtual void vfn_0x10_004439F0(); virtual void vfn_0x14(); virtual void vfn_0x18_004439F0(); 
	virtual void ShowUIHintsForUsers_004439F0();   // +0x1c
	virtual void vfn_0x20();
	virtual cSC4TutorialTask_004439F0 *GetCurrentTask_004439F0();   // +0x24
	bool ReStartCurrentTask();
private:
	void DoSpecialDocumentProcessing_004439F0(cRZString &text);   // 0x00443410
	char pad_0x04[0x10 - 4];
	cRZAutoRefCount<cIGZWinGen_004439F0> mpWindow;             // +0x10
	cRZAutoRefCount<cISC4HTMLText_004439F0> mpTextWindow;   // +0x14
	char pad_0x18[0x3c - 0x18];
	cGZPoint_004439F0 mPosition;                            // +0x3c
};

#pragma code_seg(".text$004439F0")
bool cSC4TutorialUIWinProc_004439F0::ReStartCurrentTask()
{
	cSC4TutorialTask_004439F0 *task = GetCurrentTask_004439F0();
	if (task)
	{
		{
			cRZString text(*task->GetText());
			if (mpTextWindow)
			{
				mpTextWindow->SetText(text, gText_00B213E4_004439F0);
				DoSpecialDocumentProcessing_004439F0(text);
			}
		}
		task->Reset();
		ShowUIHintsForUsers_004439F0();
		if (gService_00B43D5C_004439F0->vfn_0x3c())
			gService_00B43D5C_004439F0->vfn_0x30();
		cISC4View3DWin_004439F0 *view = gView3DWin_004439F0;
		if (view)
		{
			view->vfn_0x20(task->GetPictureID());
			cIGZWin *viewWindow = view->AsIGZWin();
			mPosition = cGZPoint_004439F0(viewWindow->GetW() - mpWindow->AsIGZWin()->GetW(), 0);
			mpWindow->AsIGZWin()->GZWinMoveTo(mPosition.x, mPosition.y);
		}
		gService_00B43DBC_004439F0->vfn_0x14(1);
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
