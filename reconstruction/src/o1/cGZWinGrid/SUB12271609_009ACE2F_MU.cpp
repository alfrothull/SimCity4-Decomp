// flags: o1
#include <map>
#include "gzcom.h"

// (a row_009ACE2F/column/cell format: the font first; 0x24 bytes)
struct cGridFormatBase_009ACE2F
{
	cIGZUnknown *font;
	int32_t colors[6];
	uint8_t wrap; bool f1D; uint8_t f1E, f1F;
	int32_t f20;
};
// the fixed-size block pool the grid allocates its cells from
struct cGridPool_009ACE2F
{
	void *Allocate();   // 0x005A6290
};
extern cGridPool_009ACE2F gGridCellPool_009ACE2F;     // 0x00B17C0C
inline void *operator new(unsigned int, cGridPool_009ACE2F &pool) { return pool.Allocate(); }
inline void operator delete(void *, cGridPool_009ACE2F &) {}

struct cGridCellEntry_009ACE2F
{
	cGridCellEntry_009ACE2F() : type(0), a(0), b(0), value(0), format(0), extra(0), c(0) {}
	int32_t type;
	int32_t a, b;
	uint32_t value;
	cGridFormatBase_009ACE2F *format;    // +0x10
	void *extra;
	int32_t c;
};

// cRZSparseMatrix_009ACE2F<T>, declarations and bodies as in the integrated RZSparseMatrix.cpp. The body of InsertCell has to be
// visible here (it receives the address of newCell); with declarations only the function differs, 0.015
template<class T> class cRZSparseMatrix_009ACE2F
{
public:
	struct Cell_009ACE2F { int col; T value; };
	struct Row_009ACE2F
	{
		Row_009ACE2F(int r) : row_009ACE2F(r) {}
		int row_009ACE2F;
		std::map<int, Cell_009ACE2F> cols;
		bool GetCell(int col, Cell_009ACE2F **out);
	};
	typedef std::map<int, Row_009ACE2F> RowMap_009ACE2F;

	bool GetMatrixRow(int row_009ACE2F, Row_009ACE2F **out);
	bool GetCellPtr(int col, int row_009ACE2F, T **out);           // 0x009A9BD7
	bool InsertCell(int col, int row_009ACE2F, T *value, T *old);  // 0x009AC157

	RowMap_009ACE2F rows;
	static __forceinline std::pair<const int, Row_009ACE2F> MakeRow_009ACE2F(int row_009ACE2F)
	{
		Row_009ACE2F r(row_009ACE2F);
		return std::pair<const int, Row_009ACE2F>(row_009ACE2F, r);
	}
	int cellCount;
	int rowMin, rowMax, colMin, colMax;
	int field_0x20;                       // (the instances in the grid are 0x24 bytes apart)
};

template<class T> bool cRZSparseMatrix_009ACE2F<T>::Row_009ACE2F::GetCell(int col, Cell_009ACE2F **out)
{
	typename std::map<int, Cell_009ACE2F>::iterator it = cols.find(col);
	if (it != cols.end())
	{
		*out = &it->second;
		return true;
	}
	return false;
}
template<class T> bool cRZSparseMatrix_009ACE2F<T>::GetMatrixRow(int row_009ACE2F, Row_009ACE2F **out)
{
	typename RowMap_009ACE2F::iterator it = rows.find(row_009ACE2F);
	if (it != rows.end())
	{
		*out = &it->second;
		return true;
	}
	return false;
}
template<class T> bool cRZSparseMatrix_009ACE2F<T>::GetCellPtr(int col, int row_009ACE2F, T **out)
{
	Row_009ACE2F *r;
	if (GetMatrixRow(row_009ACE2F, &r))
	{
		Cell_009ACE2F *c;
		if (r->GetCell(col, &c))
		{
			if (out)
				*out = &c->value;
			return true;
		}
	}
	return false;
}

template<class T> bool cRZSparseMatrix_009ACE2F<T>::InsertCell(int col, int row_009ACE2F, T *value, T *old)
{
	if (row_009ACE2F < rowMin || col < colMin || row_009ACE2F > rowMax || col > colMax)
		return false;
	typename RowMap_009ACE2F::iterator it = rows.find(row_009ACE2F);
	if (it != rows.end())
	{
		std::map<int, Cell_009ACE2F> &cs = it->second.cols;
		typename std::map<int, Cell_009ACE2F>::iterator c = cs.find(col);
		if (c != cs.end())
		{
			if (old)
				*old = c->second.value;
			c->second.value = *value;
		}
		else
		{
			Cell_009ACE2F cell;
			cell.col = col;
			cell.value = *value;
			cs.insert(std::pair<const int, Cell_009ACE2F>(col, cell));
			++cellCount;
		}
	}
	else
	{
		std::pair<const int, Row_009ACE2F> rp = MakeRow_009ACE2F(row_009ACE2F);
		std::pair<typename RowMap_009ACE2F::iterator, bool> res = rows.insert(rp);
		Cell_009ACE2F cell;
		cell.col = col;
		cell.value = *value;
		res.first->second.cols.insert(std::pair<const int, Cell_009ACE2F>(col, cell));
		++cellCount;
	}
	return true;
}

