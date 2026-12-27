#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

template <class T> struct SC4Rect_005C5380
{
	SC4Rect_005C5380() {}
	SC4Rect_005C5380(const T &l, const T &t, const T &r, const T &b) : left(l), top(t), right(r), bottom(b) {}
	T left, top, right, bottom;
};
typedef SC4Rect_005C5380<int32_t> tCellRect_005C5380;
template <class T> struct SC4Point_005C5380
{
	SC4Point_005C5380(const T &ax, const T &az) : x(ax), z(az) {}
	T x, z;
};

extern float gVector3Default_005C5380;   // 0xB22F54
struct cS3DVector3_005C5380
{
	cS3DVector3_005C5380() : x(gVector3Default_005C5380), y(gVector3Default_005C5380), z(gVector3Default_005C5380) {}
	cS3DVector3_005C5380(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_005C5380(const cS3DVector3_005C5380 &v) : x(v.x), y(v.y), z(v.z) {}
	float x, y, z;
};

// The region's functions are visible: DoMessage keeps two sides of the rect it passes to them in registers across
// other calls. The constructor matches 0x442640; AddRect follows the code at 0x5C5140 (not byte-verified here).
class cRZCellMapBool_005C5380
{
public:
	cRZCellMapBool_005C5380(uint32_t width, uint32_t height, const bool &fill);   // 0x4422A0
	virtual ~cRZCellMapBool_005C5380() { DestroyData_005C5380(); }
	void DestroyData_005C5380()                                              // 0x441A60
	{
		if (mData)
		{
			for (uint32_t i = 0; i < mWidth; ++i)
				delete[] mData[i];
			delete[] mData;
		}
	}
	bool Get(uint32_t x, uint32_t y) const { return (mData[x][y >> 5] & (1 << (y & 0x1f))) != 0; }
	void Set(uint32_t x, uint32_t y, bool value)
	{
		uint32_t &word = mData[x][y >> 5];
		if (value)
			word |= 1 << (y & 0x1f);
		else
			word &= ~(1 << (y & 0x1f));
	}
	void Swap(cRZCellMapBool_005C5380 &other)
	{
		std::swap(mWidth, other.mWidth);
		std::swap(mHeight, other.mHeight);
		std::swap(mWordsPerColumn, other.mWordsPerColumn);
		std::swap(mData, other.mData);
	}
private:
	uint32_t mWidth, mHeight, mWordsPerColumn;
	uint32_t **mData;
};
class cSC4CellRegion_005C5380
{
public:
	cSC4CellRegion_005C5380(const tCellRect_005C5380 &cells_005C5380, bool fill);         // 0x442640
	void AddRect(const tCellRect_005C5380 &cells_005C5380, bool value);          // 0x5C5140
private:
	tCellRect_005C5380 mBounds_005C5380;
	cRZCellMapBool_005C5380 mCells_005C5380;
};
inline cSC4CellRegion_005C5380::cSC4CellRegion_005C5380(const tCellRect_005C5380 &cells_005C5380, bool fill)
	: mBounds_005C5380(cells_005C5380), mCells_005C5380(cells_005C5380.right - cells_005C5380.left + 1, cells_005C5380.bottom - cells_005C5380.top + 1, fill)
{
}
inline void cSC4CellRegion_005C5380::AddRect(const tCellRect_005C5380 &cells_005C5380, bool value)
{
	tCellRect_005C5380 bounds(std::min(cells_005C5380.left, mBounds_005C5380.left), std::min(cells_005C5380.top, mBounds_005C5380.top),
		std::max(cells_005C5380.right, mBounds_005C5380.right), std::max(cells_005C5380.bottom, mBounds_005C5380.bottom));
	if (bounds.left != mBounds_005C5380.left || bounds.top != mBounds_005C5380.top || bounds.right != mBounds_005C5380.right || bounds.bottom != mBounds_005C5380.bottom)
	{
		cRZCellMapBool_005C5380 grown_005C5380(bounds.right - bounds.left + 1, bounds.bottom - bounds.top + 1, false);
		int32_t offsetX = mBounds_005C5380.left - bounds.left;
		int32_t offsetZ = mBounds_005C5380.top - bounds.top;
		for (int32_t x = 0; x <= mBounds_005C5380.right - mBounds_005C5380.left; ++x)
			for (int32_t z = 0; z <= mBounds_005C5380.bottom - mBounds_005C5380.top; ++z)
				if (mCells_005C5380.Get(x, z))
					grown_005C5380.Set(x + offsetX, z + offsetZ, true);
		mBounds_005C5380 = bounds;
		mCells_005C5380.Swap(grown_005C5380);
	}
	for (int32_t x = cells_005C5380.left - mBounds_005C5380.left; x <= cells_005C5380.right - mBounds_005C5380.left; ++x)
		for (int32_t z = cells_005C5380.top - mBounds_005C5380.top; z <= cells_005C5380.bottom - mBounds_005C5380.top; ++z)
			mCells_005C5380.Set(x, z, value);
}

class cIGZVariant : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_005C5380(); virtual void vfn_0x10_005C5380(); virtual void vfn_0x14_005C5380(); virtual void vfn_0x18_005C5380();
	virtual void vfn_0x1C_005C5380(); virtual void vfn_0x20_005C5380();
	virtual bool GetValBool() const;   // +0x24
	virtual void vfn_0x28_005C5380(); virtual void vfn_0x2C_005C5380(); virtual void vfn_0x30_005C5380(); virtual void vfn_0x34_005C5380();
	virtual void vfn_0x38_005C5380(); virtual void vfn_0x3C_005C5380(); virtual void vfn_0x40_005C5380(); virtual void vfn_0x44_005C5380();
	virtual void vfn_0x48_005C5380(); virtual void vfn_0x4C_005C5380(); virtual void vfn_0x50_005C5380(); virtual void vfn_0x54_005C5380();
	virtual void vfn_0x58_005C5380(); virtual void vfn_0x5C_005C5380();
	virtual uint32_t GetValUint32() const;   // +0x60
	virtual void vfn_0x64_005C5380(); virtual void vfn_0x68_005C5380();
	virtual int32_t GetValSint32() const;   // +0x6C
	virtual void vfn_0x70_005C5380(); virtual void vfn_0x74_005C5380(); virtual void vfn_0x78_005C5380(); virtual void vfn_0x7C_005C5380();
	virtual void vfn_0x80_005C5380(); virtual void vfn_0x84_005C5380(); virtual void vfn_0x88_005C5380(); virtual void vfn_0x8C_005C5380();
	virtual float GetValFloat32() const;   // +0x90
};
class cRZVariant : public cIGZVariant
{
public:
	cRZVariant(int32_t value);    // 0x915D94
	cRZVariant(int64_t value);    // 0x915DE3
	cRZVariant(float value);      // 0x915E0B
	virtual ~cRZVariant();        // 0x915EB5
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
private:
	char mData[0x10];
};
class cIGZCommandParameterSet_005C5380 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_005C5380(); virtual void vfn_0x10_005C5380();
	virtual cIGZVariant &operator[](uint32_t index);   // +0x14
	virtual void vfn_0x18_005C5380();
	virtual void SetParameter(uint32_t index, const cIGZVariant &value);   // +0x1C
	virtual void vfn_0x20_005C5380(); virtual void vfn_0x24_005C5380();
	virtual void SetStatusParameterValue(int32_t status);   // +0x28
	virtual bool CompareParameterString(uint32_t index, const char *text, bool caseSensitive);   // +0x2C
};
class cIGZMessage2_005C5380 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_005C5380();
	virtual uint32_t GetType() const;   // +0x10
	virtual void vfn_0x14_005C5380(); virtual void vfn_0x18_005C5380(); virtual void vfn_0x1C_005C5380(); virtual void vfn_0x20_005C5380();
	virtual void vfn_0x24_005C5380();
	virtual cIGZCommandParameterSet_005C5380 *GetInput() const;   // +0x28
	virtual void vfn_0x2C_005C5380(); virtual void vfn_0x30_005C5380(); virtual void vfn_0x34_005C5380(); virtual void vfn_0x38_005C5380();
	virtual cIGZCommandParameterSet_005C5380 *GetOutput() const;   // +0x3C
};

