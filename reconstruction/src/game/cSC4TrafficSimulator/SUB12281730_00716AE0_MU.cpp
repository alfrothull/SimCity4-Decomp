// cSC4TrafficSimulator::ReadSimulatorTunableValues (00716AE0): reads the tunable values of the simulator from its exemplar.
// Members named after their offset have no known meaning; the other names are those of the matched users.
#include <vector>
#include <algorithm>
#include <math.h>
#include <stddef.h>
#include "gzcom.h"
#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cISC4City.h"
#include "cISCPropertyHolder.h"
#include "cISCResExemplar.h"

struct tCurvePoint_00716AE0
{
	float x, y;
	// by reference, like the constructor of std::pair; the matched 0051BDF0, 00512940 and 006FC0C0 accept this text too
	tCurvePoint_00716AE0(const float &px, const float &py) : x(px), y(py) {}
	tCurvePoint_00716AE0(const tCurvePoint_00716AE0 &other) : x(other.x), y(other.y) {}      // as in the matched 00512940
};
typedef std::vector<tCurvePoint_00716AE0> tCurvePoints_00716AE0;

class cISCProperty;

extern cIGZPersistResourceManager *gResourceManager_00716AE0;                       // 0x00B43CA8

extern cISC4City *gCity_00716AE0;                                                   // 0x00B43CEC

class cSC4ResponseCurve_00716AE0
{
public:
	uint32_t SetResponseCurveData(const tCurvePoints_00716AE0 &points);             // 0x005F4480
	bool SetResponseCurveData(cISCProperty *property);                     // 0x005F4620
	bool LoadFromExemplar(const cGZPersistResourceKey &key, uint32_t id);  // 0x005F4700
	void GetResponseCurveData(tCurvePoints_00716AE0 &points);                       // 0x005F4760
private:
	tCurvePoints_00716AE0 mPoints;
	int mType;
};

bool GetPropertyValue_00716AE0(cISCPropertyHolder *properties, uint32_t id, float &value);                // 0x005FD4F0
bool GetPropertyValue_00716AE0(cISCPropertyHolder *properties, uint32_t id, uint32_t &value);             // 0x005FD480
bool GetPropertyPercent_00716AE0(cISCPropertyHolder *properties, uint32_t id, float &value);              // 0x005FDAC0, any number type, stored times 0.01f
bool GetPropertyValue_00716AE0(cISCPropertyHolder *properties, uint32_t id, std::vector<float> &values);  // 0x005FFCC0
bool GetPropertyValue_00716AE0(cISCPropertyHolder *properties, uint32_t id, std::vector<bool> &values);   // 0x005FF000

extern float gInverseTravelSpeed[9][13];                                   // 0x00B4B110, per travel type and network
extern bool gFlags_00B4B100_00716AE0[9];
extern cSC4ResponseCurve_00716AE0 gTripCostCurve_00716AE0;                                   // 0x00B4B2F0

