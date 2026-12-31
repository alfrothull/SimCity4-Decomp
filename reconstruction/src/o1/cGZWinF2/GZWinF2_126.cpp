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
#include <math.h>
#include "cGZWinF2.h"

class cIGZWinSlider;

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

#pragma code_seg(".text$009D33CD")
bool cGZWinF2::GetItemInfo(int32_t id, cItemInfoF2 *info)
{
	cItemF2 *item = FindItem(id);
	if (item)
	{
		info->b2C = item->b44;
		info->b2D = item->b45;
		info->b2F = item->b46;
		info->b2E = Slot46(id);
		info->f10 = item->f3C;
		info->f14 = item->f40;
		info->f08 = item->f34;
		info->f0C = item->f38;
		info->obj = item->obj;
		info->text->Copy(item->text);
		info->f04 = item->f1C;
		info->f24 = item->f2C;
		info->f28 = item->f30;
		info->f1C = item->f24;
		info->f20 = item->f28;
		info->childIds.erase(info->childIds.begin(), info->childIds.end());
		ChildIdList &ids = info->childIds;
		for (std::list<cItemF2 *>::iterator it = item->kids.begin(); it != item->kids.end(); ++it)
		{
			id = (*it)->id;
			ids.push_back(id);
		}
		return true;
	}
	return false;
}


#pragma code_seg(".text$009D2092")
bool cGZWinF2::SetItemInfo(int32_t id, const cItemInfoF2 *info)
{
	cItemF2 *item = FindItem(id);
	if (item)
	{
		bool v = info->b2C;
		if (v != item->b44)
		{
			item->b44 = v;
			if (v)
				SendMsg(notificationTarget, 0x1AF5A13C, GetID(), item->id, 0);
			else
				SendMsg(notificationTarget, 0x1AF5A13D, GetID(), item->id, 0);
		}
		if (info->b2E)
			Slot47(id);
		if (info->b2F != item->b46)
		{
			if (info->b2F)
				Select(id, false);
			else
				Deselect(id);
		}
		item->f3C = info->f10;
		item->f40 = info->f14;
		item->f34 = info->f08;
		item->f38 = info->f0C;
		SetItemObj(id, info->obj);
		item->text.Copy(*info->text);
		item->f1C = info->f04;
		item->f2C = info->f24;
		item->f30 = info->f28;
		item->f24 = info->f1C;
		item->f28 = info->f20;
		dirty = true;
		InvalidateSelfAndParents();
		return true;
	}
	return false;
}


#pragma code_seg(".text$009D2514")
bool cGZWinF2::ClearFlags46()
{
	if (!vec.empty())
	{
		std::vector<cItemF2 *>::iterator it = vec.begin();
		while (it != vec.end())
		{
			cItemF2 *p = *it;
			++it;
			p->b46 = false;
		}
		vec.clear();
		InvalidateSelfAndParents();
		SendMsg(notificationTarget, 0x1AF5A13A, GetID(), 0, 0);
	}
	return true;
}


#pragma code_seg(".text$009D2E07")
bool cGZWinF2::RemoveItem(int32_t id)
{
	cItemF2 *item = FindItem(id);
	if (item)
	{
		cItemF2 *parent = item->parent;
		if (parent)
		{
			std::list<cItemF2 *>::iterator it = parent->kids.begin();
			std::list<cItemF2 *>::iterator end = parent->kids.end();
			if (it != end)
			{
				do
				{
					if ((*it)->id == item->id)
					{
						item->parent->kids.erase(it);
						item->parent->kidCount--;
						break;
					}
					++it;
				} while (it != end);
			}
		}
		UnlinkItem(item);
		std::map<int32_t, cItemF2 *>::iterator it = items.begin();
		std::map<int32_t, cItemF2 *>::iterator mend = items.end();
		while (it != mend)
		{
			std::map<int32_t, cItemF2 *>::iterator cur = it;
			++it;
			cItemF2 *p = cur->second;
			if (p->b4B)
			{
				delete p;
				items.erase(cur);
			}
		}
		dirty = true;
		InvalidateSelfAndParents();
		return true;
	}
	return false;
}


