#include <vector>
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "SC4Point.h"

#include "cRZAutoRefCount.h"
#include "cRZString.h"

void *AllocateObject_0051BDF0(unsigned int size);                     // 0x5E55E0
class cSC4ResponseCurve_0051BDF0
{
public:
	unsigned int SetResponseCurveData(const std::vector<SC4Point<float> > &points);   // 0x5F4480
	char pad_0x00[0x10];                                 // TODO(layout): not used here
};
struct tControllerTemplate_0051BDF0
{
	static void *operator new(unsigned int size) { return AllocateObject_0051BDF0(size); }

	char pad_0x00[4];                                    // TODO(layout): not used here
	cRZString name;                                      // +0x04
	unsigned int type;                                   // +0x18
	unsigned int kind;                                   // +0x1c
	float radius;                                        // +0x20
	cSC4ResponseCurve_0051BDF0 strength;                          // +0x24
	int field_0x34;
};
struct tAttractorTemplate_0051BDF0 : public tControllerTemplate_0051BDF0
{
	tAttractorTemplate_0051BDF0();                                // 0x51B1F0
	char pad_0x38[0x60];                                 // TODO(layout): not used here
};
struct tGeneratorTemplate_0051BDF0 : public tControllerTemplate_0051BDF0
{
	tGeneratorTemplate_0051BDF0();                                // 0x51B240
	char pad_0x38[0x7c];                                 // TODO(layout): not used here
};
void __cdecl RZSprintf_0051BDF0(cRZString &text, const char *format, ...);                                  // 0x90F574
#pragma code_seg(".text$0051BDF0")
tControllerTemplate_0051BDF0 *CreateTemplateInstance_0051BDF0(const cRZString &name, unsigned int type)
{
	// the binary keeps the NULL result in its own register (xor edi, edi at 0x51BDFD, mov eax, edi on the failing path);
	// direct returns fold it to xor eax, eax (0.264)
	tControllerTemplate_0051BDF0 *result = NULL;
	tControllerTemplate_0051BDF0 *controller;
	switch (type)
	{
	case 0x6a1628ba:
		controller = new tAttractorTemplate_0051BDF0;
		controller->kind = 0x6a1628ba;
		break;
	case 0x4a1628c5:
		controller = new tGeneratorTemplate_0051BDF0;
		controller->kind = 0x4a1628c5;
		break;
	default:
		{
			cRZString message;
			RZSprintf_0051BDF0(message, "Couldn't create a controller template for controller type %d!", type);
		}
		goto done;
	}
	controller->name = name;
	controller->type = type;
	controller->radius = 0.0f;
	controller->field_0x34 = -1;

	{
		std::vector<SC4Point<float> > curve;
		curve.push_back(SC4Point<float>(0.0f, 1.0f));
		curve.push_back(SC4Point<float>(24.0f, 1.0f));
		controller->strength.SetResponseCurveData(curve);
	}
	result = controller;
done:
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
