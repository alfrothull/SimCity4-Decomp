// flags: o1
#include <map>
#include "gzcom.h"

// (a row_009AC866/column/cell format: the font first; 0x24 bytes)
struct cGridFormatBase_009AC866
{
	cGridFormatBase_009AC866();   // 0x009A5BF2
	cIGZUnknown *font;
	int32_t colors[6];
	uint8_t wrap; bool f1D; uint8_t f1E, f1F;
	int32_t f20;
};
// the fixed-size block pools the grid allocates its cells and formats from
struct cGridPool_009AC866
{
	void *Allocate();   // 0x005A6290
};
extern cGridPool_009AC866 gGridCellPool_009AC866;     // 0x00B17C0C
extern cGridPool_009AC866 gGridFormatPool_009AC866;   // 0x00B17BEC
inline void *operator new(unsigned int, cGridPool_009AC866 &pool) { return pool.Allocate(); }
inline void operator delete(void *, cGridPool_009AC866 &) {}

struct cGridCellEntry_009AC866
{
	cGridCellEntry_009AC866() : type(0), a(0), b(0), value(0), format(0), extra(0), c(0) {}
	int32_t type;
	int32_t a, b;
	uint32_t value;
	cGridFormatBase_009AC866 *format;    // +0x10
	cIGZUnknown *extra;
	int32_t c;
};

// cRZSparseMatrix_009AC866<T>, declarations and bodies as in the integrated RZSparseMatrix.cpp; GetCellPtr and InsertCell are both visible here:
// they receive the addresses of the two pointer locals
template<class T> class cRZSparseMatrix_009AC866
{
public:
	struct Cell_009AC866 { int col; T value; };
	struct Row_009AC866
	{
		Row_009AC866(int r) : row_009AC866(r) {}
		int row_009AC866;
		std::map<int, Cell_009AC866> cols;
		bool GetCell(int col, Cell_009AC866 **out);
	};
	typedef std::map<int, Row_009AC866> RowMap_009AC866;

	bool GetMatrixRow(int row_009AC866, Row_009AC866 **out);
	bool GetCellPtr(int col, int row_009AC866, T **out);           // 0x009A9BD7
	bool InsertCell(int col, int row_009AC866, T *value, T *old);  // 0x009AC157

	RowMap_009AC866 rows;
	int cellCount;
	int rowMin, rowMax, colMin, colMax;
	int field_0x20;                       // (the instances in the grid are 0x24 bytes apart)
};

template<class T> bool cRZSparseMatrix_009AC866<T>::Row_009AC866::GetCell(int col, Cell_009AC866 **out)
{
	typename std::map<int, Cell_009AC866>::iterator it = cols.find(col);
	if (it != cols.end())
	{
		*out = &it->second;
		return true;
	}
	return false;
}
template<class T> bool cRZSparseMatrix_009AC866<T>::GetMatrixRow(int row_009AC866, Row_009AC866 **out)
{
	typename RowMap_009AC866::iterator it = rows.find(row_009AC866);
	if (it != rows.end())
	{
		*out = &it->second;
		return true;
	}
	return false;
}
template<class T> bool cRZSparseMatrix_009AC866<T>::GetCellPtr(int col, int row_009AC866, T **out)
{
	Row_009AC866 *r;
	if (GetMatrixRow(row_009AC866, &r))
	{
		Cell_009AC866 *c;
		if (r->GetCell(col, &c))
		{
			if (out)
				*out = &c->value;
			return true;
		}
	}
	return false;
}

template<class T> bool cRZSparseMatrix_009AC866<T>::InsertCell(int col, int row_009AC866, T *value, T *old)
{
	if (row_009AC866 < rowMin || col < colMin || row_009AC866 > rowMax || col > colMax)
		return false;
	typename RowMap_009AC866::iterator it = rows.find(row_009AC866);
	if (it != rows.end())
	{
		std::map<int, Cell_009AC866> &cs = it->second.cols;
		typename std::map<int, Cell_009AC866>::iterator c = cs.find(col);
		if (c != cs.end())
		{
			if (old)
				*old = c->second.value;
			c->second.value = *value;
		}
		else
		{
			Cell_009AC866 cell;
			cell.col = col;
			cell.value = *value;
			cs.insert(std::pair<const int, Cell_009AC866>(col, cell));
			++cellCount;
		}
	}
	else
	{
		std::pair<const int, Row_009AC866> rp = std::pair<const int, Row_009AC866>(row_009AC866, Row_009AC866(row_009AC866));
		std::pair<typename RowMap_009AC866::iterator, bool> res = rows.insert(rp);
		Cell_009AC866 cell;
		cell.col = col;
		cell.value = *value;
		res.first->second.cols.insert(std::pair<const int, Cell_009AC866>(col, cell));
		++cellCount;
	}
	return true;
}

