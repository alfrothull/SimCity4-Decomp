typedef unsigned int uint32_t;
class cISCEntity_005D1090_005D1090 { public: virtual void vfn_0x00_005D1090(); };
class cISC4Occupant_005D1090_005D1090
{
public:
	virtual void vfn_0x00_005D1090(); virtual void vfn_0x04_005D1090(); virtual void vfn_0x08_005D1090(); virtual void vfn_0x0c_005D1090();
	virtual void vfn_0x10_005D1090(); virtual void vfn_0x14_005D1090(); virtual void vfn_0x18_005D1090(); virtual void vfn_0x1c_005D1090();
	virtual void vfn_0x20_005D1090(); virtual void vfn_0x24_005D1090(); virtual void vfn_0x28_005D1090(); virtual void vfn_0x2c_005D1090();
	virtual void vfn_0x30_005D1090(); virtual void vfn_0x34_005D1090(); virtual void vfn_0x38_005D1090(); virtual void vfn_0x3c_005D1090();
	virtual void vfn_0x40_005D1090(); virtual void vfn_0x44_005D1090(); virtual void vfn_0x48_005D1090(); virtual void vfn_0x4c_005D1090();
	virtual void vfn_0x50_005D1090(); virtual void vfn_0x54_005D1090(); virtual void vfn_0x58_005D1090(); virtual void vfn_0x5c_005D1090();
	virtual void vfn_0x60_005D1090(); virtual void vfn_0x64_005D1090(); virtual void vfn_0x68_005D1090(); virtual void vfn_0x6c_005D1090();
	virtual void vfn_0x70_005D1090();
	virtual void SetFlag(int flag);      // +0x74
	virtual void vfn_0x78_005D1090();
	virtual void ClearFlag_005D1090(int flag);    // +0x7c
	virtual bool IsFlagSet_005D1090(int flag);      // +0x80
	char pad_0x04[0x34];
};
class cISC4OccupantFilter_005D1090_005D1090
{
public:
	virtual void vfn_0x00_005D1090(); virtual void vfn_0x04_005D1090(); virtual void vfn_0x08_005D1090();
	virtual bool IsOccupantIncluded(cISC4Occupant_005D1090_005D1090 *occupant);   // +0x0c
};
class cISC43DRender_005D1090_005D1090
{
public:
	virtual void vfn_0x00_005D1090(); virtual void vfn_0x04_005D1090(); virtual void vfn_0x08_005D1090(); virtual void vfn_0x0c_005D1090();
	virtual void vfn_0x10_005D1090(); virtual void vfn_0x14_005D1090(); virtual void vfn_0x18_005D1090(); virtual void vfn_0x1c_005D1090();
	virtual void vfn_0x20_005D1090(); virtual void vfn_0x24_005D1090(); virtual void vfn_0x28_005D1090(); virtual void vfn_0x2c_005D1090();
	virtual void vfn_0x30_005D1090(); virtual void vfn_0x34_005D1090(); virtual void vfn_0x38_005D1090(); virtual void vfn_0x3c_005D1090();
	virtual void vfn_0x40_005D1090(); virtual void vfn_0x44_005D1090(); virtual void vfn_0x48_005D1090(); virtual void vfn_0x4c_005D1090();
	virtual void vfn_0x50_005D1090(); virtual void vfn_0x54_005D1090(); virtual void vfn_0x58_005D1090(); virtual void vfn_0x5c_005D1090();
	virtual void vfn_0x60_005D1090(); virtual void vfn_0x64_005D1090(); virtual void vfn_0x68_005D1090(); virtual void vfn_0x6c_005D1090();
	virtual void InsertModel(cISCEntity_005D1090_005D1090 *entity);      // +0x70
	virtual void RemoveModel(cISCEntity_005D1090_005D1090 *entity);   // +0x74
};
extern cISC43DRender_005D1090_005D1090 *DAT_00b43dd0_005D1090;
struct ViewMode_005D1090_005D1090 { cISC4OccupantFilter_005D1090_005D1090 *filter; int id; };
class cIGZMessage2_005D1090_005D1090
{
public:
	virtual void vfn_0x00_005D1090(); virtual void vfn_0x04_005D1090(); virtual void vfn_0x08_005D1090(); virtual void vfn_0x0c_005D1090();
	virtual uint32_t GetType();                 // +0x10
	virtual void vfn_0x14_005D1090(); virtual void vfn_0x18_005D1090(); virtual void vfn_0x1c_005D1090();
	virtual void vfn_0x20_005D1090(); virtual void vfn_0x24_005D1090();
	virtual ViewMode_005D1090_005D1090 *GetVoid1();      // +0x28
	virtual void vfn_0x2c_005D1090(); virtual void vfn_0x30_005D1090(); virtual void vfn_0x34_005D1090();
	virtual uint32_t GetData2();                // +0x38
	virtual ViewMode_005D1090_005D1090 *GetVoid2();      // +0x3c
};
class cSC4OccupantBase_005D1090_005D1090 { public: virtual void vfn_0x00_005D1090(); };
class cIGZMessageTarget2_005D1090_005D1090 { public: virtual bool DoMessage(cIGZMessage2_005D1090_005D1090 *message); };
class cSC4ConstructionOccupant_005D1090_005D1090 : public cSC4OccupantBase_005D1090_005D1090, public cIGZMessageTarget2_005D1090_005D1090,
	public cISC4Occupant_005D1090_005D1090, public virtual cISCEntity_005D1090_005D1090
{
public:
	virtual bool DoMessage(cIGZMessage2_005D1090_005D1090 *message);
	void CreateScaffolding_005D1090();                                       // 0x5CAD60
	void CreateCrane_005D1090(float x, float z, int type);         // 0x5CC820
	void AddToRenderer_005D1090();                                           // 0x5CA960
	void DoAnimationTick_005D1090(uint32_t elapsed);                         // 0x5CE110
	void DoSimulationTick_005D1090();                                        // 0x5D0680
	char pad_0x44[0xd8 - 0x44];
	bool hasCrane;          // +0xd8
	bool needsRebuild;      // +0xd9
	char pad_0xda[0x100 - 0xda];
	bool viewModeChanged;   // +0x100
	char pad_0x101[0x108 - 0x101];
	float craneX;         // +0x108
	int pad_0x10c;
	float craneZ;       // +0x110
	char pad_0x114[0x124 - 0x114];
	unsigned char craneType;   // +0x124
	char pad_0x125[0x140 - 0x125];
	int state;              // +0x140
};
#pragma code_seg(".text$005D1090")
bool cSC4ConstructionOccupant_005D1090_005D1090::DoMessage(cIGZMessage2_005D1090_005D1090 *message)
{
	switch (message->GetType())
	{
	case 0x26d31ec1:
		if (needsRebuild)
		{
			CreateScaffolding_005D1090();
			if (hasCrane)
				CreateCrane_005D1090(craneX, craneZ, craneType);
			AddToRenderer_005D1090();
			if (state == 2)
			{
				state = 1;
				DoAnimationTick_005D1090(0);
				state = 2;
			}
			else
				DoAnimationTick_005D1090(0);
			needsRebuild = false;
		}
		break;
	case 0x66956814:
		DoSimulationTick_005D1090();
		break;
	case 0x6cdb65b:
	{
		ViewMode_005D1090_005D1090 *mode = message->GetVoid2();
		if (mode->filter->IsOccupantIncluded(this))
		{
			if (!IsFlagSet_005D1090(2))
			{
				SetFlag(2);
				DAT_00b43dd0_005D1090->InsertModel(this);
			}
		}
		else if (IsFlagSet_005D1090(2))
		{
			ClearFlag_005D1090(2);
			DAT_00b43dd0_005D1090->RemoveModel(this);
		}
		break;
	}
	case 0xa6b79602:
	{
		ViewMode_005D1090_005D1090 *oldMode = message->GetVoid1();
		ViewMode_005D1090_005D1090 *newMode = message->GetVoid2();
		if (oldMode->id != newMode->id)
			viewModeChanged = true;
		break;
	}
	case 0x86ad10ee:
		DoAnimationTick_005D1090(message->GetData2() / 1000);
		break;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
