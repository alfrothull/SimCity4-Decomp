#include "cRZAutoRefCount.h"
#include "cIGZCOM.h"
#include "cIGZWin.h"
#include "cIGZWinGen.h"

cIGZCOM* RZGetFramework_COM_0077BEC0();   // 0x0090DDF1
class cSC4SubBudgetWindow_0077BEC0
{
public:
	void* vtable;               // 0x00
	char pad_0x04[0x0c];
	cIGZWin* win;               // 0x10
	cIGZWin* panel;             // 0x14
	cIGZWin* innerPanel;        // 0x18
	char pad_0x1c[0x64];
	uint32_t curY;              // 0x80
	uint32_t width;             // 0x84
	char pad_0x88[0x10];
	uint32_t sliderTop;         // 0x98
	uint32_t comboTop;          // 0x9c
	char pad_0xa0[0x94];
	uint32_t budgetType;        // 0x134

	int GetBudgetSegment_0077BEC0(uint32_t id, int flag, uint32_t y, cIGZWin* parent);   // 0x0077A390
	int add_text_0077BEC0(cIGZWin* parent, uint32_t id, int x, int y, int value, int a6, uint32_t textId, int r, int g, int b);   // 0x00779660
	void add_image_button2_0077BEC0(cIGZWin* parent, uint32_t id, int x, int y, uint32_t imageId, int a6, int a7);              // 0x0077B960
	void SetupWindow_0077BEC0(cIGZWin* w, uint32_t a, uint32_t b);
	void SetupWindowBig_0077BEC0(cIGZWin* w, uint32_t a, uint32_t b);
	void SetupWindowIndiv_0077BEC0(cIGZWin* w, uint32_t n);
	void SetEmptyWindow(cIGZWin* w, int a2, int a3);
};

struct cSLBuffer_0077BEC0
{
	int pad_0x00;
	void* data;                 // 0x04
	char pad_0x08[0x28];
	cSLBuffer_0077BEC0(uint32_t group, uint32_t type, uint32_t inst, int a4, int a5);   // 0x00602B70
	~cSLBuffer_0077BEC0();                                                            // 0x00602BE0
};

template <class T> __forceinline void AssignRef_0077BEC0(T*& dst, T* src)
{
	T* old = dst;
	if (src != old)
	{
		if (src) src->AddRef();
		dst = src;
		if (old) old->Release();
	}
}

#pragma code_seg(".text$0077BEC0")
void cSC4SubBudgetWindow_0077BEC0::SetEmptyWindow(cIGZWin* w, int a2, int a3)
{
	cRZAutoRefCount<cIGZWinGen> gen;
	if (RZGetFramework_COM_0077BEC0()->GetClassObject(0x4386d516, 0x5386d516, gen.AsPPVoid()))
	{
		AssignRef_0077BEC0(panel, gen->AsIGZWin());
		gen->SetWinGenFlag(1, false);
		gen->SetWinGenFlag(2, false);
		gen->SetWinGenFlag(0x10000, false);
		gen->SetWinGenFlag(0x20, false);
		gen->SetWinGenFlag(0x40, false);
		gen->SetWinGenFlag(0x1000, true);
		gen->SetWinGenFlag(0x2000, true);
		gen->SetWinGenFlag(0x4000, true);
		panel->SetFlag(0x10000, false);
		panel->SetFlag(0x200000, false);
		panel->SetFlag(0x800, true);
		panel->PullToFront();
		panel->SetFlag(0x800, false);
		panel->SetID(0x423278d);
		w->ChildAdd(panel);

		cRZAutoRefCount<cIGZWinGen> gen2;
		if (RZGetFramework_COM_0077BEC0()->GetClassObject(0x4386d516, 0x5386d516, gen2.AsPPVoid()))
		{
			AssignRef_0077BEC0(innerPanel, gen2->AsIGZWin());
			gen2->SetWinGenFlag(1, false);
			gen2->SetWinGenFlag(2, false);
			gen2->SetWinGenFlag(0x10000, false);
			gen2->SetWinGenFlag(0x20, false);
			gen2->SetWinGenFlag(0x40, false);
			gen2->SetWinGenFlag(0x1000, true);
			gen2->SetWinGenFlag(0x2000, false);
			gen2->SetWinGenFlag(0x4000, true);
			innerPanel->SetFlag(0x100, true);
			innerPanel->SetFlag(0x10000, true);
			innerPanel->SetFlag(0x20000, true);
			innerPanel->SetFlag(0x200000, true);
			innerPanel->SetFlag(0x800, false);
			innerPanel->SetFlag(4, true);
			innerPanel->SetID(0x423278f);
			panel->ChildAdd(innerPanel);
		}
		cSLBuffer_0077BEC0 caption(0x856ddbac, 0x46a006b0, 0x144161e4, 1, 0);
		gen2->SetBackgroundBitmap(2, reinterpret_cast<cIGZBuffer *>(caption.data));
		panel->SetSize(300, 100);
		innerPanel->SetSize(300, 100);
		panel->GZWinMoveTo(0, 0);
		innerPanel->GZWinMoveTo(0, 0);
		w->SetSize(300, 100);
		{
			w->GZWinMoveTo((w->GetParentWin()->GetW() - w->GetW()) / 2, (w->GetParentWin()->GetH() - w->GetH()) / 2);
		}
		add_text_0077BEC0(innerPanel, 0xabce000, 10, 5, a2, 0, 0xea85d307, 0x44, 0x55, 0x66);
		add_text_0077BEC0(innerPanel, 0xabce001, 0xf, 0x19, a3, 99, 0xea85d308, 0x44, 0x55, 0x66);
		add_image_button2_0077BEC0(panel, 0x385, 0, 0, 0x14416242, 0, 0);
		add_image_button2_0077BEC0(panel, 0xcc, 0x10d, 0xb, 0x140155b4, 0, 0);
		panel->GetChildWindowFromIDRecursive(0x385)->SetSize(300, 100);
		panel->GetChildWindowFromIDRecursive(0x485)->SetSize(300, 100);
		panel->GetChildWindowFromIDRecursive(0x385)->SetNotificationTarget(w);
		panel->GetChildWindowFromIDRecursive(0xcc)->SetNotificationTarget(w);
	}
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
