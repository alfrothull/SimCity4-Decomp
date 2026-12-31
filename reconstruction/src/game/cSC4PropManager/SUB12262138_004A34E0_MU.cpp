#include <string>
#include "cIGZVariant.h"
#include "cRZString.h"
#include "cS3DVector3.h"

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;


// Assignment from another holder, as expanded at 0x004A3720: the source is read again after AddRef.
template <class T> class cRZAutoRefCount
{
public:
	T *p;
	cRZAutoRefCount() : p(0) {}
	~cRZAutoRefCount() { if (p) p->Release(); }
	cRZAutoRefCount &operator=(const cRZAutoRefCount &src)
	{
		if (src.p != p)
		{
			if (src.p) src.p->AddRef();
			if (p) p->Release();
			p = src.p;
		}
		return *this;
	}
};

class cIGZScriptArguments_004A34E0
{
public:
	virtual void vfn_0x00_004A34E0();
	virtual void vfn_0x04_004A34E0();
	virtual void vfn_0x08_004A34E0();
	virtual int GetCount();   // 0x0c
	virtual void vfn_0x10_004A34E0();
	virtual cIGZVariant *GetArgument(int index);   // 0x14
};
class cIGZScriptMessage_004A34E0
{
public:
	virtual void vfn_0x00_004A34E0();
	virtual void vfn_0x04_004A34E0();
	virtual void vfn_0x08_004A34E0();
	virtual void vfn_0x0c_004A34E0();
	virtual uint32_t GetType();   // 0x10
	virtual void vfn_0x14_004A34E0();
	virtual void vfn_0x18_004A34E0();
	virtual void vfn_0x1c_004A34E0();
	virtual void vfn_0x20_004A34E0();
	virtual void vfn_0x24_004A34E0();
	virtual cIGZScriptArguments_004A34E0 *GetArguments();   // 0x28
	virtual void vfn_0x2c_004A34E0();
	virtual void vfn_0x30_004A34E0();
	virtual void vfn_0x34_004A34E0();
	virtual void vfn_0x38_004A34E0();
	virtual cRZAutoRefCount<cIGZUnknown> &GetSource();   // 0x3c
};
class cISC4Terrain_004A34E0
{
public:
	virtual void vfn_0x00_004A34E0();
	virtual void vfn_0x04_004A34E0();
	virtual void vfn_0x08_004A34E0();
	virtual void vfn_0x0c_004A34E0();
	virtual void vfn_0x10_004A34E0();
	virtual void vfn_0x14_004A34E0();
	virtual void vfn_0x18_004A34E0();
	virtual void vfn_0x1c_004A34E0();
	virtual void vfn_0x20_004A34E0();
	virtual void vfn_0x24_004A34E0();
	virtual void vfn_0x28_004A34E0();
	virtual void vfn_0x2c_004A34E0();
	virtual void vfn_0x30_004A34E0();
	virtual float GetAltitude(float x, float z);   // 0x34
};
extern cISC4Terrain_004A34E0 *gTerrain_004A34E0;   // 0x00B43CF4
void *GZNewObject_004A34E0(unsigned int size);   // 0x005F7D80

class cISC4TextDecal_004A34E0
{
public:
	virtual void vfn_0x00_004A34E0();
	virtual uint32_t AddRef();   // 0x04
	virtual void vfn_0x08_004A34E0();
	virtual uint32_t GetID();   // 0x0c
	virtual void SetText(const cRZString &text);   // 0x10
	virtual void vfn_0x14_004A34E0();
	virtual void SetTextHeight(float opacity);   // 0x18
	virtual void vfn_0x1c_004A34E0();
	virtual void SetTextColor(cS3DVector3 color);   // 0x20
	virtual void vfn_0x24_004A34E0();
	virtual void SetAlpha(float alpha);   // 0x28
};
class cTextDecalBase1_004A34E0 { public: virtual void vfn_base1_0x00_004A34E0(); };
class cTextDecalBase2_004A34E0 { public: virtual void vfn_base2_0x00_004A34E0(); };
class cISC4Occupant_004A34E0
{
public:
	virtual void vfn_0x00_004A34E0();
	virtual void vfn_0x04_004A34E0();
	virtual void vfn_0x08_004A34E0();
	virtual void vfn_0x0c_004A34E0();
	virtual void vfn_0x10_004A34E0();
	virtual void vfn_0x14_004A34E0();
	virtual void vfn_0x18_004A34E0();
	virtual void vfn_0x1c_004A34E0();
	virtual void vfn_0x20_004A34E0();
	virtual bool SetPosition(const cS3DVector3 &position);   // 0x24
};
class cSC4TextDecalOccupant_004A34E0 : public cISC4TextDecal_004A34E0, public cTextDecalBase1_004A34E0, public cTextDecalBase2_004A34E0, public cISC4Occupant_004A34E0
{
public:
	cSC4TextDecalOccupant_004A34E0();   // 0x005F8300
	static void *operator new(unsigned int size) { return GZNewObject_004A34E0(size); }
private:
	char pad_0x10[0xac];
};

