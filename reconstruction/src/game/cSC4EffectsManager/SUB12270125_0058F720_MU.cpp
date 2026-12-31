// cSC4EffectsManager::sCreateEffect_0058F720: script function (name, x, y, z): starts the named effect at the given place.
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cRZVariant.h"
#include "cISC4VisualEffect.h"

extern float DAT_00b22c5c_0058F720;          // fill value of an unset vector component

struct cS3DVector3_0058F720
{
	float x, y, z;
	cS3DVector3_0058F720() : x(DAT_00b22c5c_0058F720), y(DAT_00b22c5c_0058F720), z(DAT_00b22c5c_0058F720) {}
	cS3DVector3_0058F720(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_0058F720 &operator=(const cS3DVector3_0058F720 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	void Set(float x_, float y_, float z_) { x = x_; y = y_; z = z_; }
	float &operator[](int i) { return (&x)[i]; }
};
// same members as in 0055E550
// codegen-only: __forceinline on the two constructors, each tested alone as a plain member: cl leaves a call, the binary expands both
struct cS3DMatrix3_0058F720
{
	cS3DVector3_0058F720 rows[3];
	__forceinline cS3DMatrix3_0058F720() {}
	void SetIdentity()
	{
		SetColumn_0058F720(0, cS3DVector3_0058F720(1.0f, 0.0f, 0.0f));
		SetColumn_0058F720(1, cS3DVector3_0058F720(0.0f, 1.0f, 0.0f));
		SetColumn_0058F720(2, cS3DVector3_0058F720(0.0f, 0.0f, 1.0f));
	}
	void SetColumn_0058F720(int i, const cS3DVector3_0058F720 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
};
struct cS3DTransform
{
	unsigned char changeCount_0058F720;
	unsigned char changeFlags_0058F720;      // 1: moved, 2: scaled, 4: rotated
	cS3DMatrix3_0058F720 rotation;           // +0x04
	cS3DVector3_0058F720 position;           // +0x28
	float scale;                    // +0x34
	__forceinline cS3DTransform() : changeCount_0058F720(0), changeFlags_0058F720(0) { SetIdentity(); }
	void SetIdentity()
	{
		rotation.SetIdentity();
		scale = 1.0f;
		position.Set(0.0f, 0.0f, 0.0f);
		changeFlags_0058F720 = 0;
		changeCount_0058F720 = 0;
	}
	void SetPosition(const cS3DVector3_0058F720 &place)
	{
		position = place;
		changeFlags_0058F720 |= 1;
		changeCount_0058F720++;
	}
};

#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4

class cISC4VisualEffectCreator_0058F720
{
public:
	V4 V1 V1 V1
	virtual bool CreateVisualEffect(const char *name, void **effect);   // +0x1c
};
class cIGZScriptValues_0058F720
{
public:
	V4 V1
	virtual cIGZVariant *GetValue(int index);                               // +0x14
	V1
	virtual void SetValue(int index, const cRZVariant &value);              // +0x1c
};
class cIGZScriptContext_0058F720
{
public:
	V4 V4
	virtual void *GetFunction(void *state);                                 // +0x20
	V4 V4 V1
	virtual cISC4VisualEffectCreator_0058F720 *GetOwner(void *function);             // +0x48
};

#pragma code_seg(".text$0058F720")
bool sCreateEffect_0058F720(void *state, cIGZScriptValues_0058F720 *arguments, cIGZScriptValues_0058F720 *results, cIGZScriptContext_0058F720 *context)
{
	cISC4VisualEffectCreator_0058F720 *effects = context->GetOwner(context->GetFunction(state));
	bool created = false;
	cRZAutoRefCount<cISC4VisualEffect> effect;
	if (effects)
	{
		cRZString name;
		cS3DVector3_0058F720 position;
		arguments->GetValue(0)->GetValString(name);
		arguments->GetValue(1)->GetValFloat32(position.x);
		arguments->GetValue(2)->GetValFloat32(position.y);
		arguments->GetValue(3)->GetValFloat32(position.z);
		if (effects->CreateVisualEffect(name.ToChar(), effect.AsPPVoid()))
		{
			created = true;
			cS3DTransform transform;
			transform.SetPosition(position);
			effect->SetSourceTransform(transform);
			effect->Start(0);
		}
	}
	results->SetValue(1, cRZVariant(created));
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
