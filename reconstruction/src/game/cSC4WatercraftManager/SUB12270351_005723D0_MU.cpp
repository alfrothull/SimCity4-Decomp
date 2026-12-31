#include <vector>
#include <math.h>
#include "gzcom.h"
#include "models/GZGeometry.h"
#include "cGZPersistResourceKey.h"
#include "cS3DVector3.h"
#include "cRZRandom.h"
#include "cISC4Automaton.h"
#include "cISC4City.h"
#include "cISTETerrain.h"

// smart pointer; the constructor from a pointer is a call in the original (0x004F20C0)
template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount(T *q);
	cRZAutoRefCount(const cRZAutoRefCount &src) : p(src.p)
	{
		if (p)
			p->AddRef();
	}
	~cRZAutoRefCount()
	{
		if (p)
			p->Release();
	}

	T *p;
};

extern const float DAT_00b0a18c_005723D0;   // 1.0f
extern float DAT_00b22a80_005723D0;         // fill value of an unset vector component
struct cCell_005723D0
{
	int x, z;
	cCell_005723D0(int ax, int az) : x(ax), z(az) {}
};

class cSC4Watercraft_005723D0 : public cISC4Automaton
{
public:
	void SetWaitTime(float time)
	{
		field_0x2b4 = time;
		field_0x2b8 = 0;
	}

	char pad_0x004[0x2b4 - 0x004];
	float field_0x2b4;
	int field_0x2b8;
	char pad_0x2bc[0x2cc - 0x2bc];
	bool field_0x2cc;   // 0x2cc
};
class cISC4TrafficNetwork_005723D0
{
public:
	virtual void vfn_0x00_005723D0();
	virtual void vfn_0x04_005723D0();
	virtual void vfn_0x08_005723D0();
	virtual void vfn_0x0c_005723D0();
	virtual void vfn_0x10_005723D0();
	virtual void vfn_0x14_005723D0();
	virtual void vfn_0x18_005723D0();
	virtual void vfn_0x1c_005723D0();
	virtual void vfn_0x20_005723D0();
	virtual void vfn_0x24_005723D0();
	virtual void vfn_0x28_005723D0();
	virtual void vfn_0x2c_005723D0();
	virtual void vfn_0x30_005723D0();
	virtual void vfn_0x34_005723D0();
	virtual void vfn_0x38_005723D0();
	virtual void vfn_0x3c_005723D0();
	virtual void vfn_0x40_005723D0();
	virtual const cRZRect &GetVisibleCellRect();   // 0x44
};
class cIGZMessageTarget2_005723D0;

extern cISC4TrafficNetwork_005723D0 *DAT_00b43d54_005723D0;
extern cISTETerrain *DAT_00b43cf4_005723D0;
extern cISC4City *DAT_00b43cec_005723D0;
extern cRZRandomSuper *DAT_00b22a78_005723D0;
extern uint32_t DAT_00b0a170_005723D0;   // most boats at a time (5)
extern float DAT_00b0a174_005723D0;      // time between two boats
extern int DAT_00b22abc_005723D0;        // the edge of the view that is next

class cSC4WatercraftManager_005723D0
{
public:
	virtual void vfn_0x00_005723D0();
	virtual void vfn_0x04_005723D0();
	virtual void vfn_0x08_005723D0();
	virtual void vfn_0x0c_005723D0();
	virtual void vfn_0x10_005723D0();
	virtual void vfn_0x14_005723D0();
	virtual void vfn_0x18_005723D0();
	virtual void vfn_0x1c_005723D0();
	virtual void vfn_0x20_005723D0();
	virtual void vfn_0x24_005723D0();
	virtual void vfn_0x28_005723D0();
	virtual void vfn_0x2c_005723D0();
	virtual void vfn_0x30_005723D0();
	virtual bool vfn_0x34_005723D0();   // 0x34
	virtual void vfn_0x38_005723D0();
	virtual cISC4Automaton *CreateAutomaton_005723D0(uint32_t group, const cS3DVector3 &position, uint32_t flags, const cGZPersistResourceKey &key, cIGZMessageTarget2_005723D0 *target, uint8_t arg5, const cS3DVector3 *direction_005723D0);   // 0x3c

	void GetEdgeCells(int &edge, std::vector<cCell_005723D0> &cells);   // 0x00571630
	bool ClearToLaunchBoat_005723D0(int cellX, int cellZ, int size);     // 0x00568FD0
	void PopulateVisibleArea(float elapsed);

	char pad_0x004[0xab0 - 0x004];
	uint32_t field_0xab0;
	char pad_0xab4[0xac8 - 0xab4];
	std::vector<cRZAutoRefCount<cSC4Watercraft_005723D0> > boats;   // 0xac8
};

