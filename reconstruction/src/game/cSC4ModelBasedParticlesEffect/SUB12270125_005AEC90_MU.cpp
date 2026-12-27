#include <stddef.h>
#include <string>
#include <vector>
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

// Local copy of cIGZString/cRZString: the original inlines the default constructor and uses the
// string reference that Sprintf returns; the shared header declares neither.
// codegen-only: novtable (without it the vtable pointer of the base is stored first)
class __declspec(novtable) cIGZString
{
public:
	virtual void vfn_0x00_005AEC90(); virtual void vfn_0x04_005AEC90(); virtual void vfn_0x08_005AEC90(); virtual void vfn_0x0c_005AEC90(); virtual void vfn_0x10_005AEC90();
	virtual const char *ToChar() const;                      // +0x14
	virtual void vfn_0x18_005AEC90(); virtual void vfn_0x1c_005AEC90(); virtual void vfn_0x20_005AEC90(); virtual void vfn_0x24_005AEC90(); virtual void vfn_0x28_005AEC90(); virtual void vfn_0x2c_005AEC90(); virtual void vfn_0x30_005AEC90(); virtual void vfn_0x34_005AEC90(); virtual void vfn_0x38_005AEC90(); virtual void vfn_0x3c_005AEC90(); virtual void vfn_0x40_005AEC90(); virtual void vfn_0x44_005AEC90(); virtual void vfn_0x48_005AEC90(); virtual void vfn_0x4c_005AEC90(); virtual void vfn_0x50_005AEC90(); virtual void vfn_0x54_005AEC90(); virtual void vfn_0x58_005AEC90(); virtual void vfn_0x5c_005AEC90(); virtual void vfn_0x60_005AEC90(); virtual void vfn_0x64_005AEC90(); virtual void vfn_0x68_005AEC90();
	virtual cIGZString &Sprintf(const char *format, ...);    // +0x6c
};
class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}
	~cRZString() {}
	virtual void vfn_0x00_005AEC90(); virtual void vfn_0x04_005AEC90(); virtual void vfn_0x08_005AEC90(); virtual void vfn_0x0c_005AEC90(); virtual void vfn_0x10_005AEC90();
	virtual const char *ToChar() const;
	virtual void vfn_0x18_005AEC90(); virtual void vfn_0x1c_005AEC90(); virtual void vfn_0x20_005AEC90(); virtual void vfn_0x24_005AEC90(); virtual void vfn_0x28_005AEC90(); virtual void vfn_0x2c_005AEC90(); virtual void vfn_0x30_005AEC90(); virtual void vfn_0x34_005AEC90(); virtual void vfn_0x38_005AEC90(); virtual void vfn_0x3c_005AEC90(); virtual void vfn_0x40_005AEC90(); virtual void vfn_0x44_005AEC90(); virtual void vfn_0x48_005AEC90(); virtual void vfn_0x4c_005AEC90(); virtual void vfn_0x50_005AEC90(); virtual void vfn_0x54_005AEC90(); virtual void vfn_0x58_005AEC90(); virtual void vfn_0x5c_005AEC90(); virtual void vfn_0x60_005AEC90(); virtual void vfn_0x64_005AEC90(); virtual void vfn_0x68_005AEC90();
	virtual cIGZString &Sprintf(const char *format, ...);
	uint32_t refCount;
};
struct cS3DVector3_005AEC90
{
	float x, y, z;
	cS3DVector3_005AEC90(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};
class cRZRandom_005AEC90 { public: uint32_t RandomUint32Uniform(uint32_t limit); };   // 0x9136B1
extern cRZRandom_005AEC90 gParticleRandom_005AEC90;       // 0xB22DF8
struct cSC4ParticlesDescription_005AEC90
{
	uint32_t drawFlags;             // +0x00
	char pad_0x04[4];             // TODO(layout): only the members used here are named
	uint32_t flags;               // +0x08
	char pad_0x0c[0xc4];
	uint32_t modelId;             // +0xd0
	char pad_0xd4[0x8c];
	std::string name;             // +0x160
	char pad_0x16c[0x74];
	std::vector<uint32_t> modelIds;   // +0x1e0
	bool HasFlag(int bit) const { return (flags >> bit) & 1; }
	bool HasDrawFlag(int bit) const { return (drawFlags >> bit) & 1; }
};
struct sModelDrawSettings_005AEC90
{
	uint8_t flags;                // +0x00
	uint8_t field_0x01;
	float colour[4];              // +0x04
	sModelDrawSettings_005AEC90();         // 0x48EEF0
};
struct cISC4ModelInstance_005AEC90
{
	virtual void vfn_0x00_005AEC90(); virtual uint32_t AddRef();   // +0x04
	virtual uint32_t Release();                                 // +0x08
	virtual void vfn_0x0c_005AEC90(); virtual void vfn_0x10_005AEC90(); virtual void vfn_0x14_005AEC90(); virtual void vfn_0x18_005AEC90(); virtual void vfn_0x1c_005AEC90(); virtual void vfn_0x20_005AEC90(); virtual void vfn_0x24_005AEC90(); virtual void vfn_0x28_005AEC90(); virtual void vfn_0x2c_005AEC90(); virtual void vfn_0x30_005AEC90(); virtual void vfn_0x34_005AEC90(); virtual void vfn_0x38_005AEC90(); virtual void vfn_0x3c_005AEC90();
	virtual void SetDrawSettings(const sModelDrawSettings_005AEC90 &settings);   // +0x40
};
struct cISTEAnimation_005AEC90 { virtual void vfn_0x00_005AEC90(); virtual void vfn_0x04_005AEC90(); virtual void vfn_0x08_005AEC90(); virtual void vfn_0x0c_005AEC90(); virtual void vfn_0x10_005AEC90(); virtual void vfn_0x14_005AEC90(); virtual void vfn_0x18_005AEC90(); virtual void AddRef(); virtual void Release(); };     // +0x1c, +0x20
struct cRefCountBase_005AEC90 { virtual void vfn_0x00_005AEC90(); virtual uint32_t AddRef(); virtual uint32_t Release(); };   // +0x08
struct cInstanceData_005AEC90 { int field_0x00; };
struct cModelInstanceData_005AEC90 : cInstanceData_005AEC90, virtual cRefCountBase_005AEC90 {};
struct cISC4EffectsManager_005AEC90 { virtual void vfn_0x00_005AEC90(); virtual void vfn_0x04_005AEC90(); virtual void vfn_0x08_005AEC90(); virtual void vfn_0x0c_005AEC90(); virtual void vfn_0x10_005AEC90(); virtual bool HasVisualEffect(const char *name); };   // +0x14
extern cISC4EffectsManager_005AEC90 *gEffectsManager_005AEC90;                 // 0xB43D1C
inline bool HasEffect_005AEC90(const cIGZString &name)
{
	cISC4EffectsManager_005AEC90 *manager = gEffectsManager_005AEC90;
	return manager->HasVisualEffect(name.ToChar());
}
class cS3DModelProcessor_005AEC90
{
public:
	bool SetModel(cISC4ModelInstance_005AEC90 *model);                // 0x8038D0
	void SetDescription(cSC4ParticlesDescription_005AEC90 *newDescription);   // 0x5AC110
	void SetVertexFormat(uint32_t format);                   // 0x989A60
	void SortMeshes(const cS3DVector3_005AEC90 &direction);           // 0x802DB0
private:
	char pad_0x00[0x44];
};
#include "cRZAutoRefCount.h"
class cSC4ParticlesEffect_005AEC90
{
public:
	virtual void vfn_0x00_005AEC90(); virtual void vfn_0x04_005AEC90(); virtual void vfn_0x08_005AEC90(); virtual void vfn_0x0c_005AEC90(); virtual void vfn_0x10_005AEC90(); virtual void vfn_0x14_005AEC90(); virtual void vfn_0x18_005AEC90(); virtual void vfn_0x1c_005AEC90(); virtual void vfn_0x20_005AEC90(); virtual void vfn_0x24_005AEC90();
	virtual void SetDescription(cSC4ParticlesDescription_005AEC90 *newDescription);   // +0x28, 0x5B7C90
	virtual void vfn_0x2c_005AEC90(); virtual void vfn_0x30_005AEC90(); virtual void vfn_0x34_005AEC90(); virtual void vfn_0x38_005AEC90(); virtual void vfn_0x3c_005AEC90(); virtual void vfn_0x40_005AEC90(); virtual void vfn_0x44_005AEC90(); virtual void vfn_0x48_005AEC90(); virtual void vfn_0x4c_005AEC90(); virtual void vfn_0x50_005AEC90();
	virtual void vfn_0x54_005AEC90(uint32_t modelId);               // +0x54
	char pad_0x04[0x20];
	cRZAutoRefCount<cSC4ParticlesDescription_005AEC90> description;                   // +0x24
	char pad_0x28[0x1f8];
};
class cSC4ModelBasedParticlesEffect_005AEC90 : public cSC4ParticlesEffect_005AEC90
{
public:
	virtual void SetDescription(cSC4ParticlesDescription_005AEC90 *newDescription);
	cRZAutoRefCount<cISC4ModelInstance_005AEC90> model;                // +0x220
	cRZAutoRefCount<cModelInstanceData_005AEC90> modelData;            // +0x224
	cS3DModelProcessor_005AEC90 modelProcessor;        // +0x228
	bool modelReady;                          // +0x26c
	bool hasSlaveEffect;                      // +0x26d
	bool hasDeathEffect;                      // +0x26e
	bool field_0x26f;
	uint32_t field_0x270;
	float modelScale;                         // +0x274
	cRZAutoRefCount<cISTEAnimation_005AEC90> animation;                // +0x278
};
#pragma code_seg(".text$005AEC90")
void cSC4ModelBasedParticlesEffect_005AEC90::SetDescription(cSC4ParticlesDescription_005AEC90 *newDescription)
{
	if (!(newDescription->HasFlag(0)))
		return;
	cSC4ParticlesEffect_005AEC90::SetDescription(newDescription);
	model = 0;
	modelData = 0;
	modelScale = 1.0f;
	animation = 0;
	modelProcessor.SetModel(0);
	modelReady = false;
	field_0x26f = false;
	field_0x270 = 0;
	uint32_t modelId = newDescription->modelId;
	if ((modelId != 0 && modelId != 0xffffffff) || !newDescription->modelIds.empty())
	{
		if (newDescription->modelIds.empty())
			vfn_0x54_005AEC90(modelId);
		else
			vfn_0x54_005AEC90(newDescription->modelIds[gParticleRandom_005AEC90.RandomUint32Uniform(newDescription->modelIds.size())]);
		if (model)
		{
			if (description->HasDrawFlag(0))
			{
				sModelDrawSettings_005AEC90 settings;
				settings.flags |= 4;
				model->SetDrawSettings(settings);
			}
			if (description->HasFlag(8) || description->HasFlag(2))
			{
				if (description->HasFlag(8))
					modelProcessor.SetDescription(description);
				modelProcessor.SetVertexFormat(10);
				modelReady = modelProcessor.SetModel(model);
				if (modelReady)
					modelProcessor.SortMeshes(cS3DVector3_005AEC90(0.0f, 0.0f, -1.0f));
			}
		}
	}
	hasSlaveEffect = HasEffect_005AEC90(cRZString().Sprintf("%s_slave", description->name.c_str()));
	hasDeathEffect = HasEffect_005AEC90(cRZString().Sprintf("%s_death", description->name.c_str()));
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