class cSC4ViewInputControlPlaceLot_005C5380
{
public:
	cSC4ViewInputControlPlaceLot_005C5380(int32_t unknown1, uint32_t lotID, uint32_t buildingID, void *unknown2);     // 0x4C0430
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();       // +0x0c
	virtual bool Shutdown();   // +0x10
	bool PlaceLot(const cS3DVector3_005C5380 &position, int32_t orientation, bool showEffects, tCellRect_005C5380 &cells_005C5380);      // 0x4C1740
private:
	char pad_0x04[0x158 - 0x04];
};
class cISC4NetworkToolUI_005C5380 : public cIGZUnknown
{
public:
	virtual bool Shutdown();   // +0x0C
};
class cISC4NetworkTool_005C5380 : public cIGZUnknown
{
public:
	virtual bool Init();   // +0x0C
	virtual bool Shutdown();   // +0x10
	virtual void vfn_0x14_005C5380();
	virtual bool GetUITool(cISC4NetworkToolUI_005C5380 **toolUI);   // +0x18
	virtual bool PlaceNetworkOccupants(int32_t startX, int32_t startZ, int32_t endX, int32_t endZ, uint32_t flags, cISC4NetworkTool_005C5380 *other, bool unknown1, int32_t unknown2);   // +0x1C
};
class cISC4NetworkManager_005C5380 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_005C5380(); virtual void vfn_0x10_005C5380();
	virtual cISC4NetworkTool_005C5380 *GetNetworkTool(int32_t networkType, bool unknown);   // +0x14
};
namespace SL { cISC4NetworkManager_005C5380 *NetworkManager(); }   // 0x602680

