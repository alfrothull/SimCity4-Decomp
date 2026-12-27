// cSC4DynamicParticleSystem_00583C10::Update (vtable 0x00A9EF80, slot 3)
#include <list>
extern float DAT_00b22c34_00583C10;                                     // fill value of an unset vector component (see 0x583A00)

struct cS3DVector3_00583C10 { float x, y, z; cS3DVector3_00583C10() : x(DAT_00b22c34_00583C10), y(DAT_00b22c34_00583C10), z(DAT_00b22c34_00583C10) {} };
struct cS3DMatrix3_00583C10 { float m[9]; };
struct cS3DTransform_00583C10 { bool mDirty, mDirty2; cS3DMatrix3_00583C10 mRotation; float mTranslation[3]; float mScale; };
struct tMaterialState_00583C10 { unsigned char flags; float red, green, blue, alpha; };
class SC4DrawContext_00583C10 { public: void ResetShade(); };
class cISTETerrain_00583C10 { public: virtual void vfn_0x00_00583C10(); virtual void vfn_0x04_00583C10(); virtual void vfn_0x08_00583C10(); virtual void vfn_0x0c_00583C10(); virtual void vfn_0x10_00583C10(); virtual void vfn_0x14_00583C10(); virtual void vfn_0x18_00583C10(); virtual void vfn_0x1c_00583C10(); virtual void vfn_0x20_00583C10(); virtual void vfn_0x24_00583C10(); virtual void vfn_0x28_00583C10(); virtual void vfn_0x2c_00583C10(); virtual void vfn_0x30_00583C10(); virtual void vfn_0x34_00583C10(); virtual void vfn_0x38_00583C10(); virtual void vfn_0x3c_00583C10(); virtual void vfn_0x40_00583C10(); virtual void vfn_0x44_00583C10(); virtual void vfn_0x48_00583C10(); virtual void vfn_0x4c_00583C10(); virtual void vfn_0x50_00583C10(); virtual void vfn_0x54_00583C10(); virtual void vfn_0x58_00583C10(); virtual void vfn_0x5c_00583C10(); virtual void vfn_0x60_00583C10(); virtual void vfn_0x64_00583C10(); virtual void vfn_0x68_00583C10(); virtual void GetLerpedNormal(float x, float z, cS3DVector3_00583C10 *normal); };
class cISC4DrawnObject_00583C10
{
public:
	virtual void vfn_0x00_00583C10(); virtual void vfn_0x04_00583C10(); virtual void vfn_0x08_00583C10(); virtual void vfn_0x0c_00583C10(); virtual void vfn_0x10_00583C10(); virtual void vfn_0x14_00583C10(); virtual void vfn_0x18_00583C10(); virtual void vfn_0x1c_00583C10(); virtual void vfn_0x20_00583C10(); virtual void vfn_0x24_00583C10(); virtual void SetTransform(const cS3DTransform_00583C10 &transform);
	virtual void vfn_0x2c_00583C10(); virtual void Draw(SC4DrawContext_00583C10 *context, int flags); virtual void vfn_0x34_00583C10(); virtual void vfn_0x38_00583C10();
	virtual void GetMaterialState(tMaterialState_00583C10 &state); virtual void SetMaterialState(const tMaterialState_00583C10 &state);
};
struct tPosition_00583C10 { float x, z; };
extern cISTETerrain_00583C10 *DAT_00b43cf8_00583C10;
struct cDrawnObjectPtr_00583C10 {
	cISC4DrawnObject_00583C10 *p;
	cISC4DrawnObject_00583C10 *operator->() const { return p; }
	operator cISC4DrawnObject_00583C10 *() const { return p; }
};

#pragma code_seg(".text$00583C10")
struct tParticle_00583C10 { const tPosition_00583C10 *mPosition; cDrawnObjectPtr_00583C10 mObject; int field_0x08, field_0x0c, field_0x10, field_0x14; cS3DTransform_00583C10 mTransform; };
class cSC4DynamicParticleSystem_00583C10 { public: bool Update(SC4DrawContext_00583C10 *context); int pad_0x00[4]; std::list<tParticle_00583C10> mParticles; };
bool cSC4DynamicParticleSystem_00583C10::Update(SC4DrawContext_00583C10 *context)
{
	cISTETerrain_00583C10 *terrain = DAT_00b43cf8_00583C10;
	for (std::list<tParticle_00583C10>::iterator it = mParticles.begin(), end = mParticles.end(); it != end; ++it)
	{
		tParticle_00583C10 &particle = *it;
		if (particle.mPosition)
		{
			cS3DVector3_00583C10 normal;
			terrain->GetLerpedNormal(particle.mPosition->x, particle.mPosition->z, &normal);
			if (particle.mObject)
			{
				tMaterialState_00583C10 state;
				particle.mObject->GetMaterialState(state);
				particle.mObject->SetTransform(particle.mTransform);
				state.flags &= ~2;
				state.alpha = 255.0f;
				state.red = 1.0f;
				state.green = 1.0f;
				state.blue = 1.0f;
				particle.mObject->SetMaterialState(state);
				particle.mObject->Draw(context, 0);
			}
		}
	}
	context->ResetShade();
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
