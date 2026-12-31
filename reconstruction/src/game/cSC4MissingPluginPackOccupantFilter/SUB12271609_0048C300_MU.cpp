#include <vector>
#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
class cISC4Occupant_0048C300;
extern cIGZPersistResourceManager *DAT_00b43ca8_0048C300;  // the resource manager service
// 0x00497120; type and group are written through the last two pointers
void GetModelInstanceIds_0048C300(std::vector<unsigned long> *instances, std::vector<float> *offsets, cISC4Occupant_0048C300 *occupant, int zoom, int rotation,
	int state, bool flag, int orientation, uint32_t *type, uint32_t *group);
class cSC4MissingPluginPackOccupantFilter_0048C300
{
public:
	unsigned int AreModelsAvailableForZoomAndRotation(cISC4Occupant_0048C300 *occupant, int zoom, int rotation, int orientation, int state, bool flag);
};
// Tells the caller 0x0048C420 how the first model of the occupant resolves: 0 = its resource exists, 1 = it is
// missing, 2 = the occupant names no model for this zoom and rotation. The test for an empty list stands before the
// loop: the iterator is copied from begin() (0x0048C387) only after the branch at 0x0048C385.
#pragma code_seg(".text$0048C300")
unsigned int cSC4MissingPluginPackOccupantFilter_0048C300::AreModelsAvailableForZoomAndRotation(cISC4Occupant_0048C300 *occupant, int zoom, int rotation, int orientation, int state, bool flag)
{
	std::vector<unsigned long> instances(4);
	cGZPersistResourceKey key;
	GetModelInstanceIds_0048C300(&instances, 0, occupant, zoom, rotation, state, flag, orientation, &key.type, &key.group);
	if (instances.empty())
		return 2;
	for (std::vector<unsigned long>::iterator it = instances.begin(); it != instances.end(); ++it)
	{
		key.instance = *it;
		if (key.instance)
		{
			cIGZUnknown *model;
			if (DAT_00b43ca8_0048C300->GetResource(key, 0x456b8f1d, reinterpret_cast<void **>(&model), 0, 0))
			{
				model->Release();
				return 0;
			}
			return 1;
		}
	}
	return 2;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
