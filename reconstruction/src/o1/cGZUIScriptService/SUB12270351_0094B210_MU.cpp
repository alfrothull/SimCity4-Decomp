// flags: o1
// cClassFA3562FB_0094B210 (class ID 0xFA3562FB, constructor 0x0094B400, 0x60 bytes;
// name not known): a framework object with five small interfaces (+0 .. +0x10)
// and a cRZSystemService_0094B210 base (+0x14). It binds to a DOM-like object (class
// 0xBA2E7953) and keeps a queue of targets. All names are inferred.
#include <string>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZString.h"
#include "cIGZSystemService.h"

class cRZSystemService_0094B210 : public cIGZSystemService, public cRZUnknown
{
public:
	cRZSystemService_0094B210(uint32_t serviceId, int32_t servicePriority);   // 0x0091DE0F
	virtual ~cRZSystemService_0094B210();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual uint32_t GetServiceID();
	virtual void SetServiceID(uint32_t dwServiceId);
	virtual int32_t GetServicePriority();
	virtual bool IsServiceRunning();
	virtual void SetServiceRunning(bool bRunning);
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool OnTick(uint32_t unknown1);
	virtual bool OnIdle(uint32_t unknown1);
	virtual int32_t GetServiceTickPriority();

protected:
	uint32_t serviceId;
	int32_t servicePriority;
	int32_t tickPriority;
	bool running;
};

template <int N> struct Idx_0094B210 {};
template <class B, int N> struct FillB_0094B210 : FillB_0094B210<B, N - 1> { virtual void f(Idx_0094B210<N>) = 0; };
template <class B> struct FillB_0094B210<B, 0> : B {};

struct cKey3_0094B210 { uint32_t a; uint32_t b; uint32_t c; cKey3_0094B210() {} cKey3_0094B210(const cKey3_0094B210 &k) : a(k.a), b(k.b), c(k.c) {} };
struct cPropEntry_0094B210 { uint32_t id; void *value; };
struct cPropBag_0094B210 { cPropEntry_0094B210 *begin; cPropEntry_0094B210 *end; };

// the object bound at +0x34 (class 0xBA2E7953, interface 0x5A2C1570)
struct cIFA2_0094B210;
struct cIDom_0094B210 : public cIGZUnknown
{
	virtual void SetOwner_0094B210(cIFA2_0094B210 *owner) = 0;   // slot 3
	virtual void s4_0094B210() = 0;
	virtual void s5_0094B210() = 0;
	virtual void Do6_0094B210(uint32_t a) = 0;
	virtual void Do7_0094B210(uint32_t a) = 0;
	virtual void Do8_0094B210(uint32_t a) = 0;
	virtual void SetName_0094B210(const cRZString &name, uint32_t index) = 0;   // slot 9
};
struct cIGZLegacyControl_0094B210 : public cIGZUnknown
{
	virtual cIGZUnknown *Get() = 0;      // slot 3
	virtual void s4_0094B210() = 0;
	virtual void Set(uint32_t v) = 0;    // slot 5
	virtual void Set2_0094B210(uint32_t v) = 0;   // slot 6
};
// an item (slot 5 gives a child, slot 9 a flag)
struct cIItem_0094B210 : public cIGZUnknown
{
	virtual void s3_0094B210() = 0;
	virtual cIGZUnknown *Get4_0094B210() = 0;
	virtual cIGZUnknown *Child(uint32_t a) = 0;   // slot 5
	virtual void s6_0094B210() = 0;
	virtual void s7_0094B210() = 0;
	virtual void s8_0094B210() = 0;
	virtual void Flag(uint32_t v) = 0;   // slot 9
};
// the (resource) service pointers
struct cIResMan_0094B210;
struct cISvc_0094B210;
struct cISvc41_0094B210;
struct cResPtr_0094B210 { cIResMan_0094B210 *p; cResPtr_0094B210(); ~cResPtr_0094B210(); };   // 0x004496C0, 0x004495C0
struct cNumberServicePtr_0094B210 { cISvc_0094B210 *p; cNumberServicePtr_0094B210(); ~cNumberServicePtr_0094B210(); };   // 0x004177C0, 0x004177F0
// a bound object (slot 14 takes the key)
struct cIResMan_0094B210 : public cIGZUnknown
{
	virtual void s3_0094B210() = 0; virtual void s4_0094B210() = 0; virtual void s5_0094B210() = 0; virtual void s6_0094B210() = 0;
	virtual void s7_0094B210() = 0; virtual void s8_0094B210() = 0; virtual void s9_0094B210() = 0; virtual void s10_0094B210() = 0;
	virtual void s11_0094B210() = 0; virtual void s12_0094B210() = 0; virtual void s13_0094B210() = 0;
	virtual bool Lookup(cKey3_0094B210 *key) = 0;   // slot 14
};
struct cISvc_0094B210 : public cIGZUnknown
{
	virtual cISvc41_0094B210 *Sub() = 0;   // slot 3
};
struct cISvc41_0094B210 : FillB_0094B210<cIGZUnknown, 0xA4 / 4 - 3> { virtual uint32_t Get41() = 0; virtual uint32_t Get42() = 0; };

