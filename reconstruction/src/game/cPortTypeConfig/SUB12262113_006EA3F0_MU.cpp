// cPortTypeConfig_006EA3F0::LoadConfiguration: reads the port type's stages, its percentage, its flag byte and its two
// dimensional value table from the exemplar.
#include <vector>
#include "cIGZVariant.h"
#include "cISCPropertyHolder.h"

class cISCProperty : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_006EA3F0();
	virtual void vfn_0x10_006EA3F0();
	virtual cIGZVariant *GetPropertyValue();   // 0x14
};

struct cPortStage_006EA3F0
{
	cPortStage_006EA3F0(int index, uint32_t a, __int64 b, uint32_t c, __int64 d);   // 0x006E8F10
	static void *operator new(size_t size);   // 0x005E55E0
	static void operator delete(void *p);     // 0x005E5620
	int index;
	uint32_t field_0x04;
	__int64 field_0x08;
	uint32_t field_0x10;
	__int64 field_0x18;
};
struct cPortStageVector_006EA3F0 : public std::vector<cPortStage_006EA3F0>
{
	void push_back(const cPortStage_006EA3F0 &stage);   // 0x00692110
};
// The game's STLport takes the fill value of resize by reference (0x464130 receives a pointer); the shared
// header takes it by value. The body is visible at the call: the binary stores the 0.0f once before the loop, which cl
// only does when it sees that resize() leaves the value alone. (not byte-verified)
struct cPortTableRow_006EA3F0 : public std::vector<float>
{
	void resize(size_type count, const float &fill)   // 0x00464130
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), fill);
	}
};
struct cPortTable_006EA3F0 : public std::vector<cPortTableRow_006EA3F0>
{
	void resize(size_type count);   // 0x00464300
};

class cPortTypeConfig_006EA3F0
{
public:
	bool LoadConfiguration(int type, cISCPropertyHolder *properties);

	char pad_0x00[8];
	int mType;                 // +0x08
	uint32_t mStageCount;      // +0x0c
	float mFactor;             // +0x10
	cPortStageVector_006EA3F0 mStages;  // +0x14
	uint8_t mFlags;            // +0x20
	cPortTable_006EA3F0 mTable;         // +0x24
};

#pragma code_seg(".text$006EA3F0")
bool cPortTypeConfig_006EA3F0::LoadConfiguration(int type, cISCPropertyHolder *properties)
{
	uint8_t rowCount, columnCount;
	bool loaded;
	rowCount = columnCount = loaded = false;
	mType = type;
	cISCProperty *property = properties->GetProperty(0xca271780);
	if (property)
	{
		property->GetPropertyValue()->GetValUint32(mStageCount);
		cISCProperty *propertyA = properties->GetProperty(0xca271781);
		cISCProperty *propertyB = properties->GetProperty(0xca271783);
		cISCProperty *propertyC = properties->GetProperty(0xca271784);
		cISCProperty *propertyD = properties->GetProperty(0xca271786);
		if (propertyA && propertyB && propertyC && propertyD)
		{
			const uint32_t *valuesA = propertyA->GetPropertyValue()->RefUint32();
			const __int64 *valuesB = propertyB->GetPropertyValue()->RefSint64();
			const uint32_t *valuesC = propertyC->GetPropertyValue()->RefUint32();
			const __int64 *valuesD = propertyD->GetPropertyValue()->RefSint64();
			for (uint32_t i = 0; i < mStageCount; i++)
			{
				cPortStage_006EA3F0 *stage = new cPortStage_006EA3F0(i, valuesA[i], valuesB[i], valuesC[i], valuesD[i]);
				mStages.push_back(*stage);
				if (stage)
					delete stage;
			}
			loaded = true;
		}
		property = properties->GetProperty(0xca271785);
		if (property)
		{
			float percent;
			property->GetPropertyValue()->GetValFloat32(percent);
			mFactor = percent * 0.01f;
		}
		property = properties->GetProperty(0xca271787);
		if (property)
			property->GetPropertyValue()->GetValUint8(mFlags);
		property = properties->GetProperty(0xca271788);
		if (property)
			property->GetPropertyValue()->GetValUint8(rowCount);
		property = properties->GetProperty(0xca271789);
		if (property)
			property->GetPropertyValue()->GetValUint8(columnCount);
		if (rowCount > 0 && columnCount > 0)
		{
			property = properties->GetProperty(0xca271800);
			if (property)
			{
				cIGZVariant *value = property->GetPropertyValue();
				const float *table = value->RefFloat32();
				if (rowCount * columnCount == value->GetCount())
				{
					mTable.resize(rowCount);
					for (int row = 0; row < rowCount; row++)
						mTable[row].resize(columnCount, 0.0f);
					int index = 0;
					for (int row = 0; row < rowCount; row++)
						for (int column = 0; column < columnCount; column++, index++)
							mTable[row][column] = table[index];
				}
			}
		}
	}
	return loaded;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
