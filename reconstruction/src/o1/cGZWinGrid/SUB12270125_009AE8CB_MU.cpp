// flags: o1
// cGZWinGrid_009AE8CB::SetCellTextValue (Mac name): puts a text into a cell, as an edit control or as a string
// entry. INT_MAX as column or row means "after the last used one".
#include <map>
#include <climits>
#include <string.h>
#include "gzcom.h"

// As integrated RZSparseMatrix.cpp, reduced to what the grid uses here: a map from row to a row record, each
// holding a map from column to a cell record. The member bodies come from that file: they are visible to the callers.
template<class T> class cRZSparseMatrix_009AE8CB
{
public:
	struct Cell_009AE8CB { int col; T value; };
	struct Row_009AE8CB
	{
		Row_009AE8CB(int r) : row(r) {}
		int row;
		std::map<int, Cell_009AE8CB> cols;
	};
	typedef std::map<int, Row_009AE8CB> RowMap_009AE8CB;

	int GetMaxUsedCol(int *row);                                         // 0x009A9225
	bool InsertCell(int col, int row, T *value, T *old);                      // 0x009AC157
	bool GetMinMaxUsedRowForCol(int col, int *minRow, int *maxRow);      // 0x009A9ADA
	bool GetMinMaxUsedColForRow(int row, int *minCol, int *maxCol);      // 0x009A9A89

	RowMap_009AE8CB rows;
	static std::pair<const int, Row_009AE8CB> MakeRow_009AE8CB(int row)
	{
		Row_009AE8CB r(row);
		return std::pair<const int, Row_009AE8CB>(row, r);
	}
	int cellCount;
	int rowMin, rowMax, colMin, colMax;
};

// 0x009A9225
template<class T> int cRZSparseMatrix_009AE8CB<T>::GetMaxUsedCol(int *p)
{
	int best = INT_MIN;
	*p = INT_MIN;
	for (typename RowMap_009AE8CB::iterator it = rows.begin(); it != rows.end(); ++it)
	{
		typename std::map<int, Cell_009AE8CB>::iterator last = it->second.cols.end();
		--last;
		Cell_009AE8CB &cell = last->second;
		int col = cell.col;
		if (col > best || best == INT_MIN)
		{
			best = col;
			*p = it->second.row;
		}
	}
	return best;
}
// 0x009A9A89
template<class T> bool cRZSparseMatrix_009AE8CB<T>::GetMinMaxUsedColForRow(int row, int *minCol, int *maxCol)
{
	bool found = false;
	*minCol = INT_MAX;
	*maxCol = INT_MIN;
	typename RowMap_009AE8CB::iterator it = rows.find(row);
	if (it != rows.end())
	{
		std::map<int, Cell_009AE8CB> &c = it->second.cols;
		typename std::map<int, Cell_009AE8CB>::iterator first = c.begin();
		typename std::map<int, Cell_009AE8CB>::iterator last = c.end();
		--last;
		*minCol = first->second.col;
		*maxCol = last->second.col;
		found = true;
	}
	return found;
}
// 0x009A9ADA
template<class T> bool cRZSparseMatrix_009AE8CB<T>::GetMinMaxUsedRowForCol(int col, int *minRow, int *maxRow)
{
	bool found = false;
	*minRow = INT_MAX;
	*maxRow = INT_MIN;
	typename RowMap_009AE8CB::iterator end = rows.end();
	typename RowMap_009AE8CB::iterator it;
	for (it = rows.begin(); it != end; ++it)
	{
		if (it->second.cols.find(col) != it->second.cols.end())
		{
			*minRow = it->second.row;
			*maxRow = it->second.row;
			end = rows.begin();
			found = true;
			for (it = rows.end(); it != end; --it)
			{
				typename RowMap_009AE8CB::iterator p = it;
				--p;
				Row_009AE8CB &r = p->second;
				if (r.cols.find(col) != r.cols.end())
				{
					*maxRow = r.row;
					break;
				}
			}
			break;
		}
	}
	return found;
}
// 0x009AC157
template<class T> bool cRZSparseMatrix_009AE8CB<T>::InsertCell(int col, int row, T *value, T *old)
{
	if (row < rowMin || col < colMin || row > rowMax || col > colMax)
		return false;
	typename RowMap_009AE8CB::iterator it = rows.find(row);
	if (it != rows.end())
	{
		std::map<int, Cell_009AE8CB> &cs = it->second.cols;
		typename std::map<int, Cell_009AE8CB>::iterator c = cs.find(col);
		if (c != cs.end())
		{
			if (old)
				*old = c->second.value;
			c->second.value = *value;
		}
		else
		{
			Cell_009AE8CB cell;
			cell.col = col;
			cell.value = *value;
			cs.insert(std::pair<const int, Cell_009AE8CB>(col, cell));
			++cellCount;
		}
	}
	else
	{
		std::pair<const int, Row_009AE8CB> rp = MakeRow_009AE8CB(row);
		std::pair<typename RowMap_009AE8CB::iterator, bool> res = rows.insert(rp);
		Cell_009AE8CB cell;
		cell.col = col;
		cell.value = *value;
		res.first->second.cols.insert(std::pair<const int, Cell_009AE8CB>(col, cell));
		++cellCount;
	}
	return true;
}

