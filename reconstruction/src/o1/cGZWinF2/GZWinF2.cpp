// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
#include "cGZWinF2.h"

#pragma code_seg(".text$009D0081")
void cGZWinF2::SetInt180(int32_t v)
{
	if (int180 != v)
	{
		int180 = v;
		if (!vec.empty())
		{
			dirty = true;
			InvalidateSelfAndParents();
		}
	}
}

#pragma code_seg(".text$009D00B3")
int32_t cGZWinF2::GetCount()
{
	return vec.size();
}

#pragma code_seg(".text$009D00C5")
bool cGZWinF2::GetItemIds(int32_t *out)
{
	int32_t n = vec.size();
	for (int32_t i = 0; i < n; i++)
		out[i] = vec[i]->id;
	return true;
}

#pragma code_seg(".text$009D00FA")
int32_t cGZWinF2::GetFirstId()
{
	if (!vec.empty())
		return vec.front()->id;
	return -1;
}

#pragma code_seg(".text$009D219B")
cIGZString *cGZWinF2::GetItemText(int32_t id)
{
	cItemF2 *item = FindItem(id);
	if (item)
		return &item->text;
	return &emptyText;
}

#pragma code_seg(".text$009D21BA")
bool cGZWinF2::SetItemText(int32_t id, const cIGZString &v)
{
	cItemF2 *item = FindItem(id);
	if (item)
	{
		static_cast<cIGZString &>(item->text) = v;
		dirty = true;
		InvalidateSelfAndParents();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D22D4")
bool cGZWinF2::SetItemObj(int32_t id, cIGZObjF2 *o)
{
	cItemF2 *item = FindItem(id);
	if (item)
	{
		if (!o)
			o = defObj;
		if (item->obj != o)
		{
			item->obj = o;
			if (int128 < o->Measure(0, 0))
				int128 = item->obj->Measure(0, 0);
			dirty = true;
			InvalidateSelfAndParents();
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D23D9")
bool cGZWinF2::GetItemFlag44(int32_t id)
{
	cItemF2 *item = FindItem(id);
	if (item)
		return item->b44;
	return false;
}

#pragma code_seg(".text$009D246B")
int32_t cGZWinF2::GetItemInt88(int32_t id)
{
	cItemF2 *item = FindItem(id);
	if (item)
		return *(int32_t *)((uint8_t *)item + 0x88);
	return 0;
}

#pragma code_seg(".text$009D225F")
bool cGZWinF2::SetItemField(int32_t id, int32_t which, int32_t v)
{
	cItemF2 *item = FindItem(id);
	if (item)
	{
		switch (which)
		{
		case 0:
			item->f34 = v;
			break;
		case 1:
			item->f38 = v;
			break;
		case 2:
			item->f3C = v;
			break;
		case 3:
			item->f40 = v;
			break;
		default:
			return false;
		}
		dirty = true;
		InvalidateSelfAndParents();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D237B")
bool cGZWinF2::SetItemField2(int32_t id, int32_t which, int32_t v)
{
	cItemF2 *item = FindItem(id);
	if (item)
	{
		switch (which)
		{
		case 0:
			item->f24 = v;
			break;
		case 1:
			item->f2C = v;
			break;
		case 2:
			item->f28 = v;
			break;
		case 3:
			item->f30 = v;
			break;
		default:
			return false;
		}
		dirty = true;
		InvalidateSelfAndParents();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D23F0")
bool cGZWinF2::SetItemFlag44(int32_t id, bool v)
{
	cItemF2 *item = FindItem(id);
	if (item)
	{
		if (item->b44 != v)
		{
			item->b44 = v;
			dirty = true;
			InvalidateSelfAndParents();
			if (item->b44)
				SendMsg(notificationTarget, 0x1AF5A13C, GetID(), item->id, 0);
			else
				SendMsg(notificationTarget, 0x1AF5A13D, GetID(), item->id, 0);
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D24C4")
bool cGZWinF2::GetItemFlag46(int32_t id)
{
	cItemF2 *item = FindItem(id);
	if (item)
		return item->b46;
	return false;
}

#pragma code_seg(".text$009D24DB")
int32_t cGZWinF2::GetItemFirstChild(int32_t id)
{
	cItemF2 *item = FindItem(id);
	if (item && item->parent)
		return item->parent->id;
	return -1;
}

#pragma code_seg(".text$009D24FC")
int32_t cGZWinF2::GetItemInt4(int32_t id)
{
	cItemF2 *item = FindItem(id);
	if (item)
		return *(int32_t *)((uint8_t *)item + 4);
	return -1;
}


#pragma code_seg(".text$009D2BD9")
cItemF2::~cItemF2()
{
}

#pragma code_seg(".text$009D0C63")
bool cGZWinF2::GetRecord(uint32_t idx, int32_t *a, cRZRect *r)
{
	if (idx < recs.size())
	{
		*a = reinterpret_cast<int32_t>(recs[idx].obj);
		*r = recs[idx].rect;
		return true;
	}
	return false;
}


#pragma code_seg()
