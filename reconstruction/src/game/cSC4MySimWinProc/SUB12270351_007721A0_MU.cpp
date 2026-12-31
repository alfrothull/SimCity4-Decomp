#include "cIGZMessage2.h"
#include "cIGZMessage2Standard.h"
#include "cIGZMessageTarget2.h"
#include "cISC4Advice.h"
#include "cISC4Advisor.h"
#include "cISC4MySim.h"
// cSC4MySimWinProc_007721A0::DoMessage(cIGZMessage2 *): the message target half of the My Sim window.
#include "gzcom.h"
#include "cRZAutoRefCount.h"

class cIGZWin;
struct cGZMessage
{
	cGZMessage(uint32_t t, uint32_t d1, uint32_t d2, uint32_t d3) : type(t), data1(d1), data2(d2), data3(d3) {}

	uint32_t type;
	uint32_t data1;
	uint32_t data2;
	uint32_t data3;
};

class cIMainWindowOwner_007721A0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);   // 0x00
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZWin *GetMainWindow();   // 0x0c
};

class cIGZWinProc_007721A0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoWinProcMessage_007721A0(cIGZWin *win, cGZMessage &message);   // 0x0c
};

class cSC4MySimWinProc_007721A0 : public cIGZWinProc_007721A0, public cIGZMessageTarget2
{
public:
	virtual bool DoMessage(cIGZMessage2 *message);

	void FUN_0076F7C0_007721A0();
	void SetCurrentSim_007721A0(int index, bool a, bool b);        // 0x00771940
	void SetMySimMainWindow_007721A0();                            // 0x007719F0
	void FUN_0076EFB0_007721A0(cISC4Advice *message);       // appends the message to the list
	void FUN_0076EF40_007721A0(cISC4Advice *message);
	void updateBodyTextCtrl_007721A0();                            // 0x00770740

	char pad_0x08[0x10 - 0x08];
	cRZAutoRefCount<cIMainWindowOwner_007721A0> mainWindow;   // 0x10
	char pad_0x14[0x1c - 0x14];
	cRZAutoRefCount<cISC4MySim> sims[5];              // 0x1c, released by the destructor 0x0076F010 like +0x10
	char pad_0x30[0x48 - 0x30];
	int currentSim;                  // 0x48
	uint32_t field_0x4c;
	char pad_0x50[0x58 - 0x50];
	bool field_0x58;
};

#pragma code_seg(".text$007721A0")
bool cSC4MySimWinProc_007721A0::DoMessage(cIGZMessage2 *message)
{
	switch (message->GetType())
	{
	case 0xaa25827c:
		if (field_0x58)
		{
			int previousSim = currentSim;
			uint32_t previousCount = field_0x4c;
			FUN_0076F7C0_007721A0();
			if (field_0x4c > previousCount)
				SetCurrentSim_007721A0(previousSim, true, false);
			if (!sims[currentSim])
				SetMySimMainWindow_007721A0();
		}
		break;
	case 0x8a09fa64:
		{
			cRZAutoRefCount<cISC4Advice> advice;
			static_cast<cIGZMessage2Standard *>(message)->GetIGZUnknown()->QueryInterface(0x8a09f5f5, advice.AsPPVoid());
			if (advice)
			{
				if (sims[currentSim])
				{
					if (advice->GetAdvisorID() == sims[currentSim]->AsAdvisor()->GetID())
						FUN_0076EFB0_007721A0(advice);
				}
			}
			updateBodyTextCtrl_007721A0();
			break;
		}
	case 0xca09fa6c:
		{
			cISC4MySim *sim = sims[currentSim];
			if (!sim)
				break;
			if (sim->AsAdvisor())
			{
				cRZAutoRefCount<cISC4Advice> advice;
				static_cast<cIGZMessage2Standard *>(message)->GetIGZUnknown()->QueryInterface(0x8a09f5f5, advice.AsPPVoid());
				if (advice)
				{
					if (sims[currentSim])
					{
						if (advice->GetAdvisorID() == sims[currentSim]->AsAdvisor()->GetID())
							FUN_0076EF40_007721A0(advice);
					}
				}
			}
		}
		// fall through
	case 0x8a09fa65:
		updateBodyTextCtrl_007721A0();
		break;
	case 0xac08746e:
		DoWinProcMessage_007721A0(mainWindow->GetMainWindow(), cGZMessage(3, 0x287259f6, 0x2bbaaa68, 0));
		break;
	case 0xac08746f:
		DoWinProcMessage_007721A0(mainWindow->GetMainWindow(), cGZMessage(3, 0x287259f6, 0xebbaaa70, 0));
		break;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
