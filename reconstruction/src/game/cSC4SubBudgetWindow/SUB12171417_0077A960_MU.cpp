#include "cIGZWin.h"
#include "cIGZCOM.h"

// object fetched from the framework COM by class id 0x4386d516 / iid 0x5386d516
class cIGZWinBudgetView_0077A960
{
public:
	virtual bool QueryInterface(uint32_t riid, void** ppv);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_0077A960(); virtual void vfn_0x10_0077A960(); virtual void vfn_0x14_0077A960(); virtual void vfn_0x18_0077A960();
	virtual void vfn_0x1c_0077A960(); virtual void vfn_0x20_0077A960(); virtual void vfn_0x24_0077A960(); virtual void vfn_0x28_0077A960();
	virtual void vfn_0x2c_0077A960(); virtual void vfn_0x30_0077A960(); virtual void vfn_0x34_0077A960(); virtual void vfn_0x38_0077A960();
	virtual void vfn_0x3c_0077A960(); virtual void vfn_0x40_0077A960(); virtual void vfn_0x44_0077A960(); virtual void vfn_0x48_0077A960();
	virtual void vfn_0x4c_0077A960(); virtual void vfn_0x50_0077A960(); virtual void vfn_0x54_0077A960(); virtual void vfn_0x58_0077A960();
	virtual void vfn_0x5c_0077A960(); virtual void vfn_0x60_0077A960();
	virtual void SetCenter(uint32_t x, uint32_t y, uint32_t x2, uint32_t y2);   // 0x64
};

cIGZCOM* RZGetFramework_COM_0077A960();   // 0x0090DDF1

class cSC4SubBudgetWindow_0077A960
{
public:
	char pad_0x00[0x10];
	cIGZWin* win;          // 0x10
	char pad_0x14[0x6c];
	uint32_t curY;         // 0x80
	uint32_t width;        // 0x84
	char pad_0x88[0x10];
	uint32_t sliderTop;    // 0x98
	uint32_t comboTop;     // 0x9c

	int GetBudgetSegment_0077A960(uint32_t id, int flag, uint32_t y, cIGZWin* parent);   // 0x0077A390
	void SetupWindow_0077A960(cIGZWin* w, uint32_t a, uint32_t b);
	void SetupWindowBig_0077A960(cIGZWin* w, uint32_t a, uint32_t b);
	void SetupWindowIndiv(cIGZWin* w, uint32_t n);
};
#pragma code_seg(".text$0077A960")
void cSC4SubBudgetWindow_0077A960::SetupWindowIndiv(cIGZWin* w, uint32_t n)
{
    cIGZWinBudgetView_0077A960* view;
    { cIGZWin* parent = win; curY += GetBudgetSegment_0077A960(0x2bfeb0cf, 0, curY, parent); }
    if (n)
    {
        { cIGZWin* parent = win; curY += GetBudgetSegment_0077A960(0x2bfeb0cb, 0, curY, parent); }
        comboTop = curY;
        for (n >>= 1; n > 0; n--)
        {
            cIGZWin* parent = win;
            curY += GetBudgetSegment_0077A960(0x2bfeb0cc, 0, curY, parent);
        }
        { cIGZWin* parent = win; curY += GetBudgetSegment_0077A960(0x2bfeb0cd, 0, curY, parent); }
    }
    { cIGZWin* parent = win; curY += GetBudgetSegment_0077A960(0x2bfeb0ce, 0, curY, parent); }
    w->SetSize(width, curY);
    cIGZWin* dialog = w;
    cIGZWin* parent = dialog->GetParentWin();
    dialog->GZWinMoveTo((dialog->GetParentWin()->GetW() - dialog->GetW()) / 2, (parent->GetH() - dialog->GetH()) / 2);
    win->SetSize(width, curY);
    view = 0;
    cIGZCOM* com = RZGetFramework_COM_0077A960();
    if (view) { cIGZWinBudgetView_0077A960* old = view; view = 0; old->Release(); }
    if (com->GetClassObject(0x4386d516, 0x5386d516, reinterpret_cast<void **>(&view)))
    {
        uint32_t y = curY >> 1;
        uint32_t x = width >> 1;
        view->SetCenter(x, y, x, y);
    }
    if (view) view->Release();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
