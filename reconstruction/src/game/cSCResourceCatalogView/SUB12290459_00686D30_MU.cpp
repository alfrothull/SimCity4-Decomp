// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string>
#include "gzcom.h"

#include <vector>
#include <map>
#include <algorithm>
#include "cRZString.h"
#include "cGZPersistResourceKey.h"
#include "cIGZCOM.h"
#include "cIGZWin.h"
#include "cIGZWinBtn.h"
#include "cIGZWinMgr.h"

class cGZWin : public cIGZWin
{
public:
	virtual bool Init();                    // 0x0099C2C3
	bool IsInitialized();                   // 0x0099BC31
protected:
	cIGZWinMgr *winMgr;                     // +0x04
private:
	char pad_0x08[0xD8 - 0x08];
};
class cIGZWinText
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // +0x00
	virtual uint32_t AddRef();   // +0x04
	virtual uint32_t Release();   // +0x08
	virtual cIGZWin *AsIGZWin();   // +0x0C
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1C();
	virtual void SetColor(uint32_t color);   // +0x20
	virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2C();
	virtual void SetStyle(uint32_t style);   // +0x30
	virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3C(); virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48(uint32_t value);   // +0x48
};
// The list of resources (class 0x59B).
class cIGZWinItemList_00686D30
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // +0x00
	virtual uint32_t AddRef();   // +0x04
	virtual uint32_t Release();   // +0x08
	virtual cIGZWin *AsIGZWin();   // +0x0C
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1C();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2C();
	virtual void SetTextColor(uint32_t index, uint32_t color);   // +0x30
	virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3C();
	virtual void SetSelectionColor(uint32_t color);   // +0x40
	virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4C(); virtual void vfn_0x50();
	virtual void vfn_0x54(uint32_t value);   // +0x54
	virtual void vfn_0x58(); virtual void vfn_0x5C(); virtual void vfn_0x60(); virtual void vfn_0x64();
	virtual void vfn_0x68();
	virtual void InsertItem(const cIGZString &text, int32_t position);   // +0x6C
	virtual void Select(int32_t index, bool notify);   // +0x70
};
// Shows the resources of one type.
class cISCResourceView_00686D30
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // +0x00
	virtual uint32_t AddRef();   // +0x04
	virtual uint32_t Release();   // +0x08
	virtual cIGZWin *AsIGZWin();   // +0x0C
	virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void vfn_0x18(bool value);   // +0x18
};
cIGZCOM *GZCOM();                                   // 0x0090DDF1
// Creates an object of a registered class; the caller owns the reference.
// codegen-only: the helper is inferred, and its two returns set the operand order of addresses further down (one plain return does not)
template <class T> inline bool CreateObject_00686D30(uint32_t clsid, uint32_t iid, T *&object)
{
	if (GZCOM()->GetClassObject(clsid, iid, reinterpret_cast<void **>(&object)))
		return true;
	return false;
}

class cIGZWinGridBase_00686D30
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // +0x00
	virtual uint32_t AddRef();   // +0x04
	virtual uint32_t Release();   // +0x08
	virtual void vfn_0x0C(); virtual void vfn_0x10();
	virtual cIGZWin *AsIGZWin();   // +0x14
	virtual void vfn_0x18();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // +0x1C
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2C();
	virtual void ClearFlag(uint32_t flag);   // +0x30
	virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3C(); virtual void vfn_0x40();
	virtual void SetDefaultFontColor(uint32_t color, uint32_t index);   // +0x44
	virtual void vfn_0x48(); virtual void vfn_0x4C(); virtual void vfn_0x50(); virtual void vfn_0x54();
	virtual void vfn_0x58(); virtual void vfn_0x5C(); virtual void vfn_0x60(); virtual void vfn_0x64();
	virtual void vfn_0x68(); virtual void vfn_0x6C(); virtual void vfn_0x70(); virtual void vfn_0x74();
	virtual bool ActLikeAListbox(int32_t columns, int32_t rows, bool redraw);   // +0x78
	virtual void vfn_0x7C(); virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88();
	virtual void vfn_0x8C(); virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98();
	virtual void vfn_0x9C(); virtual void vfn_0xA0(); virtual void vfn_0xA4(); virtual void vfn_0xA8();
	virtual void vfn_0xAC(); virtual void vfn_0xB0(); virtual void vfn_0xB4(); virtual void vfn_0xB8();
	virtual void vfn_0xBC(); virtual void vfn_0xC0(); virtual void vfn_0xC4(); virtual void vfn_0xC8();
	virtual void vfn_0xCC(); virtual void vfn_0xD0(); virtual void vfn_0xD4(); virtual void vfn_0xD8();
	virtual void vfn_0xDC(); virtual void vfn_0xE0(); virtual void vfn_0xE4(); virtual void vfn_0xE8();
	virtual void vfn_0xEC(); virtual void vfn_0xF0(); virtual void vfn_0xF4(); virtual void vfn_0xF8();
	virtual void vfn_0xFC(); virtual void vfn_0x100();
	virtual bool SetColumnWidth(int32_t first, int32_t count, int32_t width);   // +0x104
	virtual bool SetRowHeight(int32_t height);   // +0x108
};
class cGZWinGrid_00686D30 : public cIGZWinGridBase_00686D30
{
public:
	cGZWinGrid_00686D30(uint32_t style);                     // 0x009ABC95
private:
	char pad_0x04[0x2E8 - 0x04];
};

