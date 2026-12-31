#define SC4_MODEL_RZSTRING_INLINE_CTOR
// codegen-only: string interfaces without a vtable store, the plain form (extra stores per string) was tested in this file
#define SC4_MODEL_RZSTRING_NV
#include "models/RZString.h"
#include "cRZRect.h"
#include "cIGZBuffer.h"
#include "cIGZCOM.h"
#include "cIGZWin.h"
#include "cIGZWinBtn.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinSpinner.h"
#include "cIGZWinText.h"
#include "cIGZWinTextEdit.h"
#include "cIGZWinMgr.h"

class cGZWin : public cIGZWin
{
public:
	bool IsInitialized();   // 0x0099BC31
	virtual bool Init();    // 0x0099C2C3
protected:
	uint8_t pad_0x04[0x24 - 4];
	cRZRect rect24;         // +0x24
	uint8_t pad_0x34[0xd8 - 0x34];
};
// the bitmap window (iid 0xC2AFA76F)
class cIGZWinBMP : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();   // 0x0c
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20(uint32_t color);   // 0x20
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30(int value);   // 0x30
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48(int value);   // 0x48
};
cIGZCOM *GZCOM();   // 0x0090DDF1
cIGZWinCtrlMgr *RZGetWinCtrlMgr();   // 0x00913C72

class cSCResKeyInputView : public cGZWin
{
public:
	virtual bool Init();
private:
	void CreateButton(cIGZWinBtn **button, uint32_t instance, uint32_t group, uint32_t id);   // 0x006824A0
	void CreateLabel(cIGZWinText **label, const cIGZString &text, uint32_t color);            // 0x00682140

	cRZRect mSavedArea;                       // +0xd8
	uint32_t field_0xe8;
	uint32_t mType;                           // +0xec
	uint32_t mGroup;                          // +0xf0
	uint32_t mInstance;                       // +0xf4
	uint8_t pad_0xf8[0x10c - 0xf8];
	cIGZWinTextEdit *mInstanceEdit;   // +0x10c
	cIGZWinTextEdit *mNameEdit;       // +0x110
	cIGZWinText *mFileLabel;          // +0x114
};

// loads the image of a resource key
class cImageResource
{
public:
	cImageResource(uint32_t type, uint32_t group, uint32_t instance, int a, int b);   // 0x00602B70
	~cImageResource();                                                                // 0x00602BE0
	cIGZBuffer *GetImage() const { return mImage; }
private:
	uint32_t field_0x00;
	cIGZBuffer *mImage;   // +0x04
	uint8_t pad_0x08[0x30 - 8];
};

// 0x006824A0 (integrated as PRM_006824A0_M.cpp): its body was visible to Init, which
// keeps the button pointer in a register across the calls that follow
#pragma code_seg(".text$006824A0")
void cSCResKeyInputView::CreateButton(cIGZWinBtn **button, uint32_t instance, uint32_t group, uint32_t id)
{
	cImageResource resource(0, group, instance, 1, 0);
	cRZString caption;
	cIGZBuffer *image = resource.GetImage();
	if (image)
	{
		*button = RZGetWinCtrlMgr()->CreateButton(2, id, caption, image, image->GetBufferArea(), 0);
	}
	else
	{
		*button = RZGetWinCtrlMgr()->CreateButton(2, id, caption, 0, 0, 0);
		(*button)->AsIGZWin()->SetSize(0x1a, 0x10);
	}
}
#pragma code_seg()

#pragma code_seg(".text$00682730")
bool cSCResKeyInputView::Init()
{
	uint32_t black = MakeFillColor(0, 0, 0);
	uint32_t grey = MakeFillColor(0xe0, 0xe0, 0xe0);
	uint32_t transparent = MakeFillColor(0, 0, 0);
	cRZString text;
	if (IsInitialized())
		return true;
	SetID(0x7a11dbee);
	SetFlag(0x800, false);
	SetFlag(0x10000, true);
	SetFillColor(grey);
	{
		cIGZWinBMP *bitmap = 0;
		if (GZCOM()->GetClassObject(0xc2afa76e, 0xc2afa76f, (void **)&bitmap))
		{
			cIGZWin *win = bitmap->AsIGZWin();
			win->SetArea(0, 0, GetW(), GetH());
			win->SetFillColor(grey);
			win->SetFlag(0x800, false);
			bitmap->vfn_0x20((uint16_t)transparent);
			bitmap->vfn_0x48(0);
			bitmap->vfn_0x30(0xf);
			ChildAdd(win);
			bitmap->Release();
		}
	}
	mSavedArea = rect24;
	int x = GetW();
	int y = GetH() - 5;
	{
		cIGZWinBtn *button;
		CreateButton(&button, 0x2001, 0x22dec92d, 0x24c93018);
		cIGZWin *win = button->AsIGZWin();
		x += -5 - button->GetImageW();
		y -= button->GetImageH();
		ChildAdd(win);
		win->GZWinMoveTo(x, y);
		win->Release();
		CreateButton(&button, 0x2007, 0x22dec92d, 0x24c93019);
		win = button->AsIGZWin();
		x += -5 - button->GetImageW();
		ChildAdd(win);
		win->GZWinMoveTo(x, y);
		win->Release();
	}

	cIGZWinText *label;
	x = 0x3c;
	CreateLabel(&label, cRZString("Group:"), black);
	ChildAdd(label->AsIGZWin());
	label->AsIGZWin()->GZWinMoveTo(0x3c - label->AsIGZWin()->GetW(), 10);
	label->Release();
	label = 0;
	text.Sprintf("0x%08X", mGroup);
	CreateLabel(&label, text, black);
	ChildAdd(label->AsIGZWin());
	label->AsIGZWin()->GZWinMoveTo(0x3c, 10);
	y = label->AsIGZWin()->GetH() + 0xf;
	label->Release();
	label = 0;

	CreateLabel(&label, cRZString("Type:"), black);
	ChildAdd(label->AsIGZWin());
	label->AsIGZWin()->GZWinMoveTo(0x3c - label->AsIGZWin()->GetW(), y);
	label->Release();
	label = 0;
	text.Sprintf("0x%08X", mType);
	CreateLabel(&label, text, black);
	ChildAdd(label->AsIGZWin());
	label->AsIGZWin()->GZWinMoveTo(0x3c, y);
	y = y + label->AsIGZWin()->GetH() + 5;
	label->Release();
	label = 0;

	CreateLabel(&label, cRZString("Instance:"), black);
	ChildAdd(label->AsIGZWin());
	label->AsIGZWin()->GZWinMoveTo(0x3c - label->AsIGZWin()->GetW(), y);
	label->Release();
	label = 0;
	if (!mInstanceEdit && GZCOM()->GetClassObject(0x231a1c58, 0x231a1c57, (void **)&mInstanceEdit))
	{
		cIGZWin *win = mInstanceEdit->AsIGZWin();
		win->SetID(0xe83b22ee);
		win->SetArea(0x3c, y, 0xaa, y + 0x12);
		mInstanceEdit->SetFlag(1);
		mInstanceEdit->SetFlag(0x200);
		mInstanceEdit->SetFlag(0x800);
		mInstanceEdit->SetFont(RZGetWinCtrlMgr()->SystemFont(0xc8963c5c));
		cRZString value;
		value.Sprintf("%d", mInstance);
		mInstanceEdit->SetText(value, false);
		mInstanceEdit->SetSelection(0, mInstanceEdit->GetTextLength());
		ChildAdd(win);
		mInstanceEdit->SetFontColor(0, black);
		mInstanceEdit->SetFontColor(4, black);
		GetWindowManager()->GZSetFocus(win);
		x = 0xaa;
	}
	cIGZWinSpinner *spinner = RZGetWinCtrlMgr()->CreateSpinner(0x4c93038, 0, 1, 0xffff, 1, mInstance);
	if (spinner)
	{
		cIGZWin *win = spinner->AsIGZWin();
		spinner->SetSpinnerFlag(1, 1);
		spinner->SetSpinnerFlag(2, 1);
		win->SetFillColor(grey);
		win->SetArea(x, y, x + 0x3c, y + 0x14);
		ChildAdd(win);
		spinner->Release();
	}
	if (mInstanceEdit)
	{
		x -= 0x6e;
		y += 0x17;
	}

	CreateLabel(&label, cRZString("Name:"), black);
	ChildAdd(label->AsIGZWin());
	label->AsIGZWin()->GZWinMoveTo(x - label->AsIGZWin()->GetW(), y);
	label->Release();
	label = 0;
	if (!mNameEdit && GZCOM()->GetClassObject(0x231a1c58, 0x231a1c57, (void **)&mNameEdit))
	{
		cIGZWin *win = mNameEdit->AsIGZWin();
		win->SetID(0x283b52ce);
		win->SetArea(x, y, x + 0x6e, y + 0x12);
		mNameEdit->SetFlag(1);
		mNameEdit->SetFlag(0x200);
		mNameEdit->SetFlag(0x800);
		mNameEdit->SetFont(RZGetWinCtrlMgr()->SystemFont(0xc8963c5c));
		ChildAdd(win);
		mNameEdit->SetFontColor(0, black);
		y += 0x17;
	}

	CreateLabel(&label, cRZString("File:"), black);
	ChildAdd(label->AsIGZWin());
	label->AsIGZWin()->GZWinMoveTo(x - label->AsIGZWin()->GetW(), y);
	label->Release();
	label = 0;
	CreateLabel(&mFileLabel, cRZString("00000000_something with a long name"), black);
	ChildAdd(mFileLabel->AsIGZWin());
	mFileLabel->AsIGZWin()->GZWinMoveTo(x, y);
	mFileLabel->AsIGZWin()->SetCaption(cRZString(""));
	return cGZWin::Init();
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/cSCResKeyInputView/PRM_006824A0_M.cpp
// merge-vas: 00682730