extern "C" int __cdecl sprintf(char *buffer, const char *format, ...);   // 0x009F06B2
unsigned long __cdecl RZHexToULong_0094B210(const char *hex);   // 0x0090FCEF

struct cTargetList_0094B210
{
	struct LNode_0094B210 { LNode_0094B210 *next; LNode_0094B210 *prev; cIGZUnknown *value; };
	struct tAlloc_0094B210 { tAlloc_0094B210() {} };
	LNode_0094B210 *head;
	cTargetList_0094B210(const tAlloc_0094B210 &a);              // 0x0093F7EB
	~cTargetList_0094B210();                            // 0x0096EDBC
	bool empty() const { return head->next == head; }
	cIGZUnknown *front() const { return head->next->value; }
	void pop_front();                          // 0x009D6185
	void remove(cIGZUnknown *const &p);        // 0x009D74D9
};

class cIFA0_0094B210 : public cIGZUnknown
{
public:
	virtual bool Call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) = 0;
	virtual cIGZUnknown *Get(const cKey3_0094B210 *key, uint32_t x, uint32_t y) = 0;
	virtual cIGZUnknown *M5_0094B210(const cKey3_0094B210 *k) = 0;
	virtual cIGZUnknown *M6_0094B210(const cKey3_0094B210 *k) = 0;
	virtual cIGZUnknown *M7_0094B210(const cKey3_0094B210 *k) = 0;
	virtual cIDom_0094B210 *GetDom_0094B210() = 0;
	virtual cIGZUnknown *GetRef5C_0094B210() = 0;
	virtual void SetRef5C_0094B210(cIGZUnknown *p) = 0;
};
struct cIFA1_0094B210 : public cIGZUnknown
{
public:
	virtual bool Init(uint32_t arg) = 0;
	virtual bool SetRef58_0094B210(cIGZUnknown *p) = 0;
};
struct cIFA2_0094B210 : public cIGZUnknown
{
public:
	virtual bool Attach_0094B210(cIGZUnknown *p) = 0;
	virtual bool Detach2_0094B210(cIGZUnknown *p, bool flag) = 0;
	virtual bool S5_0094B210(uint32_t a, uint32_t b) = 0;
};
class cIFA3_0094B210 : public cIGZUnknown
{
public:
	virtual bool Bind_0094B210(cIGZUnknown *p, uint32_t clsid) = 0;
	virtual bool Detach_0094B210(cIGZUnknown *p, void *unused) = 0;
	virtual bool S5_0094B210(uint32_t a, uint32_t b, uint32_t c) = 0;
};
class cIFA4_0094B210 : public cIGZUnknown
{
public:
	virtual bool Event_0094B210(cIGZUnknown *target, uint32_t op, cPropBag_0094B210 *bag) = 0;
};

class cClassFA3562FB_0094B210 : public cIFA0_0094B210, public cIFA1_0094B210, public cIFA2_0094B210, public cIFA3_0094B210, public cIFA4_0094B210, public cRZSystemService_0094B210
{
public:
	cClassFA3562FB_0094B210();   // 0x0094B400
	virtual ~cClassFA3562FB_0094B210();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x0094B120
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Init();       // 0x0094B07E
	virtual bool Shutdown();   // 0x0094B5F4

