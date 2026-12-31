// cSC4WinNetworkLotEditor::WriteLotData: overrides the slot of
// cSC4WinLotConfigurationEditor::WriteLotData (0x0047AB70). Brings the lot configuration
// up to date and has the network lot manager write it to the open database segment.
#include "cRZAutoRefCount.h"
#include "cISC4NetworkLotConfiguration.h"
#include "cISC4NetworkLotManager.h"
#include "gzcom.h"

class cIGZPersistDBSegment;

class cSC4WinNetworkLotEditor_0049C5E0
{
public:
	bool WriteLotData();
private:
	void UpdateNetworkLotConfiguration();   // 0x0049C3A0
	char pad_0x000[0x188];
	cIGZPersistDBSegment *mSegment;         // +0x188, in the base class
	char pad_0x18c[0x1ec - 0x18c];
	cRZAutoRefCount<cISC4NetworkLotConfiguration> mConfiguration;   // +0x1ec
	cRZAutoRefCount<cISC4NetworkLotManager> mLotManager;            // +0x1f0
};

#pragma code_seg(".text$0049C5E0")
bool cSC4WinNetworkLotEditor_0049C5E0::WriteLotData()
{
	UpdateNetworkLotConfiguration();
	return mLotManager->WriteLotConfiguration(mConfiguration, mSegment);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// fixes-bug: The recorded draft calls the virtual function at slot 0x38 as cdecl without passing the object; it is a thiscall member (WriteLotConfiguration of the network lot manager) that takes the lot configuration and the database segment, and its bool result is returned (the function overrides WriteLotData of the lot configuration editor).
