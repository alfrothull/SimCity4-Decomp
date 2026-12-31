#include "cRZString.h"
#include "cIGZCOM.h"
#include "cIGZWin.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinGrid.h"
class cIGZFont;
cIGZWinCtrlMgr *RZGetWinCtrlMgr_00669E20();                      // 0x913C72
cIGZCOM *RZGetCOM_00669E20();                                    // 0x90DDF1
const int kCohortType = 0x05342861;
class cPropertyListView_00669E20 : public cIGZWin
{
public:
	bool Init();
	char pad_0x004[0xe4];
	int resourceType;                                   // +0xe8
	char pad_0x0ec[0x10];
	bool readOnly;                                      // +0xfc
	bool IsInitialized();                               // 0x99BC31
	bool InitView_00669E20();                                    // 0x675B00
	bool FinishInit_00669E20();                                  // 0x99C2C3
	cIGZWin *CreateButton_00669E20(int x, int y, unsigned int id, unsigned int group, unsigned int instance, const cRZString &caption);   // 0x675DF0
	cIGZWin *CreateLabel_00669E20(int x, int y, const cRZString &caption, cIGZFont *font);   // 0x675C90
};
#pragma code_seg(".text$00669E20")
bool cPropertyListView_00669E20::Init()
{
	GetH();
	cIGZFont *textFont = RZGetWinCtrlMgr_00669E20()->SystemFont(0x68963c4c);
	cIGZFont *titleFont = RZGetWinCtrlMgr_00669E20()->SystemFont(0xc8963c5c);
	if (IsInitialized())
		return true;
	SetFillColor(MakeFillColor(240, 240, 240));
	bool ready = InitView_00669E20();
	if (!ready)
		return ready;
	int x = GetW();
	int y = GetH() - 5;
	if (!readOnly)
	{
		cIGZWin *button = CreateButton_00669E20(0, 0, 0x2004, 0x22dec92d, 0xda0adbaa, cRZString("Save Resource"));
		x += -5 - button->GetW();
		y -= button->GetH();
		button->GZWinMoveTo(x, y);
		button = CreateButton_00669E20(0, 0, 0x2002, 0x22dec92d, 0xda0adba8, cRZString("Add New Property"));
		x += -5 - button->GetW();
		button->GZWinMoveTo(x, y);
		button = CreateButton_00669E20(0, 0, 0x200e, 0x22dec92d, 0xda0adbad, cRZString("Edit Selected Property"));
		x += -5 - button->GetW();
		button->GZWinMoveTo(x, y);
		button = CreateButton_00669E20(0, 0, 0x2003, 0x22dec92d, 0xda0adba9, cRZString("Delete Selected Property"));
		x += -5 - button->GetW();
		button->GZWinMoveTo(x, y);
		button = CreateButton_00669E20(0, 0, 0x2006, 0x22dec92d, 0xda0adbab, cRZString("Assign Cohort"));
		x += -5 - button->GetW();
		button->GZWinMoveTo(x, y);
		button = CreateButton_00669E20(0, 0, 0x200a, 0x22dec92d, 0xda0adbac, cRZString("Unassign Cohort"));
		x += -5 - button->GetW();
		button->GZWinMoveTo(x, y);
	}
	int nameWidth = GetW() / 2;
	int valueWidth = GetW() / 2;
	cIGZWin *label;
	if (resourceType == kCohortType)
		label = CreateLabel_00669E20(5, 0, cRZString("Cohort Properties"), titleFont);
	else
		label = CreateLabel_00669E20(5, 0, cRZString("Exemplar Properties"), titleFont);
	int top = label->GetH() + 3;
	CreateLabel_00669E20(5, top, cRZString("Name"), textFont);
	label = CreateLabel_00669E20(nameWidth + 10, top, cRZString("Value"), textFont);
	top += label->GetH() + 3;
	cIGZWinGrid *grid;
	if (RZGetCOM_00669E20()->GetClassObject(0xdaa6b9bf, 0xdaa6b9be, (void **)&grid))
	{
		cIGZWin *window = grid->AsIGZWin();
		window->SetArea(5, top, GetW() - 5, GetH() + top - 115);
		top += window->GetH() + 5;
		window->SetID(0x3a0f0f21);
		grid->ActLikeAListbox(2, !readOnly, 0);
		grid->SetColumnWidth(0, 1, nameWidth);
		grid->SetColumnWidth(1, 1, valueWidth);
		grid->SetFlag(0x100);
		grid->SetDefaultFontColor(MakeFillColor(0, 0, 0), 0);
		grid->SetDefaultFontColor(MakeFillColor(240, 240, 240), 1);
		grid->SetDefaultFontColor(MakeFillColor(240, 240, 240), 4);
		grid->SetDefaultFontColor(MakeFillColor(0, 0, 0), 5);
		window = grid->AsIGZWin();
		window->SetFillColor(MakeFillColor(240, 240, 240));
		ChildAdd(grid->AsIGZWin());
		grid->Release();
	}
	if (resourceType == kCohortType)
		label = CreateLabel_00669E20(5, top, cRZString("Parent Cohort Properties"), titleFont);
	else
		label = CreateLabel_00669E20(5, top, cRZString("Assigned Cohort Properties"), titleFont);
	top += label->GetH() + 3;
	int parentLeft = label->GetW() + 10;
	label = CreateLabel_00669E20(parentLeft, top, cRZString("(none)"), textFont);
	label->SetArea(0, 0, 250, 20);
	label->SetID(0x3a0f0f23);
	top += -3 - label->GetH();
	label->GZWinMoveTo(parentLeft, top);
	label->GetH();
	return FinishInit_00669E20();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
