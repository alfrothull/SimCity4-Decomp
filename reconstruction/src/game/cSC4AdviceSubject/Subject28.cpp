// cSC4Advice (clsid 0x8A09F5F4, interface cISC4Advice 0x8A09F5F5; Mac: cSC4Advice in
// ext/mac/.../function-details.tsv, method order of the cISC4Advice interface matches
// the vtable at 0x00A808B8). Layout (inferred): +0 cISC4Advice, +4 cRZUnknown (vtable
// 0xA8089C), +0xC cIGZSerializable (vtable 0xA80884), members from +0x10.
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cIGZString.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"

// ---- cSC4AdviceSubject (clsid 0x6A26D049, interface 0x6A26D050; Mac: cSC4AdviceSubject):
// the place/object an advice is about. Layout: +0 cRZUnknown (vtable 0xA810E0), +8
// cIGZSerializable (vtable 0xA810C8), +0xC cISC4AdviceSubject (vtable 0xA81090).
// Vtable order of the interface: SetLocation, GetLocationX, GetLocationZ, HasLocation,
// SetObject, GetObject, GetData1, SetData1, GetData2, SetData2, Clone.
extern const float gFloatMin;       // 0x00A81054

template <class T> class cAutoRefCopy : public cRZAutoRefCount<T>
{
public:
	cAutoRefCopy() {}
	cAutoRefCopy(T *q) : cRZAutoRefCount<T>(q) {}
	cAutoRefCopy &operator=(const cAutoRefCopy &o)
	{
		if (&o != this)
		{
			T *q = o.p;
			T *old = this->p;
			if (q != old)
			{
				if (q)
					q->AddRef();
				this->p = q;
				if (old)
					old->Release();
			}
		}
		return *this;
	}
};

class cISC4AdviceSubject2 : public cIGZUnknown
{
public:
	virtual void SetLocation(float x, float z) = 0;
	virtual float GetLocationX() = 0;
	virtual float GetLocationZ() = 0;
	virtual bool HasLocation() = 0;
	virtual bool SetObject(cIGZUnknown *object) = 0;
	virtual cIGZUnknown *GetObject() = 0;
	virtual int32_t GetData1() = 0;
	virtual void SetData1(int32_t value) = 0;
	virtual int32_t GetData2() = 0;
	virtual void SetData2(int32_t value) = 0;
	virtual bool Clone(cISC4AdviceSubject2 **out) = 0;
};

class cSC4AdviceSubject : public cRZUnknown, public cIGZSerializable, public cISC4AdviceSubject2
{
public:
	cSC4AdviceSubject() : mHasLocation(false), mData1(0) {}
	__forceinline virtual ~cSC4AdviceSubject() { mObject = cAutoRefCopy<cIGZUnknown>((cIGZUnknown *)0); }
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return cRZUnknown::AddRef(); }
	virtual uint32_t Release() { return cRZUnknown::Release(); }

	virtual void SetLocation(float x, float z);
	virtual float GetLocationX();
	virtual float GetLocationZ();
	virtual bool HasLocation();
	virtual bool SetObject(cIGZUnknown *object);
	virtual cIGZUnknown *GetObject();
	virtual int32_t GetData1();
	virtual void SetData1(int32_t value);
	virtual int32_t GetData2();
	virtual void SetData2(int32_t value);
	virtual bool Clone(cISC4AdviceSubject2 **out);

	virtual bool Write(cIGZOStream &out);
	virtual bool Read(cIGZIStream &in);
	virtual uint32_t GetGZCLSID();

	void ClampLocation();      // 0x0040D050

protected:
	bool mHasLocation;                         // +0x10
	float mX;                                  // +0x14
	float mZ;                                  // +0x18
	int32_t mData1;                            // +0x1C
	int32_t mData2;                            // +0x20
	cAutoRefCopy<cIGZUnknown> mObject;         // +0x24
};

