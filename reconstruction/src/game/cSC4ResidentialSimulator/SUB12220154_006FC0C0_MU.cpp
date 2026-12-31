#include <stddef.h>
#include <vector>
#include <list>
#include "cGZPersistResourceKey.h"
#include "SC4Point.h"
#include "cIGZPersistResourceManager.h"
#include "cISCResExemplar.h"

// Stands for the STL's __false_type. The original does not clear this temporary, which
// needs a constructor; the __false_type of this build's STLport has none.
struct sNotPodTag_006FC0C0 { sNotPodTag_006FC0C0() {} };
struct CurvePointVector_006FC0C0 : std::vector<SC4Point<float> >
{
	// 0x7C61A0, the vector's _M_insert_overflow.
	// codegen-only: body visible and noinline, because the original calls it but keeps the unused tag
	// in the same stack slot as another live local, so it knew that the tag does not escape.
	__declspec(noinline) void InsertOverflow_006FC0C0(SC4Point<float> *position, const SC4Point<float> &value, const sNotPodTag_006FC0C0 &tag, size_t count, bool atEnd)
	{
		_M_insert_overflow(position, value, std::__false_type(), count, atEnd);
	}
	void push_back(const SC4Point<float> &value)
	{
		if (_M_finish != _M_end_of_storage._M_data)
		{
			std::_Construct(_M_finish, value);
			++_M_finish;
		}
		else
			InsertOverflow_006FC0C0(_M_finish, value, sNotPodTag_006FC0C0(), 1, true);
	}
};
class cSC4ResponseCurve_006FC0C0
{
public:
	uint32_t SetResponseCurveData(const std::vector<SC4Point<float> > &points);           // 0x5F4480
	bool LoadResponseCurveData(const cGZPersistResourceKey &key, uint32_t property);   // 0x5F4700
private:
	char pad_0x00[0x10];   // TODO(layout): a vector and one word, not needed here
};
struct SC4Percentage_006FC0C0 { float value; };
struct sTunablePopulationValues_006FC0C0
{
	float growthRate;             // +0x00
	float declineRate;            // +0x04
	short averageAge[3];          // +0x08
	uint8_t workForcePercent;     // +0x0e
	SC4Percentage_006FC0C0 field_0x10;     // +0x10
	SC4Percentage_006FC0C0 field_0x14;     // +0x14
	float field_0x18, field_0x1c, field_0x20, field_0x24, field_0x28, field_0x2c;
	float field_0x30, field_0x34, field_0x38, field_0x3c;
	cSC4ResponseCurve_006FC0C0 curve_0x40, curve_0x50, curve_0x60;
};
struct cISCPropertyHolder;
extern cIGZPersistResourceManager *gResourceManager_006FC0C0;   // 0xB43CA8
struct cSCPropertyHelp_006FC0C0
{
	static bool GetPropertyValue(cISCPropertyHolder *holder, uint32_t property, float &value);           // 0x5FD4F0
	static bool GetPropertyValue(cISCPropertyHolder *holder, uint32_t property, short &value);           // 0x5FD3F0
	static bool GetPropertyValue(cISCPropertyHolder *holder, uint32_t property, uint8_t &value);         // 0x5FD3C0
	static bool GetPropertyValue(cISCPropertyHolder *holder, uint32_t property, SC4Percentage_006FC0C0 &value);   // 0x5FDAC0
};
struct sGrowthModifier_006FC0C0
{
	char pad_0x00[0x30];   // TODO(layout): only the factor is used here
	float factor;          // +0x30
};
class cSC4ResidentialSimulator_006FC0C0
{
public:
	char pad_0x000[0x194];                         // TODO(layout): only the members used here are named
	std::list<sGrowthModifier_006FC0C0> declineModifiers;   // +0x194
	std::list<sGrowthModifier_006FC0C0> growthModifiers;    // +0x198
	char pad_0x19c[0x224];
	bool tunablesRead;                             // +0x3c0
	void ReadTunablePopulationValues(sTunablePopulationValues_006FC0C0 *values);
};
#pragma code_seg(".text$006FC0C0")
void cSC4ResidentialSimulator_006FC0C0::ReadTunablePopulationValues(sTunablePopulationValues_006FC0C0 *values)
{
	typedef std::list<sGrowthModifier_006FC0C0>::iterator ModifierIterator_006FC0C0;
	float growthFactor = 1.0f;
	for (ModifierIterator_006FC0C0 it = growthModifiers.begin(); it != growthModifiers.end(); ++it)
		growthFactor *= it->factor;
	float declineFactor = 1.0f;
	for (ModifierIterator_006FC0C0 it = declineModifiers.begin(); it != declineModifiers.end(); ++it)
		declineFactor *= it->factor;

	values->growthRate = 1.0f;
	values->declineRate = 1.0f;
	values->averageAge[0] = 25;
	values->averageAge[1] = 30;
	values->averageAge[2] = 35;
	values->workForcePercent = 40;
	values->field_0x10.value = 0.7f;
	values->field_0x14.value = 0.7f;
	values->field_0x18 = 4.0f;
	values->field_0x1c = 6.0f;
	values->field_0x20 = 8.0f;
	values->field_0x30 = 0.0f;
	values->field_0x34 = 0.0f;
	values->field_0x38 = 0.0f;
	values->field_0x3c = 0.0f;

	cISCResExemplar *exemplar;
	cGZPersistResourceKey key(0x6534284a, 0xe7e2c2db, 0x69189c84);
	if (gResourceManager_006FC0C0->GetResource(key, 0xa52160f5, reinterpret_cast<void **>(&exemplar), 0, 0))
	{
		cISCPropertyHolder *holder = exemplar->AsISCPropertyHolder();
		cSCPropertyHelp_006FC0C0::GetPropertyValue(holder, 0xc929c433, values->growthRate);
		cSCPropertyHelp_006FC0C0::GetPropertyValue(holder, 0x0929c439, values->declineRate);
		cSCPropertyHelp_006FC0C0::GetPropertyValue(holder, 0xc929c652, values->averageAge[0]);
		cSCPropertyHelp_006FC0C0::GetPropertyValue(holder, 0x0929cc30, values->averageAge[1]);
		cSCPropertyHelp_006FC0C0::GetPropertyValue(holder, 0x0929cc36, values->averageAge[2]);
		cSCPropertyHelp_006FC0C0::GetPropertyValue(holder, 0xca027307, values->workForcePercent);
		cSCPropertyHelp_006FC0C0::GetPropertyValue(holder, 0xca027325, values->field_0x10);
		cSCPropertyHelp_006FC0C0::GetPropertyValue(holder, 0xca027328, values->field_0x14);
		cSCPropertyHelp_006FC0C0::GetPropertyValue(holder, 0xc929cc58, values->field_0x18);
		cSCPropertyHelp_006FC0C0::GetPropertyValue(holder, 0x0929cc65, values->field_0x1c);
		cSCPropertyHelp_006FC0C0::GetPropertyValue(holder, 0x2929cc6b, values->field_0x20);
		cSCPropertyHelp_006FC0C0::GetPropertyValue(holder, 0xc929cc8d, values->field_0x24);
		cSCPropertyHelp_006FC0C0::GetPropertyValue(holder, 0x6929cc92, values->field_0x28);
		cSCPropertyHelp_006FC0C0::GetPropertyValue(holder, 0x4929cc97, values->field_0x2c);
		cSCPropertyHelp_006FC0C0::GetPropertyValue(holder, 0x6ab70da7, values->field_0x30);
		cSCPropertyHelp_006FC0C0::GetPropertyValue(holder, 0x6ab71654, values->field_0x34);
		cSCPropertyHelp_006FC0C0::GetPropertyValue(holder, 0x4ab71659, values->field_0x38);
		cSCPropertyHelp_006FC0C0::GetPropertyValue(holder, 0x4ab70dac, values->field_0x3c);

		CurvePointVector_006FC0C0 points;
		points.push_back(SC4Point<float>(0.0f, 0.0f));
		points.push_back(SC4Point<float>(32000.0f, 100.0f));
		values->curve_0x40.SetResponseCurveData(points);
		values->curve_0x50.SetResponseCurveData(points);
		values->curve_0x60.SetResponseCurveData(points);
		values->curve_0x40.LoadResponseCurveData(key, 0x6941b022);
		values->curve_0x50.LoadResponseCurveData(key, 0xa941b028);
		values->curve_0x60.LoadResponseCurveData(key, 0xc941b02e);
		exemplar->Release();
	}
	values->growthRate *= growthFactor;
	values->declineRate *= declineFactor;
	tunablesRead = true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
