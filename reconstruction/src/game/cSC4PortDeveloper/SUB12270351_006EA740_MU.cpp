// cSC4PortDeveloper_006EA740::LoadPort: loads the configuration exemplar of one port type and adds it to the port list.
#include <vector>
#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cISCResExemplar.h"

class cISCPropertyHolder;
extern cIGZPersistResourceManager *gResourceManager_006EA740;   // 0x00B43CA8
extern float gDefaultPortFactor_006EA740;                       // 0x00B4A5A8

struct cPortStage_006EA740
{
	int index;
	uint32_t field_0x04_006EA740;
	__int64 field_0x08;
	uint32_t field_0x10;
	__int64 field_0x18;
};
class cPortTypeConfig_006EA740
{
public:
	cPortTypeConfig_006EA740() : field_0x04_006EA740(0), mType_006EA740(-1), mStageCount_006EA740(0), mFactor_006EA740(gDefaultPortFactor_006EA740), mFlags_006EA740(2) {}
	virtual ~cPortTypeConfig_006EA740();
	static void *operator new(size_t size);   // 0x005E55E0
	bool LoadConfiguration(int type, cISCPropertyHolder *properties);   // 0x006EA3F0

	int field_0x04_006EA740;
	int mType_006EA740;                 // +0x08
	uint32_t mStageCount_006EA740;      // +0x0c
	float mFactor_006EA740;             // +0x10
	std::vector<cPortStage_006EA740> mStages;  // +0x14
	uint8_t mFlags_006EA740;            // +0x20
	std::vector<std::vector<float> > mTable;  // +0x24
};

class cSC4PortDeveloper_006EA740
{
public:
	bool LoadPort(int index);

	char pad_0x00[0x48];
	std::vector<cPortTypeConfig_006EA740 *> mPorts;      // +0x48
	std::vector<uint32_t> mPortInstances;       // +0x54
};

#pragma code_seg(".text$006EA740")
bool cSC4PortDeveloper_006EA740::LoadPort(int index)
{
	bool ok = false;
	cISCResExemplar *exemplar = 0;
	cIGZPersistResourceManager *manager = gResourceManager_006EA740;
	cGZPersistResourceKey key(0x6534284a, 0x67cd5fa1, mPortInstances[index]);
	if (manager->GetResource(key, 0xa52160f5, reinterpret_cast<void **>(&exemplar), 0, 0))
	{
		cISCPropertyHolder *properties = exemplar->AsISCPropertyHolder();
		cPortTypeConfig_006EA740 *port = new cPortTypeConfig_006EA740;
		if (port)
		{
			port->LoadConfiguration(index, properties);
			mPorts.push_back(port);
			ok = true;
		}
		exemplar->Release();
	}
	return ok;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