class cSimMgrI2 : public cIGZUnknown
{
public:
	virtual void S03() = 0;
	virtual void S04() = 0;
	virtual void S05() = 0;
	virtual void S06() = 0;
	virtual void S07() = 0;
	virtual void S08() = 0;
	virtual void S09() = 0;
	virtual void S10() = 0;
	virtual void S11() = 0;
	virtual void S12() = 0;
	virtual void S13() = 0;
	virtual void S14() = 0;
	virtual void S15() = 0;
	virtual void S16() = 0;
	virtual void S17() = 0;
	virtual void S18() = 0;
	virtual void S19() = 0;
	virtual void S20() = 0;
	virtual void S21() = 0;
	virtual void S22() = 0;
	virtual void S23() = 0;
	virtual void S24() = 0;
	virtual void S25() = 0;
	virtual void S26() = 0;
	virtual void S27() = 0;
	virtual void S28() = 0;
	virtual void S29() = 0;
	virtual void S30() = 0;
	virtual void S31() = 0;
	virtual void S32() = 0;
	virtual void S33() = 0;
	virtual void S34() = 0;
	virtual void S35() = 0;
	virtual void S36() = 0;
	virtual void S37() = 0;
	virtual void S38() = 0;
	virtual void S39() = 0;
	virtual void S40() = 0;
	virtual void S41() = 0;
	virtual void S42() = 0;
	virtual void S43() = 0;
	virtual void S44() = 0;
	virtual void S45() = 0;
	virtual void S46() = 0;
	virtual void S47() = 0;
	virtual void S48() = 0;
	virtual void S49() = 0;
	virtual void S50() = 0;
	virtual void S51() = 0;
	virtual void S52() = 0;
	virtual void S53() = 0;
	virtual void S54() = 0;
	virtual void S55() = 0;
	virtual void S56() = 0;
	virtual void S57() = 0;
	virtual void S58() = 0;
	virtual void S59() = 0;
	virtual void S60() = 0;
	virtual void S61() = 0;
	virtual void S62() = 0;
	virtual void S63() = 0;
	virtual void S64() = 0;
	virtual void S65() = 0;
	virtual void S66() = 0;
	virtual void S67() = 0;
	virtual void S68() = 0;
	virtual void S69() = 0;
	virtual void S70() = 0;
	virtual void S71() = 0;
	virtual void S72() = 0;
	virtual void S73() = 0;
	virtual void S74() = 0;
	virtual void S75() = 0;
	virtual void S76() = 0;
	virtual void S77() = 0;
	virtual void S78() = 0;
	virtual void S79() = 0;
	virtual void S80() = 0;
	virtual void S81() = 0;
	virtual void S82() = 0;
	virtual void S83() = 0;
	virtual void S84() = 0;
	virtual void S85() = 0;
	virtual void S86() = 0;
	virtual void S87() = 0;
	virtual void S88() = 0;
	virtual void S89() = 0;
	virtual void S90() = 0;
	virtual void S91() = 0;
	virtual void S92() = 0;
	virtual int32_t CitySizeX() = 0;
	virtual int32_t CitySizeZ() = 0;
};

extern cSimMgrI2 *gSimMgr2;   // 0x00B43CEC

#pragma code_seg(".text$0040CEF0")
cIGZOStream &WriteFloatToStream(cIGZOStream &stream, float value)
{
	stream.SetFloat32(value);
	return stream;
}

#pragma code_seg(".text$0040D050")
void cSC4AdviceSubject::ClampLocation()
{
	if (mHasLocation)
	{
		cSimMgrI2 *mgr = gSimMgr2;
		float maxX = (float)mgr->CitySizeX();
		float maxZ = (float)mgr->CitySizeZ();
		if (mX < gFloatMin)
			mX = 0;
		if (mZ < gFloatMin)
			mZ = 0;
		if (mX > maxX)
			mX = maxX;
		if (mZ > maxZ)
			mZ = maxZ;
	}
}

#pragma code_seg()
