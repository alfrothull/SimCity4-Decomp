#include <vector>
#include <numeric>
#include "cISC4City.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
struct CellRect_007A00B0 { int left, top, right, bottom; };

void RZSTLFree_007A00B0(void *p);                  // 0x90CF63

// A list that keeps track of the iterators that walk it, so that they survive a removal.
struct OccupantNode_007A00B0 { OccupantNode_007A00B0 *next, *prev; cISC4Lot *occupant; };
class cOccupantIterator_007A00B0;
struct IteratorNode_007A00B0 { IteratorNode_007A00B0 *next, *prev; cOccupantIterator_007A00B0 *iterator; };
struct cTrackedOccupantList_007A00B0
{
	OccupantNode_007A00B0 *mOccupants;      // sentinel
	IteratorNode_007A00B0 *mIterators;      // sentinel
};
class cOccupantIterator_007A00B0
{
public:
	bool GetNext(cISC4Lot *&occupant)
	{
		if (!mList || mCurrent == mList->mOccupants)
			return false;
		OccupantNode_007A00B0 *node = mCurrent;
		mCurrent = node->next;
		occupant = node->occupant;
		return true;
	}
	void Unregister()
	{
		if (!mList)
			return;
		IteratorNode_007A00B0 *end = mList->mIterators;
		IteratorNode_007A00B0 *node = end->next;
		while (node != end)
		{
			IteratorNode_007A00B0 *next = node->next;
			if (this == node->iterator)
			{
				IteratorNode_007A00B0 *prev = node->prev;
				prev->next = next;
				next->prev = prev;
				RZSTLFree_007A00B0(node);
			}
			node = next;
		}
	}

private:
	OccupantNode_007A00B0 *mCurrent;
	cTrackedOccupantList_007A00B0 *mList;
};
extern cISC4City *DAT_00b43cec_007A00B0;
extern cISC4LotManager *DAT_00b43d08_007A00B0;
typedef std::vector<std::vector<char> > ByteGrid_007A00B0;

#pragma code_seg(".text$007A00B0")
// Averages the values under every occupant of the chosen types, rounds away from zero to at least one step,
// and paints the result (relative to zeroValue) over the occupant's cells.
void PaintOccupantAverages_007A00B0(ByteGrid_007A00B0 &colors, const ByteGrid_007A00B0 &values, int zeroValue, unsigned int typeMask)
{
	cISC4City *city = DAT_00b43cec_007A00B0;
	city->CellCountX();
	city->CellCountZ();
	cOccupantIterator_007A00B0 *iterator = reinterpret_cast<cOccupantIterator_007A00B0 *>(DAT_00b43d08_007A00B0->GetSafeLotIterator());
	cISC4Lot *occupant;
	while (iterator->GetNext(occupant))
	{
		if ((1 << occupant->GetZoneType()) & typeMask)
		{
			CellRect_007A00B0 bounds;
			occupant->GetBoundingRect(reinterpret_cast<SC4Rect<int32_t> &>(bounds));
			int cellCount = (bounds.right - bounds.left + 1) * (bounds.bottom - bounds.top + 1);
			int sum = 0;
			for (int x = bounds.left; x <= bounds.right; ++x)
			{
				sum = std::accumulate(values[x].begin() + bounds.top, values[x].begin() + bounds.bottom + 1, sum);
			}
			int average;
			if (sum < 0)
			{
				average = (sum - cellCount / 2) / cellCount;
				if (average == 0)
					average = -1;
			}
			else
			{
				average = (sum + cellCount / 2) / cellCount;
				if (average == 0)
					average = 1;
			}
			for (int x = bounds.left; x <= bounds.right; ++x)
			{
				char color = zeroValue + average;
				char *end = colors[x].begin() + bounds.bottom + 1;
				for (char *cell = colors[x].begin() + bounds.top; cell != end; ++cell)
					*cell = color;
			}
		}
	}
	iterator->Unregister();
	delete iterator;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
