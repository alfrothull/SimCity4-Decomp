#include <list>
#include <vector>
#include <math.h>

typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct cCurvePoint { float x, y, baseX, baseY, slope; };      // 0x14 bytes, the segment that ends at x (see 0x005F4250)

class cSC4ResponseCurve
{
public:
	float GetOutputValue(float x);                                // 0x005F4250
	std::vector<cCurvePoint> mPoints;
	int mPointCount;
};
typedef std::list<cSC4ResponseCurve> ResponseCurveList;

template <class T> class cSC4SimGrid
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual T GetTileValue(int x, int z);                   // +0x1c, takes tile coordinates (0x0045DE20)
	virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual int GetCellSizeInTiles();                       // +0x28
	virtual void vfn_0x2c();
	virtual int GetCellCountX();                            // +0x30
	virtual int GetCellCountZ();                            // +0x34
	virtual float GetCellSize();                            // +0x38
	virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54();
	virtual T GetCellValue(int x, int z);                   // +0x58
	virtual void vfn_0x5c();
	virtual std::vector<std::vector<T> > *GetGrid();        // +0x60
};

class cSC4MapUtilities
{
public:
	static void AddRadiusEffectWithCurves(cSC4SimGrid<uint8_t> *gradeMap, cSC4SimGrid<float> *effect, ResponseCurveList *gradeCurves,
		float centerX, float centerZ, float radius, ResponseCurveList *distanceCurves, float strength, float maximum,
		int capacityPerCell, cSC4SimGrid<uint8_t> *counts, cSC4SimGrid<uint16_t> *population, float *total);
};

// codegen-only: the position is passed by reference; known only from the bytes
inline int ToCell(const float &position, float cellsPerMeter)
{
	return (int)(position * cellsPerMeter);
}

// Adds an effect (strength, scaled by the distance and grade curves) to the cells of a circle and sums it up by population.
#pragma code_seg(".text$005E48F0")
void cSC4MapUtilities::AddRadiusEffectWithCurves(cSC4SimGrid<uint8_t> *gradeMap, cSC4SimGrid<float> *effect, ResponseCurveList *gradeCurves,
	float centerX, float centerZ, float radius, ResponseCurveList *distanceCurves, float strength, float maximum,
	int capacityPerCell, cSC4SimGrid<uint8_t> *counts, cSC4SimGrid<uint16_t> *population, float *total)
{
	int tilesPerCell = effect->GetCellSizeInTiles();
	float cellSize = effect->GetCellSize();
	float cellsPerMeter = 1.0f / cellSize;
	int x0 = ToCell(centerX - radius, cellsPerMeter);
	int x1 = ToCell(centerX + radius, cellsPerMeter);
	int z0 = ToCell(centerZ - radius, cellsPerMeter);
	int z1 = ToCell(centerZ + radius, cellsPerMeter);
	if (x0 < 0)
		x0 = 0;
	if (x1 >= effect->GetCellCountX())
		x1 = effect->GetCellCountX() - 1;
	if (z0 < 0)
		z0 = 0;
	if (z1 >= effect->GetCellCountZ())
		z1 = effect->GetCellCountZ() - 1;
	std::vector<std::vector<uint8_t> > &countGrid = *counts->GetGrid();
	std::vector<std::vector<float> > &effectGrid = *effect->GetGrid();
	float halfCell = cellSize * 0.5f;
	float cellX = x0 * cellSize + halfCell;
	for (int x = x0; x <= x1; ++x)
	{
		// codegen-only: the brackets around the conversion here and around `factor * strength` below; known only from the bytes
		float cellZ = ((float)z0) * cellSize + halfCell;
		for (int z = z0; z <= z1; ++z)
		{
			if (population->GetCellValue(x, z))
			{
				float dx = cellX - centerX;
				float dz = cellZ - centerZ;
				float distance = sqrt(dx * dx + dz * dz);
				if (distance <= radius)
				{
					float factor = 1.0f;
					for (ResponseCurveList::iterator curve = distanceCurves->begin(), end = distanceCurves->end(); curve != end; ++curve)
						factor = factor * curve->GetOutputValue(1.0f - (radius - distance) / radius) * 0.01f;
					if (gradeMap)
					{
						for (ResponseCurveList::iterator curve = gradeCurves->begin(), end = gradeCurves->end(); curve != end; ++curve)
							factor = factor * curve->GetOutputValue(gradeMap->GetTileValue(x * tilesPerCell, z * tilesPerCell)) * 0.01f;
					}
					float value = (factor * strength);
					uint16_t people = population->GetCellValue(x, z);
					float count = countGrid[x][z];
					if (count != 0.0f)
					{
						float served = capacityPerCell / count;
						value *= served;
						people = (uint16_t)(people * served);
					}
					*total += people * value;
					float sum = value + effectGrid[x][z];
					if (sum > maximum)
						effectGrid[x][z] = maximum;
					else
						effectGrid[x][z] = sum;
				}
				cellZ += cellSize;   // as in the original: not advanced for a cell without population (0x005E4A4F)
			}
		}
		cellX += cellSize;
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
