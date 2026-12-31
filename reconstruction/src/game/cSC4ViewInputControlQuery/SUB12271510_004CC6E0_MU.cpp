// Opens the query dialog of a network piece or a power pole at the edge of the city that can be connected to a neighbour
// city, runs it as a modal dialog and reports whether it was confirmed.
// The names of the dialog callback, the modal host (0x00B43CE0) and tQueryContext_004CC6E0 are inferred.
#include <list>
#include "cGZPersistResourceKey.h"
#include "cS3DVector3.h"
#include "cIGZWinGen.h"
#include "cIGZWinMgr.h"

#define SC4_SLOT_(line, n) virtual void vfn_##line##_##n();
#define SC4_SLOT(line, n) SC4_SLOT_(line, n)
#define SC4_SLOTS4_004CC6E0(n) SC4_SLOT(__LINE__, n##0) SC4_SLOT(__LINE__, n##1) SC4_SLOT(__LINE__, n##2) SC4_SLOT(__LINE__, n##3)
#define SC4_SLOTS16_004CC6E0(n) SC4_SLOTS4_004CC6E0(n##0) SC4_SLOTS4_004CC6E0(n##1) SC4_SLOTS4_004CC6E0(n##2) SC4_SLOTS4_004CC6E0(n##3)

class cIGZWin
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out); virtual void AddRef(); virtual void Release();
	SC4_SLOTS16_004CC6E0(a) SC4_SLOTS4_004CC6E0(b)
	virtual void PullToFront();                                          // +0x5c
	SC4_SLOTS4_004CC6E0(c) SC4_SLOTS4_004CC6E0(d)
	virtual void EnumChildren(uint32_t iid, void *callback, void *data);   // +0x80
};
class cIGZWinProc;
class cRefCounted_004CC6E0
{
public:
	virtual void vfn_0x00_004CC6E0(); virtual void AddRef(); virtual void Release();
	int refCount;
};
class cIGZWinProc
{
public:
	virtual void vfn_0x00_004CC6E0();
};
class cDialogWinProc_004CC6E0 : public cRefCounted_004CC6E0, public cIGZWinProc
{
public:
	cDialogWinProc_004CC6E0(cIGZWinGen *host);
	char pad_0x0c[0xc];
};
class cDialogCallback_004CC6E0
{
public:
	virtual void vfn_0x00_004CC6E0(); virtual void AddRef(); virtual void Release();
};
class cModalWindowHost_004CC6E0
{
public:
	SC4_SLOTS4_004CC6E0(a)
	virtual void vfn_0x10_004CC6E0(); virtual void vfn_0x14_004CC6E0();
	virtual void EndModal(cIGZWin *dialog);                             // +0x18
	virtual void vfn_0x1c_004CC6E0(); virtual void vfn_0x20_004CC6E0(); virtual void vfn_0x24_004CC6E0();
	virtual void BeginModal(cIGZWin *dialog, int);                       // +0x28
};
class cISC4View3DWin_004CC6E0
{
public:
	virtual void vfn_0x00_004CC6E0(); virtual void vfn_0x04_004CC6E0(); virtual void vfn_0x08_004CC6E0();
	virtual cIGZWin *AsIGZWin();                                        // +0x0c
};
class cISC4NetworkOccupant_004CC6E0
{
public:
	virtual void vfn_0x00_004CC6E0(); virtual void AddRef(); virtual void Release();
	virtual void vfn_0x0c_004CC6E0();
	SC4_SLOTS16_004CC6E0(a)
	virtual void vfn_0x50_004CC6E0(); virtual void vfn_0x54_004CC6E0();
	virtual bool IsOfType(int networkType);                        // +0x58
};
class cISC4PowerPoleOccupant_004CC6E0
{
public:
	virtual void vfn_0x00_004CC6E0(); virtual void AddRef(); virtual void Release();
};
class cISC4Occupant_004CC6E0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out); virtual void AddRef(); virtual void Release();
	virtual void vfn_0x0c_004CC6E0(); virtual void vfn_0x10_004CC6E0(); virtual void vfn_0x14_004CC6E0(); virtual void vfn_0x18_004CC6E0(); virtual void vfn_0x1c_004CC6E0();
	virtual void GetPosition(cS3DVector3 *position);                     // +0x20
};
class cISC4City_004CC6E0
{
public:
	SC4_SLOTS16_004CC6E0(a) SC4_SLOTS16_004CC6E0(b) SC4_SLOTS16_004CC6E0(c) SC4_SLOTS16_004CC6E0(d) SC4_SLOTS16_004CC6E0(e)
	SC4_SLOTS4_004CC6E0(f) SC4_SLOTS4_004CC6E0(g) SC4_SLOTS4_004CC6E0(h)
	virtual void vfn_0x170_004CC6E0();
	virtual int CellCountX();                                          // +0x174
	virtual void vfn_0x178_004CC6E0();
	virtual void PositionToCell(float x, float z, int *cellX, int *cellZ);   // +0x17c
};
class cISC4NeighborsSimulator_004CC6E0
{
public:
	SC4_SLOTS4_004CC6E0(a) SC4_SLOTS4_004CC6E0(b)
	virtual void vfn_0x20_004CC6E0(); virtual void vfn_0x24_004CC6E0(); virtual void vfn_0x28_004CC6E0();
	virtual int FindConnection(int type, int x, int z);                   // +0x2c
};
struct tQueryContext_004CC6E0
{
	tQueryContext_004CC6E0(int cellX, int cellZ, int queryFlags, int queryType) : x(cellX), z(cellZ), flags(queryFlags), type(queryType) {}
	int x, z;
	int flags;
	int type;
};

