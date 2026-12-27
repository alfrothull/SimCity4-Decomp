// flags: o1
// cGZWinGrid_009ACED6::SortColumn: sorts the cells_009ACED6 of a column (or of every selected column) by a comparator and
// moves the selection along.
#include <stddef.h>
#include <list>
#include <map>
#include <vector>
#include "gzcom.h"

// a grid cell
struct cGridCell_009ACED6
{
	int32_t type;
	int32_t column;   // +0x04
	uint32_t row;     // +0x08
	void *object;     // +0x0C
};
typedef int (*tCellCompare)(cGridCell_009ACED6 *, cGridCell_009ACED6 *);
int DefaultCellCompare_009ACED6(cGridCell_009ACED6 *a, cGridCell_009ACED6 *b);   // 0x009A6E59

struct cGridRect_009ACED6
{
	int32_t left, top, right, bottom;
	cGridRect_009ACED6() : left(0), top(0), right(0), bottom(0) {}
	void Intersect(const cGridRect_009ACED6 *a, const cGridRect_009ACED6 *b);   // 0x005DC980
};

// comparator handed to the key sort (by value)
struct cCellSortCompare_009ACED6
{
	cCellSortCompare_009ACED6(tCellCompare compareCells, std::vector<cGridCell_009ACED6 *> *sortedCells, bool sortDescending)
		: compare(compareCells), cells_009ACED6(sortedCells), descending(sortDescending) {}
	tCellCompare compare;
	std::vector<cGridCell_009ACED6 *> *cells_009ACED6;
	bool descending;
};
void SortCellKeys_009ACED6(uint32_t *first, uint32_t *last, cCellSortCompare_009ACED6 compare);   // 0x009AB7E6
uint32_t *FindKey_009ACED6(uint32_t *first, uint32_t *last, const int32_t &value);      // 0x008BC520

// cRZSparseMatrix_009ACED6<T> (the Mac build's name): a map from row to a row record, each holding a map from
// column to a cell record (declarations of Sparse172.cpp, with the bodies this function calls).
template<class T> class cRZSparseMatrix_009ACED6
{
public:
	struct Cell_009ACED6 { int col; T value; };
	struct Row_009ACED6
	{
		int row;
		std::map<int, Cell_009ACED6> cols;
	};
	typedef std::map<int, Row_009ACED6> RowMap_009ACED6;
	// iterator over the cells_009ACED6 of a column
	struct CellIter_009ACED6
	{
		cRZSparseMatrix_009ACED6 *m;
		typename RowMap_009ACED6::iterator row;
		Cell_009ACED6 *cell;
		CellIter_009ACED6() {}
		CellIter_009ACED6(cRZSparseMatrix_009ACED6 *matrix, typename RowMap_009ACED6::iterator rowIt, Cell_009ACED6 *cellPtr) : m(matrix), row(rowIt), cell(cellPtr) {}
		CellIter_009ACED6 &operator++();   // 0x009A8FEC
		bool operator==(const CellIter_009ACED6 &o) const   // 0x009A7577
		{
			if (cell == 0 && o.cell == 0)
				return true;
			return row == o.row && cell == o.cell;
		}
	};
	CellIter_009ACED6 FindCol(int col);   // 0x009A9122
	CellIter_009ACED6 end() { return CellIter_009ACED6(this, rows.end(), 0); }
	bool RemoveCell(int col, int row, T *out);            // 0x009AB6B4
	bool InsertCell(int col, int row, T *value, T *old);  // 0x009AC157

	RowMap_009ACED6 rows;
	int cellCount;
	int rowMin, rowMax, colMin, colMax;
};

// selected cell positions (STLport list<pair<long, long> >)
struct cCellPos_009ACED6
{
	int32_t first;
	int32_t second;
};
typedef std::list<cCellPos_009ACED6> cCellPosList_009ACED6;

class cGZWinGrid_009ACED6
{
public:
	virtual void vfn_0x0_009ACED6();
	virtual void vfn_0x4_009ACED6();
	virtual void vfn_0x8_009ACED6();
	virtual void vfn_0xc_009ACED6();
	virtual void vfn_0x10_009ACED6();
	virtual void vfn_0x14_009ACED6();
	virtual void vfn_0x18_009ACED6();
	virtual void vfn_0x1c_009ACED6();
	virtual void vfn_0x20_009ACED6();
	virtual void vfn_0x24_009ACED6();
	virtual void vfn_0x28_009ACED6();
	virtual void vfn_0x2c_009ACED6();
	virtual void vfn_0x30_009ACED6();
	virtual void vfn_0x34_009ACED6();
	virtual void vfn_0x38_009ACED6();
	virtual void vfn_0x3c_009ACED6();
	virtual void vfn_0x40_009ACED6();
	virtual void vfn_0x44_009ACED6();
	virtual void vfn_0x48_009ACED6();
	virtual void vfn_0x4c_009ACED6();
	virtual void vfn_0x50_009ACED6();
	virtual void vfn_0x54_009ACED6();
	virtual void vfn_0x58_009ACED6();
	virtual void vfn_0x5c_009ACED6();
	virtual void vfn_0x60_009ACED6();
	virtual void vfn_0x64_009ACED6();
	virtual void vfn_0x68_009ACED6();
	virtual void vfn_0x6c_009ACED6();
	virtual void vfn_0x70_009ACED6();
	virtual void vfn_0x74_009ACED6();
	virtual void vfn_0x78_009ACED6();
	virtual void vfn_0x7c_009ACED6();
	virtual void vfn_0x80_009ACED6();
	virtual void vfn_0x84_009ACED6();
	virtual void vfn_0x88_009ACED6();
	virtual void vfn_0x8c_009ACED6();
	virtual void vfn_0x90_009ACED6();
	virtual void vfn_0x94_009ACED6();
	virtual void vfn_0x98_009ACED6();
	virtual void vfn_0x9c_009ACED6();
	virtual void vfn_0xa0_009ACED6();
	virtual void vfn_0xa4_009ACED6();
	virtual void vfn_0xa8_009ACED6();
	virtual void vfn_0xac_009ACED6();
	virtual void vfn_0xb0_009ACED6();
	virtual void vfn_0xb4_009ACED6();
	virtual void vfn_0xb8_009ACED6();
	virtual void vfn_0xbc_009ACED6();
	virtual void vfn_0xc0_009ACED6();
	virtual void vfn_0xc4_009ACED6();
	virtual void GetCellUsedRange_009ACED6(cGridRect_009ACED6 *rect);   // +0xC8

