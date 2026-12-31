#ifndef SC4_CISC4TUTORIALSYSTEM_H
#define SC4_CISC4TUTORIALSYSTEM_H
// cISC4TutorialSystem: 18 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slot 14 is not the one of gzcom-dll: the program returns something else, or nothing.
// Open: the function in slot 6 may return nothing; the result here is the one of gzcom-dll.
#include "gzcom.h"

struct cGZMessage;
class cISC4TutorialTask;
class cISC4WinCatalogView;
class cISCLua;

class cISC4TutorialSystem : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool startTutorial() = 0;
	virtual bool endTutorial(bool bEndTutorialRegistry) = 0;
	virtual cISCLua *GetScriptingContext() = 0;
	virtual bool IsTutorial() = 0;
	virtual bool IsEdgeScrollingAllowed() = 0;
	virtual cISC4TutorialTask *GetCurrentTask() = 0;   // slot 10
	virtual int32_t GetTutorialTaskNumber() = 0;
	virtual int32_t GetTutorialGUID() = 0;
	virtual bool FilterMessage(cGZMessage &message) = 0;
	virtual void ShowUIHintsForUsers() = 0;
	virtual bool HandleCatalogMenu(cISC4WinCatalogView *pMenu) = 0;
	virtual bool FilterLeftMouseClick(int32_t &nX, int32_t &nY, int32_t nUnknown) = 0;
	virtual bool ResetTutorialNumAndIndex(int32_t nUnknown1, int32_t nUnknown2) = 0;
};

#endif