class cIGZString : public cIGZUnknown {};
class cRZString : public cIGZString   // TODO(layout): only its size (0x14) is used here
{
public:
	cRZString(const char *text, uint32_t length);   // 0x0044ABE0
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	uint32_t pad_0x4[4];
};

class cIGZWinTextEdit_009AE8CB : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_009AE8CB();
	virtual void vfn_0x10_009AE8CB();
	virtual void vfn_0x14_009AE8CB();
	virtual void vfn_0x18_009AE8CB();
	virtual void vfn_0x1c_009AE8CB();
	virtual void vfn_0x20_009AE8CB();
	virtual void vfn_0x24_009AE8CB();
	virtual void vfn_0x28_009AE8CB();
	virtual void vfn_0x2c_009AE8CB();
	virtual void vfn_0x30_009AE8CB();
	virtual void vfn_0x34_009AE8CB();
	virtual void vfn_0x38_009AE8CB();
	virtual void vfn_0x3c_009AE8CB();
	virtual void vfn_0x40_009AE8CB();
	virtual void vfn_0x44_009AE8CB();
	virtual void vfn_0x48_009AE8CB();
	virtual void vfn_0x4c_009AE8CB();
	virtual void vfn_0x50_009AE8CB();
	virtual void vfn_0x54_009AE8CB();
	virtual void vfn_0x58_009AE8CB();
	virtual void vfn_0x5c_009AE8CB();
	virtual void vfn_0x60_009AE8CB();
	virtual void vfn_0x64_009AE8CB();
	virtual void vfn_0x68_009AE8CB();
	virtual void vfn_0x6c_009AE8CB();
	virtual void vfn_0x70_009AE8CB();
	virtual void vfn_0x74_009AE8CB();
	virtual void vfn_0x78_009AE8CB();
	virtual void vfn_0x7c_009AE8CB();
	virtual void vfn_0x80_009AE8CB();
	virtual void vfn_0x84_009AE8CB();
	virtual void vfn_0x88_009AE8CB();
	virtual void vfn_0x8c_009AE8CB();
	virtual void vfn_0x90_009AE8CB();
	virtual void vfn_0x94_009AE8CB();
	virtual void vfn_0x98_009AE8CB();
	virtual void vfn_0x9c_009AE8CB();
	virtual void vfn_0xa0_009AE8CB();
	virtual void vfn_0xa4_009AE8CB();
	virtual void vfn_0xa8_009AE8CB();
	virtual void vfn_0xac_009AE8CB();
	virtual void vfn_0xb0_009AE8CB();
	virtual void vfn_0xb4_009AE8CB();
	virtual void vfn_0xb8_009AE8CB();
	virtual void vfn_0xbc_009AE8CB();
	virtual void vfn_0xc0_009AE8CB();
	virtual void SetText(const char *text, int32_t length, int32_t param);   // 0xc4
};
class cGZWinTextEditBase_009AE8CB : public cIGZUnknown   // TODO(layout): the window base (cGZWin and its own bases)
{
public:
	uint8_t pad_0x4[0xd8 - 4];
};
class cGZWinTextEdit_009AE8CB : public cGZWinTextEditBase_009AE8CB, public cIGZWinTextEdit_009AE8CB
{
public:
	cGZWinTextEdit_009AE8CB(uint32_t id);   // 0x009C01AF
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	uint8_t pad_0xdc[0x290 - 0xdc];
};