	void SortColumn(int32_t column, int32_t ascending, bool allSelected, tCellCompare compare);
	void UpdateRows_009ACED6(int32_t first, int32_t count, int32_t flag);   // 0x009ACC5A
	void Redraw_009ACED6();                                                  // 0x009A5FAA

	uint8_t pad_0x4[0xe0];
	bool dirty;                   // +0xE4
	uint8_t pad_0xe5[0x194 - 0xe5];
	cCellPosList_009ACED6 selection;       // +0x194
	uint8_t pad_0x198[0x1e4 - 0x198];
	cRZSparseMatrix_009ACED6<cGridCell_009ACED6 *> cells_009ACED6;   // +0x1E4
};

#pragma code_seg(".text$009ACED6")
void cGZWinGrid_009ACED6::SortColumn(int32_t column, int32_t ascending, bool allSelected, tCellCompare compare)
{
	std::vector<uint32_t> keys;
	std::vector<cGridCell_009ACED6 *> sorted;
	cCellPosList_009ACED6 newSelection;
	cGridRect_009ACED6 range;
	cGridRect_009ACED6 visible;
	GetCellUsedRange_009ACED6(&range);
	if (!compare)
		compare = DefaultCellCompare_009ACED6;

	{
		cRZSparseMatrix_009ACED6<cGridCell_009ACED6 *>::CellIter_009ACED6 it = cells_009ACED6.FindCol(column);
		cRZSparseMatrix_009ACED6<cGridCell_009ACED6 *>::CellIter_009ACED6 end = cells_009ACED6.end();
		for (; !(it == end); ++it)
		{
			cGridCell_009ACED6 *cell = it.cell->value;
			if (cell)
			{
				keys.push_back(cell->row);
				sorted.push_back(cell);
			}
		}
	}
	SortCellKeys_009ACED6(keys.begin(), keys.end(), cCellSortCompare_009ACED6(compare, &sorted, !ascending));

	int32_t first, count;
	if (allSelected)
	{
		first = range.left;
		count = range.right - range.left + 1;
	}
	else
	{
		first = column;
		count = 1;
	}
	for (int32_t current = first, stop = first + count; current < stop; current++)
	{
		std::vector<cGridCell_009ACED6 *> columnCells;
		cRZSparseMatrix_009ACED6<cGridCell_009ACED6 *>::CellIter_009ACED6 it = cells_009ACED6.FindCol(current);
		cRZSparseMatrix_009ACED6<cGridCell_009ACED6 *>::CellIter_009ACED6 end = cells_009ACED6.end();
		for (; !(it == end); ++it)
		{
			cGridCell_009ACED6 *cell = it.cell->value;
			if (cell)
				columnCells.push_back(cell);
		}
		for (uint32_t i = 0; i < columnCells.size(); i++)
			cells_009ACED6.RemoveCell(columnCells[i]->column, columnCells[i]->row, 0);
		uint32_t nextKey = keys.size();
		for (uint32_t i = 0; i < columnCells.size(); i++)
		{
			cGridCell_009ACED6 *cell = columnCells[i];
			uint32_t oldRow = cell->row;
			uint32_t k;
			for (k = 0; k < keys.size(); k++)
			{
				if (oldRow == keys[k])
				{
					cell->row = k;
					break;
				}
			}
			if (k == keys.size())
				columnCells[i]->row = nextKey++;
			cells_009ACED6.InsertCell(columnCells[i]->column, columnCells[i]->row, &columnCells[i], 0);
		}
	}

	uint32_t nextKey = keys.size();
	cCellPosList_009ACED6::iterator node = selection.begin();
	cCellPosList_009ACED6::iterator last = selection.end();
	for (; node != last; ++node)
	{
		const cCellPos_009ACED6 &pos = *node;
		if (pos.first != column && !allSelected)
			newSelection.push_back(pos);
		else
		{
			cCellPos_009ACED6 moved;
			moved.first = pos.first;
			uint32_t *found = FindKey_009ACED6(keys.begin(), keys.end(), pos.second);
			if (found == keys.end())
				moved.second = nextKey++;
			else
				moved.second = found - keys.begin();
			newSelection.insert(newSelection.end(), moved);
		}
	}
	selection = newSelection;
	GetCellUsedRange_009ACED6(&visible);
	range.Intersect(&range, &visible);
	UpdateRows_009ACED6(range.top, range.bottom - range.top + 1, -1);
	dirty = true;
	Redraw_009ACED6();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
