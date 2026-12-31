// cSTESurfaceWater_0073FE70::Init (class and function name from the Mac class tables)
#include <vector>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZMessageServer2.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4City.h"
#include "cISC4Simulator.h"
#include "cISTESurfaceWater.h"

#define SLOT_0073FE70(n) virtual void vfn_0x##n();

template <class T> struct SC4Rect_0073FE70
{
	SC4Rect_0073FE70() {}
	SC4Rect_0073FE70(const T &l, const T &t, const T &r, const T &b) : left(l), top(t), right(r), bottom(b) {}
	T left, top, right, bottom;
};
typedef SC4Rect_0073FE70<int32_t> tCellRect_0073FE70;

class cRZCellMapBool_0073FE70
{
public:
	cRZCellMapBool_0073FE70(uint32_t width, uint32_t height, const bool &fill);   // 0x4422A0
	virtual ~cRZCellMapBool_0073FE70();
private:
	uint32_t mWidth, mHeight, mWordsPerColumn;
	uint32_t **mData;
};
class cSC4CellRegion_0073FE70
{
public:
	cSC4CellRegion_0073FE70(const tCellRect_0073FE70 &cells, bool fill)          // 0x442640, inline as in the matched 0047BE20; declared only, the registers differ (0.028)
		: mBounds_0073FE70(cells), mCells_0073FE70(cells.right - cells.left + 1, cells.bottom - cells.top + 1, fill)
	{
	}
private:
	tCellRect_0073FE70 mBounds_0073FE70;
	cRZCellMapBool_0073FE70 mCells_0073FE70;
};

struct cWaterVertex_0073FE70
{
	float depth;
	float field_0x04, field_0x08, field_0x0c, field_0x10, field_0x14, field_0x18;
	int field_0x1c;
	bool field_0x20;
};
// the game's vectors take the fill value of resize by reference
class cWaterVertexVector_0073FE70 : public std::vector<cWaterVertex_0073FE70>
{
public:
	void resize(uint32_t count);                               // 0x73FE20
};
class cFloatVector_0073FE70 : public std::vector<float>
{
public:
	void resize(uint32_t count, const float &value = 0.0f);    // 0x464130
};

class cSTETerrain_0073FE70 : public cIGZUnknown
{
public:
	char pad_0x04[0x34];
	uint32_t verticesX, verticesZ;                             // +0x38
	tCellRect_0073FE70 vertexBounds;                                    // +0x40
	char pad_0x50[0xc];
	uint32_t vertexCount;                                      // +0x5c
};
class cSC4SimGridFloat_0073FE70                                         // the class name is a guess
{
public:
	cSC4SimGridFloat_0073FE70(uint32_t type);                           // 0x45F9B0
	SLOT_0073FE70(00)
	virtual void vfn_0x04();
	SLOT_0073FE70(08)
	virtual void vfn_0x0c();
	SLOT_0073FE70(10) SLOT_0073FE70(14)
	virtual void vfn_0x18(uint32_t id);
	SLOT_0073FE70(1c) SLOT_0073FE70(20)
	virtual void vfn_0x24(int value);
	char pad_0x04[0x40];
};
extern cSTETerrain_0073FE70 *DAT_00b43cf4_0073FE70;
extern cIGZMessageServer2 *DAT_00b43ccc_0073FE70;
extern cISC4Simulator *DAT_00b43d5c_0073FE70;
extern cISC4City *DAT_00b43cec_0073FE70;
cIGZMessageServer2 *__cdecl FUN_00602600_0073FE70();

class cSTESurfaceWater_0073FE70 : public cISTESurfaceWater, public cIGZSerializable, public cIGZMessageTarget2
{
public:
	virtual bool Init();
	void ResetWaterToSeaLevel_0073FE70(const tCellRect_0073FE70 &vertexArea_0073FE70);    // 0x73D180

	bool initialized;                                          // +0x0c
	uint32_t refCount;                                         // +0x10
	cRZAutoRefCount<cSTETerrain_0073FE70> terrain;                      // +0x14
	cWaterVertexVector_0073FE70 vertices;                               // +0x18
	char pad_0x24[0x10];
	bool field_0x34;
	int field_0x38;
	cSC4CellRegion_0073FE70 *region;                                    // +0x3c
	cFloatVector_0073FE70 field_0x40;
	cSC4SimGridFloat_0073FE70 *field_0x4c;
};
#pragma code_seg(".text$0073FE70")
bool cSTESurfaceWater_0073FE70::Init()
{
	if (!initialized)
	{
		terrain = DAT_00b43cf4_0073FE70;
		if (!terrain)
			return false;
		uint32_t count = terrain->vertexCount;
		vertices.resize(count);
		field_0x40.resize(count);
		if (!region)
		{
			tCellRect_0073FE70 vertexArea_0073FE70(0, 0, terrain->verticesX - 1, terrain->verticesZ - 1);
			region = new cSC4CellRegion_0073FE70(vertexArea_0073FE70, false);
		}
		field_0x34 = false;
		field_0x38 = 0;
		if (!field_0x4c)
		{
			field_0x4c = new cSC4SimGridFloat_0073FE70(0x49b9e600);
			field_0x4c->vfn_0x04();
			field_0x4c->vfn_0x0c();
			field_0x4c->vfn_0x24(1);
			field_0x4c->vfn_0x18(0x4be3618b);
		}
		cIGZMessageServer2 *messageServer = DAT_00b43ccc_0073FE70;
		if (messageServer)
		{
			messageServer->AddNotification(this, 0x26d31ec1);
			messageServer->AddNotification(this, 0x26d31ec4);
			messageServer->AddNotification(this, 0x26d31ec5);
			messageServer->AddNotification(this, 0x89d3e9f3);
			messageServer->AddNotification(this, 0x99ef1142);
			messageServer->AddNotification(this, 0x99ef1143);
		}
		cISC4Simulator *simulator = DAT_00b43d5c_0073FE70;
		if (simulator)
		{
			cRZString name("cSTESurfaceWater");
			simulator->AddAgent(this, 4, name, 2);
		}
		cIGZMessageServer2 *systemMessageServer = FUN_00602600_0073FE70();
		if (systemMessageServer)
			systemMessageServer->AddNotification(this, 0xc0);
		ResetWaterToSeaLevel_0073FE70(terrain->vertexBounds);
		DAT_00b43cec_0073FE70->GetEstablished();
		initialized = true;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
