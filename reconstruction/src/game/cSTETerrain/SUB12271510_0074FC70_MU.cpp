#include <map>
#include <vector>
#include "cIGZPersistResourceManager.h"
#include "cISCResExemplar.h"
struct cISCPropertyHolder;
struct cGZPersistResourceKey { uint32_t type, group; unsigned long instance; };
extern cIGZPersistResourceManager *gResourceManager_0074FC70;            // 0xB4BC40
// The game's own STLport takes the fill value by reference; the 4.6.0 headers of this build pass it by value.
template <class T> class cGameVector_0074FC70 : public std::vector<T>
{
public:
	void resize(size_type count, const T &fill)
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), fill);
	}
	void resize(size_type count) { resize(count, T()); }
};
struct sBrushEffect_0074FC70 { uint32_t field_0x00, field_0x04; };
struct sBrushComponent_0074FC70
{
	uint32_t field_0x00;
	uint32_t type;
	int field_0x08;
	bool field_0x0c;
	std::vector<float> values_0x10;
	std::vector<float> values_0x1c;
	bool field_0x28;
	uint32_t field_0x2c, field_0x30;
	float field_0x34;
	sBrushEffect_0074FC70 effect;
	std::vector<float> values_0x40;
};                                                              // 0x4C bytes
struct sBrushDescription_0074FC70
{
	uint32_t id;
	bool isRotated;
	float angle;
	cGameVector_0074FC70<float> values;                                         // +0x0c
	std::vector<sBrushComponent_0074FC70> components;                    // +0x18
	uint32_t field_0x24[5];
	uint32_t field_0x38[10];
	int field_0x60, field_0x64;
	uint32_t field_0x68, field_0x6c;
};                                                              // 0x70 bytes
typedef std::map<unsigned long, sBrushDescription_0074FC70> BrushMap_0074FC70;
extern BrushMap_0074FC70 gBrushes_0074FC70;                                       // 0xB4BD58
bool ReadBrushWholeProperties_0074FC70(cISCPropertyHolder *properties, sBrushDescription_0074FC70 *brush);      // 0x747EC0
bool ReadBrushComponentProperties_0074FC70(cISCPropertyHolder *properties, sBrushDescription_0074FC70 *brush);  // 0x74F4A0
bool ReadBrushUIProperties_0074FC70(cISCPropertyHolder *properties, sBrushDescription_0074FC70 *brush);         // 0x747DE0
#pragma code_seg(".text$0074FC70")
void ReadBrushDescription_0074FC70(const cGZPersistResourceKey &key)
{
	const unsigned long &id = key.instance;
	if (gBrushes_0074FC70.find(id) != gBrushes_0074FC70.end())
		return;
	cISCResExemplar *resource;
	if (!gResourceManager_0074FC70->GetResource(key, 0xa52160f5, (void **)&resource, 0, 0))
		return;
	std::pair<BrushMap_0074FC70::iterator, bool> result = gBrushes_0074FC70.insert(BrushMap_0074FC70::value_type(id, sBrushDescription_0074FC70()));
	sBrushDescription_0074FC70 &brush = result.first->second;
	cISCPropertyHolder *properties = resource->AsISCPropertyHolder();
	brush.values.resize(5);
	brush.values[0] = 0.0f;
	brush.values[1] = 0.0f;
	brush.values[2] = 0.0f;
	brush.values[3] = 0.0f;
	brush.values[4] = 0.0f;
	brush.id = id;
	bool ok = ReadBrushWholeProperties_0074FC70(properties, &brush);
	if (ok)
		ok = ReadBrushComponentProperties_0074FC70(properties, &brush);
	if (ok)
		ok = ReadBrushUIProperties_0074FC70(properties, &brush);
	if (!ok)
		gBrushes_0074FC70.erase(id);
	resource->Release();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