struct cSCResourceType_00686D30                              // 0x20 bytes
{
	uint32_t type;
	uint32_t group;
	cRZString name;                                 // +0x08
	cISCResourceView_00686D30 *view;                         // +0x1C
};

class cISCResourceCatalog_00686D30
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // +0x00
};
// Init() overrides the slot of the window base, so `this` arrives at +4.
class cSCResourceCatalogView_00686D30 : public cISCResourceCatalog_00686D30, public cGZWin
{
public:
	virtual bool Init();
private:
	void CreateButton(cIGZWinBtn **button, uint32_t id, uint32_t group, uint32_t instance, const cRZString &caption);   // 0x006859B0
	void CreateLabel(cIGZWinText **label, const cRZString &text, uint32_t color);   // 0x006856C0
	void RegisterResourceTypes();                                                   // 0x00686B90
	void UpdateKeyList(const cGZPersistResourceKey &selected);                      // 0x00685AE0

	bool field_0xDC;
	bool mIsDialog;                                 // +0xDD, has "Done" and "Cancel" buttons
	uint32_t mTypeFilter;                           // +0xE0, 0: every type
	uint32_t mGroupFilter;                          // +0xE4, 0: every group
	std::map<unsigned long, unsigned long> mListedTypes;   // +0xE8, list row -> index into mResourceTypes
	uint32_t mSelectedType;                         // +0xF4
	char pad_0xf8[8];
	std::vector<cSCResourceType_00686D30> mResourceTypes;    // +0x100
	char pad_0x10c[4];
	cGZWinGrid_00686D30 *mGrid;                              // +0x110
};

