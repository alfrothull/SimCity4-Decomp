// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <stdlib.h>
#include <new>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
#include <math.h>
#include "cGZWinF2.h"
#include "cRZTimer.h"

class cIGZWinSlider;

class cIGZWinTreeView_009D1031 : public cIGZUnknown
{
public:
	struct TV_NodeInsertInfo_009D1031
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
	virtual int32_t InsertNode_009D1031(TV_NodeInsertInfo_009D1031 *insertInfo) = 0;   // slot 25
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
	virtual bool GetNodeVisible_009D1031(int32_t id) = 0;
	virtual bool SetNodeVisible_009D1031(int32_t id) = 0;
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

class cGZWinTreeView_009D1031 : public cIGZWinTreeView_009D1031, public cGZWin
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
	virtual int32_t InsertNode_009D1031(TV_NodeInsertInfo_009D1031 *insertInfo);   // 0x009D3A7A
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
	virtual bool GetNodeVisible_009D1031(int32_t id);
	virtual bool SetNodeVisible_009D1031(int32_t id);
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

	cGZWinTreeView_009D1031();   // 0x009D2BD1... (ctor 0x009D2BF0)
	virtual ~cGZWinTreeView_009D1031();   // 0x009D2D91 (body)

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

// (the service at 0x00913C72 under a name of its own: slot 17 creates a window by class id)
class cIGZWinFactoryF_009D1031 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual cIGZWinScrollbar *CreateWin_009D1031(uint32_t clsid, uint32_t flags, uint32_t a, uint32_t b, uint32_t c) = 0;   // slot 17
};
cIGZWinFactoryF_009D1031 *RZGetWinFactoryF_009D1031();   // 0x00913C72

class cRZKeyboard_009D1031
{
public:
	static bool IsKeyDownNowStatic(uint32_t key);   // 0x00891AE4
};

// (the service at 0x00913C72 once more: slot 40 is the double-click time)
class cIGZWinMgrF_009D1031 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_009D1031(); virtual void vfn_0x10_009D1031(); virtual void vfn_0x14_009D1031(); virtual void vfn_0x18_009D1031();
	virtual void vfn_0x1c_009D1031(); virtual void vfn_0x20_009D1031(); virtual void vfn_0x24_009D1031(); virtual void vfn_0x28_009D1031();
	virtual void vfn_0x2c_009D1031(); virtual void vfn_0x30_009D1031(); virtual void vfn_0x34_009D1031(); virtual void vfn_0x38_009D1031();
	virtual void vfn_0x3c_009D1031(); virtual void vfn_0x40_009D1031(); virtual void vfn_0x44_009D1031(); virtual void vfn_0x48_009D1031();
	virtual void vfn_0x4c_009D1031(); virtual void vfn_0x50_009D1031(); virtual void vfn_0x54_009D1031(); virtual void vfn_0x58_009D1031();
	virtual void vfn_0x5c_009D1031(); virtual void vfn_0x60_009D1031(); virtual void vfn_0x64_009D1031(); virtual void vfn_0x68_009D1031();
	virtual void vfn_0x6c_009D1031(); virtual void vfn_0x70_009D1031(); virtual void vfn_0x74_009D1031(); virtual void vfn_0x78_009D1031();
	virtual void vfn_0x7c_009D1031(); virtual void vfn_0x80_009D1031(); virtual void vfn_0x84_009D1031(); virtual void vfn_0x88_009D1031();
	virtual void vfn_0x8c_009D1031(); virtual void vfn_0x90_009D1031(); virtual void vfn_0x94_009D1031(); virtual void vfn_0x98_009D1031();
	virtual void vfn_0x9c_009D1031();
	virtual uint32_t GetDoubleClickTime();   // slot 40
};
cIGZWinMgrF_009D1031 *RZGetWinMgrF_009D1031();   // 0x00913C72

// The original has function-local statics `static cRZTimer clickTimer(4); static cRZRect clickRect;`.
// They are spelled out here (guard, constructors, atexit) because the build binds the compiler's
// name _$E2 for the exit function elsewhere.
extern uint32_t clickGuard_009D1031_009D1031;       // 0x00BAC0D0, one bit per static
extern cRZTimer clickTimer_009D1031_009D1031;       // 0x00BAC0B8
extern cRZRect clickRect_009D1031_009D1031;         // 0x00BAC0A0
void __cdecl Dtor_00A7F80A_009D1031();              // destroys the timer

