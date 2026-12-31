// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
#include <math.h>
#include "cGZWinF2.h"
#include "cIGZGraphicSystem.h"

class cIGZWinSlider;

#pragma code_seg(".text$009D0747")
cIGZPoolServiceF *GetPoolF()
{
	if (g_poolF == 0)
	{
		cPoolPtrF p;
		g_poolF = p.srv;
	}
	return g_poolF;
}
#pragma code_seg()










// (the service at 0x00913C72 under a name of its own: slot 17 creates a window by class id)
class cIGZWinFactoryF : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual cIGZWinScrollbar *CreateWin(uint32_t clsid, uint32_t flags, uint32_t a, uint32_t b, uint32_t c) = 0;   // slot 17
};
cIGZWinFactoryF *RZGetWinFactoryF();   // 0x00913C72

#pragma code_seg(".text$009CFC7E")
void cGZWinF2::DestroySbA()
{
	if (sbA)
	{
		ChildDelete(sbA->AsIGZWin());
		sbA->Release();
		sbA = 0;
	}
}

#pragma code_seg(".text$009CFCB3")
void cGZWinF2::DestroySbB()
{
	if (sbB)
	{
		ChildDelete(sbB->AsIGZWin());
		sbB->Release();
		sbB = 0;
	}
}

#pragma code_seg(".text$009D0112")
void cGZWinF2::CreateSbA()
{
	if (!ChildExists(0x1756BAC7))
	{
		cIGZWinFactoryF *svc = RZGetWinFactoryF();
		if (svc)
		{
			sbA = svc->CreateWin(0x1756BAC7, 1, 0, 0, 0);
			if (sbA)
			{
				cRZRect r;
				cIGZBuffer *img;
				int32_t extra;
				if (sbA->GetImage(r, img, extra))
					f144 = sbA->AsIGZWin()->GetH();
				else
				{
					f144 = 0x10;
					sbA->AsIGZWin()->SetH(f144);
				}
				ChildAdd(sbA->AsIGZWin());
			}
		}
	}
}

#pragma code_seg(".text$009D01C0")
void cGZWinF2::CreateSbB()
{
	if (!ChildExists(0x1756BAC6))
	{
		cIGZWinFactoryF *svc = RZGetWinFactoryF();
		if (svc)
		{
			sbB = svc->CreateWin(0x1756BAC6, 2, 0, 0, 0);
			if (sbB)
			{
				cRZRect r;
				cIGZBuffer *img;
				int32_t extra;
				if (sbB->GetImage(r, img, extra))
					f144 = sbB->AsIGZWin()->GetW();
				else
				{
					f144 = 0x10;
					sbB->AsIGZWin()->SetW(f144);
				}
				ChildAdd(sbB->AsIGZWin());
			}
		}
	}
}

#pragma code_seg(".text$009D026E")
void cGZWinF2::PlaceBars()
{
	if (sbB)
	{
		if (b11F)
			sbB->AsIGZWin()->SetH(rect24.bottom - f144 - rect24.top);
		else
			sbB->AsIGZWin()->SetH(rect24.bottom - rect24.top);
		sbB->AsIGZWin()->GZWinMoveTo(rect24.right - f144 - rect24.left, 0);
	}
	if (sbA)
	{
		if (b120)
			sbA->AsIGZWin()->SetW(rect24.right - f144 - rect24.left);
		else
			sbA->AsIGZWin()->SetW(rect24.right - rect24.left);
		sbA->AsIGZWin()->GZWinMoveTo(0, rect24.bottom - f144 - rect24.top);
	}
}

#pragma code_seg(".text$009D0331")
void cGZWinF2::UpdateBars()
{
	b11F = false;
	b120 = false;
	int32_t over = surf->Width() + (pair138a * 2 - rect24.Width());
	uint32_t h = rect24.bottom - pair138b * 2 - rect24.top;
	int32_t extra = limit160 - (int32_t)floor((float)h / (float)int128);
	if (over > 0)
	{
		CreateSbA();
		b11F = true;
	}
	if (extra > 0)
	{
		CreateSbB();
		b120 = true;
	}
	if (b11F)
	{
		if (!b120)
		{
			if ((int32_t)ceil((float)f144 / (float)int128) + extra > 0)
				b120 = true;
		}
	}
	if (!b11F)
	{
		if (b120)
		{
			if ((int32_t)f144 + over > 0)
				b11F = true;
		}
	}
	if (b11F)
		CreateSbA();
	else
		DestroySbA();
	if (b120)
		CreateSbB();
	else
		DestroySbB();
	PlaceBars();
}

