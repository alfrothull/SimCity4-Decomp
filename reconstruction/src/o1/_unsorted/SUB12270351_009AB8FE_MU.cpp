// flags: o1
// cGZWinGrid_009AB8FE::ClearCellFormat: releases the font of a cell format, frees the format, and removes the cell when it has no value.
#include <map>
#include "gzcom.h"

// (a row/column/cell format: the font first; 0x24 bytes)
struct cGridFormatBase_009AB8FE
{
	__declspec(noinline) cGridFormatBase_009AB8FE();   // 0x009A5BF2
	static void operator delete(void *p);   // 0x009A5C20
	cIGZUnknown *font;
	int32_t colors[6];
	uint8_t f1C; bool f1D; uint8_t f1E, f1F;
	int32_t f20;
};
struct cGridFormat_009AB8FE : public cGridFormatBase_009AB8FE
{
	cGridFormat_009AB8FE();                                // 0x009A5C36
	cGridFormat_009AB8FE(const cGridFormatBase_009AB8FE &src);      // 0x009A5C4A
	int16_t w24, w26;
};

// the fixed-size block pools the grid allocates its cells and formats from
struct cGridPool_009AB8FE
{
	void *Allocate();   // 0x005A6290
};
extern cGridPool_009AB8FE gGridCellPool_009AB8FE;     // 0x00B17C0C
extern cGridPool_009AB8FE gGridFormatPool_009AB8FE;   // 0x00B17BEC
inline void *operator new(unsigned int, cGridPool_009AB8FE &pool) { return pool.Allocate(); }
inline void operator delete(void *, cGridPool_009AB8FE &) {}

struct cGridCellEntry_009AB8FE
{
	cGridCellEntry_009AB8FE() : type(0), a(0), b(0), value(0), format(0), extra(0), c(0) {}
	int32_t type;
	int32_t a, b;
	uint32_t value;
	cGridFormatBase_009AB8FE *format;    // +0x10
	cIGZUnknown *extra;
	int32_t c;
};

// cRZSparseMatrix_009AB8FE<T>, declarations and bodies as in the integrated RZSparseMatrix.cpp; GetCellPtr is visible here because the
// address of the out-pointer does not escape in this function (not byte-verified here)
template<class T> class cRZSparseMatrix_009AB8FE
{
public:
	struct Cell_009AB8FE { int col; T value; };
	struct Row_009AB8FE
	{
		int row;
		std::map<int, Cell_009AB8FE> cols;
		bool GetCell(int col, Cell_009AB8FE **out);
	};
	typedef std::map<int, Row_009AB8FE> RowMap_009AB8FE;

	bool GetMatrixRow(int row, Row_009AB8FE **out);
	bool GetCellPtr(int col, int row, T **out);           // 0x009A9BD7
	bool InsertCell_009AB8FE(int col, int row, T *value, T *old);  // 0x009AC157
	bool RemoveCell(int col, int row, T *old);            // 0x009AB6B4

	RowMap_009AB8FE rows;
	int cellCount;
	int rowMin, rowMax, colMin, colMax;
	int field_0x20;                       // (the instances in the grid are 0x24 bytes apart)
};

template<class T> bool cRZSparseMatrix_009AB8FE<T>::Row_009AB8FE::GetCell(int col, Cell_009AB8FE **out)
{
	typename std::map<int, Cell_009AB8FE>::iterator it = cols.find(col);
	if (it != cols.end())
	{
		*out = &it->second;
		return true;
	}
	return false;
}
template<class T> bool cRZSparseMatrix_009AB8FE<T>::GetMatrixRow(int row, Row_009AB8FE **out)
{
	typename RowMap_009AB8FE::iterator it = rows.find(row);
	if (it != rows.end())
	{
		*out = &it->second;
		return true;
	}
	return false;
}
template<class T> bool cRZSparseMatrix_009AB8FE<T>::GetCellPtr(int col, int row, T **out)
{
	Row_009AB8FE *r;
	if (GetMatrixRow(row, &r))
	{
		Cell_009AB8FE *c;
		if (r->GetCell(col, &c))
		{
			if (out)
				*out = &c->value;
			return true;
		}
	}
	return false;
}

