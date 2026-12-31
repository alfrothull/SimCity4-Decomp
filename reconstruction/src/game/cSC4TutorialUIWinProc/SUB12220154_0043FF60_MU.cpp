#include <vector>
#include "cRZAutoRefCount.h"
#include "cIGZWin.h"
#include "cIGZWinMgr.h"
#include "cISC4City.h"

extern cIGZWinMgr *gWinMgr_0043FF60;                                   // 0xB43DC4
extern cISC4City *gCity_0043FF60;                                      // 0xB43CEC
typedef cRZAutoRefCount<cIGZWin> cWinPtr_0043FF60;
class cSC4TutorialPage_0043FF60
{
public:
	char pad_0x00[0xe0];                                      // TODO(layout)
	std::vector<uint32_t> windowIDs;                          // +0xe0
	cIGZWin *FindVisibleWindow();
};
#pragma code_seg(".text$0043FF60")
cIGZWin *cSC4TutorialPage_0043FF60::FindVisibleWindow()
{
	cWinPtr_0043FF60 result;
	bool topLevel = !gCity_0043FF60->GetEstablished();
	for (uint32_t i = 0; i < windowIDs.size(); ++i)
	{
		uint32_t id = windowIDs[i];
		if (id != 0)
		{
			cWinPtr_0043FF60 window(gWinMgr_0043FF60->GetMainWindow()->GetChildWindowFromIDRecursive(id));
			if (window)
			{
				window->SetFlag(2, true);
				if (!result)
				{
					cWinPtr_0043FF60 current(window);
					bool visible = current->IsVisible();
					while (current != gWinMgr_0043FF60->GetMainWindow() && visible)
					{
						visible = current->IsVisible();
						if (topLevel && current->GetParentWin()->GetID() == 0xa78827a)
						{
							current = gWinMgr_0043FF60->GetMainWindow()->GetChildWindowFromIDRecursive(0xc991eda8);
							if (window->GetID() == 0xa9ed5617)
								window = current->GetChildWindowFromID(0xa9ed5617);
							else if (window->GetID() == 0x69b9324a)
								window = current->GetChildWindowFromID(0x69b9324a);
							else if (window->GetID() == 0x4a551a6b)
								window = current->GetChildWindowFromID(0x4a551a6b);
						}
						else
							current = current->GetParentWin();
					}
					if (visible && window)
						result = window;
				}
			}
		}
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
