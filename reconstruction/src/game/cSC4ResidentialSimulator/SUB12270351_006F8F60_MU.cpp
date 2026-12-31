//@@block 006F8F60
#include <list>
#include <math.h>
#include "cS3DVector3.h"
#include "cISC4Occupant.h"

struct cCell_006F8F60 { uint32_t x, z; };
class cSC4ResponseCurve_006F8F60
{
public:
	float GetValue(float x);   // 0x005F4250
	int field_0x00[6];
};
struct tOrdinanceEffect_006F8F60
{
	int field_0x00;
	cSC4ResponseCurve_006F8F60 mDistanceCurve;   // +0x04
	cSC4ResponseCurve_006F8F60 mGradeCurve;      // +0x1c
};
template <class T> class cSC4SimGrid_006F8F60
{
public:
	virtual void vfn_0x00_006F8F60(); virtual void vfn_0x04_006F8F60(); virtual void vfn_0x08_006F8F60(); virtual void vfn_0x0c_006F8F60(); virtual void vfn_0x10_006F8F60(); virtual void vfn_0x14_006F8F60(); virtual void vfn_0x18_006F8F60(); virtual void vfn_0x1c_006F8F60(); virtual void vfn_0x20_006F8F60(); virtual void vfn_0x24_006F8F60(); virtual void vfn_0x28_006F8F60(); virtual void vfn_0x2c_006F8F60(); virtual void vfn_0x30_006F8F60(); virtual void vfn_0x34_006F8F60(); virtual void vfn_0x38_006F8F60(); virtual void vfn_0x3c_006F8F60(); virtual void vfn_0x40_006F8F60(); virtual void vfn_0x44_006F8F60(); virtual void vfn_0x48_006F8F60();
	virtual void PositionToCell(float x, float z, uint32_t *cellX, uint32_t *cellZ);   // +0x4c
	virtual void vfn_0x50_006F8F60(); virtual void vfn_0x54_006F8F60();
	virtual T GetCellValue(uint32_t x, uint32_t z);   // +0x58
};
inline int RoundToInt_006F8F60(const float &value)
{
	float shifted = value + 12582912.0f;
	return *(int *)&shifted - 0x4B400000;
}
// TODO(layout): only the members used here are named.
class cSC4ResidentialSimulator_006F8F60
{
public:
	int GetPopulationServed(cISC4Occupant *occupant, float radius, uint32_t capacity, cSC4ResponseCurve_006F8F60 *gradeCurve, cSC4ResponseCurve_006F8F60 *ageCurve,
		cSC4ResponseCurve_006F8F60 *distanceCurve, std::list<tOrdinanceEffect_006F8F60> *effects, cSC4SimGrid_006F8F60<uint8_t> *counts, uint32_t cellCount,
		std::list<cCell_006F8F60> *cells, int);
	char pad_0x00[0x48];
	cSC4SimGrid_006F8F60<uint16_t> *mPopulation[3];   // +0x48
	cSC4SimGrid_006F8F60<uint8_t> *mGrades;           // +0x54
};
#pragma code_seg(".text$006F8F60")
int cSC4ResidentialSimulator_006F8F60::GetPopulationServed(cISC4Occupant *occupant, float radius, uint32_t capacity, cSC4ResponseCurve_006F8F60 *gradeCurve,
	cSC4ResponseCurve_006F8F60 *ageCurve, cSC4ResponseCurve_006F8F60 *distanceCurve, std::list<tOrdinanceEffect_006F8F60> *effects, cSC4SimGrid_006F8F60<uint8_t> *counts,
	uint32_t cellCount, std::list<cCell_006F8F60> *cells, int)
{
	float served = 0.0f;
	uint32_t capacityPerCell = capacity / cellCount;
	if (radius <= 0.0f)
		return 0;
	std::list<cCell_006F8F60>::iterator cell = cells->begin(), end = cells->end();
	cS3DVector3 position;
	occupant->GetPosition(&position);
	uint32_t centerX, centerZ;
	mPopulation[0]->PositionToCell(position.x, position.z, &centerX, &centerZ);
	while (cell != end)
	{
		uint32_t x = cell->x;
		uint32_t z = cell->z;
		if (!counts->GetCellValue(x, z))
		{
			++cell;
			continue;
		}
		uint32_t dx = centerX - x;
		uint32_t dz = centerZ - z;
		float distance = sqrtf((float)dx * dx + dz * dz) / radius * 100.0f;
		float distanceFactor = distanceCurve->GetValue(distance) * 0.01f;
		uint8_t grade = mGrades->GetCellValue(x, z);
		float gradeFactor = gradeCurve->GetValue(grade) * 0.01f;
		for (std::list<tOrdinanceEffect_006F8F60>::iterator effect = effects->begin(), last = effects->end(); effect != last; ++effect)
		{
			distanceFactor = effect->mDistanceCurve.GetValue(distance) * distanceFactor * 0.01f;
			gradeFactor = effect->mGradeCurve.GetValue(grade) * gradeFactor * 0.01f;
		}
		for (int age = 0; age < 3; ++age)
		{
			float population = mPopulation[age]->GetCellValue(x, z);
			population = (float)capacityPerCell / counts->GetCellValue(x, z) * population;
			float ageFactor = ageCurve->GetValue((float)age) * 0.01f;
			served += ageFactor * population * gradeFactor * distanceFactor;
		}
		++cell;
	}
	return RoundToInt_006F8F60(served);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
