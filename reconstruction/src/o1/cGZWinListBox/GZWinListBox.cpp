// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
#include <algorithm>
#include "cGZWinListBox.h"

#pragma warning(disable: 4716)

#pragma code_seg(".text$009C83DE")
bool cGZWinListBox::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 0x4132242B)
	{
		if (!outPtr)
			return false;
		*outPtr = static_cast<cIGZWinListBox *>(this);
		AddRef();
		return true;
	}
	return cGZWin::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$009C85EE")
bool cGZWinListBox::Shutdown()
{
	HideWindow();
	if (obj114)
	{
		obj114->Release();
		obj114 = 0;
	}
	if (obj118)
	{
		obj118->Release();
		obj118 = 0;
	}
	if (obj10)
	{
		obj10->Release();
		obj10 = 0;
	}
	if (obj134)
	{
		obj134->Release();
		obj134 = 0;
	}
	if (obj138)
	{
		obj138->Release();
		obj138 = 0;
	}
	return cGZWin::Shutdown();
}

#pragma code_seg(".text$009C8783")
void cGZWinListBox::SetFlag35(bool v)
{
	flag10D = v;
	flag10E = 0;
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C879F")
bool cGZWinListBox::GetFlag35()
{
	return flag10D;
}

#pragma code_seg(".text$009C87A3")
void cGZWinListBox::SetFlag36(bool v)
{
	flag10E = v;
	flag10D = 0;
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C87BF")
bool cGZWinListBox::GetFlag36()
{
	return flag10E;
}

#pragma code_seg(".text$009C87C3")
void cGZWinListBox::SetColors2(uint32_t a, uint32_t b)
{
	color124 = ConvertNativeToPackedRGB(a);
	color128 = ConvertNativeToPackedRGB(b);
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C87FE")
bool cGZWinListBox::GetColors2(uint32_t *a, uint32_t *b)
{
	if (color124 != 0xDEADBEEF && color128 != 0xDEADBEEF)
	{
		*a = ConvertPackedRGBToNative(color124);
		*b = ConvertPackedRGBToNative(color128);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C8848")
bool cGZWinListBox::SetBytes54(uint8_t a, uint8_t b)
{
	b12C = a;
	b12D = b;
	Ext5();
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C8877")
bool cGZWinListBox::GetBytes54(uint8_t *a, uint8_t *b)
{
	*a = b12C;
	*b = b12D;
	return true;
}

#pragma code_seg(".text$009C888E")
bool cGZWinListBox::SetBytes56(uint8_t a, uint8_t b)
{
	b12E = a;
	b12F = b;
	Ext5();
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C88BD")
bool cGZWinListBox::GetBytes56(uint8_t *a, uint8_t *b)
{
	*a = b12E;
	*b = b12F;
	return true;
}

#pragma code_seg(".text$009C88D4")
void cGZWinListBox::SetByte37(bool v)
{
	flag10F = v;
}

#pragma code_seg(".text$009C88DE")
bool cGZWinListBox::GetByte37()
{
	return flag10F;
}

#pragma code_seg(".text$009C88E2")
void cGZWinListBox::SetObj40(cIGZUnknown *obj)
{
	if (obj)
		obj->AddRef();
	if (obj118)
		obj118->Release();
	obj118 = obj;
}

#pragma code_seg(".text$009C8934")
void cGZWinListBox::SetObj10(cIGZUnknown *obj)
{
	if (obj)
		obj->AddRef();
	if (obj10)
		obj10->Release();
	obj10 = obj;
	Ext5();
}

#pragma code_seg(".text$009C8969")
bool cGZWinListBox::SetColorIdx(int32_t index, uint32_t color)
{
	if (index >= 0 && index < 3)
	{
		bool same = colors[index] == color;
		colors[index] = color;
		if (same)
			InvalidateSelfAndParents();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C89A4")
bool cGZWinListBox::GetColorIdx(int32_t index, uint32_t *color)
{
	if (index >= 0 && index < 3 && colors[index] != 0xDEADBEEF)
	{
		*color = colors[index];
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C89CB")
bool cGZWinListBox::ClearColorIdx(int32_t index)
{
	return SetColorIdx(index, 0xDEADBEEF);
}

#pragma code_seg(".text$009C89DF")
void cGZWinListBox::SetColorC(uint32_t color)
{
	colorC = ConvertNativeToPackedRGB(color);
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C8A09")
bool cGZWinListBox::GetColorC(uint32_t *color)
{
	if (colorC == 0xDEADBEEF)
		return false;
	*color = ConvertPackedRGBToNative(colorC);
	return true;
}

#pragma code_seg(".text$009C8A31")
void cGZWinListBox::SetByte5A(bool v)
{
	b132 = v;
}

#pragma code_seg(".text$009C8A3B")
bool cGZWinListBox::GetByte5A()
{
	return b132;
}

#pragma code_seg(".text$009C8A3F")
void cGZWinListBox::SetAlpha(float value)
{
	alpha = value;
	if (alpha > 1.0f)
		alpha = 1.0f;
	if (alpha < 0.0f)
		alpha = 0.0f;
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C8BB0")
bool cGZWinListBox::Ext1(int32_t arg)
{
	if (!IsMouseCaptured())
		Slot28(arg);
	return false;
}

#pragma code_seg(".text$009C8D71")
bool cGZWinListBox::IsIndexVisible(int32_t index)
{
	return index >= unk100 && index < unkFC + unk100;
}

#pragma code_seg(".text$009C8E29")
bool cGZWinListBox::ScrollToTop()
{
	if (GetCount() > 0)
	{
		SetTop(0);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C8E46")
bool cGZWinListBox::ScrollToBottom()
{
	int32_t n = GetCount();
	if (n > 0)
	{
		if (unkFC >= n)
			SetTop(0);
		else
			SetTop(n - unkFC);
	}
	return true;
}

#pragma code_seg(".text$009C8E72")
bool cGZWinListBox::SelectPrev()
{
	if (GetCount() != 0 && unkF8 > 0 && unkF8 != -1)
	{
		SelectItem(unkF8 - 1, false);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C8E9D")
bool cGZWinListBox::SelectNext()
{
	int32_t n = GetCount();
	if (n > 0 && unkF8 < n - 1)
	{
		SelectItem(unkF8 + 1, false);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C8F3C")
void cGZWinListBox::Slot14()
{
	if (!b10C)
	{
		b10C = 1;
		Slot16();
	}
}

#pragma code_seg(".text$009C8F69")
int32_t cGZWinListBox::GetCount()
{
	return unk164;
}

#pragma code_seg(".text$009C8F70")
bool cGZWinListBox::SetByte30(uint8_t v)
{
	unk108 = v;
	Ext5();
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C8666")
void cGZWinListBox::Ext5()
{
	count = unk108;
	if (obj118)
		count = LB_MAX(count, ((cIGZBuffer *)obj118)->Height());
	if (obj10)
		count = LB_MAX(count, ((cIGZLBMeasureB *)obj10)->Measure());
	if (count == 0)
		unkFC = 0;
	else
		unkFC = (GetH() - b12F * 2) / count;
}

#pragma code_seg(".text$009C8D8F")
void cGZWinListBox::ScrollIntoView(int32_t index)
{
	if (index < unk100)
		SetTop(index);
	else if (index > unk100 + unkFC - 1)
		SetTop(index - unkFC + 1);
	Ext9();
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C8DD1")
void cGZWinListBox::SetTop(int32_t v)
{
	unk100 = v;
	if (GetCount() > unkFC && unk100 > GetCount() - unkFC)
		unk100 = GetCount() - unkFC;
	if (unk100 < 0)
		unk100 = 0;
	Ext9();
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C912B")
bool cGZWinListBox::SetBytes58(uint8_t a, uint8_t b)
{
	b130 = a;
	b131 = b;
	return true;
}

#pragma code_seg(".text$009C913E")
bool cGZWinListBox::GetBytes58(uint8_t *a, uint8_t *b)
{
	*a = b130;
	*b = b131;
	return true;
}

#pragma code_seg(".text$009C9155")
void cGZWinListBox::RemoveScrollBar(bool a, bool b)
{
	if (a)
	{
		cIGZWin *w = GetChildWindowFromID(0x4377EA2C);
		if (w)
			ChildDelete(w);
	}
	if (b)
	{
		cIGZWin *w = GetChildWindowFromID(0x4377EA2D);
		if (w)
			ChildDelete(w);
	}
}

#pragma code_seg(".text$009C919E")
bool cGZWinListBox::SetFlag160(bool v)
{
	b160 = v;
	return true;
}

#pragma code_seg(".text$009C91AD")
bool cGZWinListBox::GetFlag160()
{
	return b160;
}

#pragma code_seg(".text$009C91EE")
bool cGZWinListBox::Ext13()
{
	if (b160)
		PostMsg(notificationTarget, 3, 0x08710E0F, GetID(), Slot12());
	else
		SendMsg(notificationTarget, 3, 0x08710E0F, GetID(), Slot12());
	return true;
}

#pragma code_seg(".text$009C924E")
bool cGZWinListBox::Ext14()
{
	if (b160)
		PostMsg(notificationTarget, 3, 0x08710E10, GetID(), Slot12());
	else
		SendMsg(notificationTarget, 3, 0x08710E10, GetID(), Slot12());
	return true;
}

#pragma code_seg(".text$009C92AE")
cIGZAsWinObj *cGZWinListBox::Child92AE()
{
	cIGZAsWinObj *p = 0;
	if (GetChildAs(0x4377EA2C, 0x61325A2D, (void **)&p))
	{
		p->Release();
		return p;
	}
	return 0;
}

#pragma code_seg(".text$009C92E1")
cIGZAsWinObj *cGZWinListBox::Child92E1()
{
	cIGZAsWinObj *p = 0;
	if (GetChildAs(0x4377EA2D, 0x61325A2D, (void **)&p))
	{
		p->Release();
		return p;
	}
	return 0;
}

#pragma code_seg(".text$009C9379")
uint32_t cGZWinListBox::SetFlag(uint32_t flag, bool value)
{
	if (flag == 2)
	{
		cIGZAsWinObj *a = Child92AE();
		if (a)
			a->AsIGZWin()->SetFlag(2, value);
		cIGZAsWinObj *b = Child92E1();
		if (b)
			b->AsIGZWin()->SetFlag(2, value);
	}
	return cGZWin::SetFlag(flag, value);
}

#pragma code_seg(".text$009C8EC4")
bool cGZWinListBox::PageUp()
{
	if (GetCount() > 0)
	{
		int32_t s = unk100 - unkFC + 1;
		if (s < 0)
			s = 0;
		SetTop(s);
		SelectItem(s, false);
	}
	return true;
}

#pragma code_seg(".text$009C8EF3")
bool cGZWinListBox::PageDown()
{
	int32_t s = unk100;
	int32_t n = GetCount();
	if (n > 0)
	{
		int32_t lim = n - unkFC;
		if (unk100 < lim)
		{
			s = s + unkFC - 1;
			if (unk100 > n - unkFC)
				s = lim;
			SetTop(s);
			SelectItem(unkFC + s, false);
		}
	}
	return true;
}

#pragma code_seg(".text$009CA883")
cGZWinListBox::cGZWinListBox(bool flag)
	: member(&flag)
{
	alpha = 1.0f;
	unkF8 = -1;
	unk120 = -1;
	colorC = 0xDEADBEEF;
	obj10 = 0;
	unkFC = 0;
	unk100 = 0;
	count = 10;
	unk108 = 0;
	b10C = 0;
	flag10D = false;
	flag10E = false;
	flag10F = flag;
	b110 = 1;
	b111 = 0;
	obj114 = 0;
	obj118 = 0;
	b11C = 0;
	color124 = 0xDEADBEEF;
	color128 = 0xDEADBEEF;
	b12C = 3;
	b12D = 0;
	b12E = 3;
	b12F = 1;
	b130 = 1;
	b131 = 0;
	b132 = true;
	obj134 = 0;
	obj138 = 0;
	timer = new cRZTimer(4);
	b160 = 0;
	b161 = 0;
	unk164 = 0;
	cGZWin::SetFillColor(RZGetLineInputService()->GetColorValue(0x28963FA8));
	for (int i = 0; i < 3; i++)
		colors[i] = 0xDEADBEEF;
	if (flag10F)
		cGZWinListBox::SetFlag35(true);
	else
		cGZWinListBox::SetFlag36(true);
}

#pragma code_seg(".text$009CAA15")
cGZWinListBox::~cGZWinListBox()
{
	delete timer;
	cGZWinListBox::Shutdown();
}

#pragma code_seg()
