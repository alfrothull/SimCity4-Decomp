// cSC4WinNetworkLotEditor::WriteLotData: overrides the slot of
// cSC4WinLotConfigurationEditor::WriteLotData (0x0047AB70). Brings the lot configuration
// up to date and has the network lot manager write it to the open database segment.
#include "cRZAutoRefCount.h"
typedef unsigned int uint32_t;

class cIGZPersistDBSegment;

class cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
};

class cISC4NetworkLotConfiguration : public cIGZUnknown {};

class cISC4NetworkLotManager : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void vfn_0x20() = 0;
	virtual void vfn_0x24() = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2c() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual bool WriteLotConfiguration(cISC4NetworkLotConfiguration *configuration, cIGZPersistDBSegment *segment) = 0;   // +0x38
};

class cSC4WinNetworkLotEditor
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
bool cSC4WinNetworkLotEditor::WriteLotData()
{
	UpdateNetworkLotConfiguration();
	return mLotManager->WriteLotConfiguration(mConfiguration, mSegment);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// fixes-bug: The recorded draft calls the virtual function at slot 0x38 as cdecl without passing the object; it is a thiscall member (WriteLotConfiguration of the network lot manager) that takes the lot configuration and the database segment, and its bool result is returned (the function overrides WriteLotData of the lot configuration editor).