class cDecalScriptOwner_004A34E0
{
public:
	virtual void vfn_0x00_004A34E0();
	virtual void vfn_0x04_004A34E0();
	virtual void vfn_0x08_004A34E0();
	virtual void vfn_0x0c_004A34E0();
	virtual void vfn_0x10_004A34E0();
	virtual void vfn_0x14_004A34E0();
	virtual void vfn_0x18_004A34E0();
	virtual void vfn_0x1c_004A34E0();
	virtual void vfn_0x20_004A34E0();
	virtual void vfn_0x24_004A34E0();
	virtual void vfn_0x28_004A34E0();
	virtual void vfn_0x2c_004A34E0();
	virtual void vfn_0x30_004A34E0();
	virtual void vfn_0x34_004A34E0();
	virtual void vfn_0x38_004A34E0();
	virtual void vfn_0x3c_004A34E0();
	virtual void vfn_0x40_004A34E0();
	virtual void vfn_0x44_004A34E0();
	virtual void vfn_0x48_004A34E0();
	virtual void SetDecalID_004A34E0(uint32_t id);   // 0x4c
};
class cDecalMessageTarget_004A34E0 { public: virtual bool DoMessage(cIGZScriptMessage_004A34E0 *message); };
// The message target is the second base: this points at +4 and the primary object at this - 4.
class cDecalScriptHandler_004A34E0 : public cDecalScriptOwner_004A34E0, public cDecalMessageTarget_004A34E0
{
public:
	virtual bool DoMessage(cIGZScriptMessage_004A34E0 *message);
private:
	char pad_0x08[0x1c];
	cRZAutoRefCount<cIGZUnknown> mSource;   // 0x24
};

#pragma code_seg(".text$004A34E0")
bool cDecalScriptHandler_004A34E0::DoMessage(cIGZScriptMessage_004A34E0 *message)
{
	switch (message->GetType())
	{
	case 0xa6b79602:
		message->GetArguments();
		message->GetSource();
		break;

	case 0x0beaf1a2:
	{
		cIGZScriptArguments_004A34E0 *arguments = message->GetArguments();
		int count = arguments->GetCount();
		if (count > 2)
		{
			cRZString text;
			arguments->GetArgument(0)->GetValString(text);
			float x = arguments->GetArgument(1)->GetValFloat32();
			float z = arguments->GetArgument(2)->GetValFloat32();
			float opacity;
			if (count > 3)
				opacity = arguments->GetArgument(3)->GetValFloat32();
			else
				opacity = 1.0f;
			float red = 1.0f;
			float green = 1.0f;
			float blue = 1.0f;
			float alpha = 1.0f;
			if (count > 7)
			{
				red = arguments->GetArgument(4)->GetValFloat32();
				green = arguments->GetArgument(5)->GetValFloat32();
				blue = arguments->GetArgument(6)->GetValFloat32();
				alpha = arguments->GetArgument(7)->GetValFloat32();
			}
			cSC4TextDecalOccupant_004A34E0 *decal = new cSC4TextDecalOccupant_004A34E0;
			decal->AddRef();
			SetDecalID_004A34E0(decal->GetID());
			decal->SetPosition(cS3DVector3(x, gTerrain_004A34E0->GetAltitude(x, z), z));
			decal->SetText(text);
			decal->SetTextColor(cS3DVector3(red, green, blue));
			decal->SetAlpha(alpha);
			decal->SetTextHeight(opacity);
		}
		break;
	}

	case 0x06cdb65b:
		message->GetArguments();
		mSource = message->GetSource();
		break;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
