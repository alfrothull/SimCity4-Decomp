// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over a
// cIGZWin interface of 151 slots. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does; the rest are numbered.
// Overloaded interface methods get distinct names here (MSVC would group
// overloads, which the numbered layout must not do).
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
#include <algorithm>
#include "cGZWinListBox.h"
#include "cIGZWinMgr.h"

#pragma warning(disable: 4716)

#pragma code_seg(".text$009C8A7E")
bool cGZWinListBox::Slot09()
{
	if (count == 0)
		return false;
	int32_t h = GetH();
	int32_t pad = b12F * 2;
	int32_t rows = (h - pad) / count;
	int32_t newH = rows * count + pad;
	if (newH != h)
	{
		SetH(newH);
		unkFC = rows;
	}
	Ext10();
	Ext9();
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C8B24")
bool cGZWinListBox::Slot08(const cIGZString *s, int32_t b)
{
	int32_t n = GetCount();
	if (!n)
		return false;
	int32_t idx = b;
	if (idx == -2 || idx >= n)
		idx = n - 1;
	else if (idx < 0)
		idx = 0;
	cLBItem *item;
	if (Ext6(idx, &item))
	{
		item->Copy(*s);
		if (flag10F)
		{
			if (b110)
				Slot47();
			if (b111)
				Slot48();
		}
		InvalidateSelfAndParents();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C8F99")
int32_t cGZWinListBox::Slot34(int32_t x, int32_t y, bool clamp)
{
	int32_t n = GetCount();
	if (n)
	{
		if (y < 0 && clamp)
			y = 0;
		if (y >= GetH() && clamp)
			y = GetH() - 1;
		int32_t idx = (y - b12F) / count + unk100;
		if (idx >= n)
		{
			if (clamp)
				return n - 1;
		}
		else
			return idx;
	}
	return -1;
}

#pragma code_seg(".text$009C900F")
bool cGZWinListBox::Slot47()
{
	if (!flag10F)
		return false;
	int32_t avail;
	int32_t n = GetCount();
	b110 = 1;
	if (n < unkFC || n <= 0)
		return false;
	int32_t need = count * n + b12F * 2;
	int32_t ph;
	if (GetParentWin())
		ph = GetParentWin()->GetH();
	else
		ph = 0x7FFFFFFF;
	avail = ph - GetT() - 1 - 1;
	if (need <= avail)
	{
		SetSize(GetW(), need);
		unkFC = n;
		SetTop(0);
		RemoveScrollBar(true, false);
	}
	else
	{
		SetSize(GetW(), avail);
		unkFC = (avail - b12F * 2) / count;
		AddScrollBar(true, false);
		Slot09();
	}
	Ext10();
	Ext9();
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C9C82")
bool cGZWinListBox::Slot11(int32_t value, bool notify)
{
	int32_t idx = 0;
	cLBNode *n;
	for (n = member.list->next; n != member.list; n = n->next)
	{
		if (n->item.value == value)
			break;
		idx++;
	}
	if (n == member.list)
		return false;
	if (idx != unkF8)
	{
		unkF8 = idx;
		if (idx >= 0)
		{
			if (!IsIndexVisible(idx))
				ScrollIntoView(idx);
		}
	}
	if (notify && !flag10F)
		Ext13();
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C9AEB")
void cGZWinListBox::Slot19(cRZRect *r)
{
	GetArea(*r);
	r->Offset(-r->left, -r->top);
	r->left += b12E;
	r->right -= b12E;
	r->top += b12F;
	r->bottom -= b12F;
	cIGZAsWinObj *c = Child92AE();
	if (c)
		r->right -= c->AsIGZWin()->GetW() + b12C;
}

#pragma code_seg(".text$009C9B9B")
bool cGZWinListBox::Ext6(int32_t idx, cLBItem **out)
{
	if (idx > unk164 - 1)
		return false;
	cLBNode *n = member.list->next;
	for (uint32_t i = 0; i < (uint32_t)unk164; i++)
	{
		if (i == (uint32_t)idx)
		{
			*out = &n->item;
			return true;
		}
		n = n->next;
	}
	return false;
}

#pragma code_seg(".text$009C9E41")
uint32_t cGZWinListBox::Slot13()
{
	std::list<cLBItem> &items = *reinterpret_cast<std::list<cLBItem> *>(&member);
	std::list<cLBItem>::iterator it = items.begin();
	if (unkF8 >= 0 && (uint32_t)unkF8 < (uint32_t)unk164)
	{
		std::advance(it, unkF8);
		return (*it).value;
	}
	return 0;
}

#pragma code_seg(".text$009C9BD7")
bool cGZWinListBox::Slot50(int32_t *out, const cIGZString *text)
{
	std::list<cLBItem> &items = *reinterpret_cast<std::list<cLBItem> *>(&member);
	int32_t idx = 0;
	for (std::list<cLBItem>::iterator it = items.begin(); it != items.end(); ++it)
	{
		if (text->IsEqual(&*it, true))
		{
			*out = idx;
			return true;
		}
		idx++;
	}
	return false;
}

#pragma code_seg(".text$009C9C20")
bool cGZWinListBox::Ext4(int32_t *out, const cLBItem *key)
{
	std::list<cLBItem> &items = *reinterpret_cast<std::list<cLBItem> *>(&member);
	int32_t idx = 0;
	for (std::list<cLBItem>::iterator it = items.begin(); it != items.end(); ++it)
	{
		const std::string *a = &*it;
		const std::string *b = key;
		if (*a == *b)
		{
			*out = idx;
			return true;
		}
		idx++;
	}
	return false;
}


#pragma code_seg(".text$009C9CFA")
bool cGZWinListBox::Slot28(char c)
{
	std::list<cLBItem> &items = *reinterpret_cast<std::list<cLBItem> *>(&member);
	int32_t idx = 0;
	for (std::list<cLBItem>::iterator it = items.begin(); it != items.end(); ++it)
	{
		if ((*it).BeginsWith(&c, 1))
		{
			SelectItem(idx, true);
			return true;
		}
		idx++;
	}
	return false;
}

#pragma code_seg(".text$009C9E74")
bool cGZWinListBox::Slot05(const cIGZString &s)
{
	cRZString tmp(s);
	return Ext0(tmp);
}

#pragma code_seg(".text$009C9EBB")
bool cGZWinListBox::Slot49(int32_t idx, cIGZString *out)
{
	cRZString tmp;
	bool ok = Ext3(idx, tmp);
	if (ok)
		out->Copy(tmp);
	return ok;
}

#pragma code_seg(".text$009C9D3B")
bool cGZWinListBox::Slot48()
{
	if (flag10F)
	{
		b111 = 1;
		std::list<cLBItem> &items = *reinterpret_cast<std::list<cLBItem> *>(&member);
		uint32_t maxw = 1;
		if (!items.empty())
		{
			if (!obj10)
				SetObj10(RZGetLineInputService()->GetFont(0x68963C4C));
			for (std::list<cLBItem>::iterator it = items.begin(); it != items.end(); ++it)
			{
				uint32_t len = (*it).size();
				uint32_t w = static_cast<cIGZLineFont *>(obj10)->Width49((*it).data(), len, &len);
				if (maxw < w)
					maxw = w;
			}
		}
		SetW(maxw + b12E * 2);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C9A19")
void cGZWinListBox::Ext9()
{
	cIGZWinScrollbar *sb = reinterpret_cast<cIGZWinScrollbar *>(Child92AE());
	if (sb && unkFC)
	{
		int32_t m = GetCount() - unkFC;
		if (m < 0)
			m = 0;
		sb->SetMinMax(0, m);
		sb->SetLineAndPageCount(m, GetCount() / unkFC + 1);
		sb->SetValue(Slot33());
	}
}

#pragma code_seg(".text$009C9F12")
bool cGZWinListBox::Slot07(const cIGZString *s, int32_t pos, uint32_t value)
{
	int32_t n = GetCount();
	if (pos == -2 || pos > n)
		pos = n;
	else if (pos < 0)
		pos = 0;
	{
		cLBItem item(*s);
		item.value = value;
		Ext8(pos, item);
	}
	if (n == 0 && unkF8 != -1)
		SelectItem(0, true);
	else if (pos <= unkF8 && unkF8 != -1)
		SelectItem(unkF8 + 1, true);
	if (flag10F)
	{
		if (b110)
			Slot47();
		if (b111)
			Slot48();
	}
	if (!Child92AE() && GetCount() > unkFC)
		AddScrollBar(true, false);
	else
	{
		Ext10();
		Ext9();
	}
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009CA0DF")
bool cGZWinListBox::Ext7(int32_t idx)
{
#define LBITEMS (*reinterpret_cast<std::list<cLBItem> *>(&member))
	if (!unk164)
		return false;
	if (idx == 0)
		LBITEMS.pop_front();
	else if (idx != -2 && idx < unk164)
	{
		int32_t i = 0;
		std::list<cLBItem>::iterator it;
		for (it = LBITEMS.begin(); it != LBITEMS.end(); ++it)
		{
			if (i == idx)
			{
				LBITEMS.erase(it);
				break;
			}
			i++;
		}
	}
	else
		LBITEMS.pop_back();
	unk164--;
	return true;
}

// @place 009C9B72 ??$__advance@U?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@_STL@@H@_STL@@YAXAAU?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@0@HABUbidirectional_iterator_tag@0@@Z
// @place 009C9E29 ??$advance@U?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@_STL@@H@_STL@@YAXAAU?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@0@H@Z
#pragma code_seg(".text$009C8CC7")
bool cGZWinListBox::GZOnKeyUp(uint32_t key, uint32_t modifiers)
{
	if (flag10F)
		return true;
	return SendMsg(notificationTarget, 6, key, modifiers, 0);
}

#pragma code_seg(".text$009C870B")
void cGZWinListBox::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	bool resized = (right - left != GetW()) || (bottom - top != GetH());
	cGZWin::SetArea(left, top, right, bottom);
	Ext5();
	if (resized)
	{
		Ext10();
		Ext9();
	}
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C8909")
void cGZWinListBox::Ext2(cIGZUnknown *o)
{
	if (o)
		o->AddRef();
	if (obj114)
		obj114->Release();
	obj114 = o;
}

#pragma code_seg(".text$009C91B4")
bool cGZWinListBox::Ext15(uint32_t x)
{
	if (!flag10F)
		return false;
	GetWindowManager()->GZWinMsgPost(0xF, reinterpret_cast<uint32_t>(AsIGZWin()), x);
	return true;
}

#pragma code_seg(".text$009CAC56")
bool cGZWinListBox::Ext8(int32_t idx, cLBItem &item)
{
#define LBITEMS (*reinterpret_cast<std::list<cLBItem> *>(&member))
	if (idx == 0)
		LBITEMS.push_front(item);
	else if (idx != -2 && idx < GetCount())
	{
		int32_t i = 0;
		std::list<cLBItem>::iterator it;
		for (it = LBITEMS.begin(); it != LBITEMS.end(); ++it)
		{
			if (i == idx)
			{
				LBITEMS.insert(it, item);
				break;
			}
			i++;
		}
	}
	else
		LBITEMS.push_back(item);
	unk164++;
	return true;
}

#pragma code_seg()
// @place 00955144 ?pop_back@?$list@UcLBItem@@V?$allocator@UcLBItem@@@_STL@@@_STL@@QAEXXZ
// @place 009560FE ?_M_create_node@?$list@UcLBItem@@V?$allocator@UcLBItem@@@_STL@@@_STL@@IAEPAU?$_List_node@UcLBItem@@@2@ABUcLBItem@@@Z
// @place 009CAA81 ?push_front@?$list@UcLBItem@@V?$allocator@UcLBItem@@@_STL@@@_STL@@QAEXABUcLBItem@@@Z
// @place 009CAA5C ?insert@?$list@UcLBItem@@V?$allocator@UcLBItem@@@_STL@@@_STL@@QAE?AU?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@2@U32@ABUcLBItem@@@Z
// @place 009CAA9D ?push_back@?$list@UcLBItem@@V?$allocator@UcLBItem@@@_STL@@@_STL@@QAEXABUcLBItem@@@Z