#pragma code_seg(".text$009D3E50")
bool cGZWinF2::Slot47(int32_t id)
{
	cItemF2 *item = FindItem(id);
	if (item)
	{
		if (dirty)
			Layout354F();
		if (!item->b47)
		{
			for (cItemF2 *p = item->parent; p; p = p->parent)
			{
				if (!p->b44)
				{
					p->b44 = true;
					SendMsg(notificationTarget, 0x1AF5A13C, GetID(), p->id, 0);
				}
			}
			Layout354F();
			if (!item->b47)
				return false;
		}
		uint32_t v = item->f7C;
		if (v < pos158)
		{
			if (sbB)
				((cIGZScrollF2 *)sbB)->SetPos(v);
		}
		else if (v >= pos158 + base168)
		{
			if (sbB)
				((cIGZScrollF2 *)sbB)->SetPos(v - base168 + 1);
		}
		return true;
	}
	return false;
}


#pragma code_seg(".text$009D2EE6")
bool cGZWinF2::Select(int32_t id, bool force)
{
	cItemF2 *item = FindItem(id);
	if (item)
	{
		bool changed = false;
		if ((item->b46 && vec.size() > 1) || (!item->b46 && vec.size() > 0))
		{
			if (force || !GetFlagF(0x10))
			{
				std::vector<cItemF2 *>::iterator it = vec.begin();
				while (it != vec.end())
				{
					(*it)->b46 = false;
					it = vec.erase(it);
				}
				changed = true;
			}
		}
		if (!item->b46)
		{
			Slot47(id);
			item->b46 = true;
			vec.push_back(item);
			changed = true;
		}
		if (changed)
		{
			InvalidateSelfAndParents();
			SendMsg(notificationTarget, 0x1AF5A13A, GetID(), 0, 0);
		}
		return true;
	}
	return false;
}


#pragma code_seg(".text$009D2BF0")
cGZWinF2::cGZWinF2() : f0DC(0), root(0), defObj(0), count(11), flag11C(false), dirty(false), b11E(false), b11F(false), b120(false), b121(false),
	int124(0xDEADBEEF), int128(16), int12C(0), int130(9), int134(3), pair138a(3), pair138b(3), f140(0), f144(0), flags(0x2C),
	surf(0), sbA(0), sbB(0), pos158(0), pad15C(0), limit160(0), pad164(0), base168(0), pair16Ca(0), pair16Cb(1),
	rect184(0, 0, 0, 0), rect194(0, 0, 0, 0)
{
	f174 = 0xDEADBEEF;
	f178 = 0xDEADBEEF;
	f17C = 0xDEADBEEF;
	int180 = 0xDEADBEEF;
}


#pragma code_seg(".text$009D2D91")
cGZWinF2::~cGZWinF2()
{
}


#pragma code_seg(".text$009D1FAB")
void cGZWinF2::Reparent(int32_t id, int32_t newParent, int32_t pos)
{
	cItemF2 *item = FindItem(id);
	cItemF2 *np = FindItem(newParent);
	if (item && np)
	{
		cItemF2 *old = item->parent;
		if (old)
		{
			std::list<cItemF2 *> &ok = old->kids;
			std::list<cItemF2 *>::iterator it = std::find(ok.begin(), ok.end(), item);
			std::list<cItemF2 *>::iterator end = np->kids.end();
			std::list<cItemF2 *>::iterator p = np->kids.begin();
			if (pos != -2)
			{
				if (pos == -3)
					p = end;
				else if (pos > 0)
				{
					while (p != end && (*p)->id != pos)
						++p;
					++p;
				}
			}
			np->kids.splice(p, ok, it);
			old->kidCount--;
			np->kidCount++;
			item->parent = np;
			dirty = true;
			InvalidateSelfAndParents();
		}
	}
}
#pragma code_seg(".text$009D2B42")
cItemF2::cItemF2() : id(0), f04(-3), text(), f1C(0), obj(0), f24(0), f28(0), f2C(0), f30(0), f34(0), f38(0), f3C(0), f40(0),
	b44(false), b45(false), b46(false), b47(false), b48(false), b49(false), b4A(false), b4B(false),
	r4C(0, 0, 0, 0), r5C(0, 0, 0, 0), r6C(0, 0, 0, 0), f7C(0),
	parent(0), kids(), kidCount(0)
{
}
bool __cdecl F126StrLess(const std::string *a, const std::string *b);   // 0x004B5CA0

