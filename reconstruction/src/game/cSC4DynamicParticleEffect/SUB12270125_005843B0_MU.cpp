#include <string>
#include <vector>
#include "cRZAutoRefCount.h"

typedef unsigned int uint32_t;
// codegen-only: novtable on the two interfaces, without it their vtable pointer is stored first
class __declspec(novtable) cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
};

class __declspec(novtable) cIGZString : public cIGZUnknown
{
public:
	virtual void FromChar(const char *otherStr) = 0;
	virtual void FromChar(const char *otherStr, uint32_t length) = 0;
	virtual const char *ToChar() const = 0;
	virtual const char *Data() const = 0;
	virtual uint32_t Strlen() const = 0;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const = 0;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual cIGZString &operator=(const cIGZString &other) = 0;
	virtual void Copy(const cIGZString &src) = 0;
	virtual void Resize(uint32_t newLength) = 0;
	virtual cIGZString &Append(const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Append(const cIGZString &src) = 0;
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Erase(uint32_t position, uint32_t length) = 0;
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual void Sprintf(const char *format, ...) = 0;
};
class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1) : std::string(src, position, count), refCount(0) {}
	cRZString(const std::string &src) : std::string(src), refCount(0) {}
	cRZString(const char *src, uint32_t length) : std::string(src, src + length), refCount(0) {}
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);
	virtual ~cRZString() {}
protected:
	uint32_t refCount;
};

class cRZRandom_005843B0
{
public:
	uint32_t Uniform(uint32_t limit);                                       // 0x009136b1
};
extern cRZRandom_005843B0 DAT_00b22c38_005843B0;

extern cIGZString *(*DAT_00a8087c_005843B0)(cRZString *text, const char *format, ...);   // sprintf into a string

class cISC4EffectsManager_005843B0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void vfn_0x0c_005843B0() = 0;
	virtual void vfn_0x10_005843B0() = 0;
	virtual bool HasVisualEffect(const char *name) = 0;                     // +0x14
};
extern cISC4EffectsManager_005843B0 *DAT_00b43d1c_005843B0;

class cSC4DynamicParticleDescription_005843B0
{
public:
	virtual ~cSC4DynamicParticleDescription_005843B0();
	virtual void Release();                                                 // +0x04
	virtual void AddRef();                                                  // +0x08

	char pad_0x04[0xc - 0x04];
	std::string effectName;                                                 // +0x0c
	char pad_0x18[0x30 - 0x18];
	uint32_t modelID;                                                       // +0x30, 0 or -1: none
	std::vector<uint32_t> modelIDs;                                         // +0x34, one of them is picked at random
};

class cSC4DynamicParticleEffect_005843B0
{
public:
	virtual void Start(int transition);
	virtual void Stop_005843B0(int transition);
	virtual bool IsStarted_005843B0() const;
	virtual void vfn_0x0c_005843B0();
	virtual void ApplyEffect_005843B0(float deltaTime);                              // +0x10
	virtual void vfn_0x14_005843B0();
	virtual void vfn_0x18_005843B0();
	virtual void vfn_0x1c_005843B0();
	virtual void vfn_0x20_005843B0();
	virtual void vfn_0x24_005843B0();
	virtual void vfn_0x28_005843B0();
	virtual void SetModel_005843B0(uint32_t modelID);                                // +0x2c
	void SetDescription(cSC4DynamicParticleDescription_005843B0 *newDescription);

	char pad_0x04[0x94 - 0x04];
	cRZAutoRefCount<cSC4DynamicParticleDescription_005843B0> description;            // +0x94
	void *attachedEffect;                                                   // +0x98
	bool field_0x9c;
	bool hasCollisionEffect;                                                // +0x9d
};

#pragma code_seg(".text$005843B0")
void cSC4DynamicParticleEffect_005843B0::SetDescription(cSC4DynamicParticleDescription_005843B0 *newDescription)
{
	description = newDescription;

	uint32_t modelID = newDescription->modelID;
	if ((modelID != 0 && modelID != (uint32_t)-1) || !newDescription->modelIDs.empty())
	{
		if (!newDescription->modelIDs.empty())
			SetModel_005843B0(newDescription->modelIDs[DAT_00b22c38_005843B0.Uniform(newDescription->modelIDs.size())]);
		else
			SetModel_005843B0(modelID);
	}

	cRZString name;
	cIGZString *text = DAT_00a8087c_005843B0(&name, "%s_collide", description->effectName.c_str());
	cISC4EffectsManager_005843B0 *effectsManager = DAT_00b43d1c_005843B0;
	hasCollisionEffect = effectsManager->HasVisualEffect(text->ToChar());
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