	// cIFA0_0094B210
	virtual bool Call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);   // 0x0094B08B
	virtual cIGZUnknown *Get(const cKey3_0094B210 *key, uint32_t x, uint32_t y);              // 0x0094B210
	virtual cIGZUnknown *M5_0094B210(const cKey3_0094B210 *k);   // 0x0094BA22
	virtual cIGZUnknown *M6_0094B210(const cKey3_0094B210 *k);   // 0x0094BA51
	virtual cIGZUnknown *M7_0094B210(const cKey3_0094B210 *k);   // 0x0094BA80
	virtual cIDom_0094B210 *GetDom_0094B210();                   // 0x0094BAAF
	virtual cIGZUnknown *GetRef5C_0094B210();           // 0x009D41AD
	virtual void SetRef5C_0094B210(cIGZUnknown *p);     // 0x0094B0C7
	// cIFA1_0094B210
	virtual bool Init(uint32_t arg);           // 0x0094B676
	virtual bool SetRef58_0094B210(cIGZUnknown *p);     // 0x0094B0F3
	// cIFA2_0094B210
	virtual bool Attach_0094B210(cIGZUnknown *p);                  // 0x0094B19D
	virtual bool Detach2_0094B210(cIGZUnknown *p, bool flag);      // 0x0094B55D
	virtual bool S5_0094B210(uint32_t a, uint32_t b);              // 0x0092B33A
	// cIFA3_0094B210
	virtual bool Bind_0094B210(cIGZUnknown *p, uint32_t clsid);    // 0x0094B364
	virtual bool Detach_0094B210(cIGZUnknown *p, void *unused);    // 0x0094B1F4
	virtual bool S5_0094B210(uint32_t a, uint32_t b, uint32_t c);  // 0x0092973B
	// cIFA4_0094B210
	virtual bool Event_0094B210(cIGZUnknown *target, uint32_t op, cPropBag_0094B210 *bag);   // 0x0094BABC

	bool EnsureDom_0094B210();          // 0x0094B73A
	cIGZUnknown *Front_0094B210();      // 0x0094B354
	bool PopTarget_0094B210();          // 0x0094B53A
	bool ReleasePending_0094B210();     // 0x0094B653

	bool active;               // +0x30
	cIDom_0094B210 *dom;                // +0x34
	cIGZUnknown *obj38;        // +0x38
	bool flag3c;               // +0x3C
	cTargetList_0094B210 targets;       // +0x40
	cIGZUnknown *pending;      // +0x44
	bool flag48;               // +0x48
	uint32_t id4c;             // +0x4C
	cIGZUnknown *r50;          // +0x50
	cIGZUnknown *r54;          // +0x54
	cIGZUnknown *r58;          // +0x58
	cIGZUnknown *r5c;          // +0x5C
};

#pragma code_seg(".text$0094B210")
// looks the key up with the second part replaced by the number that the service gives
// ("%.4u%.4u" read as hexadecimal), then returns the object that the item's child holds
cIGZUnknown *cClassFA3562FB_0094B210::Get(const cKey3_0094B210 *key, uint32_t x, uint32_t y)
{
	cIGZUnknown *result = 0;
	cKey3_0094B210 lookupKey = *key;
	cResPtr_0094B210 resources;
	if (resources.p)
	{
		cNumberServicePtr_0094B210 service;
		if (service.p)
		{
			cISvc41_0094B210 *numbers = service.p->Sub();
			if (numbers)
			{
				uint32_t first = numbers->Get41();
				uint32_t second = numbers->Get42();
				char text[0x30];
				sprintf(text, "0x%.4u%.4u", first, second);
				lookupKey.b = RZHexToULong_0094B210(text);
				if (!resources.p->Lookup(&lookupKey))
					lookupKey.b = key->b;
			}
		}
	}
	Init(x);
	cIItem_0094B210 *item = static_cast<cIItem_0094B210 *>(M7_0094B210(&lookupKey));
	if (item)
	{
		cIGZUnknown *child = item->Child(y);
		if (child)
		{
			cIGZLegacyControl_0094B210 *holder = 0;
			if (child->QueryInterface(0x9A4527CB, reinterpret_cast<void **>(&holder)))
			{
				result = holder->Get();
				if (result)
					result->AddRef();
				holder->Release();
			}
		}
		item->Flag(0);
		item->Release();
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