#pragma code_seg(".text$009D1031")
bool cGZWinTreeView_009D1031::GZOnMouseDownL(int32_t x, int32_t z, uint32_t modifiers)
{
	if (!(clickGuard_009D1031_009D1031 & 1))
	{
		clickGuard_009D1031_009D1031 |= 1;
		new (&clickTimer_009D1031_009D1031) cRZTimer(4);
		atexit(Dtor_00A7F80A_009D1031);
	}
	if (!(clickGuard_009D1031_009D1031 & 2))
	{
		clickGuard_009D1031_009D1031 |= 2;
		new (&clickRect_009D1031_009D1031) cRZRect;
	}
	static int32_t lastClickId;
	static uint32_t lastClickTime;
	bool control = cRZKeyboard_009D1031::IsKeyDownNowStatic(0x11);
	bool doubleClick = false;
	cItemF2 *item = ItemAtPoint(x, z);
	if (item)
	{
		SetNodeVisible_009D1031(item->id);
		if (!lastClickTime)
		{
			clickTimer_009D1031_009D1031.Restart();
			lastClickTime = 1;
			lastClickId = item->id;
		}
		else
		{
			if (lastClickId == item->id)
			{
				cIGZWinMgrF_009D1031 *mgr = RZGetWinMgrF_009D1031();
				if (clickTimer_009D1031_009D1031.GetElapsedTime() - lastClickTime < mgr->GetDoubleClickTime())
					doubleClick = true;
			}
			lastClickId = item->id;
			lastClickTime = clickTimer_009D1031_009D1031.GetElapsedTime();
		}
		x += f140 - pair138a;
		z -= pair138b;
		// a hit on one of the two label boxes selects the item; a second click on
		// the same box reports a double click and toggles the item instead
		bool hit = false;
		bool toggle = false;
		if (item->b48 && item->r4C.ContainsInclusive(x, z))
		{
			clickRect_009D1031_009D1031 = item->r4C;
			item->b44 = !item->b44;
			if (!item->b44)
			{
				ClearFlag46Rec(item, false, true);
				b11E = true;
			}
			dirty = true;
			InvalidateSelfAndParents();
			if (item->b44)
				SendMsg(notificationTarget, 0x1AF5A13C, GetID(), item->id, 0);
			else
				SendMsg(notificationTarget, 0x1AF5A13D, GetID(), item->id, 0);
			SendMsg(notificationTarget, 0x1AF5A13F, item->id, 0, 0);
			return true;
		}
		if (item->b4A && item->r6C.ContainsInclusive(x, z))
		{
			hit = true;
			if (doubleClick && clickRect_009D1031_009D1031 == item->r6C)
				toggle = true;
			else
				clickRect_009D1031_009D1031 = item->r6C;
		}
		else if (item->b49 && item->r5C.ContainsInclusive(x, z))
		{
			hit = true;
			if (doubleClick && clickRect_009D1031_009D1031 == item->r5C)
				toggle = true;
			else
				clickRect_009D1031_009D1031 = item->r5C;
		}
		if (!hit)
		{
			SendMsg(notificationTarget, 0x1AF5A13F, item->id, 0, 0);
			return true;
		}
		if (toggle)
		{
			SendMsg(notificationTarget, 0x1AF5A13B, GetID(), item->id, 0);
			if (!item->b48 && !item->b45)
				toggle = false;
		}
		if (!toggle)
		{
			if (control && GetFlagF(0x10))
			{
				if (item->b46)
					Deselect(item->id);
				else
					Select(item->id, false);
			}
			else
				Select(item->id, true);
		}
		else
		{
			item->b44 = !item->b44;
			if (!item->b44)
			{
				ClearFlag46Rec(item, false, true);
				b11E = true;
			}
			dirty = true;
			InvalidateSelfAndParents();
			if (item->b44)
				SendMsg(notificationTarget, 0x1AF5A13C, GetID(), item->id, 0);
			else
				SendMsg(notificationTarget, 0x1AF5A13D, GetID(), item->id, 0);
			SendMsg(notificationTarget, 0x1AF5A13F, item->id, 0, 0);
			return true;
		}
		SendMsg(notificationTarget, 0x1AF5A13F, item->id, 0, 0);
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