class cISC4Demolition_005C5380 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_005C5380(); virtual void vfn_0x10_005C5380(); virtual void vfn_0x14_005C5380();
	virtual bool DemolishRegion(int32_t unknown1, cSC4CellRegion_005C5380 &region, int32_t reallyDemolish, int32_t effectStyle, int32_t unknown2, void *filter, int64_t *cost, int32_t unknown3, int32_t unknown4, int32_t unknown5, int32_t unknown6);   // +0x18
};
class cISC4ZoneManager_005C5380 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_005C5380(); virtual void vfn_0x10_005C5380(); virtual void vfn_0x14_005C5380(); virtual void vfn_0x18_005C5380();
	virtual void vfn_0x1C_005C5380(); virtual void vfn_0x20_005C5380(); virtual void vfn_0x24_005C5380(); virtual void vfn_0x28_005C5380();
	virtual bool PlaceZone(cSC4CellRegion_005C5380 &region, int32_t zoneType, bool unknown1, bool unknown2, bool reallyPlace, bool unknown3, bool unknown4, int64_t *cost, int32_t *errorCode, void *lots);   // +0x2C
};
class cISC4LotConfigurationManager_005C5380 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_005C5380(); virtual void vfn_0x10_005C5380(); virtual void vfn_0x14_005C5380(); virtual void vfn_0x18_005C5380();
	virtual void vfn_0x1C_005C5380();
	virtual void *GetLotConfiguration(uint32_t lotID);   // +0x20
};
class cSC4CameraControl_005C5380
{
public:
	bool SetViewTargetPosition(const cS3DVector3_005C5380 &position);   // 0x7CD810

