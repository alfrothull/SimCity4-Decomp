// cSC4WinMapView_007A1390 (007A1390): brings the markers on the map in line with the wanted ones
#include <set>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cISC4Occupant.h"

// the model that shows it on the map (made by PlaceModel_007A1390)
class cISceneModel_007A1390 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007A1390();
	virtual bool SetVisible(bool visible);   // 0x10
};

// one marker of the map; the sets are ordered by the occupant's address
struct cPlacedModel_007A1390
{
	bool operator<(const cPlacedModel_007A1390 &other) const { return (int)(cISC4Occupant *)occupant < (int)(cISC4Occupant *)other.occupant; }
	cPlacedModel_007A1390 &operator=(const cPlacedModel_007A1390 &other);   // 0x0079F760

	// Takes the marker off the map. Expanded at all three places; where the occupant is known to be null cl drops
	// that half of it, which still shifts the registers of the later virtual calls.
	void Hide()
	{
		if (occupant)
			occupant->SetHighlight(0, 0);
		if (model)
			model->SetVisible(false);
	}

	cRZAutoRefCount<cISC4Occupant> occupant;
	cRZAutoRefCount<cISceneModel_007A1390> model;   // +0x04
	float halfScale;                       // +0x08
	cS3DVector3 position;                  // +0x0c
};
typedef std::multiset<cPlacedModel_007A1390> cPlacedModelSet_007A1390;

class cSC4WinMapView_007A1390
{
public:
	bool UpdatePlacedModels();

private:
	void PlaceModel_007A1390(cPlacedModel_007A1390 *placed);   // 0x0079F620

	uint8_t pad_0x000[0x968];
	cPlacedModelSet_007A1390 mPlacedModels;   // +0x968
	cPlacedModelSet_007A1390 mWantedModels;   // +0x974
};

#pragma code_seg(".text$007A1390")
// Makes the placed markers equal to the wanted ones (both sets are walked in order) and empties the wanted set.
bool cSC4WinMapView_007A1390::UpdatePlacedModels()
{
	cPlacedModelSet_007A1390::iterator placed = mPlacedModels.begin(), placedEnd = mPlacedModels.end();
	cPlacedModelSet_007A1390::iterator wanted = mWantedModels.begin(), wantedEnd = mWantedModels.end();
	bool changed = false;
	while (placed != placedEnd && wanted != wantedEnd)
	{
		cPlacedModel_007A1390 &current = const_cast<cPlacedModel_007A1390 &>(*placed);
		cPlacedModel_007A1390 &target = const_cast<cPlacedModel_007A1390 &>(*wanted);
		if (current < target)
		{
			current.Hide();
			mPlacedModels.erase(placed++);
			changed = true;
		}
		else if (target < current)
		{
			PlaceModel_007A1390(&target);
			mPlacedModels.insert(placed, target);
			++wanted;
			changed = true;
		}
		else if (!current.occupant)
		{
			// markers without an occupant are not told apart by the order
			current.Hide();
			PlaceModel_007A1390(&target);
			current = target;
			++placed;
			++wanted;
			changed = true;
		}
		else
		{
			++placed;
			++wanted;
		}
	}
	if (placed != placedEnd || wanted != wantedEnd)
		changed = true;
	while (placed != placedEnd)
	{
		const_cast<cPlacedModel_007A1390 &>(*placed).Hide();
		mPlacedModels.erase(placed++);
	}
	while (wanted != wantedEnd)
	{
		PlaceModel_007A1390(const_cast<cPlacedModel_007A1390 *>(&*wanted));
		mPlacedModels.insert(placedEnd, *wanted);
		++wanted;
	}
	mWantedModels.clear();
	return changed;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
