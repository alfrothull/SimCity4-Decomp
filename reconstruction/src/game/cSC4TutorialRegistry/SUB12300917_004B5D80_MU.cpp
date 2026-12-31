#include "cISC4App.h"
// cSC4TutorialRegistry::SetActive: switches a tutorial on or off and keeps the list of inactive ones in the preferences.
// The preferences keep the ids of the tutorials that are not active. startTutorial (0x43F0FE) passes true, endTutorial (0x43F159) false.
struct sTutorialEntry_004B5D80
{
	int id;
	int order;
	int firstTask;
	int taskCount;
	bool isActive;                                // +0x10
};
struct SC4Preferences
{
	char pad_0x0[0xf34];
	int tutorialIds[256];                         // +0xf34
};
extern cISC4App *DAT_00b43c94_004B5D80;                    // the application

class cSC4TutorialRegistry
{
public:
	bool SetActive(int id, bool isActive);
private:
	sTutorialEntry_004B5D80 *GetItem(int id);              // 0x004B5D10
};

#pragma code_seg(".text$004B5D80")
bool cSC4TutorialRegistry::SetActive(int id, bool isActive)
{
	sTutorialEntry_004B5D80 *entry = GetItem(id);
	if (!entry || entry->isActive == isActive)
		return false;
	entry->isActive = isActive;
	int *tutorialId = DAT_00b43c94_004B5D80->GetPreferences()->tutorialIds;
	bool changed = false;
	for (int i = 0; i < 256; i++, tutorialId++)
	{
		if (isActive)
		{
			if (*tutorialId == id)
			{
				*tutorialId = 0;
				changed = true;
				break;
			}
		}
		else if (!*tutorialId)
		{
			*tutorialId = id;
			changed = true;
			break;
		}
	}
	if (changed)
		DAT_00b43c94_004B5D80->SavePreferences();
	return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
