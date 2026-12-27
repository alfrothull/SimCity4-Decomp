#include <algorithm>
#include <hash_map>
#include <hash_set>
#include <list>

typedef unsigned int uint32_t;
typedef unsigned short uint16_t;

struct cSC4Cell_0052C4E0
{
	cSC4Cell_0052C4E0() {}
	cSC4Cell_0052C4E0(uint16_t cellX, uint16_t cellZ) : x(cellX), z(cellZ) {}
	cSC4Cell_0052C4E0(const cSC4Cell_0052C4E0 &other) : x(other.x), z(other.z) {}
	uint16_t x, z;
};
inline bool operator==(const cSC4Cell_0052C4E0 &a, const cSC4Cell_0052C4E0 &b) { return a.x == b.x && a.z == b.z; }
struct tCellHash_0052C4E0 { size_t operator()(const cSC4Cell_0052C4E0 &cell) const { return (static_cast<uint32_t>(cell.z) << 16) | cell.x; } };

template <class T> struct SC4Rect_0052C4E0
{
	SC4Rect_0052C4E0() {}
	template <class U> SC4Rect_0052C4E0(const SC4Rect_0052C4E0<U> &other) : left((T)other.left), top((T)other.top), right((T)other.right), bottom((T)other.bottom) {}
	T left, top, right, bottom;
};

class cISTETerrainDecal_0052C4E0
{
public:
	virtual void vfn_0x00_0052C4E0() = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void vfn_0x0c(int) = 0;
	virtual void vfn_0x10_0052C4E0() = 0;
	virtual void vfn_0x14_0052C4E0() = 0;
	virtual void vfn_0x18_0052C4E0() = 0;
	virtual void vfn_0x1c_0052C4E0() = 0;
	virtual void vfn_0x20_0052C4E0() = 0;
	virtual void vfn_0x24_0052C4E0() = 0;
	virtual void vfn_0x28_0052C4E0() = 0;
	virtual void vfn_0x2c_0052C4E0() = 0;
	virtual void vfn_0x30(int, const SC4Rect_0052C4E0<float> &area, int) = 0;
};

// Smart pointer that releases a GZCOM interface when it goes out of scope.
template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : p(0) {}
	cRZAutoRefCount(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	cRZAutoRefCount(const cRZAutoRefCount &other) : p(other.p)
	{
		if (p)
			p->AddRef();
	}
	~cRZAutoRefCount()
	{
		if (p)
			p->Release();
	}
	cRZAutoRefCount &operator=(T *q)
	{
		T *old = p;
		if (q != old)
		{
			if (q)
				q->AddRef();
			p = q;
			if (old)
				old->Release();
		}
		return *this;
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }
	// for QueryInterface(): releases the current object first
	void **AsPPVoid()
	{
		if (p)
		{
			T *old = p;
			p = 0;
			old->Release();
		}
		return (void **)&p;
	}

	T *p;
};

typedef std::hash_set<cSC4Cell_0052C4E0, tCellHash_0052C4E0> tCellSet_0052C4E0;
typedef std::hash_map<cSC4Cell_0052C4E0, cRZAutoRefCount<cISTETerrainDecal_0052C4E0>, tCellHash_0052C4E0> tCellDecalMap_0052C4E0;
typedef std::list<cSC4Cell_0052C4E0> tCellList_0052C4E0;