#pragma code_seg(".text$009D049B")
void cGZWinF2::SyncBars()
{
	if (b11F)
	{
		int32_t winW = rect24.right - rect24.left;
		int32_t v = surf->Width() + (pair138a * 2 - winW);
		if (b120)
			v += f144;
		int32_t mn, mx;
		sbA->GetMinMax(mn, mx);
		if (mx != v)
		{
			sbA->SetMinMax(0, v);
			sbA->SetLineAndPageCount(v, v);
			if (sbA->GetValue() > v)
				sbA->SetValue(v);
		}
	}
	if (b120)
	{
		uint32_t rows = (rect24.bottom - pair138b * 2 - rect24.top) / int128;
		int32_t v = limit160 - rows;
		if (b11F)
			v += (int32_t)ceil((float)f144 / (float)int128);
		int32_t mn, mx;
		sbB->GetMinMax(mn, mx);
		if (mx != v)
		{
			sbB->SetMinMax(0, v);
			sbB->SetLineAndPageCount(v, rows ? (limit160 + rows - 1) / rows : v);
			if (sbB->GetValue() > v)
				sbB->SetValue(v);
		}
	}
}

#pragma code_seg(".text$009D0626")
cItemF2 *cGZWinF2::ItemAtPoint(int32_t x, int32_t y)
{
	int32_t dy = y - pair138b;
	int32_t dx = x - pair138a;
	if (rect184.ContainsInclusive(dx, dy))
	{
		uint32_t row = (uint32_t)dy / int128;
		if (row <= pad15C - pos158)
			return vecF8[pos158 + row];
	}
	return 0;
}

#pragma code_seg(".text$009D0F85")
void cGZWinF2::ClearFlag46Rec(cItemF2 *item, bool a, bool b)
{
	if (item)
	{
		if (!a && !b)
			item->b46 = false;
		for (std::list<cItemF2 *>::iterator it = item->kids.begin(); it != item->kids.end(); ++it)
			ClearFlag46Rec(*it, a, false);
	}
}

#pragma code_seg(".text$009D0FD1")
void cGZWinF2::PruneSelection()
{
	bool changed = false;
	std::vector<cItemF2 *>::iterator it = vec.begin();
	while (it != vec.end())
	{
		if (!(*it)->b46)
		{
			it = vec.erase(it);
			changed = true;
		}
		else
			++it;
	}
	if (changed)
		SendMsg(notificationTarget, 0x1AF5A13A, GetID(), 0, 0);
}