	char pad_0x00[0x44];
	cS3DVector3_005C5380 viewTargetPosition;                            // +0x44
};
class cISC43DRender_005C5380 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_005C5380(); virtual void vfn_0x10_005C5380(); virtual void vfn_0x14_005C5380(); virtual void vfn_0x18_005C5380();
	virtual void vfn_0x1C_005C5380(); virtual void vfn_0x20_005C5380(); virtual void vfn_0x24_005C5380(); virtual void vfn_0x28_005C5380();
	virtual void vfn_0x2C_005C5380(); virtual void vfn_0x30_005C5380(); virtual void vfn_0x34_005C5380(); virtual void vfn_0x38_005C5380();
	virtual void vfn_0x3C_005C5380();
	virtual cSC4CameraControl_005C5380 *GetCameraControl();   // +0x40
};
class cISTETerrain_005C5380 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_005C5380(); virtual void vfn_0x10_005C5380(); virtual void vfn_0x14_005C5380(); virtual void vfn_0x18_005C5380();
	virtual void vfn_0x1C_005C5380(); virtual void vfn_0x20_005C5380(); virtual void vfn_0x24_005C5380(); virtual void vfn_0x28_005C5380();
	virtual void vfn_0x2C_005C5380(); virtual void vfn_0x30_005C5380();
	virtual float GetAltitude(float x, float z);   // +0x34
};

extern void *gCity_005C5380;                                            // 0xB43CEC
extern cISTETerrain_005C5380 *gTerrain_005C5380;                                 // 0xB43CF4
extern cISC4Demolition_005C5380 *gDemolition_005C5380;                           // 0xB43D00
extern cISC4ZoneManager_005C5380 *gZoneManager_005C5380;                         // 0xB43D14
extern cISC4LotConfigurationManager_005C5380 *gLotConfigurationManager_005C5380;       // 0xB43D18
extern cISC43DRender_005C5380 *g3DRender_005C5380;                               // 0xB43DD0
inline cSC4CameraControl_005C5380 *GetCameraControl() { return g3DRender_005C5380 ? g3DRender_005C5380->GetCameraControl() : 0; }

class cIGZMessageTarget2_005C5380 : public cIGZUnknown
{
public:
	virtual bool DoMessage(cIGZMessage2_005C5380 *message);   // +0x0C
};
class cGZToolCommandSystemSupport_005C5380 : public cIGZMessageTarget2_005C5380
{
public:
	virtual bool DoMessage(cIGZMessage2_005C5380 *message);
private:
	void ImplementGUIDragOperation_005C5380(int32_t startX, int32_t startZ, int32_t endX, int32_t endZ);   // 0x5C4740
};

