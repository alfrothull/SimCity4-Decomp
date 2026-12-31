#include "cRZAutoRefCount.h"
#include "cIGZWin.h"
#include "cIGZWinBtn.h"
extern const unsigned int gTabToggleIDs_007ABDF0[3];   // 0xAB91AC
const unsigned int kIID_cIGZWinBtn = 0x8810;
class cSC4WinRegionScreen_007ABDF0 : public cIGZWin
{
public:
    void ShowTab(int tab);

    char pad_0x004[0xe8];
    cRZAutoRefCount<cIGZWin> tabButtons[3];   // +0xec
    cRZAutoRefCount<cIGZWin> tabPanels[3];    // +0xf8
};
#pragma code_seg(".text$007ABDF0")
// Shows one tab, or hides it when it is already visible.
void cSC4WinRegionScreen_007ABDF0::ShowTab(int tab)
{
    int selected = -1;
    cIGZWin *bar = GetChildWindowFromID(0x09ebe9ee);
    if (tab >= 0 && tabButtons[tab] && tabButtons[tab]->IsVisible())
    {
        if (tabButtons[tab])
        {
            tabButtons[tab]->HideWindow();
            if (tabPanels[tab])
                tabPanels[tab]->HideWindow();
        }
    }
    else
    {
        selected = tab;
        for (int i = 0; i < 3; ++i)
        {
            if (tabButtons[i])
                tabButtons[i]->SetFlag(1, i == tab);
            if (tabPanels[i])
            {
                if (i == tab)
                {
                    tabPanels[i]->MoveRelativeTo(bar, 1);
                    tabPanels[i]->ShowWindow();
                }
                else
                {
                    tabPanels[i]->HideWindow();
                }
            }
        }
    }
    for (unsigned int j = 0; j < 3; ++j)
    {
        cRZAutoRefCount<cIGZWinBtn> button;
        if (GetChildAsRecursive(gTabToggleIDs_007ABDF0[j], kIID_cIGZWinBtn, button.AsPPVoid()))
            button->SetChecked(j == selected);
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
