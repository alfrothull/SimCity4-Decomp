// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over a
// cIGZWin interface of 151 slots. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does; the rest are numbered.
// Overloaded interface methods get distinct names here (MSVC would group
// overloads, which the numbered layout must not do).
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
#include "cGZWinItems.h"
#include "cIGZWinMgr.h"

#pragma code_seg(".text$009D57DF")
cItemI::cItemI(const cIGZString &t, cIGZIcon *i) : text(t), icon(i)
{
	f1C = 0;
	f20 = 0;
	f24 = 0;
	f28 = 0;
	f2C = 0;
	enabled = true;
}

#pragma code_seg(".text$009D5814")
cItemI::~cItemI()
{
}

#pragma code_seg(".text$009D582B")
cItemI::cItemI(const cItemI &o) : text(o.text), icon(o.icon)
{
	enabled = o.enabled;
	f1C = o.f1C;
	f20 = o.f20;
	f24 = o.f24;
	f28 = o.f28;
	f2C = o.f2C;
}

#pragma code_seg(".text$009D58C5")
cItemI &cItemI::operator=(const cItemI &o)
{
	text = o.text;
	icon = o.icon;
	enabled = o.enabled;
	f1C = o.f1C;
	f20 = o.f20;
	f24 = o.f24;
	f28 = o.f28;
	f2C = o.f2C;
	return *this;
}

#pragma code_seg(".text$009D5AF1")
cGZWinItems::~cGZWinItems()
{
	if (obj188)
	{
		obj188->Release();
		obj188 = 0;
	}
	Items().~vector();
}

#pragma code_seg(".text$009D40F2")
void cGZWinItems::SetColE0(uint8_t r, uint8_t g, uint8_t b)
{
	colE0 = MakeFillColor(r, g, b);
}

#pragma code_seg(".text$009D4116")
void cGZWinItems::SetColE4(uint8_t r, uint8_t g, uint8_t b)
{
	colE4 = MakeFillColor(r, g, b);
}

#pragma code_seg(".text$009D413A")
void cGZWinItems::SetColE8(uint8_t r, uint8_t g, uint8_t b)
{
	colE8 = MakeFillColor(r, g, b);
}

#pragma code_seg(".text$009D415E")
void cGZWinItems::SetI158(int32_t v)
{
	i158 = v;
}

#pragma code_seg(".text$009D416B")
void cGZWinItems::SetI168(int32_t v)
{
	i168 = v;
}

#pragma code_seg(".text$009D4178")
void cGZWinItems::SetI16C(int32_t v)
{
	i16C = v;
}

#pragma code_seg(".text$009D41CD")
bool cGZWinItems::Relayout()
{
	bool r = Layout();
	int32_t l = i128 - i130;
	int32_t t = i12C - i134;
	i138 = l;
	i13C = t;
	SetArea(l, t, l + i140, t + i144);
	return r;
}

#pragma code_seg(".text$009D4454")
void cGZWinItems::SendNotify(int32_t arg)
{
	if (b184)
	{
		winMgr->GZWinMsgPost(0xF, (uint32_t)static_cast<cGZWin *>(this), arg);
		b148 = false;
		b149 = false;
	}
	else
		S50();
}

#pragma code_seg(".text$009D4490")
void cGZWinItems::SendNotifyCur()
{
	SendNotify(sel);
}

#pragma code_seg(".text$009D4A6C")
int32_t cGZWinItems::GetCount()
{
	return Items().size();
}

#pragma code_seg(".text$009D4C30")
void cGZWinItems::SetItemEnabled(int32_t idx, bool value)
{
	if (idx >= 0 && idx < (int32_t)Items().size())
		Items()[idx].enabled = value;
}

#pragma code_seg(".text$009D5C62")
void cGZWinItems::ClearItems()
{
	Items().erase(Items().begin(), Items().end());
	sel = -1;
}

#pragma code_seg(".text$009D5CB6")
bool cGZWinItems::AddItem(const cIGZString &text, cIGZIcon *icon)
{
	cItemI item(text, icon);
	Items().push_back(item);
	return true;
}

#pragma code_seg(".text$009D40C5")
bool cGZWinItems::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x1AAD4A4A)
		return cGZWin::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZItemsI *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009D44BB")
int32_t cGZWinItems::S47(int32_t a, int32_t b, int32_t c, int32_t d)
{
	S48(a, b, c, d);
	int32_t r = S49();
	S50();
	return r;
}

#pragma code_seg(".text$009D44F4")
void cGZWinItems::S48(int32_t a, int32_t b, int32_t c, int32_t d)
{
	b184 = false;
	cIGZWin *w = winMgr->GZGetCapture();
	if (w)
		winMgr->GZReleaseCapture(w);
	CaptureMouse();
	S51(a, b, c, d);
	SetSel(sel, false);
}

#pragma code_seg(".text$009D454E")
int32_t cGZWinItems::S49()
{
	b184 = true;
	return winMgr->DoModalWin(this);
}

#pragma code_seg(".text$009D456C")
void cGZWinItems::S50()
{
	if (i178 >= 0)
		S52();
}

