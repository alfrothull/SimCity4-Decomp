#include <vector>
#include <stdlib.h>
#include "cRZAutoRefCount.h"
#pragma intrinsic(abs)

struct cPoint
{
	int x, z;
	cPoint() {}
	cPoint(const cPoint &other) : x(other.x), z(other.z) {}
};
// lowest and highest cell of one row
struct cSpan { int low, high; };
// codegen-only: the span is passed by value; known only from the bytes
inline bool IsSingleCell(cSpan span) { return span.low == span.high; }
inline void Widen(cSpan &span, int by)
{
	if (by < 0)
		span.low += by;
	else
		span.high += by;
}
// the cells of one row: indices into the cell list
struct cSegment
{
	unsigned int first, last;
	int field_0x08;
	cSegment() : first(0), last(0), field_0x08(0) {}
};

class cIGZUnknown
{
public:
	virtual bool QueryInterface(unsigned int iid, void **object);
	virtual unsigned int AddRef();
	virtual unsigned int Release();
};
#define SLOTS4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define SLOTS16(a) SLOTS4(a##0) SLOTS4(a##1) SLOTS4(a##2) SLOTS4(a##3)
class cISC4Occupant : public cIGZUnknown {};
class cISC4NetworkOccupant : public cIGZUnknown
{
public:
	SLOTS16(vfn_a) SLOTS16(vfn_b) virtual void vfn_0x8C(); virtual void vfn_0x90(); virtual void vfn_0x94();
	virtual unsigned int GetEdgeTypesFlag(int networkType);   // +0x98
};
class cISC4OccupantFilter : public cIGZUnknown {};
class cISC4OccupantManager
{
public:
	SLOTS16(vfn_a) SLOTS16(vfn_b)
	virtual bool GetOccupant(void **occupant, int x, int z, cISC4OccupantFilter *filter);   // +0x80
};

class cIOccupantFilterBase { public: virtual void vfn_b_0x00(); };
class cSC4OccupantFilter : public cISC4OccupantFilter, public cIOccupantFilterBase
{
public:
	cSC4OccupantFilter();   // 0x005EA080
	int mRefCount;          // +0x08
};
// vtables 0x00AA8BBC, 0x00AA8BA4
class cNetworkToolFilter : public cSC4OccupantFilter
{
public:
	cNetworkToolFilter(cIGZUnknown *owner) : mOwner(owner) {}
	virtual bool QueryInterface(unsigned int iid, void **object);
	virtual void vfn_b_0x00();
	cRZAutoRefCount<cIGZUnknown> mOwner;   // +0x0c
};

struct tNetworkTypeInfo
{
	char pad_0x00[0x1c];
	unsigned int width;    // +0x1c
	unsigned int length;   // +0x20
	char pad_0x24[0xf0];
};
extern tNetworkTypeInfo gNetworkTypeInfo_00B452C8[];
extern bool gRowsAlongX_00B464F0;

class cSC4NetworkTool
{
public:
	SLOTS16(vfn_a) SLOTS16(vfn_b) SLOTS16(vfn_c) SLOTS16(vfn_d)
	virtual bool vfn_0x100();
	virtual bool vfn_0x104(int x, int z);
	// one of sideX and sideZ is 1: the axis along which the cells of one row lie
	void BuildRows(cPoint &start, cPoint &end, int sideX, int sideZ, int networkType);

	char pad_0x004[0x44];
	cISC4OccupantManager *mOccupantManager;   // +0x048
	char pad_0x04c[8];
	std::vector<cSegment> mSegments;   // +0x054
	std::vector<cPoint> mCells;        // +0x060
	char pad_0x06c[4];
	int mRowCount;                     // +0x070, length of the line
	int mShortLength;                  // +0x074
	char pad_0x078[8];
	int mMinorDirection;               // +0x080
	char pad_0x084[0x240 - 0x84];
	unsigned int mCityWidth;           // +0x240
	unsigned int mCityHeight;          // +0x244
	char pad_0x248[0x364 - 0x248];
	cIGZUnknown *mFilterOwner;         // +0x364
};