#pragma code_seg(".text$009D1708")
bool F126TextCmp(cLIText *a, cLIText *b)
{
	return !F126StrLess((std::string *)b, (std::string *)a);
}

#pragma code_seg(".text$009D067F")
void cGZWinF2::SetDrop(std::vector<cItemF2 *> *src, int32_t x, int32_t y, int32_t unused)
{
	uint32_t h = int128;
	cItemF2 *item = ItemAtPoint(x, y + (h >> 2));
	bool upper = false;
	if (((h >> 2) - pair138b + y) % h < (h >> 1))
		upper = true;
	cItemF2 *first = vec.empty() ? 0 : vec[0];
	if (b121 != upper || first != item)
	{
		if (item)
			for (cItemF2 *p = item; item && p; p = p->parent)
		{
			std::vector<cItemF2 *>::iterator it = src->begin();
			std::vector<cItemF2 *>::iterator e = src->end();
			for (; it != e; ++it)
			{
				if (p == *it)
				{
					item = 0;
					break;
				}
			}
		}
		b121 = upper;
		if (item)
			Select(item->id, true);
		else
			ClearFlags46();
		InvalidateSelfAndParents();
	}
}
#pragma code_seg()

// ---- cGZWinTreeView_009D3A7A (class and named slots from the class tables)
// cIGZWinTreeView_009D3A7A at +0 (vtable 0xAE3240, 60 slots), cGZWin at +4.
class cIGZWinTreeView_009D3A7A : public cIGZUnknown
{
public:
	struct TV_NodeInsertInfo_009D3A7A
	{
		int32_t parentID;
		int32_t position;   // -2 first child, -3 last child, -4 sorted by text, else the id of the node to insert before
		cItemInfoF2 info;
	};
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void SetFlagF(uint32_t mask, bool on) = 0;   // slot 3
	virtual bool GetFlagF(uint32_t mask) = 0;
	virtual void SetPair138(int32_t a, int32_t b) = 0;
	virtual void GetPair138(int32_t *a, int32_t *b) = 0;
	virtual void SetInt134(int32_t v) = 0;
	virtual void S8() = 0;
	virtual void SetPair16C(int32_t a, int32_t b) = 0;
	virtual void GetPair16C(int32_t *a, int32_t *b) = 0;
	virtual void SetInt128(int32_t v) = 0;
	virtual void S12() = 0;
	virtual void SetInt130(uint32_t v) = 0;
	virtual uint32_t GetInt130() = 0;
	virtual void SetInt124(uint32_t v) = 0;
	virtual uint32_t GetColor124() = 0;
	virtual void SetInt180(int32_t v) = 0;
	virtual int32_t GetInt180() = 0;
	virtual bool SetSlotObj(int32_t index, cIGZBuffer *obj, const cRZRect *rect) = 0;   // slot 19
	virtual int32_t AddSlotObj(cIGZBuffer *obj, const cRZRect *rect) = 0;   // slot 20
	virtual bool GetRecord(uint32_t idx, int32_t *a, cRZRect *r) = 0;   // slot 21
	virtual void ClearExtraObjs() = 0;   // slot 22
	virtual int32_t AddItemFull(int32_t a, int32_t b, const cIGZString &text, int32_t f04, int32_t f0C, int32_t f10, int32_t f14) = 0;   // slot 23
	virtual int32_t AddItemText(int32_t a, int32_t b, const cIGZString &text, int32_t f04) = 0;   // slot 24
	virtual int32_t InsertNode(TV_NodeInsertInfo_009D3A7A *insertInfo) = 0;   // slot 25
	virtual void Reparent(int32_t id, int32_t newParent, int32_t pos) = 0;   // slot 26
	virtual bool RemoveItem(int32_t id) = 0;   // slot 27
	virtual void PullBack() = 0;
	virtual bool GetItemInfo(int32_t id, cItemInfoF2 *info) = 0;   // slot 29
	virtual bool SetItemInfo(int32_t id, const cItemInfoF2 *info) = 0;   // slot 30
	virtual cIGZString *GetItemText(int32_t id) = 0;   // slot 31
	virtual bool SetItemText(int32_t id, const cIGZString &v) = 0;
	virtual int32_t GetItemInt1C(int32_t id) = 0;
	virtual bool SetItemInt1C(int32_t id, int32_t value) = 0;
	virtual int32_t GetItemField(int32_t id, int32_t which) = 0;
	virtual bool SetItemField(int32_t id, int32_t which, int32_t v) = 0;   // slot 36
	virtual void SetObj(cIGZObjF2 *obj) = 0;
	virtual cIGZObjF2 *GetItemObj(int32_t id) = 0;
	virtual bool SetItemObj(int32_t id, cIGZObjF2 *o) = 0;   // slot 39
	virtual int32_t GetArr(int32_t index) = 0;
	virtual void SetArr(int32_t index, int32_t value) = 0;
	virtual int32_t GetItemField2(int32_t id, int32_t which) = 0;
	virtual bool SetItemField2(int32_t id, int32_t which, int32_t v) = 0;   // slot 43
	virtual bool GetItemFlag44(int32_t id) = 0;
	virtual bool SetItemFlag44(int32_t id, bool v) = 0;
	virtual bool GetNodeVisible(int32_t id) = 0;
	virtual bool SetNodeVisible(int32_t id) = 0;
	virtual int32_t GetItemInt88(int32_t id) = 0;
	virtual bool GetChildIds(int32_t id, int32_t *out) = 0;   // slot 49
	virtual bool GetItemFlag46(int32_t id) = 0;
	virtual int32_t GetItemFirstChild(int32_t id) = 0;
	virtual int32_t GetItemInt4(int32_t id) = 0;
	virtual int32_t GetCount() = 0;
	virtual int32_t GetFirstId() = 0;
	virtual bool GetItemIds(int32_t *out) = 0;
	virtual bool Select(int32_t id, bool force) = 0;   // slot 56
	virtual bool Deselect(int32_t id) = 0;
	virtual bool ClearFlags46() = 0;
	virtual cGZWin *GetGZWin() = 0;   // slot 59 (0x009CFA36)
};
class cGZWinTreeView_009D3A7A : public cIGZWinTreeView_009D3A7A, public cGZWin
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void SetFlagF(uint32_t mask, bool on);
	virtual bool GetFlagF(uint32_t mask);
	virtual void SetPair138(int32_t a, int32_t b);
	virtual void GetPair138(int32_t *a, int32_t *b);
	virtual void SetInt134(int32_t v);
	virtual void S8();
	virtual void SetPair16C(int32_t a, int32_t b);
	virtual void GetPair16C(int32_t *a, int32_t *b);
	virtual void SetInt128(int32_t v);
	virtual void S12();
	virtual void SetInt130(uint32_t v);
	virtual uint32_t GetInt130();
	virtual void SetInt124(uint32_t v);
	virtual uint32_t GetColor124();
	virtual void SetInt180(int32_t v);
	virtual int32_t GetInt180();
	virtual bool SetSlotObj(int32_t index, cIGZBuffer *obj, const cRZRect *rect);
	virtual int32_t AddSlotObj(cIGZBuffer *obj, const cRZRect *rect);
	virtual bool GetRecord(uint32_t idx, int32_t *a, cRZRect *r);
	virtual void ClearExtraObjs();
	virtual int32_t AddItemFull(int32_t a, int32_t b, const cIGZString &text, int32_t f04, int32_t f0C, int32_t f10, int32_t f14);
	virtual int32_t AddItemText(int32_t a, int32_t b, const cIGZString &text, int32_t f04);
	virtual int32_t InsertNode(TV_NodeInsertInfo_009D3A7A *insertInfo);   // 0x009D3A7A
	virtual void Reparent(int32_t id, int32_t newParent, int32_t pos);
	virtual bool RemoveItem(int32_t id);
	virtual void PullBack();
	virtual bool GetItemInfo(int32_t id, cItemInfoF2 *info);
	virtual bool SetItemInfo(int32_t id, const cItemInfoF2 *info);
	virtual cIGZString *GetItemText(int32_t id);
	virtual bool SetItemText(int32_t id, const cIGZString &v);
	virtual int32_t GetItemInt1C(int32_t id);
	virtual bool SetItemInt1C(int32_t id, int32_t value);
	virtual int32_t GetItemField(int32_t id, int32_t which);
	virtual bool SetItemField(int32_t id, int32_t which, int32_t v);
	virtual void SetObj(cIGZObjF2 *obj);
	virtual cIGZObjF2 *GetItemObj(int32_t id);
	virtual bool SetItemObj(int32_t id, cIGZObjF2 *o);
	virtual int32_t GetArr(int32_t index);
	virtual void SetArr(int32_t index, int32_t value);
	virtual int32_t GetItemField2(int32_t id, int32_t which);
	virtual bool SetItemField2(int32_t id, int32_t which, int32_t v);
	virtual bool GetItemFlag44(int32_t id);
	virtual bool SetItemFlag44(int32_t id, bool v);
	virtual bool GetNodeVisible(int32_t id);
	virtual bool SetNodeVisible(int32_t id);
	virtual int32_t GetItemInt88(int32_t id);
	virtual bool GetChildIds(int32_t id, int32_t *out);
	virtual bool GetItemFlag46(int32_t id);
	virtual int32_t GetItemFirstChild(int32_t id);
	virtual int32_t GetItemInt4(int32_t id);
	virtual int32_t GetCount();
	virtual int32_t GetFirstId();
	virtual bool GetItemIds(int32_t *out);
	virtual bool Select(int32_t id, bool force);
	virtual bool Deselect(int32_t id);
	virtual bool ClearFlags46();
	virtual cGZWin *GetGZWin();

	// overrides of cGZWin virtuals the class declares itself
	virtual bool DoMessage(cGZMessage &msg);   // 0x009CFD0B
	virtual bool Shutdown();   // 0x009D320F
	virtual bool GZPaint();   // 0x009D37C6
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x009D14BF
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);   // 0x009CFF04
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);   // 0x009D1031
	virtual bool GZOnMouseDownR(int32_t x, int32_t z, uint32_t flags);   // 0x009D135A
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);   // 0x009D2577
	virtual bool Init();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual bool GZOnMouseWheel(int32_t x, int32_t z, uint32_t flags, int32_t delta);

	cItemF2 *FindItem(int32_t id);   // 0x009D1EE1
	void Layout354F();   // 0x009D354F
	cItemF2 *ItemAtPoint(int32_t x, int32_t y);   // 0x009D0626
	void SetDrop(std::vector<cItemF2 *> *src, int32_t x, int32_t y);   // 0x009D067F
	void ClearFlag46Rec(cItemF2 *item, bool a, bool b);   // 0x009D0F85
	void PruneSelection();   // 0x009D0FD1
	void CreateSbA();   // 0x009D0112
	void CreateSbB();   // 0x009D01C0
	void DestroySbA();  // 0x009CFC7E
	void DestroySbB();  // 0x009CFCB3
	void PlaceBars();   // 0x009D026E
	void UpdateBars();  // 0x009D0331
	void SyncBars();    // 0x009D049B
	void EnsureRoot();   // 0x009D3312
	void Layout3956();   // 0x009D3956
	void Setup0888();   // 0x009D0888
	void UnlinkItem(cItemF2 *item);   // 0x009D1735
	void LayoutItem(cItemF2 *item, uint32_t *count, int32_t depth, uint32_t *maxWidth);   // 0x009D2FD6
	void DrawItem(cItemF2 *item, uint32_t *count, int32_t depth, std::vector<bool> *bits, int32_t flag);   // 0x009D17A8

	cGZWinTreeView_009D3A7A();   // 0x009D2BD1... (ctor 0x009D2BF0)
	virtual ~cGZWinTreeView_009D3A7A();   // 0x009D2D91 (body)