class cGZWinGrid_009AB8FE
{
public:
	virtual void vfn_0x00_009AB8FE();
	virtual void vfn_0x04_009AB8FE();
	virtual void vfn_0x08_009AB8FE();
	virtual void vfn_0x0c_009AB8FE();
	virtual void vfn_0x10_009AB8FE();
	virtual void vfn_0x14_009AB8FE();
	virtual void vfn_0x18_009AB8FE();
	virtual void vfn_0x1c_009AB8FE();
	virtual void vfn_0x20_009AB8FE();
	virtual void vfn_0x24_009AB8FE();
	virtual void vfn_0x28_009AB8FE();
	virtual void vfn_0x2c_009AB8FE();
	virtual void vfn_0x30_009AB8FE();
	virtual void vfn_0x34_009AB8FE();
	virtual void vfn_0x38_009AB8FE();
	virtual void vfn_0x3c_009AB8FE();
	virtual void vfn_0x40_009AB8FE();
	virtual void vfn_0x44_009AB8FE();
	virtual void vfn_0x48_009AB8FE();
	virtual void vfn_0x4c_009AB8FE();
	virtual void vfn_0x50_009AB8FE();
	virtual void vfn_0x54_009AB8FE();
	virtual void vfn_0x58_009AB8FE();
	virtual void vfn_0x5c_009AB8FE();
	virtual void vfn_0x60_009AB8FE();
	virtual void vfn_0x64_009AB8FE();
	virtual void vfn_0x68_009AB8FE();
	virtual void vfn_0x6c_009AB8FE();
	virtual void vfn_0x70_009AB8FE();
	virtual void vfn_0x74_009AB8FE();
	virtual void vfn_0x78_009AB8FE();
	virtual void vfn_0x7c_009AB8FE();
	virtual void vfn_0x80_009AB8FE();
	virtual void vfn_0x84_009AB8FE();
	virtual void vfn_0x88_009AB8FE();
	virtual void vfn_0x8c_009AB8FE();
	virtual void vfn_0x90_009AB8FE();
	virtual void vfn_0x94_009AB8FE();
	virtual void vfn_0x98_009AB8FE();
	virtual void vfn_0x9c_009AB8FE();
	virtual void vfn_0xa0_009AB8FE();
	virtual void vfn_0xa4_009AB8FE();
	virtual void vfn_0xa8_009AB8FE();
	virtual void vfn_0xac_009AB8FE();
	virtual void vfn_0xb0_009AB8FE();
	virtual void vfn_0xb4_009AB8FE();
	virtual void vfn_0xb8_009AB8FE();
	virtual void vfn_0xbc_009AB8FE();
	virtual void vfn_0xc0_009AB8FE();
	virtual void vfn_0xc4_009AB8FE();
	virtual void vfn_0xc8_009AB8FE();
	virtual void vfn_0xcc_009AB8FE();
	virtual void vfn_0xd0_009AB8FE();
	virtual void vfn_0xd4_009AB8FE();
	virtual bool IsCellWithinBounds_009AB8FE(int32_t row, int32_t col);   // +0xd8

	bool ClearCellFormat(int32_t column, int32_t row);
	void RequestRedraw_009AB8FE();   // 0x009A5FAA

	char pad_0x4[0xe0];
	bool needsLayout;                 // +0xe4
	char pad_0xe5[0x19c - 0xe5];
	cRZSparseMatrix_009AB8FE<cGridFormatBase_009AB8FE *> rowFormats;        // +0x19c
	cRZSparseMatrix_009AB8FE<cGridFormatBase_009AB8FE *> columnFormats;     // +0x1c0
	cRZSparseMatrix_009AB8FE<cGridCellEntry_009AB8FE *> cells;               // +0x1e4
	cGridFormatBase_009AB8FE defaultFormat;    // +0x208
};

#pragma code_seg(".text$009AB8FE")
bool cGZWinGrid_009AB8FE::ClearCellFormat(int32_t column, int32_t row)
{
	bool changed = false;
	cGridCellEntry_009AB8FE **slot = 0;
	if (cells.GetCellPtr(column, row, &slot) && slot)
	{
		cGridFormatBase_009AB8FE *cellFormat = (*slot)->format;
		if (cellFormat)
		{
			if (cellFormat->font)
			{
				cellFormat->font->Release();
				changed = true;
			}
			delete (*slot)->format;
			(*slot)->format = 0;
			if ((*slot)->value == 0)
			{
				cells.RemoveCell(column, row, 0);
				changed = true;
			}
			if (changed)
				needsLayout = true;
		}
	}
	RequestRedraw_009AB8FE();
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
