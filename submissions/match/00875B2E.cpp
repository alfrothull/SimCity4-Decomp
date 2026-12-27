// flags: o1
// DirectSound 3D listener service (class id 0x89D3D983; names inferred). Init gets the DirectSound object
// from the driver service, creates the listener object 0x1C5F21FE and registers this service with the sound service.
#include "gzcom.h"

template <int N> struct SlotIdx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(SlotIdx<N>) = 0; };
template <> struct Fill<0> {};

struct cIGZUnknownLike
{
	virtual bool QueryInterface(uint32_t iid, void **out) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
};

struct cIListener : public cIGZUnknownLike
{
	virtual void vfn_0x0C() = 0;
};

struct cIDriverService : public Fill<4> { virtual void *vfn_0x10() = 0; };
struct cISoundService : public Fill<21>
{
	virtual bool vfn_0x54() = 0;
	virtual void vfn_0x58() = 0; virtual void vfn_0x5C() = 0; virtual void vfn_0x60() = 0; virtual void vfn_0x64() = 0;
	virtual void vfn_0x68() = 0; virtual void vfn_0x6C() = 0; virtual void vfn_0x70() = 0; virtual void vfn_0x74() = 0;
	virtual void vfn_0x78() = 0; virtual void vfn_0x7C() = 0; virtual void vfn_0x80() = 0; virtual void vfn_0x84() = 0;
	virtual void vfn_0x88() = 0;
	virtual void vfn_0x8C(void *service) = 0;
};
class cIGZCOM : public Fill<3> { public: virtual bool GetClassObject(uint32_t clsid, uint32_t iid, void **out) = 0; };

struct cSoundServicePtr
{
	cSoundServicePtr();    // 0x004302E0
	~cSoundServicePtr();   // 0x00430310
	cISoundService *p;
};
struct cDriverServicePtr
{
	cDriverServicePtr();    // 0x007CE170
	~cDriverServicePtr();   // 0x007CE1A0
	cIDriverService *p;
};

cIGZCOM *GZCOM();          // 0x0090DDF1
cISoundService *RZGetTESvcB();   // 0x00913C9E

extern cIGZUnknownLike *gSnd91A0;   // 0x00B540A0
extern cIGZUnknownLike *gSnd91A4;   // 0x00B540A4

struct B0L91
{
	virtual bool QueryInterface(uint32_t iid, void **out) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void vfn_0x0C(void *out) = 0;
};
struct B1L91
{
	virtual void vfn_0x00() = 0;
	virtual void vfn_0x04() = 0;
	virtual void vfn_0x08() = 0;
	virtual bool Init() = 0;
};
struct B2L91
{
	virtual void vfn_0x00() = 0;
};
struct cSndL91 : public B0L91, public B1L91, public B2L91
{
	virtual bool Init();
	uint8_t pad_0x0C[0x20 - 0x0C];
	uint32_t m20;               // +0x20
	uint32_t m24;               // +0x24
	uint32_t pad_0x28;
	cIListener *listener;    // +0x2C
	void *m30;                  // +0x30
	uint32_t m34;               // +0x34
	uint8_t pad_0x38[0x50 - 0x38];
	cISoundService *te;               // +0x50
};

#pragma code_seg(".text$00875B2E")
bool cSndL91::Init()
{
	m20 = 0;
	m24 = 0;
	te = RZGetTESvcB();
	if (!te->vfn_0x54())
		return true;
	cDriverServicePtr driverService;

	m30 = driverService.p->vfn_0x10();
	if (!m30)
		return false;
	static_cast<B0L91 *>(this)->vfn_0x0C(&m34);
	if (GZCOM()->GetClassObject(0x1C5F21FE, 0x406077D2, reinterpret_cast<void **>(&listener)) && listener)
	{
		gSnd91A4 = listener;
		listener->AddRef();
		listener->vfn_0x0C();
		void *queried = 0;
		listener->QueryInterface(0x5B30E7B3, &queried);
		gSnd91A0 = static_cast<cIGZUnknownLike *>(queried);
	}
	{
		cSoundServicePtr soundService;
		if (soundService.p)
			soundService.p->vfn_0x8C(static_cast<B2L91 *>(this));
	}
	return true;
}

#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
