#include <list>
typedef unsigned int uint32_t;
#define VFN4_006E9BD0(a) virtual void vfn_##a##0(); virtual void vfn_##a##4(); virtual void vfn_##a##8(); virtual void vfn_##a##c();
struct sPortStage_006E9BD0                                         // 32 bytes
{
	int field_0x00;
	int lotType;                                          // +0x04
	int field_0x08, field_0x0c;
	uint32_t requiredTraffic;                             // +0x10
	int field_0x14;
	int demandType, demandAmount;                         // +0x18
};
struct sPortStageTable_006E9BD0
{
	char pad_0x00[0xc];
	uint32_t stageCount;                                  // +0x0c
	int field_0x10;
	sPortStage_006E9BD0 *stages;                                   // +0x14
};
class cSC4PortDeveloper_006E9BD0;
class cISC4Lot_006E9BD0 { public: VFN4_006E9BD0(0x0) VFN4_006E9BD0(0x1) VFN4_006E9BD0(0x2) VFN4_006E9BD0(0x3) VFN4_006E9BD0(0x4) VFN4_006E9BD0(0x5) VFN4_006E9BD0(0x6) VFN4_006E9BD0(0x7) virtual void vfn_0x80_006E9BD0(); virtual int GetState_006E9BD0(); };
class cPortLot_006E9BD0
{
public:
	bool IsGrowthTriggered(cSC4PortDeveloper_006E9BD0 *developer); // 0x006E96E0
	void AdvanceStage()
	{
		if (mStage + 1 < mStageTable->stageCount)
			mStage++;
	}
	cISC4Lot_006E9BD0 *GetLot_006E9BD0();                                   // 0x006E91C0
	int field_0x00;
	uint32_t mStage;                                      // +0x04
	sPortStageTable_006E9BD0 *mStageTable;                         // +0x08
};
class cISC4DemandReceiver_006E9BD0
{
public:
	VFN4_006E9BD0(0x0) VFN4_006E9BD0(0x1)
	virtual void AddDemand(int demandType, int amount);   // +0x20
};
class cSC4PortDeveloper_006E9BD0
{
public:
	VFN4_006E9BD0(0x0) VFN4_006E9BD0(0x1) VFN4_006E9BD0(0x2)
	virtual uint32_t GetTripsForPort_006E9BD0(cPortLot_006E9BD0 *port);      // +0x30
	virtual void OnStageChange_006E9BD0(cPortLot_006E9BD0 *port);               // +0x34
	virtual void vfn_0x38_006E9BD0(); virtual void vfn_0x3c_006E9BD0(); virtual void vfn_0x40_006E9BD0();
	virtual void UpdateBudget_006E9BD0();                          // +0x44
	bool GrowPorts();                                     // 0x006E9BD0
	bool ReplaceLot_006E9BD0(cPortLot_006E9BD0 *port, int lotType);         // 0x006E92A0
private:
	char pad_0x04[0x28];
	cISC4DemandReceiver_006E9BD0 *mDemand;                         // +0x2c
	char pad_0x30[0x14];
	std::list<cPortLot_006E9BD0 *> mPorts;                         // +0x44
};


#pragma code_seg(".text$006E9BD0")
bool cSC4PortDeveloper_006E9BD0::GrowPorts()
{
	for (std::list<cPortLot_006E9BD0 *>::iterator it = mPorts.begin(); it != mPorts.end(); ++it)
	{
		cPortLot_006E9BD0 *port = *it;
		if (port->IsGrowthTriggered(this))
		{
			const sPortStageTable_006E9BD0 *table = port->mStageTable;
			uint32_t nextStage = port->mStage + 1;
			if (nextStage < table->stageCount)
			{
				const sPortStage_006E9BD0 &stage = table->stages[nextStage];
				if (ReplaceLot_006E9BD0(port, stage.lotType))
				{
					port->AdvanceStage();
					mDemand->AddDemand(stage.demandType, stage.demandAmount);
					OnStageChange_006E9BD0(port);
					UpdateBudget_006E9BD0();
				}
			}
		}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