// (the pool the grid's cell entries come from)
struct cGridEntryPool_009AE8CB
{
	void *Allocate();   // 0x005A6290
};
extern cGridEntryPool_009AE8CB gGridEntryPool_009AE8CB;   // 0x00B17C0C
struct cGridCellEntry_009AE8CB
{
	cGridCellEntry_009AE8CB() : type(0), col(0), row(0), value(0), field_0x10_009AE8CB(0), extra(0), flags(0) {}
	static void *operator new(size_t) { return gGridEntryPool_009AE8CB.Allocate(); }
	int32_t type;        // 2: a string
	int32_t col, row;
	cIGZUnknown *value;
	int32_t field_0x10_009AE8CB;
	cIGZUnknown *extra;
	uint32_t flags;
};

class cIGZWinGrid_009AE8CB : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_009AE8CB();
	virtual void vfn_0x10_009AE8CB();
	virtual void vfn_0x14_009AE8CB();
	virtual void vfn_0x18_009AE8CB();
	virtual void vfn_0x1c_009AE8CB();
	virtual void vfn_0x20_009AE8CB();
	virtual void vfn_0x24_009AE8CB();
	virtual void vfn_0x28_009AE8CB();
	virtual void vfn_0x2c_009AE8CB();
	virtual void vfn_0x30_009AE8CB();
	virtual void vfn_0x34_009AE8CB();
	virtual void vfn_0x38_009AE8CB();
	virtual void vfn_0x3c_009AE8CB();
	virtual void vfn_0x40_009AE8CB();
	virtual void vfn_0x44_009AE8CB();
	virtual void vfn_0x48_009AE8CB();
	virtual void vfn_0x4c_009AE8CB();
	virtual void vfn_0x50_009AE8CB();
	virtual void vfn_0x54_009AE8CB();
	virtual void vfn_0x58_009AE8CB();
	virtual void vfn_0x5c_009AE8CB();
	virtual void vfn_0x60_009AE8CB();
	virtual void vfn_0x64_009AE8CB();
	virtual void vfn_0x68_009AE8CB();
	virtual void vfn_0x6c_009AE8CB();
	virtual void vfn_0x70_009AE8CB();
	virtual void vfn_0x74_009AE8CB();
	virtual void vfn_0x78_009AE8CB();
	virtual void vfn_0x7c_009AE8CB();
	virtual void vfn_0x80_009AE8CB();
	virtual void vfn_0x84_009AE8CB();
	virtual void vfn_0x88_009AE8CB();
	virtual void vfn_0x8c_009AE8CB();
	virtual void vfn_0x90_009AE8CB();
	virtual void vfn_0x94_009AE8CB();
	virtual void vfn_0x98_009AE8CB();
	virtual void vfn_0x9c_009AE8CB();
	virtual void vfn_0xa0_009AE8CB();
	virtual void vfn_0xa4_009AE8CB();
	virtual void vfn_0xa8_009AE8CB();
	virtual void vfn_0xac_009AE8CB();
	virtual void vfn_0xb0_009AE8CB();
	virtual void vfn_0xb4_009AE8CB();
	virtual void vfn_0xb8_009AE8CB();
	virtual void vfn_0xbc_009AE8CB();
	virtual void vfn_0xc0_009AE8CB();
	virtual void vfn_0xc4_009AE8CB();
	virtual void vfn_0xc8_009AE8CB();
	virtual void vfn_0xcc_009AE8CB();
	virtual void vfn_0xd0_009AE8CB();
	virtual void vfn_0xd4_009AE8CB();
	virtual bool IsCellWithinBounds_009AE8CB(int32_t col, int32_t row);   // 0xd8
	virtual void vfn_0xdc_009AE8CB();
	virtual void vfn_0xe0_009AE8CB();
	virtual void vfn_0xe4_009AE8CB();
	virtual void vfn_0xe8_009AE8CB();
	virtual void vfn_0xec_009AE8CB();
	virtual void vfn_0xf0_009AE8CB();
	virtual void vfn_0xf4_009AE8CB();
	virtual void vfn_0xf8_009AE8CB();
	virtual void vfn_0xfc_009AE8CB();
	virtual void vfn_0x100_009AE8CB();
	virtual void vfn_0x104_009AE8CB();
	virtual void vfn_0x108_009AE8CB();
	virtual void vfn_0x10c_009AE8CB();
	virtual void vfn_0x110_009AE8CB();
	virtual void vfn_0x114_009AE8CB();
	virtual void vfn_0x118_009AE8CB();
	virtual void vfn_0x11c_009AE8CB();
	virtual void vfn_0x120_009AE8CB();
	virtual void vfn_0x124_009AE8CB();
	virtual void vfn_0x128_009AE8CB();
	virtual void vfn_0x12c_009AE8CB();
	virtual void vfn_0x130_009AE8CB();
	virtual void vfn_0x134_009AE8CB();
	virtual void vfn_0x138_009AE8CB();
	virtual void vfn_0x13c_009AE8CB();
	virtual void vfn_0x140_009AE8CB();
	virtual void vfn_0x144_009AE8CB();
	virtual void vfn_0x148_009AE8CB();
	virtual void vfn_0x14c_009AE8CB();
	virtual void vfn_0x150_009AE8CB();
	virtual void vfn_0x154_009AE8CB();
	virtual void vfn_0x158_009AE8CB();
	virtual void vfn_0x15c_009AE8CB();
	virtual void vfn_0x160_009AE8CB();
	virtual void vfn_0x164_009AE8CB();
	virtual void vfn_0x168_009AE8CB();
	virtual void vfn_0x16c_009AE8CB();
	virtual void vfn_0x170_009AE8CB();
	virtual void vfn_0x174_009AE8CB();
	virtual void vfn_0x178_009AE8CB();
	virtual void vfn_0x17c_009AE8CB();
	virtual bool ClearCell_009AE8CB(int32_t col, int32_t row);   // 0x180
	virtual void vfn_0x184_009AE8CB();
	virtual void vfn_0x188_009AE8CB();
	virtual void vfn_0x18c_009AE8CB();
	virtual void vfn_0x190_009AE8CB();
	virtual void vfn_0x194_009AE8CB();
	virtual void vfn_0x198_009AE8CB();
	virtual void vfn_0x19c_009AE8CB();
	virtual void vfn_0x1a0_009AE8CB();
	virtual void vfn_0x1a4_009AE8CB();
	virtual void vfn_0x1a8_009AE8CB();
	virtual void vfn_0x1ac_009AE8CB();
	virtual void vfn_0x1b0_009AE8CB();
	virtual void vfn_0x1b4_009AE8CB();
	virtual void vfn_0x1b8_009AE8CB();
	virtual void vfn_0x1bc_009AE8CB();
	virtual bool SetCellTextValue(int32_t col, int32_t row, const char *text, int32_t length, int32_t mode, bool editable);   // 0x1c0
	virtual void vfn_0x1c4_009AE8CB();
	virtual void vfn_0x1c8_009AE8CB();
	virtual bool GetCellWindow_009AE8CB(int32_t col, int32_t row, cIGZUnknown **object);   // 0x1cc
	virtual bool SetCellWindow_009AE8CB(int32_t col, int32_t row, cIGZUnknown *window, bool sizeWidth, bool sizeHeight, int32_t mode);   // 0x1d0
};
class cGZWinGrid_009AE8CB : public cIGZWinGrid_009AE8CB
{
public:
	virtual bool SetCellTextValue(int32_t col, int32_t row, const char *text, int32_t length, int32_t mode, bool editable);
	bool MakeRoom_009AE8CB(int32_t col, int32_t row, int32_t count, int32_t mode);   // 0x009ADE44
	void RequestRedraw_009AE8CB();   // 0x009A5FAA