#pragma code_seg(".text$009D081F")
bool cGZWinF2::Deselect(int32_t id)
{
	std::vector<cItemF2 *>::iterator e = vec.end();
	for (std::vector<cItemF2 *>::iterator it = vec.begin(); it != e; ++it)
	{
		cItemF2 *p = *it;
		if (p->id == id)
		{
			p->b46 = false;
			vec.erase(it);
			InvalidateSelfAndParents();
			SendMsg(notificationTarget, 0x1AF5A13A, GetID(), 0, 0);
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009D135A")
bool cGZWinF2::GZOnMouseDownR(int32_t x, int32_t z, uint32_t flags)
{
	cItemF2 *item = ItemAtPoint(x, z);
	if (item)
	{
		Slot47(item->id);
		x += f140 - pair138a;
		z -= pair138b;
		if ((item->b4A && item->r6C.ContainsInclusive(x, z)) || (item->b49 && item->r5C.ContainsInclusive(x, z)))
		{
			Select(item->id, true);
			SendMsg(notificationTarget, 0x1AF5A13E, item->id, 0, 0);
			SendMsg(notificationTarget, 0x1AF5A13F, item->id, 0, 0);
		}
		return true;
	}
	return false;
}


class cIGZFontSvcF : public cIGZUnknown
{
public:
	virtual void Unused03(); virtual void Unused04();
	virtual cIGZObjF2 *GetFont(uint32_t id);   // slot 5
};
cIGZFontSvcF *RZGetFontSvcF();   // 0x00913C72

#pragma code_seg(".text$009D3956")
void cGZWinF2::Layout3956()
{
	if (!flag11C)
	{
		flag11C = true;
		if (int124 == 0xDEADBEEF)
			int124 = -1;
		if (f174 == 0xDEADBEEF)
			f174 = MakeFillColor(0, 0, 0);
		if (f178 == 0xDEADBEEF)
			f178 = MakeFillColor(0xFF, 0xFF, 0xFF);
		if (f17C == 0xDEADBEEF)
			f17C = MakeFillColor(0xFF, 0xFF, 0xFF);
		if (int180 == 0xDEADBEEF)
			int180 = MakeFillColor(0, 0, 0);
		if (defObj == 0)
		{
			defObj = RZGetFontSvcF()->GetFont(0x68963C4C);
			if (defObj)
				defObj->AddRef();
		}
		Setup0888();
		if (root == 0)
			EnsureRoot();
		if (surf == 0)
		{
			cIGZGraphicSystem *gs = RZGetGraphicSystem();
			if (gs)
			{
				if (gs->CreateBuffer(&surf))
				{
					if (!surf->Init(1, 1, cGZBufferColorType(1)))
					{
						surf->Release();
						surf = 0;
					}
				}
			}
		}
	}
}

#pragma code_seg(".text$009D3CBA")
int32_t cGZWinF2::AddItemText(int32_t a, int32_t b, const cIGZString &text, int32_t f04)
{
	if (!flag11C)
		Layout3956();
	cAddArgF2 arg;
	arg.a = a;
	arg.b = b;
	arg.info.text->Copy(text);
	arg.info.f04 = f04;
	arg.info.f08 = 0;
	arg.info.obj = defObj;
	arg.info.f1C = f174;
	arg.info.f20 = f17C;
	arg.info.f24 = f178;
	arg.info.f28 = int180;
	arg.info.b2C = false;
	arg.info.b2D = false;
	arg.info.f10 = 2;
	arg.info.f14 = 3;
	arg.info.f0C = 1;
	return AddItemRaw(&arg);
}

#pragma code_seg(".text$009D3D60")
int32_t cGZWinF2::AddItemFull(int32_t a, int32_t b, const cIGZString &text, int32_t f04, int32_t f0C, int32_t f10, int32_t f14)
{
	if (!flag11C)
		Layout3956();
	cAddArgF2 arg;
	arg.a = a;
	arg.b = b;
	arg.info.text->Copy(text);
	arg.info.f10 = f10;
	arg.info.f14 = f14;
	arg.info.f04 = 0;
	arg.info.f08 = f04;
	arg.info.f0C = f0C;
	arg.info.obj = defObj;
	arg.info.f1C = f174;
	arg.info.f20 = f17C;
	arg.info.f24 = f178;
	arg.info.f28 = int180;
	arg.info.b2C = false;
	arg.info.b2D = false;
	return AddItemRaw(&arg);
}

#pragma code_seg(".text$009D3123")
cItemInfoF2::cItemInfoF2()
	: f04(0), f08(-1), f0C(-1), f10(-1), f14(-1), obj(0), f1C(0), f20(-1), f24(-1), f28(0),
	b2C(true), b2D(false), b2E(true), b2F(false), childIds()
{
	text = new cLIText;
	text->AddRef();
}

#pragma code_seg(".text$009D318C")
cItemInfoF2::~cItemInfoF2()
{
	text->Release();
	text = 0;
}

#pragma code_seg()

template class std::list<int32_t, _STL::cPoolAllocF<int32_t> >;
// @place 009D1F03 ?erase@?$list@HV?$cPoolAllocF@H@_STL@@@_STL@@QAE?AU?$_List_iterator@HU?$_Nonconst_traits@H@_STL@@@2@U32@@Z
// @place 009D1F8B ?_M_create_node@?$list@HV?$cPoolAllocF@H@_STL@@@_STL@@IAEPAU?$_List_node@H@2@ABH@Z
// @place 009D1F2B ??0?$_List_base@HV?$cPoolAllocF@H@_STL@@@_STL@@QAE@ABV?$cPoolAllocF@H@1@@Z
// @place 009D1E2A ?clear@?$_List_base@HV?$cPoolAllocF@H@_STL@@@_STL@@QAEXXZ
// @place 009D291C ?erase@?$list@HV?$cPoolAllocF@H@_STL@@@_STL@@QAE?AU?$_List_iterator@HU?$_Nonconst_traits@H@_STL@@@2@U32@0@Z
// @place 009D2950 ?insert@?$list@HV?$cPoolAllocF@H@_STL@@@_STL@@QAE?AU?$_List_iterator@HU?$_Nonconst_traits@H@_STL@@@2@U32@ABH@Z
// @place 009D31A2 ?push_back@?$list@HV?$cPoolAllocF@H@_STL@@@_STL@@QAEXABH@Z
// @place 009D1F4C ??1?$_List_base@HV?$cPoolAllocF@H@_STL@@@_STL@@QAE@XZ
