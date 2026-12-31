// flags: o1
#include <map>
#include "gzcom.h"

// (a row/column/cell format: the font first; 0x24 bytes)
struct cGridFormatBase_009AC741
{
	__declspec(noinline) cGridFormatBase_009AC741();   // 0x009A5BF2
	cIGZUnknown *font;
	int32_t colors[6];
	uint8_t f1C; bool f1D; uint8_t f1E, f1F;
	int32_t f20;
};
struct cGridFormat_009AC741 : public cGridFormatBase_009AC741
{
	cGridFormat_009AC741();                                // 0x009A5C36
	cGridFormat_009AC741(const cGridFormatBase_009AC741 &src);      // 0x009A5C4A
	int16_t w24, w26;
};

// the fixed-size block pools the grid allocates its cells and formats from
struct cGridPool_009AC741
{
	void *Allocate();   // 0x005A6290
};
extern cGridPool_009AC741 gGridCellPool_009AC741;     // 0x00B17C0C
extern cGridPool_009AC741 gGridFormatPool_009AC741;   // 0x00B17BEC
inline void *operator new(unsigned int, cGridPool_009AC741 &pool) { return pool.Allocate(); }
inline void operator delete(void *, cGridPool_009AC741 &) {}

struct cGridCellEntry_009AC741
{
	cGridCellEntry_009AC741() : type(0), a(0), b(0), value(0), format(0), extra(0), c(0) {}
	int32_t type;
	int32_t a, b;
	uint32_t value;
	cGridFormatBase_009AC741 *format;    // +0x10
	cIGZUnknown *extra;
	int32_t c;
};

// cRZSparseMatrix_009AC741<T>, declarations and bodies as in the integrated RZSparseMatrix.cpp; GetCellPtr is visible here because the
// address of the out-pointer does not escape in this function (not byte-verified here)
template<class T> class cRZSparseMatrix_009AC741
{
public:
	struct Cell_009AC741 { int col; T value; };
	struct Row_009AC741
	{
		int row;
		std::map<int, Cell_009AC741> cols;
		bool GetCell(int col, Cell_009AC741 **out);
	};
	typedef std::map<int, Row_009AC741> RowMap_009AC741;

	bool GetMatrixRow(int row, Row_009AC741 **out);
	bool GetCellPtr(int col, int row, T **out);           // 0x009A9BD7
	bool InsertCell(int col, int row, T *value, T *old);  // 0x009AC157

	RowMap_009AC741 rows;
	int cellCount;
	int rowMin, rowMax, colMin, colMax;
	int field_0x20;                       // (the instances in the grid are 0x24 bytes apart)
};

template<class T> bool cRZSparseMatrix_009AC741<T>::Row_009AC741::GetCell(int col, Cell_009AC741 **out)
{
	typename std::map<int, Cell_009AC741>::iterator it = cols.find(col);
	if (it != cols.end())
	{
		*out = &it->second;
		return true;
	}
	return false;
}
template<class T> bool cRZSparseMatrix_009AC741<T>::GetMatrixRow(int row, Row_009AC741 **out)
{
	typename RowMap_009AC741::iterator it = rows.find(row);
	if (it != rows.end())
	{
		*out = &it->second;
		return true;
	}
	return false;
}
template<class T> bool cRZSparseMatrix_009AC741<T>::GetCellPtr(int col, int row, T **out)
{
	Row_009AC741 *r;
	if (GetMatrixRow(row, &r))
	{
		Cell_009AC741 *c;
		if (r->GetCell(col, &c))
		{
			if (out)
				*out = &c->value;
			return true;
		}
	}
	return false;
}

