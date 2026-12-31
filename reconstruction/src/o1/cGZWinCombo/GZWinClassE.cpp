// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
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

// Only the smaller methods are written here.
class cIGZChildE : public cIGZUnknown
{
public:
	virtual void S3() = 0; virtual void S4() = 0; virtual void S5() = 0; virtual void S6() = 0;
	virtual void S7() = 0; virtual void S8() = 0;
	virtual bool SetFont(cIGZFont *font) = 0;   // slot 9
	virtual void S10() = 0; virtual void S11() = 0;
	virtual bool SetColor(uint32_t index, uint32_t color) = 0;   // slot 12
	virtual void S13() = 0; virtual void S14() = 0; virtual void S15() = 0; virtual void S16() = 0;
	virtual void S17() = 0; virtual void S18() = 0; virtual void S19() = 0; virtual void S20() = 0;
	virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0; virtual void S24() = 0;
	virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0; virtual void S28() = 0;
	virtual void S29() = 0; virtual void S30() = 0; virtual void S31() = 0; virtual void S32() = 0;
	virtual void S33() = 0; virtual void S34() = 0; virtual void S35() = 0; virtual void S36() = 0;
	virtual void S37() = 0; virtual void S38() = 0; virtual void S39() = 0; virtual void S40() = 0;
	virtual void S41() = 0; virtual void S42() = 0; virtual void S43() = 0; virtual void S44() = 0;
	virtual void S45() = 0; virtual void S46() = 0; virtual void S47() = 0; virtual void S48() = 0;
	virtual void S49() = 0; virtual void S50() = 0; virtual void S51() = 0; virtual void S52() = 0;
	virtual void S53() = 0; virtual void S54() = 0; virtual void S55() = 0; virtual void S56() = 0;
	virtual void S57() = 0; virtual void S58() = 0; virtual void S59() = 0; virtual void S60() = 0;
	virtual void S61() = 0; virtual void S62() = 0; virtual void S63() = 0; virtual void S64() = 0;
	virtual void S65() = 0; virtual void S66() = 0; virtual void S67() = 0; virtual void S68() = 0;
	virtual void S69() = 0; virtual void S70() = 0; virtual void S71() = 0; virtual void S72() = 0;
	virtual void S73() = 0; virtual void S74() = 0; virtual void S75() = 0;
	virtual void SetFlagA(bool value) = 0;   // slot 76
	virtual void S77() = 0;
	virtual void SetFlagB(bool value) = 0;   // slot 78
};

extern const float gFloatMin;   // 0x00A81054
extern const float gFloatMax;   // 0x00A81228

class cIGZWinE : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
	virtual void S4() = 0;
	virtual cIGZChildE *GetChild() = 0;   // slot 5
	virtual void AddFlag(uint32_t mask) = 0;
	virtual void SetFlags(uint32_t flags) = 0;   // slot 7
	virtual void ClearFlag(uint32_t mask) = 0;
	virtual void S9() = 0;
	virtual uint32_t GetFlags() = 0;
	virtual void SetFont(cIGZFont *font) = 0;   // slot 11
	virtual bool SetColor(int32_t index, uint32_t color) = 0;
	virtual bool GetColor(int32_t index, uint32_t *color) = 0;
	virtual uint32_t GetColorRaw(int32_t index) = 0;
	virtual bool ClearColor(int32_t index) = 0;
	virtual bool SetValue28(uint32_t value) = 0;
	virtual bool GetValue28(uint32_t *value) = 0;
	virtual bool SetFloat(float value) = 0;
	virtual bool GetFloat(float *value) = 0;
	virtual bool GetBool() = 0;
	virtual bool SetBool(bool value) = 0;
	virtual bool SetValue30(uint32_t value) = 0;
	virtual bool GetValue30(uint32_t *value) = 0;
	virtual bool RemoveItem(int32_t index) = 0;
	virtual bool SelectItem(int32_t index) = 0;
	virtual void S26() = 0;
	virtual void S27() = 0;
	virtual void S28() = 0;
	virtual bool GetSelected(int32_t *index, uint32_t arg) = 0;
	virtual void S30() = 0;
	virtual bool S31(uint32_t a, cIGZWin *b) = 0;
	virtual void S32() = 0;
	virtual void S33() = 0;
	virtual void S34() = 0;
	virtual bool SetValue58(uint32_t value) = 0;
	virtual bool GetValue58(uint32_t *value) = 0;
	virtual bool SetByte5C(bool value) = 0;
	virtual bool GetByte5C(bool *value) = 0;
	virtual bool SetBytes5D(int8_t a, int8_t b) = 0;
	virtual bool GetBytes5D(int8_t *a, int8_t *b) = 0;
	virtual bool GetMinMax(int32_t *out) = 0;
};