class cSC4Situation_0052C4E0
{
public:
	virtual void vfn_0x00_0052C4E0() = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10_0052C4E0() = 0;
	virtual void vfn_0x14_0052C4E0() = 0;
	virtual void vfn_0x18_0052C4E0() = 0;
	virtual void vfn_0x1c_0052C4E0() = 0;
	virtual void vfn_0x20_0052C4E0() = 0;
	virtual void vfn_0x24_0052C4E0() = 0;
	virtual void vfn_0x28_0052C4E0() = 0;
	virtual void vfn_0x2c_0052C4E0() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34_0052C4E0() = 0;
	virtual void vfn_0x38_0052C4E0() = 0;
	virtual void vfn_0x3c_0052C4E0() = 0;
	virtual void vfn_0x40_0052C4E0() = 0;
	virtual void vfn_0x44_0052C4E0() = 0;
	virtual void vfn_0x48_0052C4E0() = 0;
	virtual void vfn_0x4c_0052C4E0() = 0;
	virtual void vfn_0x50_0052C4E0() = 0;
	virtual void vfn_0x54_0052C4E0() = 0;
	virtual void vfn_0x58_0052C4E0() = 0;
	virtual void vfn_0x5c_0052C4E0() = 0;
	virtual void vfn_0x60_0052C4E0() = 0;
	virtual void vfn_0x64_0052C4E0() = 0;
	virtual void vfn_0x68_0052C4E0() = 0;
	virtual void vfn_0x6c_0052C4E0() = 0;
	virtual void vfn_0x70_0052C4E0() = 0;
	virtual void vfn_0x74_0052C4E0() = 0;
	virtual void vfn_0x78_0052C4E0() = 0;
	virtual void vfn_0x7c_0052C4E0() = 0;
	virtual void vfn_0x80_0052C4E0() = 0;
	virtual void vfn_0x84_0052C4E0() = 0;
	virtual void vfn_0x88_0052C4E0() = 0;
	virtual void vfn_0x8c_0052C4E0() = 0;
	virtual int GetTargetType() = 0;
	virtual void vfn_0x94_0052C4E0() = 0;
	virtual void vfn_0x98_0052C4E0() = 0;
	virtual void vfn_0x9c_0052C4E0() = 0;
	virtual const SC4Rect_0052C4E0<uint16_t> *GetTargetArea() = 0;
	virtual const tCellList_0052C4E0 &GetTargetCells() = 0;
};
class cISC4City_0052C4E0
{
public:
	virtual void vfn_0x00_0052C4E0() = 0;
	virtual void vfn_0x04_0052C4E0() = 0;
	virtual void vfn_0x08_0052C4E0() = 0;
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10_0052C4E0() = 0;
	virtual void vfn_0x14_0052C4E0() = 0;
	virtual void vfn_0x18_0052C4E0() = 0;
	virtual void vfn_0x1c_0052C4E0() = 0;
	virtual void vfn_0x20_0052C4E0() = 0;
	virtual void vfn_0x24_0052C4E0() = 0;
	virtual void vfn_0x28_0052C4E0() = 0;
	virtual void vfn_0x2c_0052C4E0() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34_0052C4E0() = 0;
	virtual void vfn_0x38_0052C4E0() = 0;
	virtual void vfn_0x3c_0052C4E0() = 0;
	virtual void vfn_0x40_0052C4E0() = 0;
	virtual void vfn_0x44_0052C4E0() = 0;
	virtual void vfn_0x48_0052C4E0() = 0;
	virtual void vfn_0x4c_0052C4E0() = 0;
	virtual void vfn_0x50_0052C4E0() = 0;
	virtual void vfn_0x54_0052C4E0() = 0;
	virtual void vfn_0x58_0052C4E0() = 0;
	virtual void vfn_0x5c_0052C4E0() = 0;
	virtual void vfn_0x60_0052C4E0() = 0;
	virtual void vfn_0x64_0052C4E0() = 0;
	virtual void vfn_0x68_0052C4E0() = 0;
	virtual void vfn_0x6c_0052C4E0() = 0;
	virtual void vfn_0x70_0052C4E0() = 0;
	virtual void vfn_0x74_0052C4E0() = 0;
	virtual void vfn_0x78_0052C4E0() = 0;
	virtual void vfn_0x7c_0052C4E0() = 0;
	virtual void vfn_0x80_0052C4E0() = 0;
	virtual void vfn_0x84_0052C4E0() = 0;
	virtual void vfn_0x88_0052C4E0() = 0;
	virtual void vfn_0x8c_0052C4E0() = 0;
	virtual void vfn_0x90_0052C4E0() = 0;
	virtual void vfn_0x94_0052C4E0() = 0;
	virtual void vfn_0x98_0052C4E0() = 0;
	virtual void vfn_0x9c_0052C4E0() = 0;
	virtual void vfn_0xa0_0052C4E0() = 0;
	virtual void vfn_0xa4_0052C4E0() = 0;
	virtual void vfn_0xa8_0052C4E0() = 0;
	virtual void vfn_0xac_0052C4E0() = 0;
	virtual void vfn_0xb0_0052C4E0() = 0;
	virtual void vfn_0xb4_0052C4E0() = 0;
	virtual void vfn_0xb8_0052C4E0() = 0;
	virtual void vfn_0xbc_0052C4E0() = 0;
	virtual void vfn_0xc0_0052C4E0() = 0;
	virtual void vfn_0xc4_0052C4E0() = 0;
	virtual void vfn_0xc8_0052C4E0() = 0;
	virtual void vfn_0xcc_0052C4E0() = 0;
	virtual void vfn_0xd0_0052C4E0() = 0;
	virtual void vfn_0xd4_0052C4E0() = 0;
	virtual void vfn_0xd8_0052C4E0() = 0;
	virtual void vfn_0xdc_0052C4E0() = 0;
	virtual void vfn_0xe0_0052C4E0() = 0;
	virtual void vfn_0xe4_0052C4E0() = 0;
	virtual void vfn_0xe8_0052C4E0() = 0;
	virtual void vfn_0xec_0052C4E0() = 0;
	virtual void vfn_0xf0_0052C4E0() = 0;
	virtual void vfn_0xf4_0052C4E0() = 0;
	virtual void vfn_0xf8_0052C4E0() = 0;
	virtual void vfn_0xfc_0052C4E0() = 0;
	virtual void vfn_0x100_0052C4E0() = 0;
	virtual void vfn_0x104_0052C4E0() = 0;
	virtual void vfn_0x108_0052C4E0() = 0;
	virtual void vfn_0x10c_0052C4E0() = 0;
	virtual void vfn_0x110_0052C4E0() = 0;
	virtual void vfn_0x114_0052C4E0() = 0;
	virtual void vfn_0x118_0052C4E0() = 0;
	virtual void vfn_0x11c_0052C4E0() = 0;
	virtual void vfn_0x120_0052C4E0() = 0;
	virtual void vfn_0x124_0052C4E0() = 0;
	virtual void vfn_0x128_0052C4E0() = 0;
	virtual void vfn_0x12c_0052C4E0() = 0;
	virtual void vfn_0x130_0052C4E0() = 0;
	virtual void vfn_0x134_0052C4E0() = 0;
	virtual void vfn_0x138_0052C4E0() = 0;
	virtual void vfn_0x13c_0052C4E0() = 0;
	virtual void vfn_0x140_0052C4E0() = 0;
	virtual void vfn_0x144_0052C4E0() = 0;
	virtual void vfn_0x148_0052C4E0() = 0;
	virtual void vfn_0x14c_0052C4E0() = 0;
	virtual void vfn_0x150_0052C4E0() = 0;
	virtual void vfn_0x154_0052C4E0() = 0;
	virtual void vfn_0x158_0052C4E0() = 0;
	virtual void vfn_0x15c_0052C4E0() = 0;
	virtual void vfn_0x160_0052C4E0() = 0;
	virtual void vfn_0x164_0052C4E0() = 0;
	virtual void vfn_0x168_0052C4E0() = 0;
	virtual void vfn_0x16c_0052C4E0() = 0;
	virtual void vfn_0x170_0052C4E0() = 0;
	virtual int CellCountX() = 0;
	virtual int CellCountZ() = 0;
};
class cISC4EffectsManager_0052C4E0
{
public:
	virtual void vfn_0x00_0052C4E0() = 0;
	virtual void vfn_0x04_0052C4E0() = 0;
	virtual void vfn_0x08_0052C4E0() = 0;
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10_0052C4E0() = 0;
	virtual void vfn_0x14_0052C4E0() = 0;
	virtual void vfn_0x18_0052C4E0() = 0;
	virtual bool CreateVisualEffect(uint32_t textureId, void **decal) = 0;
};