class cGZWinGrid_009AC741
{
public:
	virtual void vfn_0x00_009AC741();
	virtual void vfn_0x04_009AC741();
	virtual void vfn_0x08_009AC741();
	virtual void vfn_0x0c_009AC741();
	virtual void vfn_0x10_009AC741();
	virtual void vfn_0x14_009AC741();
	virtual void vfn_0x18_009AC741();
	virtual void vfn_0x1c_009AC741();
	virtual void vfn_0x20_009AC741();
	virtual void vfn_0x24_009AC741();
	virtual void vfn_0x28_009AC741();
	virtual void vfn_0x2c_009AC741();
	virtual void vfn_0x30_009AC741();
	virtual void vfn_0x34_009AC741();
	virtual void vfn_0x38_009AC741();
	virtual void vfn_0x3c_009AC741();
	virtual void vfn_0x40_009AC741();
	virtual void vfn_0x44_009AC741();
	virtual void vfn_0x48_009AC741();
	virtual void vfn_0x4c_009AC741();
	virtual void vfn_0x50_009AC741();
	virtual void vfn_0x54_009AC741();
	virtual void vfn_0x58_009AC741();
	virtual void vfn_0x5c_009AC741();
	virtual void vfn_0x60_009AC741();
	virtual void vfn_0x64_009AC741();
	virtual void vfn_0x68_009AC741();
	virtual void vfn_0x6c_009AC741();
	virtual void vfn_0x70_009AC741();
	virtual void vfn_0x74_009AC741();
	virtual void vfn_0x78_009AC741();
	virtual void vfn_0x7c_009AC741();
	virtual void vfn_0x80_009AC741();
	virtual void vfn_0x84_009AC741();
	virtual void vfn_0x88_009AC741();
	virtual void vfn_0x8c_009AC741();
	virtual void vfn_0x90_009AC741();
	virtual void vfn_0x94_009AC741();
	virtual void vfn_0x98_009AC741();
	virtual void vfn_0x9c_009AC741();
	virtual void vfn_0xa0_009AC741();
	virtual void vfn_0xa4_009AC741();
	virtual void vfn_0xa8_009AC741();
	virtual void vfn_0xac_009AC741();
	virtual void vfn_0xb0_009AC741();
	virtual void vfn_0xb4_009AC741();
	virtual void vfn_0xb8_009AC741();
	virtual void vfn_0xbc_009AC741();
	virtual void vfn_0xc0_009AC741();
	virtual void vfn_0xc4_009AC741();
	virtual void vfn_0xc8_009AC741();
	virtual void vfn_0xcc_009AC741();
	virtual void vfn_0xd0_009AC741();
	virtual void vfn_0xd4_009AC741();
	virtual bool IsCellWithinBounds_009AC741(int32_t row, int32_t col);   // +0xd8

	bool SetCellFont(int32_t row, int32_t col, cIGZUnknown *font);
	void RequestRedraw_009AC741();   // 0x009A5FAA

	char pad_0x4[0xe0];
	bool needsLayout;                 // +0xe4
	char pad_0xe5[0x19c - 0xe5];
	cRZSparseMatrix_009AC741<cGridFormatBase_009AC741 *> rowFormats;        // +0x19c
	cRZSparseMatrix_009AC741<cGridFormatBase_009AC741 *> columnFormats;     // +0x1c0
	cRZSparseMatrix_009AC741<cGridCellEntry_009AC741 *> cells;               // +0x1e4
	cGridFormatBase_009AC741 defaultFormat;    // +0x208
};

#pragma code_seg(".text$009AC741")
bool cGZWinGrid_009AC741::SetCellFont(int32_t column, int32_t row, cIGZUnknown *font)
{
	if (IsCellWithinBounds_009AC741(column, row))
	{
		bool changed = false;
		cGridCellEntry_009AC741 **slot = 0;
		if (font)
		{
			font->AddRef();
			changed = true;
		}
		if (cells.GetCellPtr(column, row, &slot) && slot)
		{
			cGridFormatBase_009AC741 *cellFormat = (*slot)->format;
			if (cellFormat)
			{
				if (cellFormat->font)
				{
					cellFormat->font->Release();
					changed = true;
				}
			}
			else
				(*slot)->format = new (gGridFormatPool_009AC741) cGridFormatBase_009AC741;
			(*slot)->format->font = font;
		}
		else
		{
			cGridCellEntry_009AC741 *newCell = new (gGridCellPool_009AC741) cGridCellEntry_009AC741;
			cGridFormatBase_009AC741 *cellFormat = new (gGridFormatPool_009AC741) cGridFormatBase_009AC741;
			newCell->format = cellFormat;
			cellFormat->font = font;
			cells.InsertCell(column, row, &newCell, 0);
		}
		if (changed)
		{
			needsLayout = true;
			RequestRedraw_009AC741();
		}
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
