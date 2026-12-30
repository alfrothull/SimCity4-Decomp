#include <vector>
#include <list>

struct cISC4Lot;

// Smart pointer of the lot lists. The copy constructor counts too: without it cl drops the AddRef and Release pairs.
template <class T> struct tCountedPtr
{
	tCountedPtr(T *object) : p(object) { if (p) p->AddRef(); }
	tCountedPtr(const tCountedPtr &other) : p(other.p) { if (p) p->AddRef(); }
	~tCountedPtr() { if (p) p->Release(); }
	operator T *() const { return p; }
	T *p;
};
typedef std::list<tCountedPtr<cISC4Lot> > cLotList;

struct cISC4BuildingOccupant;

// Lots that are developed together.
struct cISC4BusinessUnit
{
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual bool Add(cISC4Lot *lot);         // +0x0C
	virtual bool Remove(cISC4Lot *lot);      // +0x10
	virtual cLotList *GetMembers();          // +0x14
};

struct cISC4Lot
{
	virtual void vfn_0x00();
	virtual void AddRef();                   // +0x04
	virtual void Release();                  // +0x08
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual void vfn_0x58();
	virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual cISC4BusinessUnit *GetUnit();    // +0x64
	virtual void vfn_0x68();
	virtual void vfn_0x6c();
	virtual bool HasRoadAccess();            // +0x70
	virtual void vfn_0x74();
	virtual void vfn_0x78();
	virtual void vfn_0x7c();
	virtual void vfn_0x80();
	virtual void vfn_0x84();
	virtual void vfn_0x88();
	virtual void vfn_0x8c();
	virtual void vfn_0x90();
	virtual void vfn_0x94();
	virtual void vfn_0x98();
	virtual void vfn_0x9c();
	virtual void vfn_0xa0();
	virtual void vfn_0xa4();
	virtual void vfn_0xa8();
	virtual void vfn_0xac();
	virtual void vfn_0xb0();
	virtual void vfn_0xb4();
	virtual void vfn_0xb8();
	virtual void vfn_0xbc();
	virtual cISC4BuildingOccupant *GetBuilding();       // +0xC0
	virtual void vfn_0xc4();
	virtual void vfn_0xc8();
	virtual void vfn_0xcc();
	virtual void vfn_0xd0();
	virtual void vfn_0xd4();
	virtual void vfn_0xd8();
	virtual void vfn_0xdc();
	virtual void vfn_0xe0();
	virtual void vfn_0xe4();
	virtual void vfn_0xe8();
	virtual cISC4Lot *GetTravelDesignate();             // +0xEC
	virtual bool SetTravelDesignate(cISC4Lot *lot);     // +0xF0
};

class cSC4LotDeveloper
{
public:
	void PickUnitToJoin(cISC4Lot *lot);              // 0x006CB260
	void UpdateTravelDesignates(cISC4BusinessUnit *&unit);
};

// The iterator of the entry, or last if there is none.
// codegen-only: result starts as last and a break ends the loop; known only from the bytes
inline cLotList::iterator FindLot(cLotList::iterator first, cLotList::iterator last, const tCountedPtr<cISC4Lot> &lot)
{
	cLotList::iterator result = last;
	for (; first != last; ++first)
	{
		if (*first == lot)
		{
			result = first;
			break;
		}
	}
	return result;
}

// Sends the lots of a unit that have no usable travel designate to the first lot with road access and a building.
// Without such a lot the unit is dissolved: its lots leave it one by one until one of them finds another unit. All of
// them join that unit, and unit becomes that unit, or 0 if none was found.
#pragma code_seg(".text$006CB4D0")
void cSC4LotDeveloper::UpdateTravelDesignates(cISC4BusinessUnit *&unit)
{
	std::vector<tCountedPtr<cISC4Lot> > designates;
	cLotList *lots = unit->GetMembers();
	cLotList::iterator it;
	for (it = lots->begin(); it != lots->end(); ++it)
	{
		cISC4Lot *lot = *it;
		if (lot->HasRoadAccess() && lot->GetBuilding())
		{
			designates.push_back(tCountedPtr<cISC4Lot>(lot));
			break;
		}
	}

	int count = designates.size();
	if (count > 0)
	{
		for (it = lots->begin(); it != lots->end(); ++it)
		{
			cISC4Lot *lot = *it;
			cISC4Lot *designate = lot->GetTravelDesignate();
			bool isForeign = designate && FindLot(lots->begin(), lots->end(), tCountedPtr<cISC4Lot>(designate)) == lots->end();
			if (isForeign)
				lot->SetTravelDesignate(0);
			else if (designate)
			{
				if (designate->HasRoadAccess())
					continue;
				lot->SetTravelDesignate(0);
			}
			cISC4Lot *newDesignate = designates[0];
			if (lot != newDesignate)
				lot->SetTravelDesignate(newDesignate);
		}
	}
	else
	{
		cISC4BusinessUnit *newUnit = 0;
		cLotList oldLots(*unit->GetMembers());
		for (it = oldLots.begin(); it != oldLots.end(); ++it)
		{
			cISC4Lot *lot = *it;
			unit->Remove(lot);
			PickUnitToJoin(lot);
			newUnit = lot->GetUnit();
			if (newUnit)
				break;
		}
		if (newUnit)
		{
			for (it = oldLots.begin(); it != oldLots.end(); ++it)
			{
				cISC4Lot *lot = *it;
				cISC4BusinessUnit *oldUnit = lot->GetUnit();
				if (oldUnit)
					oldUnit->Remove(lot);
				newUnit->Add(lot);
			}
		}
		unit = newUnit;
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 006CB4D0