// 0x00571630 (not byte-verified). The caller keeps begin and size of the cells in registers after passing their
// address, so the original compiler had seen this body.
// The cells along one edge of the view; the edge counter wraps at 4
inline void cSC4WatercraftManager_005723D0::GetEdgeCells(int &edge, std::vector<cCell_005723D0> &cells)
{
	edge %= 4;
	cRZRect area = DAT_00b43d54_005723D0->GetVisibleCellRect();
	cS3DVector3 center_005723D0(0.0f, DAT_00b43cf4_005723D0->GetSeaLevel(), 0.0f);
	float top = (float)area.top;
	float left = (float)area.left;
	DAT_00b43cec_005723D0->CellCenterToPosition((int)(((float)area.right - left) * 0.5f + left), (int)(((float)area.bottom - top) * 0.5f + top), center_005723D0.x, center_005723D0.z);
	int width = area.right - area.left;
	int height = area.bottom - area.top;
	int i;
	switch (edge)
	{
	case 0:
		for (i = 0; i < width; i++)
			cells.push_back(cCell_005723D0(area.left + i, area.top));
		break;
	case 1:
		for (i = 0; i < height; i++)
			cells.push_back(cCell_005723D0(area.right, area.top + i));
		break;
	case 2:
		for (i = 0; i < width; i++)
			cells.push_back(cCell_005723D0(area.left + i, area.bottom));
		break;
	case 3:
		for (i = 0; i < height; i++)
			cells.push_back(cCell_005723D0(area.left, area.top + i));
		break;
	}
}

#pragma code_seg(".text$005723D0")
// from time to time starts one boat at the edge of the view, heading for its centre
void cSC4WatercraftManager_005723D0::PopulateVisibleArea(float elapsed)
{
	static float timeSinceBoat = DAT_00b0a174_005723D0 + 1.0f;   // 0x00B22AC0
	if (timeSinceBoat < DAT_00b0a174_005723D0)
	{
		timeSinceBoat += elapsed;
		return;
	}
	if (boats.size() > DAT_00b0a170_005723D0 || field_0xab0 < 1)
		return;
	bool secondKind = false;
	if (vfn_0x34_005723D0())
	{
		if (DAT_00b22a78_005723D0 && DAT_00b22a78_005723D0->RandomDoubleUniform() > 0.05f)
			return;
		if (DAT_00b22a78_005723D0 && DAT_00b22a78_005723D0->RandomDoubleUniform() > 0.5f)
			secondKind = true;
	}
	else
	{
		if (DAT_00b22a78_005723D0 && DAT_00b22a78_005723D0->RandomDoubleUniform() > 0.1f)
			return;
	}
	cRZRect area = DAT_00b43d54_005723D0->GetVisibleCellRect();
	cS3DVector3 center_005723D0(0.0f, DAT_00b43cf4_005723D0->GetSeaLevel(), 0.0f);
	float top = (float)area.top;
	float left = (float)area.left;
	DAT_00b43cec_005723D0->CellCenterToPosition((int)(((float)area.right - left) * 0.5f + left), (int)(((float)area.bottom - top) * 0.5f + top), center_005723D0.x, center_005723D0.z);
	std::vector<cCell_005723D0> cells;
	GetEdgeCells(DAT_00b22abc_005723D0, cells);
	DAT_00b22abc_005723D0++;
	for (uint32_t i = 0; i < cells.size(); i++)
	{
		if (DAT_00b43cec_005723D0->CellIsInBounds(cells[i].x, cells[i].z) && ClearToLaunchBoat_005723D0(cells[i].x, cells[i].z, 2))
		{
			cS3DVector3 position(DAT_00b22a80_005723D0);
			DAT_00b43cec_005723D0->CellCenterToPosition(cells[i].x, cells[i].z, position.x, position.z);
			position.y = DAT_00b43cf4_005723D0->GetSeaLevel();
			cISC4Automaton *automaton;
			if (secondKind)
				automaton = CreateAutomaton_005723D0(0x4417, position, 0x10002, cGZPersistResourceKey(), 0, 0, 0);
			else
				automaton = CreateAutomaton_005723D0(0x4418, position, 0x10002, cGZPersistResourceKey(), 0, 0, 0);
			if (automaton)
			{
				cS3DVector3 direction_005723D0(center_005723D0.x - position.x, center_005723D0.y - position.y, center_005723D0.z - position.z);
				// (kept in its own stack slot in the binary; written inside the *= it stays on the x87 stack)
				float inverse = DAT_00b0a18c_005723D0 / direction_005723D0.Length();
				direction_005723D0 *= inverse;
				timeSinceBoat = 0.0f;
				automaton->MoveTo(reinterpret_cast<const cS3DVector3 *>(&position), reinterpret_cast<const cS3DVector3 *>(&direction_005723D0));
				cSC4Watercraft_005723D0 *boat = static_cast<cSC4Watercraft_005723D0 *>(automaton);
				boat->SetWaitTime(45000.0f);
				boat->field_0x2cc = secondKind;
				boats.push_back(boat);
				return;
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