class cGZWinGrid_009AC866
{
public:
	virtual void vfn_0x00_009AC866();
	virtual void vfn_0x04_009AC866();
	virtual void vfn_0x08_009AC866();
	virtual void vfn_0x0c_009AC866();
	virtual void vfn_0x10_009AC866();
	virtual void vfn_0x14_009AC866();
	virtual void vfn_0x18_009AC866();
	virtual void vfn_0x1c_009AC866();
	virtual void vfn_0x20_009AC866();
	virtual void vfn_0x24_009AC866();
	virtual void vfn_0x28_009AC866();
	virtual void vfn_0x2c_009AC866();
	virtual void vfn_0x30_009AC866();
	virtual void vfn_0x34_009AC866();
	virtual void vfn_0x38_009AC866();
	virtual void vfn_0x3c_009AC866();
	virtual void vfn_0x40_009AC866();
	virtual void vfn_0x44_009AC866();
	virtual void vfn_0x48_009AC866();
	virtual void vfn_0x4c_009AC866();
	virtual void vfn_0x50_009AC866();
	virtual void vfn_0x54_009AC866();
	virtual void vfn_0x58_009AC866();
	virtual void vfn_0x5c_009AC866();
	virtual void vfn_0x60_009AC866();
	virtual void vfn_0x64_009AC866();
	virtual void vfn_0x68_009AC866();
	virtual void vfn_0x6c_009AC866();
	virtual void vfn_0x70_009AC866();
	virtual void vfn_0x74_009AC866();
	virtual void vfn_0x78_009AC866();
	virtual void vfn_0x7c_009AC866();
	virtual void vfn_0x80_009AC866();
	virtual void vfn_0x84_009AC866();
	virtual void vfn_0x88_009AC866();
	virtual void vfn_0x8c_009AC866();
	virtual void vfn_0x90_009AC866();
	virtual void vfn_0x94_009AC866();
	virtual void vfn_0x98_009AC866();
	virtual void vfn_0x9c_009AC866();
	virtual void vfn_0xa0_009AC866();
	virtual void vfn_0xa4_009AC866();
	virtual void vfn_0xa8_009AC866();
	virtual void vfn_0xac_009AC866();
	virtual void vfn_0xb0_009AC866();
	virtual void vfn_0xb4_009AC866();
	virtual void vfn_0xb8_009AC866();
	virtual void vfn_0xbc_009AC866();
	virtual void vfn_0xc0_009AC866();
	virtual void vfn_0xc4_009AC866();
	virtual void vfn_0xc8_009AC866();
	virtual void vfn_0xcc_009AC866();
	virtual void vfn_0xd0_009AC866();
	virtual void vfn_0xd4_009AC866();
	virtual bool IsCellWithinBounds_009AC866(int32_t column, int32_t row_009AC866);   // +0xd8

	bool SetCellColors(int32_t column, int32_t row_009AC866, int32_t index, uint32_t color);
	void RequestRedraw_009AC866();   // 0x009A5FAA

	char pad_0x4[0xe0];
	bool needsLayout;                 // +0xe4
	char pad_0xe5[0x19c - 0xe5];
	cRZSparseMatrix_009AC866<cGridFormatBase_009AC866 *> rowFormats;        // +0x19c
	cRZSparseMatrix_009AC866<cGridFormatBase_009AC866 *> columnFormats;     // +0x1c0
	cRZSparseMatrix_009AC866<cGridCellEntry_009AC866 *> cells;               // +0x1e4
	cGridFormatBase_009AC866 defaultFormat;    // +0x208
};

#pragma code_seg(".text$009AC866")
bool cGZWinGrid_009AC866::SetCellColors(int32_t column, int32_t row_009AC866, int32_t index, uint32_t color)
{
	if (IsCellWithinBounds_009AC866(column, row_009AC866))
	{
		cGridCellEntry_009AC866 **slot = 0;
		if (cells.GetCellPtr(column, row_009AC866, &slot) && slot)
		{
			if (!(*slot)->format)
				(*slot)->format = new (gGridFormatPool_009AC866) cGridFormatBase_009AC866;
			(*slot)->format->colors[index] = color;
		}
		else
		{
			cGridCellEntry_009AC866 *newCell = new (gGridCellPool_009AC866) cGridCellEntry_009AC866;
			newCell->format = new (gGridFormatPool_009AC866) cGridFormatBase_009AC866;
			newCell->format->colors[index] = color;
			cells.InsertCell(column, row_009AC866, &newCell, 0);
		}
		RequestRedraw_009AC866();
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
