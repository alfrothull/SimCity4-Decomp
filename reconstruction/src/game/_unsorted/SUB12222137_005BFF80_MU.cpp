//@@block 005BFF80
#include <string>
#include <vector>
#include "cRZAutoRefCount.h"
#include "cS3DTransform.h"
#include "gzcom.h"

// default fill value of an unset vector component
extern float gUnsetComponent_00B22E74_005BFF80;

inline void Reset(cS3DTransform &transform)
{
	if (transform.changeFlags)
	{
		transform.rotation.SetIdentity();
		transform.scale = 1.0f;
		transform.position.Set(0.0f, 0.0f, 0.0f);
		transform.changeFlags = 0;
		++transform.changeCount;
	}
}

// A child of the effect, held by pointer. A class of its own: vector_0x12c is cleared
// element by element, not with memmove.
struct cEffectChild_005BFF80 { void *object; };

// What a playing effect is started with.
struct cEffectStart_005BFF80
{
	void *owner;
	char pad_0x04[0x1c];
	cS3DVector3 position;   // +0x20
};

struct cIEffect_005BFF80
{
	virtual void vfn_0x00_005BFF80() = 0;
};
struct cIEffectUnknown_005BFF80            // vtable 0x00A9EBE4
{
	virtual void vfn_b_0x00_005BFF80();
};

// Effect object with four transforms (vtables 0x00AA1170, 0x00AA1148).
class cTransformedEffect_005BFF80 : public cIEffect_005BFF80, public cIEffectUnknown_005BFF80
{
public:
	cTransformedEffect_005BFF80();
	void Start(const cEffectStart_005BFF80 *start);
	virtual void vfn_0x00_005BFF80();
	virtual void vfn_b_0x00_005BFF80();

	int refCount;                   // +0x08
	std::string name;               // +0x0c
	int field_0x18;
	int field_0x1c;
	int field_0x20;
	bool field_0x24;
	bool field_0x25;
	void *owner;                    // +0x28
	int field_0x2c;
	int field_0x30;
	cS3DTransform transform_0x34;
	cS3DTransform transform_0x6c;
	cS3DTransform transform_0xa4;
	cS3DTransform transform_0xdc;
	std::vector<int> vector_0x114;
	cS3DVector3 position;               // +0x120
	std::vector<cEffectChild_005BFF80> vector_0x12c;
	std::vector<int> vector_0x138;
	int state;                      // +0x144
	cRZAutoRefCount<cIGZUnknown> object_0x148;
};

#pragma code_seg(".text$005BFF80")
void cTransformedEffect_005BFF80::Start(const cEffectStart_005BFF80 *start)
{
	owner = start->owner;
	field_0x2c = 0;
	state = 0;
	Reset(transform_0x34);
	Reset(transform_0x6c);
	Reset(transform_0xa4);
	Reset(transform_0xdc);
	position = start->position;
	vector_0x12c.clear();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
