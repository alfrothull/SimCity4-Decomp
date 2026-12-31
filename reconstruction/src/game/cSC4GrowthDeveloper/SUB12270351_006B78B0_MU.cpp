#include <map>
#include <vector>
#include "cIGZVariant.h"
#include "SC4Point.h"
#include "cISC4Demand.h"
#include "cISC4DemandSimulator.h"
#include "cISCPropertyHolder.h"

// The game's STLport takes the fill value of resize by reference (0x5BE170 and 0x5ABD50 receive a pointer).
template <class T> struct cGameVector_006B78B0 : std::vector<T>
{
	void resize(size_type count, const T &fill)
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), fill);
	}
	void resize(size_type count) { resize(count, T()); }
};

void *operator new(size_t size);                                      // 0x005E55E0
void operator delete(void *memory);                                   // 0x005E5620

typedef std::vector<SC4Point<float> > tCurvePoints_006B78B0;

class cISCProperty;

class cSC4ResponseCurve_006B78B0
{
public:
	cSC4ResponseCurve_006B78B0();                                              // 0x007D0410
	uint32_t SetResponseCurveData(const tCurvePoints_006B78B0 &newPoints);     // 0x005F4480
	uint32_t SetResponseCurveData(cISCProperty *property);            // 0x005F4620
private:
	tCurvePoints_006B78B0 points;
	int i0x0c;
};

struct SC4Percentage_006B78B0
{
	float value;
	SC4Percentage_006B78B0() : value(0) {}
	SC4Percentage_006B78B0(float newValue) : value(newValue) {}
};

class cISCProperty
{
public:
	virtual void vfn_0x00_006B78B0(); virtual void vfn_0x04_006B78B0(); virtual void vfn_0x08_006B78B0(); virtual void vfn_0x0c_006B78B0(); virtual void vfn_0x10_006B78B0();
	virtual cIGZVariant *GetPropertyValue();                          // +0x14
};

extern cISC4DemandSimulator *DAT_00b43d74_006B78B0;

bool GetPropertyValue(cISCPropertyHolder *properties, uint32_t id, uint32_t &value);           // 0x005FD480
bool GetPropertyValue(cISCPropertyHolder *properties, uint32_t id, uint8_t &value);            // 0x005FD3C0
bool GetPropertyValue(cISCPropertyHolder *properties, uint32_t id, bool &value);               // 0x005FD390
bool GetPropertyValue(cISCPropertyHolder *properties, uint32_t id, int &value);                // 0x005FD450
bool GetPropertyValue(cISCPropertyHolder *properties, uint32_t id, std::vector<int> &values);  // 0x005FFC00

class cSC4GrowthDeveloper_006B78B0
{
public:
	virtual ~cSC4GrowthDeveloper_006B78B0();
	void SetTractSize_006B78B0(uint8_t size);                                  // 0x006B3D30
	void ReadSimulatorTunableValues();

private:
	int pad_0x04[(0x30 - 0x04) / 4];
	cISCPropertyHolder *mProperties;                                  // +0x30
	cISC4Demand *m0x34;
	uint32_t m0x38;
	uint32_t m0x3c;
	int m0x40;
	uint8_t m0x44;
	uint8_t m0x45;
	uint8_t m0x46;
	bool m0x47;
	cSC4ResponseCurve_006B78B0 *mCurve0x48;
	cSC4ResponseCurve_006B78B0 *mCurve0x4c;
	std::vector<cSC4ResponseCurve_006B78B0 *> mCurves0x50;
	cSC4ResponseCurve_006B78B0 *mCurve0x5c;
	cSC4ResponseCurve_006B78B0 *mCurve0x60;
	cSC4ResponseCurve_006B78B0 *mCurve0x64;
	cSC4ResponseCurve_006B78B0 *mCurve0x68;
	cSC4ResponseCurve_006B78B0 *mCurve0x6c;
	cSC4ResponseCurve_006B78B0 *mCurve0x70;
	cSC4ResponseCurve_006B78B0 *mCurve0x74;
	cSC4ResponseCurve_006B78B0 *mCurve0x78;
	cSC4ResponseCurve_006B78B0 *mCurve0x7c;
	cSC4ResponseCurve_006B78B0 *mCurve0x80;
	cSC4ResponseCurve_006B78B0 *mCurve0x84;
	cSC4ResponseCurve_006B78B0 *mCurve0x88;
	cSC4ResponseCurve_006B78B0 *mCurve0x8c;
	int m0x90;
	int m0x94;
	int m0x98;
	bool m0x9c;
	cGameVector_006B78B0<cSC4ResponseCurve_006B78B0> mCurves0xa0;
	uint8_t m0xac;
	uint8_t m0xad;
	uint8_t m0xae;
	uint8_t m0xaf;
	std::map<int, float> mDensityFactors;                             // +0xb0
	int m0xbc;
	std::map<unsigned long, SC4Percentage_006B78B0> mPercentages;              // +0xc0
	uint32_t m0xcc;
	uint32_t m0xd0;
	int pad_0xd4[(0x124 - 0xd4) / 4];
	std::vector<int> m0x124;
	std::vector<int> m0x130;
};

// The property holds the curve; without it the curve is dropped.
#define READ_CURVE_006B78B0(id, curve) \
	{ \
		cISCProperty *property = mProperties->GetProperty(id); \
		if (property) \
		{ \
			if (!curve) \
				curve = new cSC4ResponseCurve_006B78B0; \
			curve->SetResponseCurveData(property); \
		} \
		else if (curve) \
		{ \
			delete curve; \
			curve = 0; \
		} \
	}