#pragma code_seg(".text$009D457E")
void cGZWinItems::SetSizes(int32_t a, int32_t b)
{
	i17C = a;
	i180 = b;
}

#pragma code_seg(".text$009D4595")
bool cGZWinItems::SetObj188(cIGZUnknown *o)
{
	if (obj188)
		obj188->Release();
	obj188 = o;
	if (o)
		o->AddRef();
	return true;
}

#pragma code_seg(".text$009D4E9C")
void cGZWinItems::S52()
{
	cIGZWin *parent = GetParentWin();
	for (uint32_t i = 0; i < Items().size(); i++)
	{
		cIGZIcon *icon = Items()[i].icon.p;
		if (icon)
			parent->ChildRemove(icon->GetWin());
	}
	b148 = false;
}

#pragma code_seg(".text$009D4F11")
int32_t cGZWinItems::GetCenterX()
{
	if (Items().size() > 0 && sel >= 0)
		return Items()[sel].f28 / 2 + Items()[sel].f20;
	return 0;
}

#pragma code_seg(".text$009D4F4F")
int32_t cGZWinItems::GetCenterY()
{
	if (Items().size() > 0 && sel >= 0) return Items()[sel].f2C / 2 + Items()[sel].f24;
	return 0;
}


#pragma code_seg(".text$009D45D8")
bool cGZWinItems::Init()
{
	if (!IsInitialized())
	{
		cSvc22C2Ptr svc;
		SetFlag(0, true);
		if (voiceEC.p == 0 && svc)
			S35(((cIGZService22C2EB1F *)svc)->GetObj(0x68963C4C));
		if (colE0 == 0)
			colE0 = MakeFillColor(0xB9, 0xB9, 0xD0);
		if (colE4 == 0)
			colE4 = MakeFillColor(0, 0xFF, 0xFF);
		if (colE8 == 0)
			colE8 = MakeFillColor(0xFF, 0xFF, 0xFF);
		if (GetFillColorRGB() == 0)
			SetFillColor(MakeFillColor(0x76, 0x76, 0x76));
		if (voiceF0.p)
			voiceF0 = ((cIGZService22C2EB1F *)svc)->GetVoice(0xA8963EE8);
	}
	return cGZWin::Init();
}

#pragma code_seg(".text$009D46E7")
bool cGZWinItems::Shutdown()
{
	voiceF0 = 0;
	voiceEC = 0;
	return cGZWin::Shutdown();
}

#pragma code_seg(".text$009D420F")
bool cGZWinItems::GZOnCharacter(uint8_t character)
{
	if (notificationTarget)
		SendMsg(notificationTarget, 3, 0x1AAD67D8, (int8_t)character, 0);
	return cGZWin::GZOnCharacter(character);
}

#pragma code_seg(".text$009D4242")
bool cGZWinItems::GZOnKeyDown(uint32_t key, uint32_t modifiers)
{
	if (key != 0x1B)
	{
		if (notificationTarget)
			SendMsg(notificationTarget, 3, 0x1AAD67D9, key, 0);
		return false;
	}
	sel = -1;
	if (notificationTarget)
		SendMsg(notificationTarget, 3, 0x1AAD67D7, 0x1B, 0);
	SendNotifyCur();
	return true;
}

#pragma code_seg(".text$009D42A2")
bool cGZWinItems::GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags)
{
	b151 = false;
	if (b14A && i16C)
		GZOnMouseUpL(x, z, flags);
	else
	{
		GZOnMouseMove(x, z, flags);
		b14A = true;
	}
	return true;
}

#pragma code_seg(".text$009D42F4")
bool cGZWinItems::GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags)
{
	b151 = false;
	GZOnMouseMove(x, z, flags);
	if (b149)
	{
		if (!b14A)
		{
			if (b150 || !(f160 > (float)i15C))
				b14A = true;
			else
				SetSel(sel, true);
		}
		else
			SetSel(sel, true);
	}
	b150 = false;
	return true;
}

#pragma code_seg(".text$009D4988")
bool cGZWinItems::SetSel(int32_t idx, bool notify)
{
	if (idx != -1 && !(idx >= 0 && idx < (int32_t)Items().size()))
	{
		if (idx < 0)
			idx = 0;
		if (idx >= (int32_t)Items().size())
			idx = (int32_t)Items().size() - 1;
	}
	if (idx != sel)
		sel = idx;
	if (notificationTarget)
		SendMsg(notificationTarget, 3, 0x1AAD67D5, (uint32_t)static_cast<cGZWin *>(this), 0);
	if (notify)
	{
		if (notificationTarget)
		{
			if (sel == -1)
				SendMsg(notificationTarget, 3, 0x1AAD67D7, (uint32_t)static_cast<cGZWin *>(this), 0);
			else
				SendMsg(notificationTarget, 3, 0x1AAD67D6, (uint32_t)static_cast<cGZWin *>(this), 0);
		}
		if (i178)
			SendNotifyCur();
	}
	else
		this->InvalidateSelf();
	return true;
}


#pragma code_seg(".text$009D4368")
bool cGZWinItems::GZOnMouseDownR(int32_t x, int32_t z, uint32_t flags)
{
	return cGZWin::GZOnMouseDownR(x, z, flags);
}


#pragma code_seg()