class cGZWinGrid_009ACE2F
{
public:
	virtual void vfn_0x00_009ACE2F();
	virtual void vfn_0x04_009ACE2F();
	virtual void vfn_0x08_009ACE2F();
	virtual void vfn_0x0c_009ACE2F();
	virtual void vfn_0x10_009ACE2F();
	virtual void vfn_0x14_009ACE2F();
	virtual void vfn_0x18_009ACE2F();
	virtual void vfn_0x1c_009ACE2F();
	virtual void vfn_0x20_009ACE2F();
	virtual void vfn_0x24_009ACE2F();
	virtual void vfn_0x28_009ACE2F();
	virtual void vfn_0x2c_009ACE2F();
	virtual void vfn_0x30_009ACE2F();
	virtual void vfn_0x34_009ACE2F();
	virtual void vfn_0x38_009ACE2F();
	virtual void vfn_0x3c_009ACE2F();
	virtual void vfn_0x40_009ACE2F();
	virtual void vfn_0x44_009ACE2F();
	virtual void vfn_0x48_009ACE2F();
	virtual void vfn_0x4c_009ACE2F();
	virtual void vfn_0x50_009ACE2F();
	virtual void vfn_0x54_009ACE2F();
	virtual void vfn_0x58_009ACE2F();
	virtual void vfn_0x5c_009ACE2F();
	virtual void vfn_0x60_009ACE2F();
	virtual void vfn_0x64_009ACE2F();
	virtual void vfn_0x68_009ACE2F();
	virtual void vfn_0x6c_009ACE2F();
	virtual void vfn_0x70_009ACE2F();
	virtual void vfn_0x74_009ACE2F();
	virtual void vfn_0x78_009ACE2F();
	virtual void vfn_0x7c_009ACE2F();
	virtual void vfn_0x80_009ACE2F();
	virtual void vfn_0x84_009ACE2F();
	virtual void vfn_0x88_009ACE2F();
	virtual void vfn_0x8c_009ACE2F();
	virtual void vfn_0x90_009ACE2F();
	virtual void vfn_0x94_009ACE2F();
	virtual void vfn_0x98_009ACE2F();
	virtual void vfn_0x9c_009ACE2F();
	virtual void vfn_0xa0_009ACE2F();
	virtual void vfn_0xa4_009ACE2F();
	virtual void vfn_0xa8_009ACE2F();
	virtual void vfn_0xac_009ACE2F();
	virtual void vfn_0xb0_009ACE2F();
	virtual void vfn_0xb4_009ACE2F();
	virtual void vfn_0xb8_009ACE2F();
	virtual void vfn_0xbc_009ACE2F();
	virtual void vfn_0xc0_009ACE2F();
	virtual void vfn_0xc4_009ACE2F();
	virtual void vfn_0xc8_009ACE2F();
	virtual void vfn_0xcc_009ACE2F();
	virtual void vfn_0xd0_009ACE2F();
	virtual void vfn_0xd4_009ACE2F();
	virtual bool IsCellWithinBounds_009ACE2F(int32_t column, int32_t row_009ACE2F);   // +0xd8

	bool SetCellExtraData(int32_t column, int32_t row_009ACE2F, void *extra);

	char pad_0x4[0x188 - 0x4];
	int32_t extraKind;                // +0x188, as in the integrated grid files
	char pad_0x18c[0x19c - 0x18c];
	cRZSparseMatrix_009ACE2F<cGridFormatBase_009ACE2F *> rowFormats;        // +0x19c
	cRZSparseMatrix_009ACE2F<cGridFormatBase_009ACE2F *> columnFormats;     // +0x1c0
	cRZSparseMatrix_009ACE2F<cGridCellEntry_009ACE2F *> cells;               // +0x1e4
};

#pragma code_seg(".text$009ACE2F")
bool cGZWinGrid_009ACE2F::SetCellExtraData(int32_t column, int32_t row_009ACE2F, void *extra)
{
	extraKind = 1;
	if (IsCellWithinBounds_009ACE2F(column, row_009ACE2F))
	{
		cGridCellEntry_009ACE2F **slot;
		if (cells.GetCellPtr(column, row_009ACE2F, &slot))
		{
			if (*slot)
			{
				(*slot)->extra = extra;
				return true;
			}
		}
		else
		{
			if (extra)
			{
				cGridCellEntry_009ACE2F *newCell = new (gGridCellPool_009ACE2F) cGridCellEntry_009ACE2F;
				newCell->extra = extra;
				cells.InsertCell(column, row_009ACE2F, &newCell, 0);
			}
			return true;
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
