#include <algorithm>
#include <list>
#include <vector>

class cISC4Occupant_0049EF60
{
public:
	virtual void vfn_0x00_0049EF60();
	virtual void AddRef();                                         // +0x04
	virtual void Release();                                        // +0x08
	virtual void vfn_0x0c();
	virtual void vfn_0x10_0049EF60();
	virtual void vfn_0x14_0049EF60();
	virtual int vfn_0x18();
	virtual void vfn_0x1c_0049EF60();
	virtual void vfn_0x20_0049EF60();
	virtual void vfn_0x24_0049EF60();
	virtual void GetBoundingBox(float *low, float *high);               // +0x28
	virtual void vfn_0x2c_0049EF60();
	virtual void vfn_0x30_0049EF60();
	virtual void vfn_0x34_0049EF60();
	virtual void vfn_0x38_0049EF60();
	virtual void PostOccupantMessage(unsigned int message, unsigned int data);   // +0x3c
	virtual void vfn_0x40_0049EF60();
	virtual void vfn_0x44_0049EF60();
	virtual void vfn_0x48_0049EF60();
	virtual void vfn_0x4c_0049EF60();
	virtual void vfn_0x50_0049EF60();
	virtual void vfn_0x54_0049EF60();
	virtual void vfn_0x58_0049EF60();
	virtual void vfn_0x5c_0049EF60();
	virtual void vfn_0x60_0049EF60();
	virtual void vfn_0x64_0049EF60();
	virtual void SetOccupantManagerBBox(unsigned char *cells);                // +0x68: x0, z0, x1, z1; may change them
	virtual void vfn_0x6c_0049EF60();
	virtual void vfn_0x70_0049EF60();
	virtual void SetFlag(int flag);                                // +0x74
	virtual void vfn_0x78_0049EF60();
	virtual void vfn_0x7c_0049EF60();
	virtual bool IsFlagSet(int flag);                                // +0x80
};

// An entry is the occupant_0049EF60's address; bit 0 is set when the occupant_0049EF60 covers a single cell.
typedef std::list<unsigned int> CellOccupantList_0049EF60;

struct IsOccupant_0049EF60
{
	unsigned int occupant_0049EF60;
	IsOccupant_0049EF60(unsigned int o) : occupant_0049EF60(o) {}
	bool operator()(unsigned int entry) const { return occupant_0049EF60 == (entry & ~1u); }
};

struct cRZCriticalSection
{
	virtual void vfn_0x00_0049EF60();
	virtual void Lock();     // +0x04
	virtual void Unlock();   // +0x08
};

class cOccupantGrid_0049EF60
{
public:
	virtual void vfn_0x00_0049EF60();
	virtual void vfn_0x04_0049EF60();
	virtual void vfn_0x08_0049EF60();
	virtual void vfn_0x0c();
	virtual void vfn_0x10_0049EF60();
	virtual void vfn_0x14_0049EF60();
	virtual void vfn_0x18();
	virtual void vfn_0x1c_0049EF60();
	virtual void vfn_0x20_0049EF60();
	virtual void vfn_0x24_0049EF60();
	virtual void vfn_0x28_0049EF60();
	virtual void vfn_0x2c_0049EF60();
	virtual void vfn_0x30_0049EF60();
	virtual void vfn_0x34_0049EF60();
	virtual void vfn_0x38_0049EF60();
	virtual void PositionToCell_0049EF60(float x, float z, int *cellX, int *cellZ);   // +0x3c

	void PositionToCell8_0049EF60(float x, float z, unsigned char *cellX, unsigned char *cellZ);   // 0x49DAC0
	bool AddOccupant(cISC4Occupant_0049EF60 *occupant_0049EF60, unsigned int messageData);

private:
	char pad_0x04[0x10];
	cRZCriticalSection criticalSection;                      // +0x14
	char pad_0x18[0x20];
	std::vector<std::vector<CellOccupantList_0049EF60 *> > cells;     // +0x38
};

#pragma code_seg(".text$0049EF60")
bool cOccupantGrid_0049EF60::AddOccupant(cISC4Occupant_0049EF60 *occupant_0049EF60, unsigned int messageData)
{
	bool added = false;
	if (occupant_0049EF60 && !occupant_0049EF60->IsFlagSet(1))
	{
		criticalSection.Lock();
		occupant_0049EF60->AddRef();
		occupant_0049EF60->vfn_0x0c();
		if (occupant_0049EF60->vfn_0x18())
		{
			bool firstCell = true;
			unsigned char rect[4];
			{
				float low[3], high[3];
				occupant_0049EF60->GetBoundingBox(low, high);
				if (high[0] - low[0] > 1.0f)
				{
					low[0] += 0.1f;
					high[0] -= 0.1f;
				}
				if (high[2] - low[2] > 1.0f)
				{
					low[2] += 0.1f;
					high[2] -= 0.1f;
				}
				int cellX, cellZ;
				PositionToCell_0049EF60(low[0], low[2], &cellX, &cellZ);
				rect[0] = (unsigned char)cellX;
				rect[1] = (unsigned char)cellZ;
				PositionToCell8_0049EF60(high[0], high[2], &rect[2], &rect[3]);
			}
			occupant_0049EF60->SetOccupantManagerBBox(rect);
			bool singleCell = rect[2] <= rect[0] && rect[3] <= rect[1];
			unsigned int entry = (unsigned int)occupant_0049EF60 + singleCell;
			for (int x = rect[0]; x <= rect[2]; x++)
			{
				for (int z = rect[1]; z <= rect[3]; z++)
				{
					CellOccupantList_0049EF60 *cell = cells[x][z];
					if (!cell)
						cell = cells[x][z] = new CellOccupantList_0049EF60;
					if (cell)
					{
						if (firstCell)
						{
							// an occupant_0049EF60 that is already in its first cell is already in the grid
							firstCell = false;
							if (std::find_if(cell->begin(), cell->end(), IsOccupant_0049EF60((unsigned int)occupant_0049EF60)) != cell->end())
								goto unlock;
						}
						cell->push_front(entry);
					}
				}
			}
			added = true;
		}
	unlock:
		criticalSection.Unlock();
		if (added)
		{
			occupant_0049EF60->SetFlag(1);
			occupant_0049EF60->PostOccupantMessage(0x99ef1142, messageData);
		}
		else
			occupant_0049EF60->Release();
	}
	return added;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
