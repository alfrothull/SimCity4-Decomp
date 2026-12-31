// flags: eh
#include <vector>
#include "cS3DVector3.h"
#include "cISC4City.h"
#define SLOT_006F0EC0(n) virtual void vfn_0x##n();
#define SLOT4_006F0EC0(n) SLOT_006F0EC0(n##0) SLOT_006F0EC0(n##4) SLOT_006F0EC0(n##8) SLOT_006F0EC0(n##c)

// default fill value of an unset vector component
extern float gUnsetComponent_00B4A5B8_006F0EC0;
extern cISC4City *gCity_006F0EC0;                                // 0xB43CEC
class cS3DOccupantModel_006F0EC0 { public: SLOT4_006F0EC0(0) SLOT4_006F0EC0(1) virtual void GetPosition(cS3DVector3 &position); };   // +0x20
class cStateOccupant_006F0EC0
{
public:
	SLOT_006F0EC0(00) SLOT_006F0EC0(04) SLOT_006F0EC0(08)
	virtual cS3DOccupantModel_006F0EC0 *GetModel();              // +0x0c
	SLOT4_006F0EC0(1) SLOT_006F0EC0(20) SLOT_006F0EC0(24) SLOT_006F0EC0(28)
	virtual void SetActive(int active);               // +0x2c
};
class cCellStateMap_006F0EC0 { public: SLOT4_006F0EC0(0) SLOT4_006F0EC0(1) SLOT4_006F0EC0(2) SLOT4_006F0EC0(3) SLOT4_006F0EC0(4) SLOT4_006F0EC0(5) SLOT4_006F0EC0(6) SLOT4_006F0EC0(7) SLOT4_006F0EC0(8) SLOT_006F0EC0(90) virtual bool IsCellActive(int x, int z); };   // +0x94
class cOccupantStateUpdater_006F0EC0
{
public:
	void Tick(unsigned int elapsed);
	char pad_0x00[0xa18];
	cCellStateMap_006F0EC0 *cellStates;                              // +0xa18
	int field_0xa1c;
	std::vector<cStateOccupant_006F0EC0 *> occupants;        // +0xa20
	unsigned int next;                                  // +0xa2c
	int state;                                          // +0xa30, 1 = on
	int countPerTick;                                   // +0xa34
	unsigned int elapsedTime;                           // +0xa38
};
#pragma code_seg(".text$006F0EC0")
void cOccupantStateUpdater_006F0EC0::Tick(unsigned int elapsed)
{
	elapsedTime += elapsed;
	if (elapsedTime > 200)
	{
		elapsedTime = 0;
		bool isOn = state == 1;
		unsigned int cellWidthX = static_cast<unsigned int>(gCity_006F0EC0->CellWidthX());
		unsigned int cellWidthZ = static_cast<unsigned int>(gCity_006F0EC0->CellWidthZ());
		int end = next + countPerTick;
		int count = occupants.size();
		if (end > count)
		{
			end = count;
			state = 0;
		}
		for (; next < end; ++next)
		{
			bool active = isOn;
			cS3DVector3 position(gUnsetComponent_00B4A5B8_006F0EC0);
			cStateOccupant_006F0EC0 *occupant = occupants[next];
			if (isOn == true)
			{
				occupant->GetModel()->GetPosition(position);
				if (!cellStates->IsCellActive(static_cast<int>(position.x / cellWidthX), static_cast<int>(position.z / cellWidthZ)))
					active = false;
			}
			occupant->SetActive(active);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
