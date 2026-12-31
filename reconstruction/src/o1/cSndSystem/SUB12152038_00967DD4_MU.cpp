// flags: o1
// cSndSystem_00967DD4 (class name inferred; class ID 0xE41CE9FD, created by director
// 0xE9D3A40B, constructor 0x00968773, 0x128 bytes): the sound service 0x106077D2.
// It is a dispatcher: it holds lists of child objects (the sound backends) and
// forwards listener, environment and per-sound settings to them while keeping
// copies of the values itself. Six interfaces: the service 0x106077D2 (primary,
// vtable 0x00AD7180), cIGZSystemService (+4, 0x00AD714C), cIGZMessageTarget2
// (+8, 0x00AD713C), the listener 0x406077D2 (+0xC, 0x00AD7110), the
// environment 0x5B30E7B3 (+0x10, 0x00AD70DC) and 0xAB79E31C (+0x14,
// 0x00AD70C8). All names are inferred.
#include <windows.h>
#include <string.h>
#include <string>
#include <list>
#include <map>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cRZCriticalSection.h"
#include "cIGZMessage2.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSystemService.h"

class cRZTimer_00967DD4
{
public:
	cRZTimer_00967DD4(int units);
	~cRZTimer_00967DD4();
	void Start();                  // 0x0089058F
	uint32_t GetElapsedTime_00967DD4();     // 0x00890198
private:
	int units;
	int pad04;
	uint32_t start[2];
	uint32_t total[2];
};

// the interface of a sound's parameter block (obtained from cISnd5B523BA4_00967DD4)
class cISndParams_00967DD4 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void Unused06() = 0;
	virtual void Unused07() = 0;
	virtual void Unused08() = 0;
	virtual void Unused09() = 0;
	virtual void Unused10() = 0;
	virtual void SetP11_00967DD4(uint32_t value) = 0;   // +0x2C
	virtual void Unused12() = 0;
	virtual void Unused13() = 0;
	virtual void Unused14() = 0;
	virtual void Unused15() = 0;
	virtual void SetP16_00967DD4(uint32_t value) = 0;   // +0x40
	virtual void Unused17() = 0;
	virtual void Unused18() = 0;
	virtual void Unused19() = 0;
	virtual void Unused20() = 0;
	virtual void SetP21_00967DD4(uint32_t value) = 0;   // +0x54
	virtual void Unused22() = 0;
	virtual void Unused23() = 0;
	virtual void Unused24() = 0;
	virtual void Unused25() = 0;
	virtual void SetP26_00967DD4(uint32_t value) = 0;   // +0x68
	virtual void Unused27() = 0;
	virtual void Unused28() = 0;
	virtual void Unused29() = 0;
	virtual void SetP30_00967DD4(uint32_t value) = 0;   // +0x78
	virtual void Unused31() = 0;
	virtual void Unused32() = 0;
	virtual void SetP33_00967DD4(uint32_t value) = 0;   // +0x84
};

// a sound (interface 0x5B523BA4)
class cISnd5B523BA4_00967DD4 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual cISndParams_00967DD4 *GetParams_00967DD4() = 0;   // +0x18
	virtual void Unused07() = 0;
	virtual void Unused08() = 0;
	virtual void Unused09() = 0;
	virtual void Unused10() = 0;
	virtual void Unused11() = 0;
	virtual void Unused12() = 0;
	virtual void Unused13() = 0;
	virtual void Unused14() = 0;
	virtual void Unused15() = 0;
	virtual void Unused16() = 0;
	virtual void Unused17() = 0;
	virtual uint32_t GetId_00967DD4() = 0;           // +0x30 (used by the 0x206077D2 look-up)
};

