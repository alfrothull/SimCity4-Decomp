// flood fill: collects the cells connected to (x, z) that IsFloodable_00527EA0() accepts
// (names inferred from their use; the set is the hashtable instantiated at 0x005260C0)
#include <hash_set>
struct tCell_00527EA0
{
	unsigned short x, z;
	tCell_00527EA0(unsigned short newX, unsigned short newZ) : x(newX), z(newZ) {}
	tCell_00527EA0(const tCell_00527EA0 &other) : x(other.x), z(other.z) {}
};
inline bool operator==(const tCell_00527EA0 &a, const tCell_00527EA0 &b) { return a.x == b.x && a.z == b.z; }
struct tCellHash_00527EA0
{
	size_t operator()(const tCell_00527EA0 &cell) const { return ((unsigned int)cell.z << 16) | cell.x; }
};
typedef std::hash_set<tCell_00527EA0, tCellHash_00527EA0, std::equal_to<tCell_00527EA0>, std::allocator<tCell_00527EA0> > tCellSet_00527EA0;
namespace std
{
	// 0x00525A50, called in the original (expanded here when the template body is visible)
	template <> size_t hashtable<tCell_00527EA0, tCell_00527EA0, tCellHash_00527EA0, _Identity<tCell_00527EA0>, equal_to<tCell_00527EA0>, allocator<tCell_00527EA0> >::count(const tCell_00527EA0 &cell) const;
}
class cISC4CellMap_00527EA0;
class cSC4CitySituationManager_00527EA0
{
public:
	bool IsFloodable_00527EA0(const tCell_00527EA0 &cell, int level, tCellSet_00527EA0 &cells, unsigned int &count, unsigned int limit, int width, int height, cISC4CellMap_00527EA0 *map);   // 0x00524E90
	void Flood(int x, int z, int level, tCellSet_00527EA0 &cells, unsigned int &count, unsigned int limit, int width, int height, cISC4CellMap_00527EA0 *map);
};
#pragma code_seg(".text$00527EA0")
void cSC4CitySituationManager_00527EA0::Flood(int x, int z, int level, tCellSet_00527EA0 &cells, unsigned int &count, unsigned int limit, int width, int height, cISC4CellMap_00527EA0 *map)
{
	for (;;)
	{
		tCell_00527EA0 cell(x, z);
		if (!IsFloodable_00527EA0(cell, level, cells, count, limit, width, height, map))
			return;
		if (cells.count(cell) == 0)
		{
			cells.insert(cell);
			++count;
		}
		cell = tCell_00527EA0(x - 1, z);
		if (IsFloodable_00527EA0(cell, level, cells, count, limit, width, height, map))
		{
			cells.insert(cell);
			++count;
		}
		cell = tCell_00527EA0(x, z - 1);
		if (IsFloodable_00527EA0(cell, level, cells, count, limit, width, height, map))
		{
			cells.insert(cell);
			++count;
		}
		cell = tCell_00527EA0(x + 1, z);
		if (IsFloodable_00527EA0(cell, level, cells, count, limit, width, height, map))
		{
			cells.insert(cell);
			++count;
		}
		cell = tCell_00527EA0(x, z + 1);
		if (IsFloodable_00527EA0(cell, level, cells, count, limit, width, height, map))
		{
			cells.insert(cell);
			++count;
		}
		Flood(x - 1, z, level, cells, count, limit, width, height, map);
		Flood(x, z - 1, level, cells, count, limit, width, height, map);
		Flood(x + 1, z, level, cells, count, limit, width, height, map);
		++z;
	}
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