class cGZWinE : public cGZWin, public cIGZWinE
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual void SetFillColor(uint32_t color);
	virtual cIGZChildE *GetChildEdit();   // slot 151
	virtual bool Extra152();
	virtual bool Extra153(int32_t index, uint32_t *out);
	virtual void ResizeChild(int32_t width, int32_t height);   // slot 154
	virtual bool Extra155();
	virtual bool PostSelectionChanged();   // slot 156

	// the interface methods
	virtual cIGZWin *AsIGZWin();
	virtual cIGZChildE *GetChild();
	virtual void AddFlag(uint32_t mask);
	virtual void SetFlags(uint32_t newFlags);
	virtual void ClearFlag(uint32_t mask);
	virtual uint32_t GetFlags();
	virtual void SetFont(cIGZFont *newFont);
	virtual bool SetColor(int32_t index, uint32_t color);
	virtual bool GetColor(int32_t index, uint32_t *color);
	virtual uint32_t GetColorRaw(int32_t index);
	virtual bool ClearColor(int32_t index);
	virtual bool SetValue28(uint32_t value);
	virtual bool GetValue28(uint32_t *value);
	virtual bool SetFloat(float value);
	virtual bool GetFloat(float *value);
	virtual bool GetBool();
	virtual bool SetBool(bool value);
	virtual bool SetValue30(uint32_t value);
	virtual bool GetValue30(uint32_t *value);
	virtual bool SetValue58(uint32_t value);
	virtual bool GetValue58(uint32_t *value);
	virtual bool SetByte5C(bool value);
	virtual bool GetByte5C(bool *value);
	virtual bool SetBytes5D(int8_t a, int8_t b);
	virtual bool GetBytes5D(int8_t *a, int8_t *b);

protected:
	uint32_t flags;        // +0xDC
	uint32_t fieldE0, fieldE4, fieldE8, fieldEC;
	cIGZFont *font;        // +0xF0
	uint32_t colors[3];    // +0xF4
	uint32_t value28;      // +0x100
	float floatValue;      // +0x104
	uint32_t value30;      // +0x108
	bool flag34;           // +0x10C
	uint8_t pad10D[0x130 - 0x10D];
	uint32_t value58;      // +0x130
	bool flag5C;           // +0x134
	int8_t byte5D, byte5E; // +0x135
	bool dirty;            // +0x137
};