#pragma code_seg(".text$006B78B0")
void cSC4GrowthDeveloper_006B78B0::ReadSimulatorTunableValues()
{
	uint32_t value;
	if (GetPropertyValue(mProperties, 0x21, value))
		m0xcc = value;

	uint8_t value0x87cd6300;
	if (GetPropertyValue(mProperties, 0x87cd6300, value0x87cd6300))
		m0xd0 = value0x87cd6300;

	uint32_t filterID;
	if (GetPropertyValue(mProperties, 0x87cd6301, filterID))
	{
		if (m0x34)
			m0x34->Release();
		m0x34 = DAT_00b43d74_006B78B0->GetDemand(filterID, 0x20000);
		if (m0x34)
			m0x34->AddRef();
	}

	uint8_t tractSize;
	if (GetPropertyValue(mProperties, 0x87cd6310, tractSize))
		SetTractSize_006B78B0(tractSize);

	uint8_t value0x87cd6330;
	if (GetPropertyValue(mProperties, 0x87cd6330, value0x87cd6330))
		m0x3c = value0x87cd6330;

	uint8_t value0x87cd6332;
	if (GetPropertyValue(mProperties, 0x87cd6332, value0x87cd6332))
		m0x38 = value0x87cd6332;

	cISCProperty *property = mProperties->GetProperty(0x87cd6333);
	if (property)
	{
		const uint8_t *values = property->GetPropertyValue()->RefUint8();
		m0x45 = values[0];
		m0x46 = values[1];
	}

	m0x47 = false;
	GetPropertyValue(mProperties, 0x87cd633f, m0x47);

	READ_CURVE_006B78B0(0x87cd6340, mCurve0x48)
	READ_CURVE_006B78B0(0x87cd6398, mCurve0x4c)
	READ_CURVE_006B78B0(0x87cd6343, mCurve0x60)
	READ_CURVE_006B78B0(0x87cd6344, mCurve0x64)
	READ_CURVE_006B78B0(0x87cd6345, mCurve0x68)
	READ_CURVE_006B78B0(0x87cd6391, mCurve0x6c)
	READ_CURVE_006B78B0(0x87cd6392, mCurve0x70)
	READ_CURVE_006B78B0(0x87cd6341, mCurve0x5c)
	for (int i = 0; i < 4; ++i)
		READ_CURVE_006B78B0(0x87cd634b + i, mCurves0x50[i])
	READ_CURVE_006B78B0(0x87cd6348, mCurve0x74)
	READ_CURVE_006B78B0(0x87cd6349, mCurve0x78)
	READ_CURVE_006B78B0(0x87cd634a, mCurve0x7c)
	READ_CURVE_006B78B0(0x87cd6347, mCurve0x80)
	READ_CURVE_006B78B0(0x87cd6346, mCurve0x84)
	READ_CURVE_006B78B0(0x87cd6399, mCurve0x88)
	READ_CURVE_006B78B0(0x87cd6397, mCurve0x8c)

	m0x90 = 80;
	GetPropertyValue(mProperties, 0x87cd6357, m0x90);
	m0x94 = 80;
	GetPropertyValue(mProperties, 0x87cd6355, m0x94);
	if (!GetPropertyValue(mProperties, 0x87cd6354, m0x98))
		m0x98 = m0x94;
	m0x9c = false;
	GetPropertyValue(mProperties, 0x87cd6356, m0x9c);

	mCurves0xa0.clear();
	uint8_t curveCount = 0;
	GetPropertyValue(mProperties, 0x87cd6360, curveCount);
	mCurves0xa0.resize(curveCount);
	uint32_t curveID = 0x87cd6360;
	for (int i = 0; i < curveCount; ++i)
	{
		cISCProperty *property = mProperties->GetProperty(++curveID);
		if (property)
		{
			mCurves0xa0[i].SetResponseCurveData(property);
		}
		else
		{
			tCurvePoints_006B78B0 points;
			points.push_back(SC4Point<float>(0.0f, 0.0f));
			mCurves0xa0[i].SetResponseCurveData(points);
		}
	}

	GetPropertyValue(mProperties, 0x87cd6373, m0xac);
	GetPropertyValue(mProperties, 0x87cd6370, m0xad);
	GetPropertyValue(mProperties, 0x87cd6371, m0xae);
	GetPropertyValue(mProperties, 0x87cd6372, m0xaf);

	mDensityFactors[1] = 0.2f;
	mDensityFactors[2] = 0.2f;
	mDensityFactors[3] = 0.2f;
	property = mProperties->GetProperty(0x87cd6380);
	if (property)
	{
		const float *values = property->GetPropertyValue()->RefFloat32();
		mDensityFactors[1] = values[0];
		mDensityFactors[2] = values[1];
		mDensityFactors[3] = values[2];
	}

	uint8_t value0x87cd6381 = 1;
	GetPropertyValue(mProperties, 0x87cd6381, value0x87cd6381);
	m0xbc = value0x87cd6381;

	mPercentages.clear();
	property = mProperties->GetProperty(0x87cd63a0);
	if (property)
	{
		cIGZVariant *variant = property->GetPropertyValue();
		const uint32_t *values = variant->RefUint32();
		uint32_t count = variant->GetCount();
		for (uint32_t i = 0; i < count; ++i)
		{
			unsigned long key = values[i++];
			mPercentages[key] = SC4Percentage_006B78B0(values[i] * 0.01f);
		}
	}

	GetPropertyValue(mProperties, 0xcab1ce3a, m0x124);
	GetPropertyValue(mProperties, 0xcab1ce3c, m0x130);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
