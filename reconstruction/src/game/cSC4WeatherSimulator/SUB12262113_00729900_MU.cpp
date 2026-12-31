// cSC4WeatherSimulator_00729900::Init: sets up the weather cells (16 x 16 city cells each), their moisture maps and the
// random iterator over them, and registers for messages and the savegame.
#include <string>
#include <vector>
#include "cRZString.h"
#include "cIGZMessageServer2.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4City.h"
#include "cISC4WeatherSimulator.h"

class cISC4SerializationManager_00729900 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00729900(); virtual void vfn_0x10_00729900(); virtual void vfn_0x14_00729900(); virtual void vfn_0x18_00729900();
	virtual void vfn_0x1c_00729900(); virtual void vfn_0x20_00729900(); virtual void vfn_0x24_00729900(); virtual void vfn_0x28_00729900();
	virtual void vfn_0x2c_00729900(); virtual void vfn_0x30_00729900(); virtual void vfn_0x34_00729900(); virtual void vfn_0x38_00729900();
	virtual void vfn_0x3c_00729900(); virtual void vfn_0x40_00729900(); virtual void vfn_0x44_00729900(); virtual void vfn_0x48_00729900();
	virtual void RegisterTarget(class cIGZMessageTarget2 *target, int event, const cRZString &name, int version);   // +0x4c
};

// The game's vector takes the fill value of resize() by reference, the build's by value.
template <class T> class cGameVector_00729900 : public std::vector<T>
{
public:
	// (called for the first two maps, 0x00461120, and expanded for the other ones and for the rows)
	void resize(size_t count, const T &value)
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), value);
	}
};

struct cCellRect_00729900
{
	cCellRect_00729900() {}
	cCellRect_00729900(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
	int left, top, right, bottom;
};
class cRandomCellIterator_00729900
{
public:
	void SetArea(const cCellRect_00729900 &area)   // the body of 0x0049C820
	{
		rect = area;
		if (rect.right < rect.left)
			rect.right = rect.left;
		if (rect.bottom < rect.top)
			rect.bottom = rect.top;
		isRectChanged = true;
	}
	void SetUseStep(bool useStep_)
	{
		if (useStep != useStep_)
		{
			useStep = useStep_;
			isRectChanged = true;
		}
	}
	void Reset(bool restart);   // 0x0049D1C0

private:
	uint8_t state;
	bool useStep;
	bool isRectChanged;
	cCellRect_00729900 rect;                      // +0x04
	int cellCount;
	std::vector<uint16_t> cells;         // +0x18
	int index, current, step;
};

extern cIGZMessageServer2 *gMessageServer_00729900;                 // 0x00B43CCC
extern cISC4City *gCity_00729900;                                   // 0x00B43CEC
extern cIGZUnknown *gSharedPart_00729900;                           // 0x00B43CF4
extern cISC4SerializationManager_00729900 *gSerializationManager_00729900;   // 0x00B43D5C

class cSC4WeatherSimulator_00729900 : public cISC4WeatherSimulator, public cIGZSerializable, public cIGZMessageTarget2
{
public:
	virtual bool Init();

private:
	void ReadTuningParameters_00729900();         // 0x00725AF0
	void GenerateMoistureVariation_00729900();    // 0x00726400

	uint32_t field_0x0c;
	bool isInitialized;                  // +0x10
	char pad_0x11[7];
	bool isLoaded;                       // +0x18
	cISC4City *city;                     // +0x1c
	cISC4SerializationManager_00729900 *serializationManager;   // +0x20
	uint32_t field_0x24;
	cIGZUnknown *field_0x28;
	int columnCount, rowCount;           // +0x2c
	float columnSize, rowSize;           // +0x34, in metres
	float inverseColumnSize, inverseRowSize;
	float citySizeX, citySizeZ;          // +0x44
	int cellsPerColumn, cellsPerRow;     // +0x4c
	int updatesPerCycle;                 // +0x54
	char pad_0x58[0x64 - 0x58];
	int field_0x64;
	char pad_0x68[0x70 - 0x68];
	int field_0x70;
	cGameVector_00729900<cGameVector_00729900<uint8_t> > moisture;         // +0x74
	cGameVector_00729900<std::vector<bool> > isUpdated;           // +0x80
	char pad_0x8c[0x98 - 0x8c];
	cRandomCellIterator_00729900 cellIterator;    // +0x98
	int cellsPerUpdate;                  // +0xc8
	char pad_0xcc[0xdc - 0xcc];
	cGameVector_00729900<cGameVector_00729900<uint8_t> > field_0xdc;
	cGameVector_00729900<cGameVector_00729900<uint8_t> > field_0xe8;
	int field_0xf4, field_0xf8;
};

#pragma code_seg(".text$00729900")
bool cSC4WeatherSimulator_00729900::Init()
{
	if (!isInitialized)
	{
		ReadTuningParameters_00729900();
		if (gMessageServer_00729900)
			gMessageServer_00729900->AddNotification(this, 0x26d31ec1);
		if (!city)
		{
			city = gCity_00729900;
			city->AddRef();
		}
		if (!isLoaded)
		{
			citySizeX = city->SizeX();
			citySizeZ = city->SizeZ();
			columnCount = (int)(citySizeX * 0.0625f);
			rowCount = (int)(citySizeZ * 0.0625f);
			columnSize = 16.0f;
			rowSize = 16.0f;
			inverseColumnSize = 0.0625f;
			inverseRowSize = 0.0625f;
			cellsPerColumn = (int)(columnSize / city->CellWidthX());
			cellsPerRow = (int)(rowSize / city->CellWidthZ());
			cellsPerUpdate = (rowCount * columnCount) / 8;
			moisture.resize(columnCount, cGameVector_00729900<uint8_t>());
			for (int x = 0, count = moisture.size(); x < count; x++)
				moisture[x].resize(rowCount, 0x7f);
			field_0xdc.resize(columnCount, cGameVector_00729900<uint8_t>());
			for (int x = 0, count = field_0xdc.size(); x < count; x++)
				field_0xdc[x].resize(rowCount, 0x40);
			isUpdated.resize(columnCount, std::vector<bool>());
			for (int x = 0, count = isUpdated.size(); x < count; x++)
				isUpdated[x].resize(rowCount, false);
			field_0xe8.resize(columnCount, cGameVector_00729900<uint8_t>());
			for (int x = 0, count = field_0xe8.size(); x < count; x++)
				field_0xe8[x].resize(rowCount, 0);
			GenerateMoistureVariation_00729900();
		}
		if (!field_0x28)
		{
			field_0x28 = gSharedPart_00729900;
			field_0x28->AddRef();
		}
		if (!serializationManager)
		{
			serializationManager = gSerializationManager_00729900;
			serializationManager->AddRef();
			cRZString name("cSC4WeatherSimulator");
			serializationManager->RegisterTarget(this, 6, name, 2);
			serializationManager->RegisterTarget(this, 5, name, 2);
			serializationManager->RegisterTarget(this, 4, name, 2);
		}
		cellIterator.SetArea(cCellRect_00729900(0, 0, columnCount - 1, rowCount - 1));
		cellIterator.SetUseStep(true);
		cellIterator.Reset(true);
		cellsPerUpdate = (rowCount * columnCount) / updatesPerCycle;
		isInitialized = true;
		field_0xf4 = field_0xf8;
		field_0x70 = field_0x64;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