#pragma code_seg(".text$005C5380")
bool cGZToolCommandSystemSupport_005C5380::DoMessage(cIGZMessage2_005C5380 *message)
{
	uint32_t command = message->GetType();
	cIGZCommandParameterSet_005C5380 &input = *message->GetInput();
	cIGZCommandParameterSet_005C5380 *output = message->GetOutput();
	switch (command)
	{
	case 0x2bb48d26:   // place a lot
	{
		bool succeeded = false;
		if (gCity_005C5380)
		{
			uint32_t lotID = input[0].GetValUint32();
			if (lotID && gLotConfigurationManager_005C5380->GetLotConfiguration(lotID))
			{
				cRZAutoRefCount<cSC4ViewInputControlPlaceLot_005C5380> tool_005C5380(new cSC4ViewInputControlPlaceLot_005C5380(0, lotID, 0, 0));
				if (tool_005C5380->Init())
				{
					SC4Point_005C5380<uint32_t> cell(input[1].GetValUint32(), input[2].GetValUint32());
					cS3DVector3_005C5380 position((float)(cell.x << 4), 0.0f, (float)(cell.z << 4));
					bool showEffects = input[4].GetValBool();
					bool usesGUI = input[5].GetValBool();
					// The original compares with all four names but uses only the last answer.
					input.CompareParameterString(3, "North", false);
					input.CompareParameterString(3, "East", false);
					input.CompareParameterString(3, "South", false);
					int32_t orientation;
					if (input.CompareParameterString(3, "West", false))
						orientation = 0;
					else
						orientation = input[3].GetValSint32();
					tCellRect_005C5380 cells_005C5380;
					// The original tests the GUI flag here without a jump: both ways make the same call, and cl merged them.
					if (usesGUI)
						succeeded = tool_005C5380->PlaceLot(position, orientation, showEffects, cells_005C5380);
					else
						succeeded = tool_005C5380->PlaceLot(position, orientation, showEffects, cells_005C5380);
					tool_005C5380->Shutdown();
				}
			}
		}
		if (!succeeded)
			output->SetStatusParameterValue(2);
		break;
	}
	case 0x0bb9853c:   // get the camera's target
	{
		if (gCity_005C5380)
		{
			cISTETerrain_005C5380 *terrain = gTerrain_005C5380;
			cSC4CameraControl_005C5380 *camera = GetCameraControl();
			if (terrain && camera)
			{
				cS3DVector3_005C5380 position = camera->viewTargetPosition;
				if (input.CompareParameterString(0, "cell", false))
				{
					output->SetParameter(0, cRZVariant((int32_t)(position.x * 0.0625f)));
					output->SetParameter(1, cRZVariant((int32_t)(position.z * 0.0625f)));
				}
				else
				{
					output->SetParameter(0, cRZVariant(position.x));
					output->SetParameter(1, cRZVariant(position.y));
					output->SetParameter(2, cRZVariant(position.z));
				}
				break;
			}
		}
		output->SetStatusParameterValue(2);
		break;
	}
	case 0x2badf573:   // not implemented: reads its parameters and fails
	{
		if (input[0].GetValUint32())
		{
			tCellRect_005C5380 cells_005C5380(input[1].GetValSint32(), input[2].GetValSint32(), input[3].GetValSint32(), input[4].GetValSint32());
			input[5].GetValBool();
		}
		output->SetStatusParameterValue(2);
		break;
	}
	case 0x2bb48d41:   // demolish
	{
		bool succeeded = false;
		if (gCity_005C5380)
		{
			cISC4Demolition_005C5380 *demolition = gDemolition_005C5380;
			if (demolition)
			{
				tCellRect_005C5380 cells_005C5380(input[0].GetValSint32(), input[1].GetValSint32(), input[2].GetValSint32(), input[3].GetValSint32());
				cSC4CellRegion_005C5380 region(cells_005C5380, true);
				int32_t reallyDemolish = 1;
				int32_t effectStyle = 1;
				for (int32_t i = 4; i < 0x40; i += 4)
				{
					cells_005C5380.left = input[i].GetValSint32();
					cells_005C5380.top = input[i + 1].GetValSint32();
					cells_005C5380.right = input[i + 2].GetValSint32();
					cells_005C5380.bottom = input[i + 3].GetValSint32();
					if (cells_005C5380.right <= cells_005C5380.left || cells_005C5380.bottom <= cells_005C5380.top)
						break;
					region.AddRect(cells_005C5380, true);
				}
				if (input.CompareParameterString(-2, "Sim", false))
					reallyDemolish = 0;
				if (input.CompareParameterString(-2, "None", false))
					effectStyle = 0;
				if (input.CompareParameterString(-2, "Explode", false))
					effectStyle = 2;
				int64_t cost;
				succeeded = demolition->DemolishRegion(1, region, reallyDemolish, effectStyle, 0, 0, &cost, 0, 0, 0, 0);
				if (succeeded)
					output->SetParameter(0, cRZVariant(cost));
			}
		}
		if (!succeeded)
			output->SetStatusParameterValue(2);
		break;
	}
	case 0xebb48d31:   // zone
	{
		bool succeeded = false;
		if (gCity_005C5380)
		{
			cISC4ZoneManager_005C5380 *zoneManager = gZoneManager_005C5380;
			if (zoneManager)
			{
				int32_t zoneType = input[0].GetValSint32();
				tCellRect_005C5380 cells_005C5380(input[1].GetValSint32(), input[2].GetValSint32(), input[3].GetValSint32(), input[4].GetValSint32());
				cSC4CellRegion_005C5380 region(cells_005C5380, true);
				bool reallyPlace = true;
				int64_t cost = 0;
				int32_t errorCode = 0;
				for (int32_t i = 5; i < 0x41; i += 4)
				{
					cells_005C5380.left = input[i].GetValSint32();
					cells_005C5380.top = input[i + 1].GetValSint32();
					cells_005C5380.right = input[i + 2].GetValSint32();
					cells_005C5380.bottom = input[i + 3].GetValSint32();
					if (cells_005C5380.right <= cells_005C5380.left || cells_005C5380.bottom <= cells_005C5380.top)
						break;
					region.AddRect(cells_005C5380, true);
				}
				if (input.CompareParameterString(-2, "Sim", false))
					reallyPlace = false;
				succeeded = zoneManager->PlaceZone(region, zoneType, true, false, reallyPlace, true, false, &cost, &errorCode, 0);
				if (succeeded)
					output->SetParameter(0, cRZVariant(cost));
			}
		}
		if (!succeeded)
			output->SetStatusParameterValue(2);
		break;
	}
	case 0xcbade58e:   // draw a network
	{
		bool succeeded = false;
		if (gCity_005C5380)
		{
			int32_t networkType;
			if (input.CompareParameterString(0, "Road", false))
				networkType = 0;
			else if (input.CompareParameterString(0, "Rail", false))
				networkType = 1;
			else if (input.CompareParameterString(0, "Highway", false))
				networkType = 2;
			else if (input.CompareParameterString(0, "Street", false))
				networkType = 3;
			else if (input.CompareParameterString(0, "Pipe", false))
				networkType = 4;
			else if (input.CompareParameterString(0, "PowerLine", false))
				networkType = 5;
			else if (input.CompareParameterString(0, "Avenue", false))
				networkType = 6;
			else if (input.CompareParameterString(0, "Subway", false))
				networkType = 7;
			else if (input.CompareParameterString(0, "LightRail", false))
				networkType = 8;
			else
				networkType = input[0].GetValSint32();
			if (networkType < 13)
			{
				tCellRect_005C5380 cells_005C5380(input[1].GetValSint32(), input[2].GetValSint32(), input[3].GetValSint32(), input[4].GetValSint32());
				bool usesGUI = input[5].GetValBool();
				cRZAutoRefCount<cISC4NetworkTool_005C5380> tool_005C5380(SL::NetworkManager()->GetNetworkTool(networkType, false));
				if (tool_005C5380 && tool_005C5380->Init())
				{
					if (usesGUI)
					{
						cRZAutoRefCount<cISC4NetworkToolUI_005C5380> toolUI;
						if (tool_005C5380->GetUITool((cISC4NetworkToolUI_005C5380 **)toolUI.AsPPVoid()))
						{
							ImplementGUIDragOperation_005C5380(cells_005C5380.left, cells_005C5380.top, cells_005C5380.right, cells_005C5380.bottom);
							toolUI->Shutdown();
						}
					}
					else
						succeeded = tool_005C5380->PlaceNetworkOccupants(cells_005C5380.left, cells_005C5380.top, cells_005C5380.right, cells_005C5380.bottom, 0, 0, true, -1);
					tool_005C5380->Shutdown();
				}
			}
		}
		if (!succeeded)
			output->SetStatusParameterValue(2);
		break;
	}
	case 0x8bb756a4:   // set the camera's target
	{
		bool succeeded = false;
		if (gCity_005C5380)
		{
			cISTETerrain_005C5380 *terrain = gTerrain_005C5380;
			cSC4CameraControl_005C5380 *camera = GetCameraControl();
			if (terrain && camera)
			{
				cS3DVector3_005C5380 position;
				if (input.CompareParameterString(0, "cell", false))
				{
					position.x = (input[1].GetValUint32() + 0.5f) * 16.0f;
					position.z = (input[2].GetValUint32() + 0.5f) * 16.0f;
					position.y = terrain->GetAltitude(position.x, position.z);
				}
				else
				{
					position.x = input[1].GetValFloat32();
					position.y = input[2].GetValFloat32();
					position.z = input[3].GetValFloat32();
					if (position.y < 0.0f)
						position.y = terrain->GetAltitude(position.x, position.z);
				}
				succeeded = camera->SetViewTargetPosition(position);
			}
		}
		if (!succeeded)
			output->SetStatusParameterValue(2);
		break;
	}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