#pragma code_seg(".text$00639790")
void cSC4NetworkTool::BuildRows(cPoint &start, cPoint &end, int sideX, int sideZ, int networkType)
{
	const tNetworkTypeInfo &type = gNetworkTypeInfo_00B452C8[networkType];
	int x = start.x;
	int z = start.z;
	int row = 0;
	std::vector<cSpan> spans;
	spans.resize(mRowCount + 1);
	gRowsAlongX_00B464F0 = sideX != 0;
	bool lastStepWasX = true;
	// codegen-only: an iterator beside the pointer to the current row; known only from the bytes
	std::vector<cSpan>::iterator nextSpan = spans.begin();
	spans[row].low = 100000;
	spans[row].high = -100000;
	cSpan *span = &*nextSpan;
	for (;;)
	{
		if (gRowsAlongX_00B464F0)
		{
			if (x < span->low)
				span->low = x;
			if (x > span->high)
				span->high = x;
		}
		else
		{
			if (z < span->low)
				span->low = z;
			if (z > span->high)
				span->high = z;
		}
		if ((x == end.x && z == end.z) || row == mRowCount)
			break;
		int dx = end.x - x;
		int dz = end.z - z;
		unsigned int distanceX = abs(dx);
		unsigned int distanceZ = abs(dz);
		if (distanceX > distanceZ)
		{
			if (dx > 0)
				x++;
			else
				x--;
			lastStepWasX = true;
		}
		else if (distanceX < distanceZ)
		{
			if (dz > 0)
				z++;
			else
				z--;
			lastStepWasX = false;
		}
		else if (lastStepWasX)
		{
			if (dz > 0)
				z++;
			else
				z--;
			lastStepWasX = false;
		}
		else
		{
			if (dx > 0)
				x++;
			else
				x--;
			lastStepWasX = true;
		}
		// codegen-only: a reference to the chosen parameter; known only from the bytes
		const int &sameRow = lastStepWasX ? sideX : sideZ;
		if (!sameRow)
		{
			row++;
			++nextSpan;
			spans[row].low = 100000;
			spans[row].high = -100000;
			span = &*nextSpan;
		}
	}
	int widen;
	if (type.width > 1)
	{
		if (sideX == 0)
		{
			if (mMinorDirection == 1 || mMinorDirection == 3)
				widen = 1 - type.width;
			else
				widen = type.width - 1;
		}
		else
		{
			if (mMinorDirection == 1 || mMinorDirection == 7)
				widen = 1 - type.width;
			else
				widen = type.width - 1;
		}
		for (unsigned int i = 0; i < mShortLength; i++)
		{
			Widen(spans[i], widen);
		}
	}
	if (type.length > 1)
	{
		if (sideX == 0)
		{
			if (mMinorDirection == 1 || mMinorDirection == 3)
				widen = 1 - type.length;
			else
				widen = type.length - 1;
		}
		else
		{
			if (mMinorDirection == 1 || mMinorDirection == 7)
				widen = 1 - type.length;
			else
				widen = type.length - 1;
		}
		if (mRowCount > mShortLength)
		{
			int first = mShortLength;
			if (first > 0 || spans[first].low == spans[first].high)
				Widen(spans[first], widen);
			unsigned int last = mRowCount - 1;
			for (unsigned int i = mShortLength + 1; i < last; i++)
			{
				Widen(spans[i], widen);
			}
			if (IsSingleCell(spans[last]))
			{
				Widen(spans[last], widen);
			}
		}
	}

	mSegments.resize(mRowCount);
	int cellCount = 0;
	int rowStep;
	if (sideX == 0)
		rowStep = (unsigned int)end.x > (unsigned int)start.x ? 1 : -1;
	else
		rowStep = (unsigned int)end.z > (unsigned int)start.z ? 1 : -1;
	int rowOffset = 0;
	for (row = 0; static_cast<unsigned int>(row) < mRowCount; row++)
	{
		int length = spans[row].high - spans[row].low + 1;
		cSegment &segment = mSegments[row];
		segment.first = cellCount;
		segment.last = cellCount + length - 1;
		segment.field_0x08 = 0;
		cPoint cell;
		if (sideX == 0)
		{
			cell.x = start.x + rowOffset;
			for (int j = 0; j < length; j++)
			{
				cell.z = spans[row].low + j;
				mCells.push_back(cell);
			}
		}
		else
		{
			cell.z = start.z + rowOffset;
			for (int j = 0; j < length; j++)
			{
				cell.x = spans[row].low + j;
				mCells.push_back(cell);
			}
		}
		cellCount += length;
		rowOffset += rowStep;
	}

	if (type.width > 1)
	{
		cRZAutoRefCount<cISC4Occupant> occupant;
		cRZAutoRefCount<cISC4NetworkOccupant> network;
		cRZAutoRefCount<cISC4OccupantFilter> filter(new cNetworkToolFilter(mFilterOwner));
		int x1 = mCells[mSegments[0].first].x;
		int z1 = mCells[mSegments[0].first].z;
		int x2 = mCells[mSegments[0].last].x;
		int z2 = mCells[mSegments[0].last].z;
		bool hasFlagB = false;
		bool hasFlagsA = false;
		bool hasFlagsC = false;
		bool found1 = mOccupantManager->GetOccupant(occupant.AsPPVoid(), x1, z1, filter);
		if (occupant)
		{
			if (occupant->QueryInterface(0xa821ef94, network.AsPPVoid()))
			{
				unsigned int flags = network->GetEdgeTypesFlag(networkType);
				hasFlagsA = (flags & 0x4000400) != 0;
				hasFlagB = (flags & 0x20000) != 0;
				hasFlagsC = (flags & 0x4040404) != 0;
			}
		}
		bool found2 = mOccupantManager->GetOccupant(occupant.AsPPVoid(), x2, z2, filter);
		if (occupant)
		{
			if (occupant->QueryInterface(0xa821ef94, network.AsPPVoid()))
			{
				unsigned int flags = network->GetEdgeTypesFlag(networkType);
				hasFlagsA = hasFlagsA || (flags & 0x4000400);
				hasFlagB = hasFlagB || (flags & 0x20000);
				hasFlagsC = hasFlagsC || (flags & 0x4040404);
			}
		}
		if ((hasFlagsC || mRowCount <= mShortLength) && found1 != found2)
		{
			if (mRowCount > mShortLength && hasFlagsA)
			{
				if (hasFlagB)
				{
					x1 = mCells[mSegments[0].last].x;
					z1 = mCells[mSegments[0].last].z;
					x2 = mCells[mSegments[1].last].x;
					z2 = mCells[mSegments[1].last].z;
					found1 = mOccupantManager->GetOccupant(occupant.AsPPVoid(), x1, z1, filter);
					found2 = mOccupantManager->GetOccupant(occupant.AsPPVoid(), x2, z2, filter);
				}
				else
				{
					x2 = mCells[mSegments[1].first].x;
					z2 = mCells[mSegments[1].first].z;
					found2 = mOccupantManager->GetOccupant(occupant.AsPPVoid(), x2, z2, filter);
				}
			}
			if (found1 != found2)
			{
				int dx = found1 ? x1 - x2 : x2 - x1;
				int dz = found1 ? z1 - z2 : z2 - z1;
				int fromZ = found1 ? z1 : z2;
				int fromX = found1 ? x1 : x2;
				if (mOccupantManager->GetOccupant(occupant.AsPPVoid(), fromX + dx, fromZ + dz, filter) && (dx != 0 || dz != 0))
				{
					int count = mCells.size();
					int lastX = mCells[count - 1].x + dx;
					int lastZ = mCells[count - 1].z + dz;
					if (lastX >= 0 && lastX < mCityWidth && lastZ >= 0 && lastZ < mCityHeight)
					{
						for (int i = 0; i < count; i++)
						{
							mCells[i].x += dx;
							mCells[i].z += dz;
						}
					}
					start.x += dx;
					start.z += dz;
					end.x += dx;
					end.z += dz;
				}
			}
		}
	}

	if (type.width == 1 && (mRowCount > 2 || (mRowCount == mShortLength && mRowCount > 1)))
	{
		cRZAutoRefCount<cISC4OccupantFilter> filter(new cNetworkToolFilter(mFilterOwner));
		// extend the front by one row
		int dx, dz;
		if (mRowCount == mShortLength)
		{
			dx = mCells[mSegments[0].first].x - mCells[mSegments[1].first].x;
			dz = mCells[mSegments[0].first].z - mCells[mSegments[1].first].z;
		}
		else
		{
			dx = mCells[mSegments[1].first].x - mCells[mSegments[2].first].x;
			dz = mCells[mSegments[1].first].z - mCells[mSegments[2].first].z;
		}
		unsigned int newX = mCells[mSegments[0].first].x + dx;
		unsigned int newZ = mCells[mSegments[0].first].z + dz;
		if (newX < mCityWidth && newZ < mCityHeight && vfn_0x100() && vfn_0x104(newX, newZ))
		{
			bool replaced = false;
			bool noneYet = false;
			if (mShortLength == 0)
			{
				noneYet = true;
				if (mSegments[0].first == mSegments[0].last)
				{
					mCells[mSegments[0].first].x = newX;
					mCells[mSegments[0].first].z = newZ;
					replaced = true;
				}
			}
			// codegen-only: ? 1 : 0 on a bool, here and below; known only from the bytes
			int index = replaced ? 1 : 0;
			int count = mSegments[index].last - mSegments[index].first + 1;
			int source = mSegments[index].last;
			for (int i = 0; i < count; i++)
			{
				cPoint cell;
				cell.x = mCells[source].x + dx;
				cell.z = mCells[source].z + dz;
				mCells.insert(mCells.begin() + index, cell);
			}
			for (int j = index; j < mRowCount; j++)
			{
				mSegments[j].first += count;
				mSegments[j].last += count;
			}
			cSegment segment;
			segment.first = index;
			segment.last = index + count - 1;
			segment.field_0x08 = mSegments[0].field_0x08;
			mSegments.insert(mSegments.begin() + index, segment);
			if (!noneYet)
				mShortLength++;
			mRowCount++;
		}

		// extend the back by one row
		int last = mSegments.size() - 1;
		if (mRowCount == mShortLength)
		{
			dx = mCells[mSegments[last].first].x - mCells[mSegments[last - 1].first].x;
			dz = mCells[mSegments[last].first].z - mCells[mSegments[last - 1].first].z;
		}
		else
		{
			dx = mCells[mSegments[last - 1].first].x - mCells[mSegments[last - 2].first].x;
			dz = mCells[mSegments[last - 1].first].z - mCells[mSegments[last - 2].first].z;
		}
		newX = mCells[mSegments[last].first].x + dx;
		newZ = mCells[mSegments[last].first].z + dz;
		if (newX < mCityWidth && newZ < mCityHeight && vfn_0x100() && vfn_0x104(newX, newZ))
		{
			bool replaced = false;
			bool noneYet = false;
			if (mShortLength == 0)
			{
				noneYet = true;
				if (mSegments.back().first == mSegments.back().last)
				{
					mCells[mSegments.back().first].x = newX;
					mCells[mSegments.back().first].z = newZ;
					replaced = true;
				}
			}
			int index = replaced ? 1 : 0;
			const cSegment &segment = mSegments[mRowCount - index - 1];
			int count = segment.last - segment.first + 1;
			int source = mSegments[mRowCount - index - 1].first;
			for (int i = 0; i < count; i++, source++)
			{
				cPoint cell;
				cell.x = mCells[source].x + dx;
				cell.z = mCells[source].z + dz;
				mCells.insert(mCells.end() - index, cell);
			}
			for (int j = mSegments.size() - index; j < mRowCount; j++)
			{
				mSegments[j].first += count;
				mSegments[j].last += count;
			}
			cSegment added;
			added.first = mCells.size() - count - index;
			added.last = mCells.size() - index - 1;
			added.field_0x08 = mSegments[0].field_0x08;
			mSegments.insert(mSegments.end() - index, added);
			if (!noneYet)
				mShortLength++;
			mRowCount++;
		}
		// codegen-only: cleared before the end of the block; known only from the bytes
		filter = 0;   // the original releases it from a second register here (0063A60E), as an assignment does
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00639790