protected:
	uint32_t f0DC;                  // +0xDC
	std::map<int32_t, cItemF2 *> items;   // +0xE0
	std::vector<int32_t> vecEC;     // +0xEC
	std::vector<cItemF2 *> vecF8;   // +0xF8
	std::vector<cItemF2 *> vec;     // +0x104
	cItemF2 *root;                  // +0x110
	cIGZObjF2 *defObj;              // +0x114
	uint32_t count;                 // +0x118
	bool flag11C;                   // +0x11C
	bool dirty;                     // +0x11D
	bool b11E, b11F, b120, b121;
	uint8_t pad122[2];
	uint32_t int124;                // +0x124
	uint32_t int128;                // +0x128
	uint32_t int12C;                // +0x12C
	uint32_t int130;                // +0x130
	int32_t int134;                 // +0x134
	int32_t pair138a, pair138b;     // +0x138
	uint32_t f140, f144;
	uint32_t flags;                 // +0x148
	cIGZBuffer *surf;           // +0x14C
	cIGZWinScrollbar *sbA, *sbB;   // +0x150, +0x154
	uint32_t pos158, pad15C;
	uint32_t limit160, pad164, base168;
	int32_t pair16Ca, pair16Cb;     // +0x16C
	uint32_t f174, f178, f17C;
	int32_t int180;                 // +0x180
	cRZRect rect184;                // +0x184
	cRZRect rect194;                // +0x194
	cLIText emptyText;              // +0x1A4
	std::vector<cRecF2> recs;       // +0x1B8
};
#pragma code_seg(".text$009D3A7A")
int32_t cGZWinTreeView_009D3A7A::InsertNode(TV_NodeInsertInfo_009D3A7A *insertInfo)
{
	if (!flag11C)
		Layout3956();
	if (items.size() != 0)
	{
		cItemF2 *parent = FindItem(insertInfo->parentID);
		if (parent)
		{
			cItemF2 *item = new cItemF2;
			item->f04 = insertInfo->position;
			item->id = f0DC++;
			item->text.Copy(*insertInfo->info.text);
			item->f1C = insertInfo->info.f04;
			item->b44 = insertInfo->info.b2C;
			item->b45 = false;
			item->b46 = false;
			item->b4B = false;
			item->f34 = insertInfo->info.f08;
			item->f38 = insertInfo->info.f0C;
			item->f3C = insertInfo->info.f10;
			item->f40 = insertInfo->info.f14;
			if (insertInfo->info.obj)
				item->obj = insertInfo->info.obj;
			else
				item->obj = defObj;
			if (int128 < item->obj->Measure(0, 0))
				int128 = item->obj->Measure(0, 0);
			item->f24 = insertInfo->info.f1C;
			item->f28 = insertInfo->info.f20;
			item->f2C = insertInfo->info.f24;
			item->f30 = insertInfo->info.f28;
			item->parent = parent;
			int32_t pos = insertInfo->position;
			if (pos == -2)
			{
				parent->kids.push_front(item);
				parent->kidCount++;
			}
			else if (pos == -3)
			{
				parent->kids.push_back(item);
				parent->kidCount++;
			}
			else if (pos == -4)
			{
				std::list<cItemF2 *>::iterator it = parent->kids.begin();
				while (it != parent->kids.end())
				{
					if (F126TextCmp(&item->text, &(*it)->text))
						break;
					++it;
				}
				if (it == parent->kids.begin())
					parent->kids.push_front(item);
				else if (it == parent->kids.end())
					parent->kids.push_back(item);
				else
					parent->kids.insert(it, item);
				parent->kidCount++;
			}
			else
			{
				cItemF2 *sib = FindItem(pos);
				if (!sib)
					return -1;
				std::list<cItemF2 *>::iterator it = parent->kids.begin();
				while (it != parent->kids.end())
				{
					if (sib->id == (*it)->id)
						break;
					++it;
				}
				if (it == parent->kids.begin())
					parent->kids.push_front(item);
				else if (it == parent->kids.end())
					parent->kids.push_back(item);
				else
					parent->kids.insert(it, item);
				parent->kidCount++;
			}
			dirty = true;
			InvalidateSelfAndParents();
			int32_t key = item->id;
			items[key] = item;
			return item->id;
		}
	}
	return -1;
}
#pragma code_seg()
// needs-merge-with: src/o1/cGZWinF2/GZWinF2_126.cpp
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/o1/cGZWinF2/GZWinF2_126.cpp
// merge-vas: 009D3A7A