#pragma code_seg(".text$00686D30")
bool cSCResourceCatalogView_00686D30::Init()
{
	const uint32_t textColor = MakeFillColor(0, 0, 0);
	const uint32_t selectionColor = MakeFillColor(0, 0, 0x80);
	const uint32_t selectedTextColor = MakeFillColor(0xff, 0xff, 0xff);
	const uint32_t backColor = MakeFillColor(0xf0, 0xf0, 0xf0);
	const uint32_t titleColor = MakeFillColor(0, 0, 0);
	const int32_t listWidth = std::min(200, GetW() / 3);
	if (!IsInitialized())
	{
		SetFillColor(MakeFillColor(0xf0, 0xf0, 0xf0));
		SetFlag(0x800, false);
		SetFlag(0x10000, true);
		cGZWin::Init();
		{
			cIGZWinText *title = 0;
			if (CreateObject_00686D30(0xc2afa76e, 0xc2afa76f, title))
			{
				cIGZWin *win = title->AsIGZWin();
				win->SetArea(0, 0, GetW(), GetH());
				win->SetFillColor(backColor);
				win->SetFlag(0x800, false);
				title->SetColor(titleColor);
				title->vfn_0x48(0);
				title->SetStyle(0xf);
				ChildAdd(win);
				title->Release();
			}
		}
		int32_t x = GetW();
		int32_t y = GetH();
		{
			cIGZWinBtn *button;
			cIGZWin *win;
			if (mIsDialog)
			{
				CreateButton(&button, 0x2001, 0x22dec92d, 0x24c93018, cRZString("Done"));
				win = button->AsIGZWin();
				x -= win->GetW() + 5;
				y -= win->GetH() + 5;
				ChildAdd(win);
				win->GZWinMoveTo(x, y);
				win->Release();
			}
			CreateButton(&button, 0x2005, 0x22dec92d, 0x24c93019, cRZString("Add New Resource"));
			win = button->AsIGZWin();
			x -= win->GetW() + 5;
			if (!mIsDialog)
				y -= win->GetH() + 5;
			ChildAdd(win);
			win->GZWinMoveTo(x, y);
			win->Release();
			CreateButton(&button, 0x2008, 0x22dec92d, 0x24c9301b, cRZString("Remove Selected Resource"));
			win = button->AsIGZWin();
			x -= win->GetW() + 5;
			ChildAdd(win);
			win->GZWinMoveTo(x, y);
			win->Release();
			if (mIsDialog)
			{
				CreateButton(&button, 0x2007, 0x22dec92d, 0x24c9301a, cRZString("Cancel"));
				win = button->AsIGZWin();
				x -= win->GetW() + 5;
				ChildAdd(win);
				win->GZWinMoveTo(x, y);
				win->Release();
			}
		}
		int32_t bottom = y - 5;
		cIGZWinText *label;
		CreateLabel(&label, cRZString("Resource Type:"), textColor);
		ChildAdd(label->AsIGZWin());
		label->AsIGZWin()->GZWinMoveTo(5, 5);
		y = label->AsIGZWin()->GetH() + 10;
		label->Release();
		label = 0;
		mSelectedType = 0;
		RegisterResourceTypes();
		{
			cIGZWinItemList_00686D30 *list = 0;
			if (CreateObject_00686D30(0x59b, 0x412ce496, list))
			{
				cIGZWin *win = list->AsIGZWin();
				win->SetID(0x4c9303e);
				win->SetArea(5, y, listWidth + 5, y + 0x12);
				list->vfn_0x54(0);
				const int32_t viewLeft = listWidth + 10;
				const int32_t viewHeight = bottom - 10;
				const int32_t viewWidth = GetW() - listWidth - 20;
				unsigned long row = 0;
				for (uint32_t i = 0; i < mResourceTypes.size(); ++i)
				{
					if ((mGroupFilter == 0 && mTypeFilter == mResourceTypes[i].type)
						|| (mTypeFilter == 0 && mGroupFilter == mResourceTypes[i].group)
						|| (mTypeFilter == mResourceTypes[i].type && mGroupFilter == mResourceTypes[i].group)
						|| (mTypeFilter == 0 && mGroupFilter == 0))
					{
						cISCResourceView_00686D30 *view = mResourceTypes[i].view;
						view->vfn_0x18(field_0xDC);
						view->AsIGZWin()->SetArea(0, 0, viewWidth, viewHeight);
						view->AsIGZWin()->GZWinMoveTo(viewLeft, 5);
						view->AsIGZWin()->HideWindow();
						ChildAdd(view->AsIGZWin());
						list->InsertItem(mResourceTypes[i].name, -2);
						mListedTypes[row++] = i;
					}
				}
				list->SetSelectionColor(selectionColor);
				win->SetFillColor(backColor);
				list->Select(0, false);
				mSelectedType = mListedTypes[0];
				ChildAdd(win);
				list->SetTextColor(0, textColor);
				list->SetTextColor(2, selectedTextColor);
				list->Release();
				y += 0x17;
			}
		}
		CreateLabel(&label, cRZString("Instances:"), textColor);
		label->AsIGZWin()->GZWinMoveTo(5, y);
		label->AsIGZWin()->SetID(0x99b7a0e);
		y += label->AsIGZWin()->GetH() + 5;
		ChildAdd(label->AsIGZWin());
		label->Release();
		label = 0;
		if (!mGrid)
		{
			mGrid = new cGZWinGrid_00686D30(0x19bff);
			mGrid->AddRef();
			mGrid->ActLikeAListbox(1, 1, false);
			mGrid->SetRowHeight(0xf);
			mGrid->SetArea(5, y, listWidth + 5, GetH() - 5);
			mGrid->SetColumnWidth(0, 1, listWidth - 6);
			mGrid->ClearFlag(2);
			mGrid->ClearFlag(0x400);
			mGrid->AsIGZWin()->SetID(0x4c9303f);
			mGrid->SetDefaultFontColor(textColor, 0);
			mGrid->SetDefaultFontColor(selectedTextColor, 4);
			mGrid->SetDefaultFontColor(selectionColor, 5);
			mGrid->AsIGZWin()->SetFillColor(backColor);
			ChildAdd(mGrid->AsIGZWin());
		}
		CreateLabel(&label, cRZString("Filename:"), textColor);
		label->AsIGZWin()->GZWinMoveTo(0xdc, 0x1ae);
		label->AsIGZWin()->SetID(0xc99b85f5);
		label->AsIGZWin()->SetW(200);
		ChildAdd(label->AsIGZWin());
		label->Release();
		label = 0;
		CreateLabel(&label, cRZString("<none>"), textColor);
		label->AsIGZWin()->GZWinMoveTo(0xe6, 0x1c2);
		label->AsIGZWin()->SetW(200);
		label->AsIGZWin()->SetID(0x90f3852);
		ChildAdd(label->AsIGZWin());
		label->Release();
		label = 0;
		UpdateKeyList(cGZPersistResourceKey());
		if (mGrid)
			winMgr->GZSetFocus(mGrid->AsIGZWin());
	}
	return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
