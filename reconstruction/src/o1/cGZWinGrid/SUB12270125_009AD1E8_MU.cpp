// flags: o1
// cGZWinGrid_009AD1E8::SortRow (Mac name): sorts the columns by the cells of one row. The new column order is applied
// to that row or to all used rows, and the selected cells move along with their columns.
#include <map>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"

// As integrated RZSparseMatrix.cpp, reduced to what is used here: a map from row to a row record, each holding a
// map from column to a cell record. The bodies of the row iterator members are visible to the callers.
template<class T> class cRZSparseMatrix_009AD1E8
{
public:
	struct Cell_009AD1E8 { int col; T value; };
	struct Row_009AD1E8
	{
		Row_009AD1E8(int r) : row(r) {}
		int row;
		std::map<int, Cell_009AD1E8> cols;
	};
	typedef std::map<int, Row_009AD1E8> RowMap_009AD1E8;
	struct RowIter_009AD1E8
	{
		cRZSparseMatrix_009AD1E8 *m;
		Row_009AD1E8 *row;
		typename std::map<int, Cell_009AD1E8>::iterator col;
		bool operator==(const RowIter_009AD1E8 &o) const   // 0x009A75A3 (not byte-verified)
		{
			if (row == 0 && o.row == 0)
				return true;
			return row == o.row && col == o.col;
		}
	};
	bool GetMatrixRow_009AD1E8(int row, Row_009AD1E8 **out);               // 0x009A94A6
	RowIter_009AD1E8 row_begin(int row);                          // 0x009A9A09
	RowIter_009AD1E8 row_end(int row);                            // 0x009A9A4C
	bool RemoveCell(int col, int row, T *out);           // 0x009AB6B4
	bool InsertCell(int col, int row, T *value, T *old); // 0x009AC157

	RowMap_009AD1E8 rows;
	int cellCount;
	int rowMin, rowMax, colMin, colMax;
};

template<class T> typename cRZSparseMatrix_009AD1E8<T>::RowIter_009AD1E8 cRZSparseMatrix_009AD1E8<T>::row_begin(int row)   // 0x009A9A09 (not byte-verified)
{
	Row_009AD1E8 *r = 0;
	if (GetMatrixRow_009AD1E8(row, &r))
	{
		RowIter_009AD1E8 it;
		it.m = this;
		it.row = r;
		it.col = r->cols.begin();
		return it;
	}
	RowIter_009AD1E8 it;
	it.m = this;
	it.row = 0;
	it.col = typename std::map<int, Cell_009AD1E8>::iterator();
	return it;
}
template<class T> typename cRZSparseMatrix_009AD1E8<T>::RowIter_009AD1E8 cRZSparseMatrix_009AD1E8<T>::row_end(int row)   // 0x009A9A4C (not byte-verified)
{
	Row_009AD1E8 *r = 0;
	if (GetMatrixRow_009AD1E8(row, &r))
	{
		RowIter_009AD1E8 it;
		it.m = this;
		it.row = r;
		it.col = r->cols.end();
		return it;
	}
	RowIter_009AD1E8 it;
	it.m = this;
	it.row = 0;
	it.col = typename std::map<int, Cell_009AD1E8>::iterator();
	return it;
}

struct cGridCellEntry_009AD1E8
{
	int32_t type;
	int32_t col, row;
	cIGZUnknown *value;
	int32_t field_0x10;
	cIGZUnknown *extra;
	uint32_t flags;
};
typedef int (*tCellCompare)(const cGridCellEntry_009AD1E8 *, const cGridCellEntry_009AD1E8 *);
int CompareCells_009AD1E8(const cGridCellEntry_009AD1E8 *a, const cGridCellEntry_009AD1E8 *b);   // 0x009A6E59

// Compares two indexes by the cells they stand for (integrated GZWinGridSort.cpp has its instantiations).
struct SortCmp_009AD1E8
{
	SortCmp_009AD1E8(tCellCompare f, std::vector<cGridCellEntry_009AD1E8 *> *cells, bool ascending) : fn_009AD1E8(f), items(cells), forward(ascending) {}
	tCellCompare fn_009AD1E8;
	std::vector<cGridCellEntry_009AD1E8 *> *items;
	bool forward;
	bool operator()(const int &a, const int &b) const;   // 0x009A8888
};