extern cISC4City_0052C4E0 *gCity_0052C4E0;                  // 0x00B43CEC
extern cISC4EffectsManager_0052C4E0 *gEffectsManager_0052C4E0;      // 0x00B43D1C
extern uint32_t gTargetDecalId_0052C4E0;           // 0x00B09AE0
extern uint32_t gAreaTargetDecalId_0052C4E0;       // 0x00B09AE8

class cSC4CitySituationManager_0052C4E0
{
public:
	bool RebuildTargetCoverage();
	void InitLotCoverageCells_0052C4E0();          // 0x005299C0
	void InitNetworkCoverageCells_0052C4E0();      // 0x00529680
	void InitZoneCoverageCells_0052C4E0();         // 0x0052B450
	void UpdateTargetMarker_0052C4E0();            // 0x00529560

	char pad_0x000[0x9f4];
	cRZAutoRefCount<cSC4Situation_0052C4E0> situation;             // +0x9f4
	char pad_0x9f8[0x54];
	cRZAutoRefCount<cSC4Situation_0052C4E0> trackedObject;                  // +0xa4c
	char pad_0xa50[0x58];
	tCellSet_0052C4E0 coverageCells;               // +0xaa8
	uint32_t treatedCellCount;            // +0xabc
	uint32_t coverageCellCount;           // +0xac0
	tCellDecalMap_0052C4E0 cellDecals;             // +0xac4
	cSC4Cell_0052C4E0 coverageCenter;              // +0xad8
};