#pragma code_seg(".text$009CE74A")
bool cGZWinE::QueryInterface(uint32_t iid, void **outPtr)
{
	bool found = (iid == 0x412CE496);
	if (found)
	{
		if (!outPtr)
			return false;
		*outPtr = static_cast<cIGZWinE *>(this);
		AddRef();
		return true;
	}
	return cGZWin::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$009CE781")
cIGZChildE *cGZWinE::GetChild()
{
	cIGZChildE *child = GetChildEdit();
	if (child)
		return child;
	if (Extra152())
		return GetChildEdit();
	return 0;
}

#pragma code_seg(".text$009CE973")
void cGZWinE::AddFlag(uint32_t mask)
{
	if (!(mask & flags))
		SetFlags(flags | mask);
}

#pragma code_seg(".text$009CE9A5")
void cGZWinE::SetFlags(uint32_t newFlags)
{
	if (newFlags == flags)
		return;
	uint32_t changed = flags ^ newFlags;
	flags = newFlags;
	if (changed & 1)
		dirty = true;
}

#pragma code_seg(".text$009CE98B")
void cGZWinE::ClearFlag(uint32_t mask)
{
	if (mask & flags)
		SetFlags(flags & ~mask);
}

#pragma code_seg(".text$009CEC0B")
void cGZWinE::SetFont(cIGZFont *newFont)
{
	if (font)
		font->Release();
	font = newFont;
	if (newFont)
		newFont->AddRef();
	cIGZChildE *child = GetChildEdit();
	if (child)
		child->SetFont(font);
}

#pragma code_seg(".text$009CEAA2")
bool cGZWinE::SetColor(int32_t index, uint32_t color)
{
	if (index < 0 || index >= 3)
		return false;
	bool changed = colors[index] != color;
	colors[index] = color;
	if (changed)
	{
		InvalidateSelfAndParents();
		cIGZChildE *child = GetChildEdit();
		if (child)
		{
			uint32_t id;
			switch (index)
			{
			case 0:
				id = 0;
				break;
			case 1:
				id = 2;
				break;
			case 2:
				id = 4;
				break;
			default:
				return false;
			}
			child->SetColor(id, color);
		}
	}
	return true;
}

#pragma code_seg(".text$009CEB16")
bool cGZWinE::GetColor(int32_t index, uint32_t *color)
{
	uint32_t c = colors[index];
	if (c != 0xDEADBEEF)
	{
		*color = c;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009CEB0B")
uint32_t cGZWinE::GetColorRaw(int32_t index)
{
	return colors[index];
}

#pragma code_seg(".text$009CEB34")
bool cGZWinE::ClearColor(int32_t index)
{
	return SetColor(index, 0xDEADBEEF);
}

#pragma code_seg(".text$009CEC8A")
bool cGZWinE::SetValue28(uint32_t value)
{
	value28 = value;
	cIGZChildE *child = GetChildEdit();
	if (child)
		child->SetColor(5, value28);
	return true;
}

#pragma code_seg(".text$009CECB8")
bool cGZWinE::GetValue28(uint32_t *value)
{
	uint32_t v = value28;
	if (v != 0xDEADBEEF)
	{
		*value = v;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009CECD1")
bool cGZWinE::SetFloat(float value)
{
	floatValue = value;
	if (floatValue < gFloatMin)
		floatValue = 0;
	if (floatValue > gFloatMax)
		floatValue = 1;
	return true;
}

#pragma code_seg(".text$009CED04")
bool cGZWinE::GetFloat(float *value)
{
	*value = floatValue;
	return true;
}

#pragma code_seg(".text$009CEC4A")
bool cGZWinE::GetBool()
{
	return flag34;
}

#pragma code_seg(".text$009CEC4E")
bool cGZWinE::SetBool(bool value)
{
	cIGZChildE *child = GetChildEdit();
	if (child)
	{
		if (value)
			child->SetFlagA(true);
		else
			child->SetFlagB(true);
	}
	flag34 = value;
	return true;
}

#pragma code_seg(".text$009CED12")
bool cGZWinE::SetValue30(uint32_t value)
{
	value30 = value;
	return true;
}

#pragma code_seg(".text$009CED1E")
bool cGZWinE::GetValue30(uint32_t *value)
{
	*value = value30;
	return true;
}

#pragma code_seg(".text$009CEA7A")
bool cGZWinE::SetValue58(uint32_t value)
{
	value58 = value;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009CEA94")
bool cGZWinE::GetValue58(uint32_t *value)
{
	*value = value58;
	return true;
}

#pragma code_seg(".text$009CEB45")
bool cGZWinE::SetByte5C(bool value)
{
	flag5C = value;
	ResizeChild(GetW(), GetH());
	return true;
}

#pragma code_seg(".text$009CEB79")
bool cGZWinE::GetByte5C(bool *value)
{
	*value = flag5C;
	return true;
}

#pragma code_seg(".text$009CEBF4")
bool cGZWinE::GetBytes5D(int8_t *a, int8_t *b)
{
	*a = byte5D;
	*b = byte5E;
	return true;
}

#pragma code_seg(".text$009CED2C")
bool cGZWinE::GZOnMouseDownL(int32_t x, int32_t z, uint32_t mouseFlags)
{
	Extra155();
	return true;
}

#pragma code_seg(".text$009CF071")
bool cGZWinE::PostSelectionChanged()
{
	SendMsg(notificationTarget, 3, 0xE8711255, GetID(), 0);
	return true;
}
#pragma code_seg()