struct cGridRect_009AD1E8
{
	cGridRect_009AD1E8() : left(0), top(0), right(0), bottom(0) {}
	bool Intersect(const cGridRect_009AD1E8 &a, const cGridRect_009AD1E8 &b);   // 0x005DC980
	int32_t left, top, right, bottom;
};
struct cGridPos_009AD1E8
{
	int32_t col, row;
};

class cIGZWinGrid_009AD1E8 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_009AD1E8();
	virtual void vfn_0x10_009AD1E8();
	virtual void vfn_0x14_009AD1E8();
	virtual void vfn_0x18_009AD1E8();
	virtual void vfn_0x1c_009AD1E8();
	virtual void vfn_0x20_009AD1E8();
	virtual void vfn_0x24_009AD1E8();
	virtual void vfn_0x28_009AD1E8();
	virtual void vfn_0x2c_009AD1E8();
	virtual void vfn_0x30_009AD1E8();
	virtual void vfn_0x34_009AD1E8();
	virtual void vfn_0x38_009AD1E8();
	virtual void vfn_0x3c_009AD1E8();
	virtual void vfn_0x40_009AD1E8();
	virtual void vfn_0x44_009AD1E8();
	virtual void vfn_0x48_009AD1E8();
	virtual void vfn_0x4c_009AD1E8();
	virtual void vfn_0x50_009AD1E8();
	virtual void vfn_0x54_009AD1E8();
	virtual void vfn_0x58_009AD1E8();
	virtual void vfn_0x5c_009AD1E8();
	virtual void vfn_0x60_009AD1E8();
	virtual void vfn_0x64_009AD1E8();
	virtual void vfn_0x68_009AD1E8();
	virtual void vfn_0x6c_009AD1E8();
	virtual void vfn_0x70_009AD1E8();
	virtual void vfn_0x74_009AD1E8();
	virtual void vfn_0x78_009AD1E8();
	virtual void vfn_0x7c_009AD1E8();
	virtual void vfn_0x80_009AD1E8();
	virtual void vfn_0x84_009AD1E8();
	virtual void vfn_0x88_009AD1E8();
	virtual void vfn_0x8c_009AD1E8();
	virtual void vfn_0x90_009AD1E8();
	virtual void vfn_0x94_009AD1E8();
	virtual void vfn_0x98_009AD1E8();
	virtual void vfn_0x9c_009AD1E8();
	virtual void vfn_0xa0_009AD1E8();
	virtual void vfn_0xa4_009AD1E8();
	virtual void vfn_0xa8_009AD1E8();
	virtual void vfn_0xac_009AD1E8();
	virtual void vfn_0xb0_009AD1E8();
	virtual void vfn_0xb4_009AD1E8();
	virtual void vfn_0xb8_009AD1E8();
	virtual void vfn_0xbc_009AD1E8();
	virtual void vfn_0xc0_009AD1E8();
	virtual void vfn_0xc4_009AD1E8();
	virtual bool GetCellUsedRange_009AD1E8(cGridRect_009AD1E8 *cells);   // 0xc8
	virtual void vfn_0xcc_009AD1E8();
	virtual void vfn_0xd0_009AD1E8();
	virtual void vfn_0xd4_009AD1E8();
	virtual void vfn_0xd8_009AD1E8();
	virtual void vfn_0xdc_009AD1E8();
	virtual void vfn_0xe0_009AD1E8();
	virtual void vfn_0xe4_009AD1E8();
	virtual void vfn_0xe8_009AD1E8();
	virtual void vfn_0xec_009AD1E8();
	virtual void vfn_0xf0_009AD1E8();
	virtual void vfn_0xf4_009AD1E8();
	virtual void vfn_0xf8_009AD1E8();
	virtual void vfn_0xfc_009AD1E8();
	virtual void vfn_0x100_009AD1E8();
	virtual void vfn_0x104_009AD1E8();
	virtual void vfn_0x108_009AD1E8();
	virtual void vfn_0x10c_009AD1E8();
	virtual void vfn_0x110_009AD1E8();
	virtual void vfn_0x114_009AD1E8();
	virtual void vfn_0x118_009AD1E8();
	virtual void vfn_0x11c_009AD1E8();
	virtual void vfn_0x120_009AD1E8();
	virtual void vfn_0x124_009AD1E8();
	virtual void vfn_0x128_009AD1E8();
	virtual void vfn_0x12c_009AD1E8();
	virtual void vfn_0x130_009AD1E8();
	virtual void vfn_0x134_009AD1E8();
	virtual void vfn_0x138_009AD1E8();
	virtual void vfn_0x13c_009AD1E8();
	virtual void vfn_0x140_009AD1E8();
	virtual void vfn_0x144_009AD1E8();
	virtual void vfn_0x148_009AD1E8();
	virtual void vfn_0x14c_009AD1E8();
	virtual void vfn_0x150_009AD1E8();
	virtual void vfn_0x154_009AD1E8();
	virtual void vfn_0x158_009AD1E8();
	virtual void vfn_0x15c_009AD1E8();
	virtual void vfn_0x160_009AD1E8();
	virtual void vfn_0x164_009AD1E8();
	virtual void vfn_0x168_009AD1E8();
	virtual void vfn_0x16c_009AD1E8();
	virtual void vfn_0x170_009AD1E8();
	virtual void vfn_0x174_009AD1E8();
	virtual void vfn_0x178_009AD1E8();
	virtual void vfn_0x17c_009AD1E8();
	virtual void vfn_0x180_009AD1E8();
	virtual void vfn_0x184_009AD1E8();
	virtual void vfn_0x188_009AD1E8();
	virtual void vfn_0x18c_009AD1E8();
	virtual void vfn_0x190_009AD1E8();
	virtual void vfn_0x194_009AD1E8();
	virtual void vfn_0x198_009AD1E8();
	virtual void vfn_0x19c_009AD1E8();
	virtual void vfn_0x1a0_009AD1E8();
	virtual void vfn_0x1a4_009AD1E8();
	virtual void vfn_0x1a8_009AD1E8();
	virtual void vfn_0x1ac_009AD1E8();
	virtual void vfn_0x1b0_009AD1E8();
	virtual void vfn_0x1b4_009AD1E8();
	virtual void vfn_0x1b8_009AD1E8();
	virtual void vfn_0x1bc_009AD1E8();
	virtual void vfn_0x1c0_009AD1E8();
	virtual void vfn_0x1c4_009AD1E8();
	virtual void vfn_0x1c8_009AD1E8();
	virtual void vfn_0x1cc_009AD1E8();
	virtual void vfn_0x1d0_009AD1E8();
	virtual void vfn_0x1d4_009AD1E8();
	virtual void vfn_0x1d8_009AD1E8();
	virtual void vfn_0x1dc_009AD1E8();
	virtual void vfn_0x1e0_009AD1E8();
	virtual void vfn_0x1e4_009AD1E8();
	virtual void vfn_0x1e8_009AD1E8();
	virtual void vfn_0x1ec_009AD1E8();
	virtual void vfn_0x1f0_009AD1E8();
	virtual void vfn_0x1f4_009AD1E8();
	virtual void vfn_0x1f8_009AD1E8();
	virtual void vfn_0x1fc_009AD1E8();
	virtual void vfn_0x200_009AD1E8();
	virtual void vfn_0x204_009AD1E8();
	virtual void vfn_0x208_009AD1E8();
	virtual void vfn_0x20c_009AD1E8();
	virtual void SortRow(int32_t row, int32_t descending, bool allRows, tCellCompare compare);   // 0x210
};
class cGZWinGrid_009AD1E8 : public cIGZWinGrid_009AD1E8
{
public:
	virtual void SortRow(int32_t row, int32_t descending, bool allRows, tCellCompare compare);
	void Method9ACC5A_009AD1E8(int32_t firstRow, int32_t count, int32_t height);   // 0x009ACC5A
	void RequestRedraw_009AD1E8();   // 0x009A5FAA