extern cISC4City_004CC6E0 *DAT_00b43cec_004CC6E0;
extern cISC4NeighborsSimulator_004CC6E0 *DAT_00b43d8c_004CC6E0;
extern cModalWindowHost_004CC6E0 *DAT_00b43ce0_004CC6E0;
extern cISC4View3DWin_004CC6E0 *DAT_00b43dc4_004CC6E0;
extern tQueryContext_004CC6E0 *DAT_00b21840_004CC6E0;
extern tQueryContext_004CC6E0 *DAT_00b21844_004CC6E0;
extern void *DAT_00b21848_004CC6E0;
extern cIGZWin *DAT_00b2184c_004CC6E0;
extern "C" cIGZWin *__cdecl SC4CreateWindowFromScript_004CC6E0(cGZPersistResourceKey *key, int, uint32_t);   // 0x005F9390
bool __cdecl IsValidConnectionCell_004CC6E0(int x, int z, int);                // 0x006CE7A0
cIGZWinMgr *RZGetWinMgr();
void FUN_004c4340_004CC6E0();
void FUN_004c4370_004CC6E0();
void FUN_004cc660_004CC6E0();

#include "cRZAutoRefCount.h"

#pragma code_seg(".text$004CC6E0")
bool DoNeighborConnectionQueryDialog_004CC6E0(cISC4Occupant_004CC6E0 *occupant)
{
	cS3DVector3 position;
	occupant->GetPosition(&position);
	int cellX, cellZ;
	DAT_00b43cec_004CC6E0->PositionToCell(position.x, position.z, &cellX, &cellZ);
	if (cellX == 0 || cellX == DAT_00b43cec_004CC6E0->CellCountX() - 1 || cellZ == 0 || cellZ == DAT_00b43cec_004CC6E0->CellCountX() - 1)
	{
		cRZAutoRefCount<cISC4NetworkOccupant_004CC6E0> network;
		int type;
		if (occupant->QueryInterface(0xa821ef94, (void **)&network.p))
		{
			if (network->IsOfType(0xb))
				type = 0xa;
			if (network->IsOfType(0))
				type = 2;
			if (network->IsOfType(6))
				type = 8;
			if (network->IsOfType(0xc))
				type = 0xc;
			if (network->IsOfType(2))
				type = 3;
			if (network->IsOfType(7))
				type = 6;
			if (network->IsOfType(8))
				type = 7;
			if (network->IsOfType(9))
				type = 0xb;
			if (network->IsOfType(1))
				type = 1;
			if (network->IsOfType(4))
				type = 5;
		}
		else
		{
			cRZAutoRefCount<cISC4PowerPoleOccupant_004CC6E0> pole;
			if (occupant->QueryInterface(0xa8c86142, (void **)&pole.p))
				type = 4;
		}
		int offsetX[4] = { -1, 0, 1, 0 };
		int offsetZ[4] = { 0, -1, 0, 1 };
		int count = 0;
		std::list<tQueryContext_004CC6E0> contexts;
		for (int i = 0; i < 4; ++i)
		{
			int x = cellX + offsetX[i];
			int z = cellZ + offsetZ[i];
			cISC4NeighborsSimulator_004CC6E0 *neighbors = DAT_00b43d8c_004CC6E0;
			if (IsValidConnectionCell_004CC6E0(x, z, 0) && neighbors->FindConnection(type, x, z))
			{
				contexts.push_back(tQueryContext_004CC6E0(x, z, count << 9, type));
				++count;
			}
		}
		if (count == 0)
			return false;
		if (count < 1 || count > 2)
			return false;
		// other types leave id unset, as in the original
		uint32_t id;
		switch (type)
		{
			case 2:
			case 3:
			case 8:
			case 0xa:
			case 0xc:
				if (contexts.size() == 1)
					id = 0xca566f94;
				else
					id = 0xaa5e14cc;
				break;
			case 1:
			case 6:
			case 7:
			case 0xb:
				if (contexts.size() == 1)
					id = 0xea566a49;
				else
					id = 0x4a5e7ed3;
				break;
			case 5:
				if (contexts.size() == 1)
					id = 0x4a566d6e;
				else
					id = 0x2a5e7490;
				break;
			case 4:
				if (contexts.size() == 1)
					id = 0x4a566c14;
				else
					id = 0x8a5e7bd2;
				break;
		}
		cGZPersistResourceKey key;
		key.type = 0;
		key.group = 0x96a006b0;
		key.instance = id;
		cIGZWinGen *host;
		bool confirmed;
		cIGZWin *dialog = SC4CreateWindowFromScript_004CC6E0(&key, 0, 0x10000005);
		if (dialog)
		{
			dialog->PullToFront();
			cRZAutoRefCount<cDialogWinProc_004CC6E0> winProc;
			if (dialog->QueryInterface(0x5386d516, (void **)&host))
			{
				cDialogWinProc_004CC6E0 *newWinProc = new cDialogWinProc_004CC6E0(host);
				winProc = newWinProc;
				host->SetWinProc((cIGZWinProc *)newWinProc);
				host->Release();
			}
			cRZAutoRefCount<cDialogCallback_004CC6E0> callback = new cDialogCallback_004CC6E0;
			dialog->EnumChildren(0x22ba0121, (void *)FUN_004c4340_004CC6E0, callback);
			std::list<tQueryContext_004CC6E0>::iterator it = contexts.begin();
			DAT_00b21848_004CC6E0 = (void *)FUN_004cc660_004CC6E0;
			DAT_00b2184c_004CC6E0 = dialog;
			tQueryContext_004CC6E0 **slots[2] = { &DAT_00b21840_004CC6E0, &DAT_00b21844_004CC6E0 };
			uint32_t slot = 0;
			dialog->AddRef();
			while (it != contexts.end())
			{
				tQueryContext_004CC6E0 *context = &*it;
				dialog->EnumChildren(0x22ba0121, (void *)FUN_004cc660_004CC6E0, context);
				if (slot < 2)
					*slots[slot++] = context;
				++it;
			}
			cIGZWinMgr *winMgr = RZGetWinMgr();
			DAT_00b43ce0_004CC6E0->BeginModal(dialog, 1);
			int answer = winMgr->DoModalWin(dialog);
			DAT_00b43ce0_004CC6E0->EndModal(dialog);
			DAT_00b21848_004CC6E0 = 0;
			DAT_00b21840_004CC6E0 = 0;
			DAT_00b21844_004CC6E0 = 0;
			confirmed = answer == 0;
			dialog->Release();
			DAT_00b2184c_004CC6E0 = 0;
			dialog->EnumChildren(0x22ba0121, (void *)FUN_004c4370_004CC6E0, callback);
			winMgr->DestroyWindow(dialog);
			dialog->Release();
			winMgr->GZSetFocus(DAT_00b43dc4_004CC6E0->AsIGZWin());
		}
		return confirmed;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