class cSC4TrafficSimulator_00716AE0
{
public:
	void ReadSimulatorTunableValues();
	void UpdateTravelStrategies();
	uint8_t pad_0x000[0x974 - 0x0];
	float mTunable_0x974;                                  // +0x974
	float mTunable_0x978;                                  // +0x978
	float mVolumeDecay;                                  // +0x97c
	float mTravelSpeed[9][13];                             // +0x980
	float mTunables_0xb54[13];                             // +0xb54
	float mTunable_0xb88;                                   // +0xb88
	float mTunable_0xb8c;                                   // +0xb8c
	float mBridgeCost;                                  // +0xb90
	uint8_t pad_0xb94[0xba4 - 0xb94];
	float mCostPerCell[9];                              // +0xba4
	uint8_t pad_0xbc8[0xbcc - 0xbc8];
	float mTunables_0xbcc[13];                             // +0xbcc
	float mInverseNetworkSpeed[13];                               // +0xc00
	bool mCountsTraffic[9];                                  // +0xc34
	bool mCanReachGoal[9];                                  // +0xc3d
	uint8_t pad_0xc46[0xc48 - 0xc46];
	uint32_t mDaysPerCycle;                               // +0xc48
	uint32_t mIndexLimit;                               // +0xc4c
	uint32_t mMaxStartDistance;                               // +0xc50
	float mMaxTripCost;                                    // +0xc54
	float mCongestionScale;                                      // +0xc58
	uint8_t pad_0xc5c[0xc68 - 0xc5c];
	uint8_t mValueCount;                                   // +0xc68
	uint8_t pad_0xc69[0xc6c - 0xc69];
	std::vector<float> mInverseValues;                     // +0xc6c
	float mStartingCosts[9];                              // +0xc78
	float mTunables_0xc9c[9];                              // +0xc9c
	float mTunables_0xcc0[9];                              // +0xcc0
	float mTunable_0xce4;                                  // +0xce4
	float mTunables_0xce8[3];                              // +0xce8
	float mTunable_0xcf4;                                  // +0xcf4
	float mHeuristicWeight;                                  // +0xcf8
	float mTunable_0xcfc;                                  // +0xcfc
	float mTunable_0xd00;                                  // +0xd00
	float mTunable_0xd04;                                  // +0xd04
	float mCostPerStop;                                  // +0xd08
	float mNoiseScale;                                  // +0xd0c
	cSC4ResponseCurve_00716AE0 mCurve_0xd10;                        // +0xd10
	cSC4ResponseCurve_00716AE0 mCurve_0xd20;                        // +0xd20
	cSC4ResponseCurve_00716AE0 mLoadToRisk;                        // +0xd30
	cSC4ResponseCurve_00716AE0 mSpeedToRisk;                        // +0xd40
	float mAccidentDuration;                               // +0xd50
	float mAccidentInterval;                               // +0xd54
};
#define SC4_OFFSET_CHECK_00716AE0(m, o) typedef char check_##m[(offsetof(cSC4TrafficSimulator_00716AE0, m) == (o)) ? 1 : -1]
SC4_OFFSET_CHECK_00716AE0(mTravelSpeed, 0x980);
SC4_OFFSET_CHECK_00716AE0(mInverseValues, 0xc6c);
SC4_OFFSET_CHECK_00716AE0(mAccidentInterval, 0xd54);

