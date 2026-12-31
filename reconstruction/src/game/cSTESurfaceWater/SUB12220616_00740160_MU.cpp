#include "cS3DVector3.h"
#include "cRZAutoRefCount.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4City.h"
#include "gzcom.h"

class cISC4Model_00740160 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00740160(); virtual void vfn_0x10_00740160(); virtual void vfn_0x14_00740160(); virtual void vfn_0x18_00740160(); virtual void vfn_0x1c_00740160();
	virtual void GetPosition(cS3DVector3 *position);     // +0x20
};
const unsigned int kOccupantTypeNetwork = 0x40000;
class cISC4Occupant_00740160 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00740160(); virtual void vfn_0x10_00740160(); virtual void vfn_0x14_00740160(); virtual void vfn_0x18_00740160(); virtual void vfn_0x1c_00740160();
	virtual bool IsOccupantType(unsigned int type);      // +0x20
	virtual void vfn_0x24_00740160(); virtual void vfn_0x28_00740160(); virtual void vfn_0x2c_00740160(); virtual void vfn_0x30_00740160(); virtual void vfn_0x34_00740160(); virtual void vfn_0x38_00740160(); virtual void vfn_0x3c_00740160(); virtual void vfn_0x40_00740160(); virtual void vfn_0x44_00740160(); virtual void vfn_0x48_00740160();
	virtual bool IsRemoved();                            // +0x4c
	virtual void vfn_0x50_00740160(); virtual void vfn_0x54_00740160(); virtual void vfn_0x58_00740160(); virtual void vfn_0x5c_00740160(); virtual void vfn_0x60_00740160(); virtual void vfn_0x64_00740160(); virtual void vfn_0x68_00740160(); virtual void vfn_0x6c_00740160(); virtual void vfn_0x70_00740160(); virtual void vfn_0x74_00740160(); virtual void vfn_0x78_00740160(); virtual void vfn_0x7c_00740160(); virtual void vfn_0x80_00740160(); virtual void vfn_0x84_00740160(); virtual void vfn_0x88_00740160(); virtual void vfn_0x8c_00740160(); virtual void vfn_0x90_00740160(); virtual void vfn_0x94_00740160(); virtual void vfn_0x98_00740160(); virtual void vfn_0x9c_00740160();
	virtual unsigned char GetEdgeFlags();                // +0xa0
	virtual void vfn_0xa4_00740160(); virtual void vfn_0xa8_00740160(); virtual void vfn_0xac_00740160(); virtual void vfn_0xb0_00740160(); virtual void vfn_0xb4_00740160(); virtual void vfn_0xb8_00740160(); virtual void vfn_0xbc_00740160();
	virtual cISC4Model_00740160 *GetModel();                      // +0xc0
};
class cISC4OccupantManager_00740160 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00740160(); virtual void vfn_0x10_00740160(); virtual void vfn_0x14_00740160(); virtual void vfn_0x18_00740160(); virtual void vfn_0x1c_00740160();
	virtual cISC4Occupant_00740160 *GetOccupant(int cellX, int cellZ, unsigned int type, int flags);   // +0x20
};
class cISC4CellEvent_00740160 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00740160(); virtual void vfn_0x10_00740160(); virtual void vfn_0x14_00740160(); virtual void vfn_0x18_00740160(); virtual void vfn_0x1c_00740160();
	virtual void GetCell(int *cellX, int *cellZ);        // +0x20
	virtual void vfn_0x24_00740160(); virtual void vfn_0x28_00740160(); virtual void vfn_0x2c_00740160(); virtual void vfn_0x30_00740160();
	virtual bool IsSuppressed();                         // +0x34
};
class cIGZMessage2 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00740160();
	virtual unsigned int GetType();                      // +0x10
	virtual void vfn_0x14_00740160(); virtual void vfn_0x18_00740160(); virtual void vfn_0x1c_00740160(); virtual void vfn_0x20_00740160();
	virtual int GetData1();                              // +0x24
	virtual cIGZUnknown *GetVoid1();                     // +0x28
	virtual void vfn_0x2c_00740160(); virtual void vfn_0x30_00740160(); virtual void vfn_0x34_00740160(); virtual void vfn_0x38_00740160(); virtual void vfn_0x3c_00740160(); virtual void vfn_0x40_00740160(); virtual void vfn_0x44_00740160(); virtual void vfn_0x48_00740160();
	virtual unsigned int GetData3();                     // +0x4c
	virtual void vfn_0x50_00740160(); virtual void vfn_0x54_00740160(); virtual void vfn_0x58_00740160(); virtual void vfn_0x5c_00740160(); virtual void vfn_0x60_00740160(); virtual void vfn_0x64_00740160(); virtual void vfn_0x68_00740160(); virtual void vfn_0x6c_00740160(); virtual void vfn_0x70_00740160(); virtual void vfn_0x74_00740160(); virtual void vfn_0x78_00740160(); virtual void vfn_0x7c_00740160();
	virtual cIGZUnknown *GetIGZUnknown();                     // +0x80
};
extern cISC4City *gCity_00740160;                                 // 0xB43CEC
extern cISC4OccupantManager_00740160 *gOccupantManager_00740160;           // 0xB43D54
// codegen-only: __forceinline (tested: as a plain inline function cl calls it, the original has it inline)
template <class T> __forceinline cRZAutoRefCount<T> QueryFor_00740160(cIGZUnknown *object, unsigned int iid)
{
	cRZAutoRefCount<T> result;
	object->QueryInterface(iid, (void **)&result.p);
	return result;
}
class cISC4WaterSimulator_00740160
{
public:
	virtual void vfn_0x00_00740160(); virtual void vfn_0x04_00740160(); virtual void vfn_0x08_00740160(); virtual void vfn_0x0c_00740160(); virtual void vfn_0x10_00740160(); virtual void vfn_0x14_00740160();
	virtual float GetWaterDepth_00740160(int cellX, int cellZ);   // +0x18
};
class cSC4WaterSimulator_00740160 : public cISC4WaterSimulator_00740160, public cIGZSerializable, public cIGZMessageTarget2
{
public:
	virtual bool DoMessage(cIGZMessage2 *message);
	void Reset();                                        // 0x73D850
	void Rebuild_00740160();                                      // 0x73EAF0
	void Animate_00740160();                                      // 0x73FDD0
	char pad_0x0c[0x28];
	bool animated;                                       // +0x34
	char pad_0x35[0x1b];
	bool needsRebuild;                                   // +0x50
};
#pragma code_seg(".text$00740160")
bool cSC4WaterSimulator_00740160::DoMessage(cIGZMessage2 *message)
{
	switch (message->GetType())
	{
	case 0x66956814:
		if (needsRebuild)
		{
			Rebuild_00740160();
			needsRebuild = false;
		}
		break;
	case 0x26d31ec1:
		if (!gCity_00740160->GetEstablished())
			break;
	case 0x26d31ec4:
		Reset();
		Rebuild_00740160();
		break;
	case 0x86ad10ee:
		if (animated)
			Animate_00740160();
		break;
	case 0x99ef1142:
	case 0x99ef1143:
		if (message->GetData3() == 0x2890d4de)
		{
			cRZAutoRefCount<cISC4CellEvent_00740160> event;
			if (message->GetVoid1()->QueryInterface(0xa8c86142, event.AsPPVoid()) && !event->IsSuppressed())
			{
				int cellX, cellZ;
				event->GetCell(&cellX, &cellZ);
				if (GetWaterDepth_00740160(cellX, cellZ) > 0.0f)
					needsRebuild = true;
			}
		}
		break;
	case 0x89d3e9f3:
		{
			cRZAutoRefCount<cISC4Occupant_00740160> occupant_00740160(QueryFor_00740160<cISC4Occupant_00740160>(message->GetIGZUnknown(), 0xa821ef94));
			bool inserted = message->GetData1() != 0;
			if (occupant_00740160 && inserted && occupant_00740160->IsOccupantType(kOccupantTypeNetwork))
			{
				cISC4City *city = gCity_00740160;
				cISC4OccupantManager_00740160 *occupantManager = gOccupantManager_00740160;
				if (!occupantManager)
					break;
				cS3DVector3 position;
				occupant_00740160->GetModel()->GetPosition(&position);
				int cellX, cellZ;
				city->PositionToCell(position.x, position.z, cellX, cellZ);
				bool connected = false;
				unsigned char edges = occupant_00740160->GetEdgeFlags();
				int offsetX[4] = { -1, 0, 1, 0 };
				int offsetZ[4] = { 0, -1, 0, 1 };
				for (int edge = 0; edge < 4; ++edge)
				{
					if (edges & (1 << edge))
					{
						int x = offsetX[edge] + cellX;
						int z = offsetZ[edge] + cellZ;
						if (x >= 0 && z >= 0 && x < city->CellCountX() - 1 && z < city->CellCountZ() - 1)
						{
							cISC4Occupant_00740160 *neighbor = occupantManager->GetOccupant(x, z, 0x1f4f, 1);
							if (neighbor && neighbor->IsOccupantType(kOccupantTypeNetwork) && !neighbor->IsRemoved())
								connected = true;
						}
					}
				}
				if (!connected)
					Rebuild_00740160();
			}
		}
		break;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
