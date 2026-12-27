// flags: DEFAULT
// Grid of occupant lists: first occupant that overlaps one cell and passes the filter (names inferred).
#include <list>
#include <vector>

struct cS3DVector3_0049E690
{
	float x, y, z;
	void Set(float x_, float y_, float z_) { x = x_; y = y_; z = z_; }
};

class cISC4Occupant_0049E690
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
	virtual void vfn_0x0c_0049E690();
	virtual void vfn_0x10_0049E690();
	virtual void vfn_0x14_0049E690();
	virtual void vfn_0x18_0049E690();
	virtual void vfn_0x1c_0049E690();
	virtual void vfn_0x20_0049E690();
	virtual void vfn_0x24_0049E690();
	virtual void GetBoundingBox(cS3DVector3_0049E690 *low, cS3DVector3_0049E690 *high);   // 0x28
};

class cISC4OccupantFilter_0049E690
{
public:
	virtual void vfn_0x00_0049E690();
	virtual void vfn_0x04_0049E690();
	virtual void vfn_0x08_0049E690();
	virtual bool IsOccupantIncluded(cISC4Occupant_0049E690 *occupant);      // 0x0c
};

class cLock_0049E690
{
public:
	virtual void vfn_0x00_0049E690();
	virtual void Lock();        // 0x04
	virtual void Unlock();      // 0x08
};

class cLockHolder_0049E690
{
public:
	cLockHolder_0049E690(cLock_0049E690 *newLock) : lock(newLock) { lock->Lock(); }
	~cLockHolder_0049E690() { lock->Unlock(); }
private:
	int field_0x00;             // TODO(layout): never read here, the binary leaves the slot unused
	cLock_0049E690 *lock;
};

typedef std::list<unsigned int> tOccupantList_0049E690;   // occupant pointers, bit 0 is a flag

class cOccupantGrid_0049E690
{
public:
	virtual void vfn_0x00_0049E690();
	virtual void vfn_0x04_0049E690();
	virtual void vfn_0x08_0049E690();
	virtual void vfn_0x0c_0049E690();
	virtual void vfn_0x10_0049E690();
	virtual void vfn_0x14_0049E690();
	virtual void vfn_0x18_0049E690();
	virtual void vfn_0x1c_0049E690();
	virtual void vfn_0x20_0049E690();
	virtual void vfn_0x24_0049E690();
	virtual void vfn_0x28_0049E690();
	virtual void vfn_0x2c_0049E690();
	virtual void vfn_0x30_0049E690();
	virtual void vfn_0x34_0049E690();
	virtual void vfn_0x38_0049E690();
	virtual void PositionToCell_0049E690(float x, float z, int *cellX, int *cellZ);   // 0x3c

	bool FindOccupantInCell(cISC4Occupant_0049E690 **result, int x, int z, cISC4OccupantFilter_0049E690 *filter);

private:
	int pad_0x04[2];
	bool hasOccupants;                                   // +0x0c
	int pad_0x10;
	cLock_0049E690 lock;                                          // +0x14
	int pad_0x18[5];
	int cellCountX;                                      // +0x2c
	int cellCountZ;                                      // +0x30
	int pad_0x34;
	std::vector<std::vector<tOccupantList_0049E690 *> > cells;    // +0x38
};

#pragma code_seg(".text$0049E690")
bool cOccupantGrid_0049E690::FindOccupantInCell(cISC4Occupant_0049E690 **result, int x, int z, cISC4OccupantFilter_0049E690 *filter)
{
	bool found = false;
	cLockHolder_0049E690 holder_0049E690(&lock);
	if (hasOccupants)
	{
		cS3DVector3_0049E690 areaHigh, areaLow;
		areaLow.Set((float)(x << 4), 0.0f, (float)(z << 4));
		areaHigh.Set(areaLow.x + 16.0f, 0.0f, areaLow.z + 16.0f);
		areaLow.x += 0.1f;
		areaLow.z += 0.1f;
		areaHigh.x -= 0.1f;
		areaHigh.z -= 0.1f;
		int cellX, cellZ;
		PositionToCell_0049E690(areaLow.x, areaLow.z, &cellX, &cellZ);
		tOccupantList_0049E690 *cell = cells[cellX][cellZ];
		if (cell)
		{
			tOccupantList_0049E690::iterator end = cell->end();
			for (tOccupantList_0049E690::iterator it = cell->begin(); it != end; ++it)
			{
				cISC4Occupant_0049E690 *occupant = reinterpret_cast<cISC4Occupant_0049E690 *>(*it & ~1u);
				if (!filter || filter->IsOccupantIncluded(occupant))
				{
					cS3DVector3_0049E690 low, high;
					occupant->GetBoundingBox(&low, &high);
					if (!(low.x >= areaHigh.x || areaLow.x >= high.x || low.z >= areaHigh.z || areaLow.z >= high.z))
					{
						*result = occupant;
						occupant->AddRef();
						found = true;
						break;
					}
				}
			}
		}
	}
	return found;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