#pragma code_seg(".text$0052C4E0")
bool cSC4CitySituationManager_0052C4E0::RebuildTargetCoverage()
{
	coverageCells.clear();
	if (situation && trackedObject)
	{
		switch (situation->GetTargetType())
		{
		case 2:
			InitLotCoverageCells_0052C4E0();
			break;
		case 3:
			InitNetworkCoverageCells_0052C4E0();
			break;
		case 4:
			{
				SC4Rect_0052C4E0<uint16_t> area = *situation->GetTargetArea();
				for (uint16_t x = area.left; x <= area.right; ++x)
					for (uint16_t z = area.top; z <= area.bottom; ++z)
						coverageCells.insert(cSC4Cell_0052C4E0(x, z));
			}
			break;
		case 7:
			{
				int centerX = gCity_0052C4E0->CellCountX() / 2;
				int centerZ = gCity_0052C4E0->CellCountZ() / 2;
				coverageCells.clear();
				const tCellList_0052C4E0 &cells = situation->GetTargetCells();
				for (tCellList_0052C4E0::const_iterator it = cells.begin(), end = cells.end(); it != end; ++it)
				{
					cSC4Cell_0052C4E0 cell(*it);
					cell.x += centerX;
					cell.z += centerZ;
					if (!coverageCells.count(cell))
						coverageCells.insert(cell);
				}
			}
			break;
		case 1:
		case 5:
		case 6:
			InitZoneCoverageCells_0052C4E0();
			break;
		}

		coverageCellCount = coverageCells.size();
		treatedCellCount = 0;
		if (coverageCellCount > 0)
		{
			cISC4EffectsManager_0052C4E0 *factory = gEffectsManager_0052C4E0;
			if (factory)
			{
				cRZAutoRefCount<cISTETerrainDecal_0052C4E0> decal;
				tCellSet_0052C4E0::iterator it = coverageCells.begin();
				SC4Rect_0052C4E0<long> bounds;
				bounds.left = bounds.right = it->x;
				bounds.top = bounds.bottom = it->z;
				for (it = coverageCells.begin(); it != coverageCells.end(); ++it)
				{
					bounds.left = std::min<int>(bounds.left, it->x);
					bounds.right = std::max<int>(bounds.right, it->x);
					bounds.top = std::min<int>(bounds.top, it->z);
					bounds.bottom = std::min<int>(bounds.bottom, it->z);   // the original takes the minimum here too
					uint32_t textureId = situation->GetTargetType() == 6 ? gAreaTargetDecalId_0052C4E0 : gTargetDecalId_0052C4E0;
					if (factory->CreateVisualEffect(textureId, decal.AsPPVoid()))
					{
						SC4Rect_0052C4E0<int> cellArea;
						cellArea.left = it->x;
						cellArea.right = cellArea.left + 1;
						cellArea.top = it->z;
						cellArea.bottom = cellArea.top + 1;
						cISTETerrainDecal_0052C4E0 *newDecal = decal;
						newDecal->vfn_0x30(12, cellArea, 4);
						decal->vfn_0x0c(0);
						cellDecals.insert(tCellDecalMap_0052C4E0::value_type(*it, decal));
					}
				}
				coverageCenter.x = bounds.left + (bounds.right - bounds.left) / 2;
				coverageCenter.z = bounds.top + (bounds.bottom - bounds.top) / 2;
				UpdateTargetMarker_0052C4E0();
			}
		}
		return coverageCellCount > 0;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