	uint8_t pad_0x4[0xe4 - 4];
	bool layoutDirty;                              // +0xE4
	uint8_t pad_0xe5[0x194 - 0xe5];
	std::list<cGridPos_009AD1E8> selection;                 // +0x194
	uint8_t pad_0x198[0x1e4 - 0x198];
	cRZSparseMatrix_009AD1E8<cGridCellEntry_009AD1E8 *> cells;       // +0x1E4
};

#pragma code_seg(".text$009AD1E8")
void cGZWinGrid_009AD1E8::SortRow(int32_t row, int32_t descending, bool allRows, tCellCompare compare)
{
	std::vector<int> columns;
	std::vector<cGridCellEntry_009AD1E8 *> rowCells;
	std::list<cGridPos_009AD1E8> newSelection;
	cGridRect_009AD1E8 used;
	cGridRect_009AD1E8 visible;
	GetCellUsedRange_009AD1E8(&used);
	if (!compare)
		compare = CompareCells_009AD1E8;

	{
		cRZSparseMatrix_009AD1E8<cGridCellEntry_009AD1E8 *>::RowIter_009AD1E8 it = cells.row_begin(row);
		cRZSparseMatrix_009AD1E8<cGridCellEntry_009AD1E8 *>::RowIter_009AD1E8 end = cells.row_end(row);
		for (; !(it == end); ++it.col)
		{
			cGridCellEntry_009AD1E8 *entry = it.col->second.value;
			if (entry)
			{
				columns.push_back(entry->col);
				rowCells.push_back(entry);
			}
		}
	}
	std::stable_sort(columns.begin(), columns.end(), SortCmp_009AD1E8(compare, &rowCells, descending == 0));

	int32_t firstRow, rowCount;
	if (allRows)
	{
		firstRow = used.top;
		rowCount = used.bottom - used.top + 1;
	}
	else
	{
		firstRow = row;
		rowCount = 1;
	}
	for (int32_t r = firstRow, last = firstRow + rowCount; r < last; r++)
	{
		std::vector<cGridCellEntry_009AD1E8 *> moved;
		cRZSparseMatrix_009AD1E8<cGridCellEntry_009AD1E8 *>::RowIter_009AD1E8 it = cells.row_begin(r);
		cRZSparseMatrix_009AD1E8<cGridCellEntry_009AD1E8 *>::RowIter_009AD1E8 end = cells.row_end(r);
		for (; !(it == end); ++it.col)
		{
			cGridCellEntry_009AD1E8 *entry = it.col->second.value;
			if (entry)
				moved.push_back(entry);
		}
		for (uint32_t i = 0; i < moved.size(); i++)
			cells.RemoveCell(moved[i]->col, moved[i]->row, 0);
		uint32_t nextColumn = columns.size();
		for (uint32_t j = 0; j < moved.size(); j++)
		{
			int32_t column = moved[j]->col;   // (read once, ahead of the test of the search loop, 0x9AD3AD)
			uint32_t k;
			for (k = 0; k < columns.size(); k++)
			{
				if (column == columns[k])
				{
					moved[j]->col = k;
					break;
				}
			}
			if (k == columns.size())
				moved[j]->col = nextColumn++;
			cells.InsertCell(moved[j]->col, moved[j]->row, &moved[j], 0);
		}
	}

	uint32_t nextColumn = columns.size();
	// (the list's end is read once, before its first node, and kept through the calls: 0x9AD428)
	for (std::list<cGridPos_009AD1E8>::iterator it = selection.begin(), last = selection.end(); it != last; ++it)
	{
		const cGridPos_009AD1E8 &cell = *it;
		if (cell.row != row && !allRows)
			newSelection.push_back(cell);
		else
		{
			cGridPos_009AD1E8 pos;
			pos.row = cell.row;
			std::vector<int>::iterator found = std::find(columns.begin(), columns.end(), cell.row);
			if (found == columns.end())
				pos.col = nextColumn++;
			else
				pos.col = found - columns.begin();
			newSelection.insert(newSelection.end(), pos);
		}
	}
	selection = newSelection;
	GetCellUsedRange_009AD1E8(&visible);
	used.Intersect(used, visible);
	Method9ACC5A_009AD1E8(used.top, used.bottom - used.top + 1, -1);
	layoutDirty = true;
	RequestRedraw_009AD1E8();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
