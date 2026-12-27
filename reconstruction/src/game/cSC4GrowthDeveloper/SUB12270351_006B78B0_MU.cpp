#include <map>
#include <vector>
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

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

struct cS3DVector2_006B78B0
{
	float x, y;
	cS3DVector2_006B78B0(float newX, float newY) : x(newX), y(newY) {}
	cS3DVector2_006B78B0(const cS3DVector2_006B78B0 &other) : x(other.x), y(other.y) {}
};
typedef std::vector<cS3DVector2_006B78B0> tCurvePoints_006B78B0;

class cISCProperty_006B78B0;

class cSC4ResponseCurve_006B78B0
{
public:
	cSC4ResponseCurve_006B78B0();                                              // 0x007D0410
	uint32_t SetResponseCurveData(const tCurvePoints_006B78B0 &newPoints);     // 0x005F4480
	uint32_t SetResponseCurveData(cISCProperty_006B78B0 *property);            // 0x005F4620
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

class cIGZVariant
{
public:
	virtual void vfn_0x00_006B78B0(); virtual void vfn_0x04_006B78B0(); virtual void vfn_0x08_006B78B0(); virtual void vfn_0x0c_006B78B0();
	virtual uint32_t GetCount();                                      // +0x10
	virtual void vfn_0x14_006B78B0(); virtual void vfn_0x18_006B78B0(); virtual void vfn_0x1c_006B78B0(); virtual void vfn_0x20_006B78B0(); virtual void vfn_0x24_006B78B0(); virtual void vfn_0x28_006B78B0();
	virtual void vfn_0x2c_006B78B0(); virtual void vfn_0x30_006B78B0(); virtual void vfn_0x34_006B78B0(); virtual void vfn_0x38_006B78B0(); virtual void vfn_0x3c_006B78B0(); virtual void vfn_0x40_006B78B0();
	virtual void vfn_0x44_006B78B0(); virtual void vfn_0x48_006B78B0(); virtual void vfn_0x4c_006B78B0(); virtual void vfn_0x50_006B78B0(); virtual void vfn_0x54_006B78B0(); virtual void vfn_0x58_006B78B0();
	virtual void vfn_0x5c_006B78B0(); virtual void vfn_0x60_006B78B0(); virtual void vfn_0x64_006B78B0(); virtual void vfn_0x68_006B78B0(); virtual void vfn_0x6c_006B78B0(); virtual void vfn_0x70_006B78B0();
	virtual void vfn_0x74_006B78B0(); virtual void vfn_0x78_006B78B0(); virtual void vfn_0x7c_006B78B0(); virtual void vfn_0x80_006B78B0(); virtual void vfn_0x84_006B78B0(); virtual void vfn_0x88_006B78B0();
	virtual void vfn_0x8c_006B78B0(); virtual void vfn_0x90_006B78B0(); virtual void vfn_0x94_006B78B0(); virtual void vfn_0x98_006B78B0(); virtual void vfn_0x9c_006B78B0(); virtual void vfn_0xa0_006B78B0();
	virtual void vfn_0xa4_006B78B0(); virtual void vfn_0xa8_006B78B0(); virtual void vfn_0xac_006B78B0(); virtual void vfn_0xb0_006B78B0(); virtual void vfn_0xb4_006B78B0(); virtual void vfn_0xb8_006B78B0();
	virtual void vfn_0xbc_006B78B0(); virtual void vfn_0xc0_006B78B0(); virtual void vfn_0xc4_006B78B0(); virtual void vfn_0xc8_006B78B0(); virtual void vfn_0xcc_006B78B0(); virtual void vfn_0xd0_006B78B0();
	virtual void vfn_0xd4_006B78B0(); virtual void vfn_0xd8_006B78B0(); virtual void vfn_0xdc_006B78B0(); virtual void vfn_0xe0_006B78B0(); virtual void vfn_0xe4_006B78B0(); virtual void vfn_0xe8_006B78B0();
	virtual void vfn_0xec_006B78B0(); virtual void vfn_0xf0_006B78B0(); virtual void vfn_0xf4_006B78B0(); virtual void vfn_0xf8_006B78B0(); virtual void vfn_0xfc_006B78B0(); virtual void vfn_0x100_006B78B0();
	virtual void vfn_0x104_006B78B0(); virtual void vfn_0x108_006B78B0(); virtual void vfn_0x10c_006B78B0(); virtual void vfn_0x110_006B78B0(); virtual void vfn_0x114_006B78B0(); virtual void vfn_0x118_006B78B0();
	virtual void vfn_0x11c_006B78B0(); virtual void vfn_0x120_006B78B0(); virtual void vfn_0x124_006B78B0(); virtual void vfn_0x128_006B78B0(); virtual void vfn_0x12c_006B78B0(); virtual void vfn_0x130_006B78B0();
	virtual void vfn_0x134_006B78B0(); virtual void vfn_0x138_006B78B0(); virtual void vfn_0x13c_006B78B0(); virtual void vfn_0x140_006B78B0(); virtual void vfn_0x144_006B78B0(); virtual void vfn_0x148_006B78B0();
	virtual void vfn_0x14c_006B78B0(); virtual void vfn_0x150_006B78B0(); virtual void vfn_0x154_006B78B0(); virtual void vfn_0x158_006B78B0(); virtual void vfn_0x15c_006B78B0(); virtual void vfn_0x160_006B78B0();
	virtual void vfn_0x164_006B78B0(); virtual void vfn_0x168_006B78B0(); virtual void vfn_0x16c_006B78B0(); virtual void vfn_0x170_006B78B0(); virtual void vfn_0x174_006B78B0(); virtual void vfn_0x178_006B78B0();
	virtual uint8_t *RefUint8();                                      // +0x17c
	virtual void vfn_0x180_006B78B0(); virtual void vfn_0x184_006B78B0(); virtual void vfn_0x188_006B78B0(); virtual void vfn_0x18c_006B78B0(); virtual void vfn_0x190_006B78B0(); virtual void vfn_0x194_006B78B0();
	virtual void vfn_0x198_006B78B0();
	virtual uint32_t *RefUint32();                                    // +0x19c
	virtual void vfn_0x1a0_006B78B0(); virtual void vfn_0x1a4_006B78B0(); virtual void vfn_0x1a8_006B78B0(); virtual void vfn_0x1ac_006B78B0(); virtual void vfn_0x1b0_006B78B0(); virtual void vfn_0x1b4_006B78B0();
	virtual void vfn_0x1b8_006B78B0();
	virtual float *RefFloat32();                                      // +0x1bc
};

class cISCProperty_006B78B0
{
public:
	virtual void vfn_0x00_006B78B0(); virtual void vfn_0x04_006B78B0(); virtual void vfn_0x08_006B78B0(); virtual void vfn_0x0c_006B78B0(); virtual void vfn_0x10_006B78B0();
	virtual cIGZVariant *GetPropertyValue();                          // +0x14
};

class cISCPropertyHolder_006B78B0
{
public:
	virtual void vfn_0x00_006B78B0(); virtual void vfn_0x04_006B78B0(); virtual void vfn_0x08_006B78B0(); virtual void vfn_0x0c_006B78B0(); virtual void vfn_0x10_006B78B0(); virtual void vfn_0x14_006B78B0();
	virtual void vfn_0x18_006B78B0(); virtual void vfn_0x1c_006B78B0(); virtual void vfn_0x20_006B78B0();
	virtual cISCProperty_006B78B0 *GetProperty(uint32_t id);                   // +0x24
};

class cISC4Demand_006B78B0
{
public:
	virtual void vfn_0x00_006B78B0();
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

class cISC4DemandSimulator_006B78B0
{
public:
	virtual void vfn_0x00_006B78B0(); virtual void vfn_0x04_006B78B0(); virtual void vfn_0x08_006B78B0(); virtual void vfn_0x0c_006B78B0(); virtual void vfn_0x10_006B78B0(); virtual void vfn_0x14_006B78B0();
	virtual cISC4Demand_006B78B0 *GetDemand(uint32_t id, uint32_t flags);   // +0x18
};
extern cISC4DemandSimulator_006B78B0 *DAT_00b43d74_006B78B0;

bool GetPropertyValue(cISCPropertyHolder_006B78B0 *properties, uint32_t id, uint32_t &value);           // 0x005FD480
bool GetPropertyValue(cISCPropertyHolder_006B78B0 *properties, uint32_t id, uint8_t &value);            // 0x005FD3C0
bool GetPropertyValue(cISCPropertyHolder_006B78B0 *properties, uint32_t id, bool &value);               // 0x005FD390
bool GetPropertyValue(cISCPropertyHolder_006B78B0 *properties, uint32_t id, int &value);                // 0x005FD450
bool GetPropertyValue(cISCPropertyHolder_006B78B0 *properties, uint32_t id, std::vector<int> &values);  // 0x005FFC00

class cSC4GrowthDeveloper_006B78B0
{
public:
	virtual ~cSC4GrowthDeveloper_006B78B0();
	void SetTractSize_006B78B0(uint8_t size);                                  // 0x006B3D30
	void ReadSimulatorTunableValues();

private:
	int pad_0x04[(0x30 - 0x04) / 4];
	cISCPropertyHolder_006B78B0 *mProperties;                                  // +0x30
	cISC4Demand_006B78B0 *m0x34;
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
		cISCProperty_006B78B0 *property = mProperties->GetProperty(id); \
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

	cISCProperty_006B78B0 *property = mProperties->GetProperty(0x87cd6333);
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
		cISCProperty_006B78B0 *property = mProperties->GetProperty(++curveID);
		if (property)
		{
			mCurves0xa0[i].SetResponseCurveData(property);
		}
		else
		{
			tCurvePoints_006B78B0 points;
			points.push_back(cS3DVector2_006B78B0(0.0f, 0.0f));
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
