//@@block 00610120
// cSC4NetworkLotManager_00610120::Init (vtable slot 3)
// codegen-only: the original stores one vtable pointer in the message string (see gzcom.h). With the
// plain headers there is a second store before it (tested in this file, 0.044 instead of 0.041).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include <vector>
#include <hash_map>
#include "cRZAutoRefCount.h"
#include "gzcom.h"
#include "cRZString.h"
#include "cIGZMessageServer2.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4City.h"
#include "cISC4NetworkLotManager.h"

extern cIGZMessageServer2 *gMessageServer_00610120;                       // 0x00B43CCC

extern cISC4City *gCity_00610120;                                         // 0x00B43CEC
inline cISC4City *City_00610120() { return gCity_00610120; }

class cNetworkLotPiece_00610120 : public cIGZUnknown                      // neutral name, the class is not known
{
public:
	virtual void vfn_0x0c_00610120();
	virtual uint32_t vfn_0x10();                                 // +0x10, compared with the ID below
};
struct cNetworkLotConfiguration_00610120
{
	int field_0x00;
	int field_0x04;
	cRZAutoRefCount<cNetworkLotPiece_00610120> configuration;        // +0x08
	uint32_t configurationID;                                    // +0x0c
};

struct cSC4CellRect_00610120
{
	int32_t left, top, right, bottom;
	cSC4CellRect_00610120() {}
	cSC4CellRect_00610120(int32_t left_, int32_t top_, int32_t right_, int32_t bottom_) : left(left_), top(top_), right(right_), bottom(bottom_) {}
	bool Contains(int32_t x, int32_t z) const { return left <= x && top <= z && right >= x && bottom >= z; }
};
// A cell position that walks over a rectangle.
class cSC4CellWalker_00610120
{
public:
	void SetBounds(const cSC4CellRect_00610120 &bounds)
	{
		mBounds = bounds;
		if (mBounds.right < mBounds.left)
			mBounds.right = mBounds.left;
		if (mBounds.bottom < mBounds.top)
			mBounds.bottom = mBounds.top;
	}
	void SetPosition(int32_t x, int32_t z)
	{
		mX = x;
		mZ = z;
		mState = 0;
		if (!mBounds.Contains(mX, mZ))
			mState = 2;
	}

	uint8_t mState;                                              // +0x00 (2: outside the rectangle)
	int32_t mX, mZ;                                              // +0x04
	int32_t field_0x0c;
	cSC4CellRect_00610120 mBounds;                                        // +0x10
};

class cSC4NetworkLotManager_00610120 : public cISC4NetworkLotManager, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool Init();
	void LoadAllConfigurations_00610120();                                // 0x006100D0

private:
	std::hash_map<unsigned short, cNetworkLotConfiguration_00610120 *> mLots;                          // +0x0c
	std::hash_map<unsigned long, std::vector<cNetworkLotPiece_00610120 *> > mConfigurations;      // +0x20
	char pad_0x34[4];
	cSC4CellWalker_00610120 mWalker;                                      // +0x38
	char pad_0x58[0x70 - 0x58];
	bool mInitialized;                                           // +0x70
};

#pragma code_seg(".text$00610120")
bool cSC4NetworkLotManager_00610120::Init()
{
	if (!mInitialized)
	{
		mInitialized = true;
		gMessageServer_00610120->AddNotification(this, 0x89d3e9f3);
		gMessageServer_00610120->AddNotification(this, 0x99ef1143);
		gMessageServer_00610120->AddNotification(this, 0xa9b6c2d6);
		gMessageServer_00610120->AddNotification(this, 0x07699455);
		gMessageServer_00610120->AddNotification(this, 0xe8bda2e7);
		gMessageServer_00610120->AddNotification(this, 0x69247dc8);

		mWalker.SetBounds(cSC4CellRect_00610120(0, 0, City_00610120()->CellCountX() - 1, City_00610120()->CellCountZ() - 1));
		mWalker.SetPosition(0, 0);
		LoadAllConfigurations_00610120();

		std::vector<unsigned long> missingLots;
		for (std::hash_map<unsigned short, cNetworkLotConfiguration_00610120 *>::iterator lot = mLots.begin(); lot != mLots.end(); ++lot)
		{
			cNetworkLotConfiguration_00610120 *entry = (*lot).second;
			bool found = false;
			for (std::hash_map<unsigned long, std::vector<cNetworkLotPiece_00610120 *> >::iterator family = mConfigurations.begin(); family != mConfigurations.end(); ++family)
			{
				std::vector<cNetworkLotPiece_00610120 *> &configurations = (*family).second;
				for (std::vector<cNetworkLotPiece_00610120 *>::iterator p = configurations.begin(), last = configurations.end(); p != last; ++p)   // (the end has its own slot)
				{
					cNetworkLotPiece_00610120 *configuration = *p;
					if (configuration->vfn_0x10() == entry->configurationID)
					{
						entry->configuration = configuration;
						found = true;
						break;
					}
				}
				if (found)
					break;
			}
			if (!found)
			{
				cRZString message;
				message.Sprintf("Missing lot configuration 0x%08x\n", entry->configurationID);
				missingLots.push_back((*lot).first);
			}
		}
		for (uint32_t i = 0; i < missingLots.size(); ++i)
			mLots.erase((unsigned short)missingLots[i]);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