	uint8_t pad_0x4[0xe4 - 4];
	bool layoutDirty;                   // +0xE4
	uint8_t pad_0xe5[0x15c - 0xe5];
	int32_t recentColumn, recentRow;    // +0x15C
	uint8_t pad_0x164[0x1e4 - 0x164];
	cRZSparseMatrix_009AE8CB<cGridCellEntry_009AE8CB *> cells;      // +0x1E4
};

#pragma code_seg(".text$009AE8CB")
bool cGZWinGrid_009AE8CB::SetCellTextValue(int32_t col, int32_t row, const char *text, int32_t length, int32_t mode, bool editable)
{
	cIGZUnknown *object = 0;
	bool found = col != INT_MAX && row != INT_MAX && GetCellWindow_009AE8CB(col, row, &object);
	if (mode == 0)
		mode = 1;
	if (editable)
	{
		if (found)
		{
			cIGZWinTextEdit_009AE8CB *edit = 0;
			if (object->QueryInterface(0x231a1c57, (void **)&edit))
			{
				edit->SetText(text, length, 0);
				edit->Release();
				return true;
			}
			ClearCell_009AE8CB(col, row);
		}
		cIGZWinTextEdit_009AE8CB *edit = new cGZWinTextEdit_009AE8CB(0x11ff);
		edit->SetText(text, length, 0);
		cIGZUnknown *window = 0;
		if (edit->QueryInterface(0x22ba0121, (void **)&window))
		{
			SetCellWindow_009AE8CB(col, row, window, true, true, 1);
			window->Release();
		}
	}
	else
	{
		if (found && object)
			ClearCell_009AE8CB(col, row);
		if (col == INT_MAX && row == INT_MAX)
		{
			int32_t last;
			col = cells.GetMaxUsedCol(&last);
			if (col == INT_MIN)
				col = 0;
		}
		if (col == INT_MAX)
		{
			int32_t last;
			if (!cells.GetMinMaxUsedColForRow(row, &col, &last))
				col = 0;
			else
				col = last + 1;
		}
		if (row == INT_MAX)
		{
			int32_t last;
			if (!cells.GetMinMaxUsedRowForCol(col, &row, &last))
				row = 0;
			else
				row = last + 1;
		}
	
		if (IsCellWithinBounds_009AE8CB(col, row))
		{
			if (text)
			{
				if (length == -1 || length == 0)
					length = strlen(text);
				cRZString *string = new cRZString(text, length);
				MakeRoom_009AE8CB(col, row, 1, mode);
				cGridCellEntry_009AE8CB *entry = new cGridCellEntry_009AE8CB;
				entry->type = 2;
				entry->col = col;
				entry->row = row;
				entry->value = string;
				cells.InsertCell(col, row, &entry, 0);
				layoutDirty = true;
				RequestRedraw_009AE8CB();
			}
			else
				ClearCell_009AE8CB(col, row);
			recentColumn = col;
			recentRow = row;
		}
		else
			ClearCell_009AE8CB(col, row);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