#pragma code_seg(".text$00716AE0")
void cSC4TrafficSimulator_00716AE0::ReadSimulatorTunableValues()
{
	cISCResExemplar *exemplar;
	cGZPersistResourceKey key(0x6534284a, 0xe7e2c2db, 0xc9133286);
	if (!gResourceManager_00716AE0->GetResource(key, 0xa52160f5, reinterpret_cast<void **>(&exemplar), 0, 0))
		return;
	cISCPropertyHolder *properties = exemplar->AsISCPropertyHolder();
	GetPropertyValue_00716AE0(properties, 0x491332e6, mTunable_0x974);
	std::vector<float> speeds;
	for (int i = 0; i < 9; ++i)
	{
		if (GetPropertyValue_00716AE0(properties, i + 0x491332e7, speeds))
		{
			int n = std::min((int)speeds.size(), 13);
			for (int j = 0; j < n; ++j)
			{
				if (speeds[j] > 0.0f)
				{
					// km/h to cells per minute
					// the city as a local, as in the matched 007A79B0
					cISC4City *city = gCity_00716AE0;
					float speed = speeds[j] * 16.666666f / city->CellWidthX();
					mTravelSpeed[i][j] = speed;
					gInverseTravelSpeed[i][j] = 1.0f / speed;
				}
				else
				{
					mTravelSpeed[i][j] = 0.0f;
					gInverseTravelSpeed[i][j] = 3.4028235e+38f;
				}
			}
			for (int j = n; j < 13; ++j)
			{
				mTravelSpeed[i][j] = 0.0f;
				gInverseTravelSpeed[i][j] = 3.4028235e+38f;
			}
		}
		else
		{
			for (int k = 0; k < 13; ++k)
			{
				mTravelSpeed[i][k] = 0.0f;
				gInverseTravelSpeed[i][k] = 3.4028235e+38f;
			}
		}
	}
	GetPropertyValue_00716AE0(properties, 0x29136788, mVolumeDecay);
	GetPropertyValue_00716AE0(properties, 0x29136789, mTunable_0x978);
	std::vector<float> values_0x6a84493e;
	GetPropertyValue_00716AE0(properties, 0x6a84493e, values_0x6a84493e);
	for (int k = 0; k < 13; ++k)
		mTunables_0xb54[k] = k < values_0x6a84493e.size() ? values_0x6a84493e[k] : 0.0f;
	GetPropertyPercent_00716AE0(properties, 0xa92356ae, mTunable_0xb88);
	GetPropertyPercent_00716AE0(properties, 0xa92356af, mTunable_0xb8c);
	GetPropertyValue_00716AE0(properties, 0xa92356b0, mBridgeCost);
	GetPropertyValue_00716AE0(properties, 0xa92356b6, mDaysPerCycle);
	GetPropertyValue_00716AE0(properties, 0xa92356b7, mIndexLimit);
	GetPropertyValue_00716AE0(properties, 0xa92356b8, mMaxStartDistance);
	std::vector<float> values_0xa92356b1;
	if (GetPropertyValue_00716AE0(properties, 0xa92356b1, values_0xa92356b1))
	{
		for (int k = 0; k < 9; ++k)
			mCostPerCell[k] = values_0xa92356b1[k];
	}
	std::vector<float> networkSpeeds;
	if (GetPropertyValue_00716AE0(properties, 0xa92356b3, networkSpeeds))
	{
		for (int k = 0; k < 13; ++k)
		{
			mTunables_0xbcc[k] = k < networkSpeeds.size() ? networkSpeeds[k] : 0.0f;
			mInverseNetworkSpeed[k] = fabs(mTunables_0xbcc[k]) > 1e-10 ? 1.0f / mTunables_0xbcc[k] : 1.0f;
		}
	}
	std::vector<bool> flags;
	if (GetPropertyValue_00716AE0(properties, 0xa92356b4, flags))
	{
		for (int k = 0; k < 9; ++k)
			mCountsTraffic[k] = k < flags.size() ? flags[k] : true;
	}
	if (GetPropertyValue_00716AE0(properties, 0xa92356bf, flags))
	{
		for (int k = 0; k < 9; ++k)
			gFlags_00B4B100_00716AE0[k] = k < flags.size() ? flags[k] : true;
	}
	if (GetPropertyValue_00716AE0(properties, 0xa92356b5, flags))
	{
		for (int k = 0; k < 9; ++k)
			mCanReachGoal[k] = k < flags.size() ? flags[k] : true;
	}
	tCurvePoints_00716AE0 tripCosts;
	gTripCostCurve_00716AE0.LoadFromExemplar(key, 0xa92356b9);
	gTripCostCurve_00716AE0.GetResponseCurveData(tripCosts);
	for (int k = 0; k < tripCosts.size(); ++k)
		tripCosts[k].y = 1.0f / tripCosts[k].y;
	gTripCostCurve_00716AE0.SetResponseCurveData(tripCosts);
	mCongestionScale = 255.0f / (tripCosts[tripCosts.size() - 1].y - 1.0f);
	GetPropertyValue_00716AE0(properties, 0xa92356ba, mMaxTripCost);
	std::vector<float> costs;
	if (GetPropertyValue_00716AE0(properties, 0xa92356bb, costs))
	{
		mValueCount = costs.size();
		mInverseValues.resize(mValueCount, 0.0f);
		for (int k = 0; k < mValueCount; ++k)
			mInverseValues[k] = 1.0f / costs[k];
	}
	std::vector<float> values;
	if (GetPropertyValue_00716AE0(properties, 0xa92356bc, values))
	{
		for (int k = 0; k < 9; ++k)
		{
			if (k < values.size())
				mStartingCosts[k] = values[k];
			else
				mStartingCosts[k] = 0.0f;
		}
	}
	if (GetPropertyValue_00716AE0(properties, 0xea8c3cdb, values))
	{
		for (int k = 0; k < 9; ++k)
		{
			if (k < values.size())
				mTunables_0xc9c[k] = values[k];
			else
				mTunables_0xc9c[k] = 0.0f;
		}
	}
	if (GetPropertyValue_00716AE0(properties, 0xcad64136, values))
	{
		for (int k = 0; k < 9; ++k)
		{
			if (k < values.size())
				mTunables_0xcc0[k] = values[k];
			else
				mTunables_0xcc0[k] = 0.0f;
		}
	}
	GetPropertyValue_00716AE0(properties, 0xa92356bd, mTunable_0xce4);
	GetPropertyValue_00716AE0(properties, 0x49a2e8be, mTunable_0xcf4);
	GetPropertyValue_00716AE0(properties, 0x4a678060, mHeuristicWeight);
	GetPropertyValue_00716AE0(properties, 0xca76013b, mTunable_0xcfc);
	GetPropertyValue_00716AE0(properties, 0xea7b5f06, mTunable_0xd00);
	std::vector<float> limits;
	if (GetPropertyValue_00716AE0(properties, 0xa92356be, limits))
	{
		int n = std::min((int)limits.size(), 3);
		int k;
		for (k = 0; k < n; ++k)
			mTunables_0xce8[k] = limits[k];
		for (; k < 3; ++k)
			mTunables_0xce8[k] = 1.0f;
	}
	cISCProperty *property = properties->GetProperty(0xca5f7821);
	if (property)
	{
		mCurve_0xd10.SetResponseCurveData(property);
	}
	else
	{
		tCurvePoints_00716AE0 points;
		points.push_back(tCurvePoint_00716AE0(0.0f, 0.0f));
		points.push_back(tCurvePoint_00716AE0(1.0f, 1.0f));
		mCurve_0xd10.SetResponseCurveData(points);
	}
	property = properties->GetProperty(0x4be09ec9);
	if (property)
	{
		mLoadToRisk.SetResponseCurveData(property);
	}
	else
	{
		tCurvePoints_00716AE0 points;
		points.push_back(tCurvePoint_00716AE0(0.0f, 0.0f));
		points.push_back(tCurvePoint_00716AE0(0.25f, 0.0f));
		points.push_back(tCurvePoint_00716AE0(1.0f, 0.05f));
		points.push_back(tCurvePoint_00716AE0(2.0f, 0.25f));
		mLoadToRisk.SetResponseCurveData(points);
	}
	property = properties->GetProperty(0x4be09eca);
	if (property)
	{
		mSpeedToRisk.SetResponseCurveData(property);
	}
	else
	{
		tCurvePoints_00716AE0 points;
		points.push_back(tCurvePoint_00716AE0(0.0f, 1.0f));
		points.push_back(tCurvePoint_00716AE0(1000.0f, 1.0f));
		mSpeedToRisk.SetResponseCurveData(points);
	}
	mAccidentDuration = 10.0f;
	GetPropertyValue_00716AE0(properties, 0x4be09ecb, mAccidentDuration);
	mAccidentInterval = 60.0f;
	GetPropertyValue_00716AE0(properties, 0x4be09ecc, mAccidentInterval);
	property = properties->GetProperty(0xbd86fd4);
	if (property)
	{
		mCurve_0xd20.SetResponseCurveData(property);
	}
	else
	{
		tCurvePoints_00716AE0 points;
		points.push_back(tCurvePoint_00716AE0(0.0f, 0.02f));
		points.push_back(tCurvePoint_00716AE0(100.0f, -0.01f));
		points.push_back(tCurvePoint_00716AE0(120.0f, -0.04f));
		mCurve_0xd20.SetResponseCurveData(points);
	}
	mTunable_0xd04 = 1.0f;
	GetPropertyValue_00716AE0(properties, 0xbd86fd5, mTunable_0xd04);
	GetPropertyValue_00716AE0(properties, 0x8c3caef5, mCostPerStop);
	GetPropertyValue_00716AE0(properties, 0xcaaaeb8, mNoiseScale);
	exemplar->Release();
	UpdateTravelStrategies();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
