#include <vector>
#include <algorithm>
#include <vector>
#include "gzcom.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISCPropertyHolder.h"

void *GZNew_004A3390(unsigned int size);   // 0x005E55E0

class cISC4PropertySource_004A3390 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004A3390();
	virtual void vfn_0x10_004A3390();
	virtual void vfn_0x14_004A3390();
	virtual cISCPropertyHolder *AsPropertyHolder();   // 0x18
};

// Vtable 0x00A8F9CC: the three cIGZUnknown slots only.
class cOccupantListProperty_004A3390 : public cIGZUnknown
{
public:
	cOccupantListProperty_004A3390() : refCount(0) {}
	static void *operator new(unsigned int size) { return GZNew_004A3390(size); }
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	std::vector<cISC4Occupant *> occupants;   // 0x04
	uint32_t refCount;                        // 0x10
};

class cOccupantGroupHandler_004A3390
{
public:
	bool RemoveOccupants(cISC4PropertySource_004A3390 *source);
private:
	char pad_0x00[0x14];
	cISC4OccupantManager *mManager;   // 0x14
};
#pragma code_seg(".text$004A3390")
bool cOccupantGroupHandler_004A3390::RemoveOccupants(cISC4PropertySource_004A3390 *source)
{
	bool result = false;
	cISCPropertyHolder *holder = source->AsPropertyHolder();
	if (holder)
	{
		cOccupantListProperty_004A3390 *property;
		if (holder->GetProperty(0xa8322b7f, 1, (void **)&property))
		{
			std::vector<cISC4Occupant *> &occupants = property->occupants;
			std::vector<cISC4Occupant *>::iterator end = occupants.end();
			for (std::vector<cISC4Occupant *>::iterator it = occupants.begin(); it != end; ++it)
			{
				cISC4Occupant *occupant = *it;
				if (mManager && occupant->IsFlagSet(1))
					mManager->RemoveOccupant(occupant, 0, 0);
				occupant->Shutdown();
			}
			occupants.clear();
			property->Release();
			holder->RemoveProperty(0xa8322b7f, 0);
			result = true;
		}
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