// Smart pointers with an out-of-line constructor that adds a reference: A has
// it at 0x0096E773, B at 0x004F20C0 (identical code in two modules).
template <class T> class cRefA_00967DD4
{
public:
	cRefA_00967DD4() : p(0) {}
	cRefA_00967DD4(T *q);   // 0x0096E773
	cRefA_00967DD4(const cRefA_00967DD4 &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	~cRefA_00967DD4()
	{
		if (p)
			p->Release();
	}
	operator T *() const { return p; }
	T *operator->() const { return p; }
	T *p;
};

template <class T> class cRefB_00967DD4
{
public:
	cRefB_00967DD4() : p(0) {}
	cRefB_00967DD4(T *q);   // 0x004F20C0
	cRefB_00967DD4(const cRefB_00967DD4 &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	~cRefB_00967DD4()
	{
		if (p)
			p->Release();
	}
	operator T *() const { return p; }
	T *operator->() const { return p; }
	T *p;
};

// a child backend of the dispatcher
class cISndChild_00967DD4 : public cIGZUnknown
{
public:
	virtual void SetVolume_00967DD4(uint32_t volume) = 0;   // +0x0C
};

// a handler that is offered every submitted sound
class cISndHandler_00967DD4 : public cIGZUnknown
{
public:
	virtual bool Offer_00967DD4(cIGZUnknown *sound) = 0;    // +0x0C
};

// the configuration table (a cRZIniFileSections): lower-case names to values
struct tSections_00967DD4 : public std::map<cRZString, uint32_t>
{
	~tSections_00967DD4();                            // 0x00662B30
	void *find(const cRZString &name);       // 0x00662840 (the node, or the header)
	uint32_t &Index(const cRZString &name);   // 0x006638F0
};
typedef std::list<cRefA_00967DD4<cISndChild_00967DD4> > tChildList_00967DD4;
typedef std::list<cRefA_00967DD4<cIGZUnknown> > tTargetList_00967DD4;
typedef std::list<cRefB_00967DD4<cISndHandler_00967DD4> > tHandlerList_00967DD4;
typedef std::list<cRefB_00967DD4<cIGZUnknown> > tSinkList_00967DD4;

// a smart pointer member that releases its object when the owner dies
template <class T> struct cMemberRef_00967DD4
{
	cMemberRef_00967DD4() : p(0) {}
	~cMemberRef_00967DD4()
	{
		if (p)
			p->Release();
	}
	operator T *() const { return p; }
	T *operator->() const { return p; }
	T *p;
};

class cISndFaderThread_00967DD4
{
public:
	virtual void Unused00(); virtual void Unused01_00967DD4(); virtual void Unused02_00967DD4(); virtual void Unused03();
	virtual void Unused04(); virtual void Unused05(); virtual void Unused06();
	virtual uint32_t GetState_00967DD4();   // +0x1C
};

class cISndFader_00967DD4
{
public:
	virtual void Unused00(); virtual void Unused01_00967DD4(); virtual void Unused02_00967DD4(); virtual void Unused03();
	virtual void Unused04(); virtual void Unused05(); virtual void Unused06(); virtual void Unused07();
	virtual void Unused08(); virtual void Unused09(); virtual void Unused10(); virtual void Unused11();
	virtual cISndFaderThread_00967DD4 *GetThread_00967DD4();   // +0x30
};

class cISndMaster_00967DD4 : public cIGZUnknown
{
public:
	virtual void Submit_00967DD4(cISndParams_00967DD4 *params) = 0;   // +0x0C
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void Unused06() = 0;
	virtual void Unused07() = 0;
	virtual void Unused08() = 0;
	virtual void Unused09() = 0;
	virtual void Unused10() = 0;
	virtual void Unused11() = 0;
	virtual void Unused12() = 0;
	virtual void Unused13() = 0;
	virtual void Unused14() = 0;
	virtual void Unused15() = 0;
	virtual void Unused16() = 0;
	virtual void Unused17() = 0;
	virtual bool GetNextMessage_00967DD4(cIGZUnknown **message) = 0;   // +0x48
};

class cISndEnvironment_00967DD4;
class cISndListener_00967DD4 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual void NotifyChildren_00967DD4() = 0;   // +0x14
	virtual void GetPosition_00967DD4(float *x, float *y, float *z) = 0;                                      // +0x18
	virtual bool SetPosition_00967DD4(float x, float y, float z) = 0;                                         // +0x1C
	virtual void GetOrientation(float *a, float *b, float *c, float *d, float *e, float *f) = 0;     // +0x20
	virtual bool SetOrientation(float a, float b, float c, float d, float e, float f) = 0;           // +0x24
	virtual cISndEnvironment_00967DD4 *GetEnvironmentInterface_00967DD4() = 0;   // +0x28
};

class cISndEnvironment_00967DD4 : public cIGZUnknown
{
public:
	virtual void GetVelocity_00967DD4(float *x, float *y, float *z) = 0;   // +0x0C
	virtual bool SetVelocity_00967DD4(float x, float y, float z) = 0;      // +0x10
	virtual void GetAll_00967DD4(float *a0, float *a1, float *a2, float *a3, float *a4, float *a5,
		float *a6, float *a7, float *a8, float *a9, float *a10, float *a11) = 0;   // +0x14
	virtual bool SetAll_00967DD4(float a0, float a1, float a2, float a3, float a4, float a5,
		float a6, float a7, float a8, float a9, float a10, float a11) = 0;         // +0x18
	virtual void GetValueA_00967DD4(float *v) = 0;   // +0x1C
	virtual bool SetValueA_00967DD4(float v) = 0;    // +0x20
	virtual void GetValueB_00967DD4(float *v) = 0;   // +0x24
	virtual bool SetValueB_00967DD4(float v) = 0;    // +0x28
	virtual void GetValueC_00967DD4(float *v) = 0;   // +0x2C
	virtual bool SetValueC_00967DD4(float v) = 0;    // +0x30
};

class cISndMixer_00967DD4 : public cIGZUnknown
{
public:
	virtual bool Mixer03_00967DD4(uint32_t a, float b, uint32_t c, uint32_t d, uint32_t e) = 0;   // +0x0C
	virtual bool Mixer04_00967DD4(uint32_t a, float b) = 0;                                       // +0x10
};

typedef bool (*tObjectCallback)(cIGZUnknown *, uint32_t, uint32_t);

// the primary interface 0x106077D2: slots 3..50
class cISndService_00967DD4 : public cIGZUnknown
{
public:
	virtual cISndListener_00967DD4 *GetListenerInterface_00967DD4() = 0;           // +0x0C
	virtual cISndEnvironment_00967DD4 *GetEnvironmentInterface_00967DD4() = 0;     // +0x10
	virtual bool Svc05_00967DD4(uint32_t id, uint32_t value, uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;
	virtual bool Svc06_00967DD4(uint32_t id, uint32_t p33, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26) = 0;
	virtual bool Svc07_00967DD4(uint32_t id, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26) = 0;
	virtual bool Dispatch_00967DD4(cIGZUnknown *arg) = 0;                 // +0x20
	virtual bool Svc09_00967DD4(uint32_t id, uint32_t value, uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;
	virtual bool Svc10_00967DD4(uint32_t id, uint32_t p33, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26) = 0;
	virtual bool Svc11_00967DD4(uint32_t id, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26) = 0;
	virtual bool SubmitSound_00967DD4(cISnd5B523BA4_00967DD4 *sound) = 0;          // +0x30
	virtual bool CreateSound_00967DD4(uint32_t id, uint32_t iid, void **out, uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;   // +0x34
	virtual bool CreateSound2_00967DD4(uint32_t iid, void **out) = 0;     // +0x38
	virtual bool AddHandler_00967DD4(cISndHandler_00967DD4 *handler) = 0;                  // +0x3C
	virtual bool RemoveHandler_00967DD4(cISndHandler_00967DD4 *handler) = 0;                  // +0x40
	virtual bool Update_00967DD4(uint32_t tick) = 0;                      // +0x44
	virtual bool GetFlag3D_00967DD4() = 0;                                // +0x48
	virtual void SetName_00967DD4(cIGZString const &name) = 0;            // +0x4C
	virtual cIGZString *GetSoundPath_00967DD4() = 0;                      // +0x50
	virtual bool GetFlag3C_00967DD4() = 0;                                // +0x54
	virtual void SetFlag3C_00967DD4(bool value) = 0;                      // +0x58
	virtual bool SetConfig_00967DD4(cIGZString const &name, uint32_t value) = 0;   // +0x5C
	virtual bool GetConfig_00967DD4(cIGZString const &name, uint32_t *value) = 0;  // +0x60
	virtual uint32_t GetUnknownC0_00967DD4() = 0;                         // +0x64
	virtual bool GetSection_00967DD4(uint32_t index, uint32_t *out) = 0;  // +0x68
	virtual bool NextConfigName_00967DD4(uint32_t offset, cIGZString *name) = 0;   // +0x6C
	virtual uint32_t GetVolume_00967DD4() = 0;                            // +0x70
	virtual bool ApplyVolume_00967DD4(uint32_t unused) = 0;               // +0x74
	virtual bool AddTarget(cIGZUnknown *target, uint32_t priority) = 0;   // +0x78
	virtual bool RemoveTarget_00967DD4(cIGZUnknown *target) = 0;          // +0x7C
	virtual bool ForEachTarget_00967DD4(tObjectCallback callback, uint32_t a, uint32_t b) = 0;   // +0x80
	virtual bool EnableForward_00967DD4() = 0;                            // +0x84
	virtual bool DisableForward_00967DD4() = 0;                           // +0x88
	virtual bool AddChild(cISndChild_00967DD4 *child) = 0;               // +0x8C
	virtual bool RemoveChild(cISndChild_00967DD4 *child) = 0;            // +0x90
	virtual bool HasChild_00967DD4(cISndChild_00967DD4 *child) = 0;               // +0x94
	virtual uint32_t GetChildCount() = 0;                        // +0x98
	virtual bool QuerySound_00967DD4(uint32_t soundId, uint32_t iid, void **out) = 0;   // +0x9C
	virtual bool HasSound_00967DD4(uint32_t soundId) = 0;                 // +0xA0
	virtual cRZCriticalSection *GetLock_00967DD4() = 0;                   // +0xA4
	virtual cIGZUnknown *GetObjectD8_00967DD4() = 0;                      // +0xA8
	virtual bool GetObjectD8Ref_00967DD4(cIGZUnknown **out) = 0;          // +0xAC
	virtual cIGZUnknown *GetObjectDC_00967DD4() = 0;                      // +0xB0
	virtual bool GetObjectDCRef_00967DD4(cIGZUnknown **out) = 0;          // +0xB4
	virtual bool AddSink_00967DD4(cIGZUnknown *sink) = 0;                 // +0xB8
	virtual void StopAll_00967DD4() = 0;                                  // +0xBC
	virtual void SetFlag121_00967DD4(bool value) = 0;                     // +0xC0
	virtual bool GetFlag121_00967DD4() = 0;                               // +0xC4
	virtual uint32_t GetFaderState_00967DD4() = 0;                        // +0xC8
};

class cSndSystem_00967DD4 : public cISndService_00967DD4, public cIGZSystemService, public cIGZMessageTarget2,
	public cISndListener_00967DD4, public cISndEnvironment_00967DD4, public cISndMixer_00967DD4
{
public:
	cSndSystem_00967DD4();                                   // 0x00968773
	virtual ~cSndSystem_00967DD4();                          // slot 51 (body 0x009681FA)
	virtual void SetFlag3D_00967DD4(bool value);             // slot 52

	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual cISndListener_00967DD4 *GetListenerInterface_00967DD4();
	virtual cISndEnvironment_00967DD4 *GetEnvironmentInterface_00967DD4();
	virtual void SetName_00967DD4(cIGZString const &name);
	virtual bool GetFlag3D_00967DD4();
	virtual bool GetFlag3C_00967DD4();
	virtual void SetFlag3C_00967DD4(bool value);
	virtual uint32_t GetUnknownC0_00967DD4();
	virtual uint32_t GetVolume_00967DD4();
	virtual bool EnableForward_00967DD4();
	virtual bool DisableForward_00967DD4();
	virtual cRZCriticalSection *GetLock_00967DD4();
	virtual bool QuerySound_00967DD4(uint32_t soundId, uint32_t iid, void **out);
	virtual bool DoMessage(cIGZMessage2 *message);
	virtual bool SubmitSound_00967DD4(cISnd5B523BA4_00967DD4 *sound);
	virtual bool Svc05_00967DD4(uint32_t id, uint32_t value, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
	virtual bool Svc06_00967DD4(uint32_t id, uint32_t p33, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26);
	virtual bool Svc07_00967DD4(uint32_t id, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26);
	virtual bool Svc09_00967DD4(uint32_t id, uint32_t value, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
	virtual bool Svc10_00967DD4(uint32_t id, uint32_t p33, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26);
	virtual bool Svc11_00967DD4(uint32_t id, uint32_t p11, uint32_t p16, uint32_t p21, uint32_t p26);
	virtual bool Dispatch_00967DD4(cIGZUnknown *arg);
	virtual bool CreateSound_00967DD4(uint32_t id, uint32_t iid, void **out, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
	virtual bool CreateSound2_00967DD4(uint32_t iid, void **out);
	virtual bool HasSound_00967DD4(uint32_t soundId);
	virtual bool ForEachTarget_00967DD4(tObjectCallback callback, uint32_t a, uint32_t b);
	virtual bool RemoveChild(cISndChild_00967DD4 *child);
	virtual bool HasChild_00967DD4(cISndChild_00967DD4 *child);
	virtual uint32_t GetChildCount();
	virtual bool AddChild(cISndChild_00967DD4 *child);
	virtual bool AddHandler_00967DD4(cISndHandler_00967DD4 *handler);
	virtual bool RemoveHandler_00967DD4(cISndHandler_00967DD4 *handler);
	virtual bool AddTarget(cIGZUnknown *target, uint32_t priority);
	virtual bool RemoveTarget_00967DD4(cIGZUnknown *target);
	virtual bool AddSink_00967DD4(cIGZUnknown *sink);
	virtual void StopAll_00967DD4();
	virtual bool Update_00967DD4(uint32_t tick);
	virtual bool ApplyVolume_00967DD4(uint32_t unused);
	virtual bool GetSection_00967DD4(uint32_t index, uint32_t *out);
	virtual bool SetConfig_00967DD4(cIGZString const &name, uint32_t value);
	virtual bool GetConfig_00967DD4(cIGZString const &name, uint32_t *value);
	virtual bool NextConfigName_00967DD4(uint32_t offset, cIGZString *name);
	bool DoMessageInternal_00967DD4();
	bool CallEach_00967DD4(tObjectCallback callback, uint32_t a, uint32_t b);   // 0x00967885
	virtual cIGZUnknown *GetObjectD8_00967DD4();
	virtual bool GetObjectD8Ref_00967DD4(cIGZUnknown **out);
	virtual cIGZUnknown *GetObjectDC_00967DD4();
	virtual bool GetObjectDCRef_00967DD4(cIGZUnknown **out);
	virtual void SetFlag121_00967DD4(bool value);
	virtual bool GetFlag121_00967DD4();
	virtual uint32_t GetFaderState_00967DD4();
	virtual cIGZString *GetSoundPath_00967DD4();

	// cIGZSystemService
	virtual uint32_t GetServiceID_00967DD4();            // 0x009DB800 (shared)
	virtual void SetServiceID_00967DD4(uint32_t id);
	virtual int32_t GetServicePriority_00967DD4();       // 0x00875293 (shared)
	virtual bool IsServiceRunning_00967DD4();            // 0x00949ADE (shared)
	virtual void SetServiceRunning_00967DD4(bool running);   // 0x00949B73 (shared)
	virtual bool Init();                        // 0x00967FE4
	virtual bool Shutdown();                    // 0x009683EF
	virtual bool OnTick_00967DD4(int32_t totalTickFrames);   // 0x0093878E (shared)
	virtual bool OnIdle_00967DD4(int32_t totalIdleFrames);   // 0x0091559A (shared)
	virtual int32_t GetServiceTickPriority_00967DD4();   // 0x00875293 (shared)

	// cISndListener_00967DD4
	virtual bool SetPosition_00967DD4(float x, float y, float z);
	virtual bool SetOrientation(float a, float b, float c, float d, float e, float f);
	virtual void GetPosition_00967DD4(float *x, float *y, float *z);
	virtual void GetOrientation(float *a, float *b, float *c, float *d, float *e, float *f);

	virtual void NotifyChildren_00967DD4();
	// cISndMixer_00967DD4
	virtual bool Mixer03_00967DD4(uint32_t a, float b, uint32_t c, uint32_t d, uint32_t e);
	virtual bool Mixer04_00967DD4(uint32_t a, float b);

	// cISndEnvironment_00967DD4
	virtual bool SetVelocity_00967DD4(float x, float y, float z);
	virtual bool SetAll_00967DD4(float a0, float a1, float a2, float a3, float a4, float a5, float a6, float a7, float a8, float a9, float a10, float a11);
	virtual bool SetValueA_00967DD4(float v);
	virtual bool SetValueB_00967DD4(float v);
	virtual bool SetValueC_00967DD4(float v);
	virtual void GetVelocity_00967DD4(float *x, float *y, float *z);
	virtual void GetAll_00967DD4(float *a0, float *a1, float *a2, float *a3, float *a4, float *a5,
		float *a6, float *a7, float *a8, float *a9, float *a10, float *a11);
	virtual void GetValueA_00967DD4(float *v);
	virtual void GetValueB_00967DD4(float *v);
	virtual void GetValueC_00967DD4(float *v);

protected:
	bool hasName;                  // +0x18
	cRZString name;                // +0x1C
	cMemberRef_00967DD4<cISndMaster_00967DD4> master;   // +0x30
	uint32_t refCount;             // +0x34
	uint32_t serviceId;            // +0x38
	bool flag3C;                   // +0x3C
	bool flag3D;                   // +0x3D
	cRZTimer_00967DD4 timer;                // +0x40
	uint32_t unk58;                // +0x58
	cISndFader_00967DD4 *fader;             // +0x5C
	cRZCriticalSection lock60;     // +0x60
	bool forward;                  // +0x68
	tTargetList_00967DD4 soundsA;            // +0x6C
	tTargetList_00967DD4 soundsB;            // +0x70
	tTargetList_00967DD4 pendingAddA;        // +0x74
	tTargetList_00967DD4 pendingAddB;        // +0x78
	tTargetList_00967DD4 pendingRemove;      // +0x7C
	long soundsBusy;               // +0x80
	long pendingBusy;              // +0x84
	cRZCriticalSection lock88;     // +0x88
	tChildList_00967DD4 children;           // +0x90
	long childrenBusy;             // +0x94
	cRZCriticalSection lock98;     // +0x98
	tHandlerList_00967DD4 listA0;             // +0xA0
	tHandlerList_00967DD4 listA4;             // +0xA4
	tHandlerList_00967DD4 listA8;             // +0xA8
	long busyAC;                   // +0xAC
	long busyB0;                   // +0xB0
	cRZCriticalSection lockB4;     // +0xB4
	tSections_00967DD4 sections;            // +0xBC (cRZIniFileSections)
	tSinkList_00967DD4 sinks;              // +0xC8
	long sinksBusy;                // +0xCC
	cRZCriticalSection lockD0;     // +0xD0
	cMemberRef_00967DD4<cIGZUnknown> objectD8;   // +0xD8
	cMemberRef_00967DD4<cIGZUnknown> objectDC;   // +0xDC
	uint32_t volume;               // +0xE0
	float listenerPos[3];          // +0xE4
	float listenerOri[6];          // +0xF0
	float velocity[3];             // +0x108
	float valueA;                  // +0x114
	float valueB;                  // +0x118
	float valueC;                  // +0x11C
	bool shuttingDown;             // +0x120
	bool flag121;                  // +0x121
};

// Near misses of cSndSystem_00967DD4 (see w12_snd.cpp):
//  0x00966E8C CreateSound2_00967DD4, 0x00966EDD CreateSound_00967DD4: the original keeps the new object's pointer in esi across
//    the QueryInterface call and releases it from there; every ref-wrapper shape reloads it from the stack.
//  0x00967DD4 AddTarget: the original builds the reference temporary first and selects the list afterwards
//    (cmp priority; push eax; jne ...); the compiler always selects the list first.
//  0x0096818B NextConfigName_00967DD4, 0x0096B9CC SetPath: the original leaves out the cRZString destructor's vptr store (dead
//    store removed); here it is kept, everything else matches.

#pragma code_seg(".text$00967DD4")
bool cSndSystem_00967DD4::AddTarget(cIGZUnknown *target, uint32_t priority)
{
	cRZCriticalSectionHolder guard(lock88);
	if (soundsBusy)
	{
		if (priority == 0x14)
			pendingAddA.push_back(cRefA_00967DD4<cIGZUnknown>(target));
		else
			pendingAddB.push_back(cRefA_00967DD4<cIGZUnknown>(target));
	}
	else
	{
		RemoveTarget_00967DD4(target);
		if (priority == 0x14)
			soundsA.push_back(cRefA_00967DD4<cIGZUnknown>(target));
		else
			soundsB.push_back(cRefA_00967DD4<cIGZUnknown>(target));
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora
