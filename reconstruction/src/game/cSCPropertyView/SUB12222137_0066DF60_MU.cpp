#include "cIGZFont.h"
#include "models/GZWinCore.h"
#include "cIGZCOM.h"
#include "cIGZFramework.h"
#include "cIGZWinTextEdit.h"

cIGZCOM *GZCOM();   // 0x0090DDF1
class cIGZFontService_0066DF60
{
public:
	virtual void vfn_0x00_0066DF60(); virtual void vfn_0x04_0066DF60(); virtual void vfn_0x08_0066DF60(); virtual void vfn_0x0c_0066DF60();
	virtual void vfn_0x10_0066DF60();
	virtual void *GetFont(uint32_t id);   // +0x14
};
cIGZFontService_0066DF60 *GetFontService_0066DF60();   // 0x00913C72
cIGZFramework *RZGetFramework();   // 0x008793EC

class cGraphicsServicePtr_0066DF60
{
public:
	cGraphicsServicePtr_0066DF60() : service(0)
	{
		cIGZFramework *framework = RZGetFramework();
		if (framework)
			framework->GetSystemService(0xc416025c, 0x73283c, (void **)&service);
	}
	~cGraphicsServicePtr_0066DF60();   // 0x004495C0
	cIGZGraphicSystem *operator->() const { return service; }
private:
	cIGZGraphicSystem *service;
};

#pragma code_seg(".text$0066DF60")
void CreateLineInput_0066DF60(int x, int y, cIGZWin *parent, uint32_t id, const cIGZString &text, uint32_t textColor)
{
	cIGZWinTextEdit *edit;
	if (GZCOM()->GetClassObject(0x231a1c58, 0x231a1c57, (void **)&edit))
	{
		uint32_t caretColor;
		uint32_t backColor;
		{
			cGraphicsServicePtr_0066DF60 graphics;
			caretColor = graphics->ConvertRGBValueToNative(0, 0, 0x80);
		}
		{
			cGraphicsServicePtr_0066DF60 graphics;
			backColor = graphics->ConvertRGBValueToNative(0xff, 0xff, 0xff);
		}
		edit->AsIGZWin()->SetArea(x, y, parent->GetW() - 10, y + 18);
		edit->SetFont(reinterpret_cast<cIGZFont *>(GetFontService_0066DF60()->GetFont(0xc8963c5c)));
		edit->SetFontColor(0, textColor);
		edit->SetCaretColor(textColor);
		edit->SetFontColor(4, backColor);
		edit->SetFontColor(5, caretColor);
		edit->SetHighlightFillColor(caretColor);
		edit->SetText(text, false);
		edit->SetFlag(1);
		edit->SetFlag(0x200);
		edit->AsIGZWin()->SetID(id);
		edit->AsIGZWin()->SetFlag(0x10000, true);
		parent->ChildAdd(edit->AsIGZWin());
		edit->Release();
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
