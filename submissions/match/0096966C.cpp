// flags: o1
// cClass7AF85B98 (director 0xE9D3A40B, constructor 0x00969AF1, 0xA8 bytes): a
// system service (0x1AF85BFB) that dispatches sound messages: it keeps
// target lists per message id, handler and sink lists and a table of
// registered objects. All names inferred (the Mac build calls the class cGZSndMgr). Interfaces: the service (+0), a
// 32-slot dispatcher interface (+0x1C, vtable 0x00AD7300) and a 4-slot tick
// target (+0x20, vtable 0x00AD72F0).
#include <list>
#include <map>
#include "cRZUnknown.h"

class cRZCriticalSection
{
public:
	virtual ~cRZCriticalSection();
	virtual uint32_t Lock();
	virtual uint32_t Unlock();
private:
	void *platformData;
};

class cLockHolder
{
public:
	cLockHolder(cRZCriticalSection &cs);   // 0x008749A9
	~cLockHolder() { cs.Unlock(); }
private:
	const void *vtable;
	cRZCriticalSection &cs;
};

class cIGZSystemService : public cIGZUnknown
{
public:
	virtual uint32_t GetServiceID() = 0;
	virtual void SetServiceID(uint32_t id) = 0;
	virtual int32_t GetServicePriority() = 0;
	virtual bool IsServiceRunning() = 0;
	virtual void SetServiceRunning(bool running) = 0;
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool OnTick(uint32_t tickCount) = 0;
	virtual bool OnIdle(int32_t totalIdleFrames) = 0;
	virtual int32_t GetServiceTickPriority() = 0;
};

class cRZSystemService : public cIGZSystemService, public cRZUnknown
{
public:
	cRZSystemService(uint32_t serviceId, int32_t servicePriority);   // 0x0091DE0F
	virtual ~cRZSystemService();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual uint32_t GetServiceID();
	virtual void SetServiceID(uint32_t id);
	virtual int32_t GetServicePriority();
	virtual bool IsServiceRunning();
	virtual void SetServiceRunning(bool running);
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool OnTick(uint32_t tickCount);
	virtual bool OnIdle(int32_t totalIdleFrames);
	virtual int32_t GetServiceTickPriority();

protected:
	uint32_t serviceId;
	int32_t servicePriority;
	int32_t tickPriority;
	bool running;
};

// a reference that is released with its owner
template <class T> struct cRefHand
{
	~cRefHand()
	{
		if (p)
			p->Release();
	}
	T *p;
};

class cIDisp
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual bool S3(uint32_t a, uint32_t b, uint32_t c) = 0;
	virtual bool S4() = 0;
	virtual uint32_t S5() = 0;
	virtual void *S6(uint32_t key) = 0;
	virtual void S7(uint32_t key, void *value) = 0;
	virtual bool S8(uint32_t v) = 0;
	virtual bool S9(uint32_t *v) = 0;
	virtual bool S10(uint32_t v) = 0;
	virtual bool S11(uint32_t *v) = 0;
	virtual void S12(cIGZUnknown *obj, uint32_t key) = 0;
	virtual void S13(uint32_t key) = 0;
	virtual void S14(cIGZUnknown *obj) = 0;
	virtual bool S15(cIGZUnknown *obj) = 0;
	virtual bool S16(cIGZUnknown *obj) = 0;
	virtual bool S17(cIGZUnknown *a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) = 0;
	virtual bool S18(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) = 0;
	virtual bool S19(uint32_t a) = 0;
	virtual bool S20(uint32_t a, uint32_t b) = 0;
	virtual bool S21(uint32_t a) = 0;
	virtual bool S22(int a, uint32_t b) = 0;
	virtual bool S23(cIGZUnknown *obj) = 0;
	virtual bool S24(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) = 0;
	virtual bool S25(cIGZUnknown *obj, uint32_t key) = 0;
	virtual bool S26(uint32_t a) = 0;
	virtual bool S27(uint32_t x) = 0;
	virtual bool S28(uint32_t a, uint32_t b, uint32_t c) = 0;
	virtual void S29(cIGZUnknown *obj, uint32_t key) = 0;
	virtual void S30(uint32_t a) = 0;
	virtual void S31(uint32_t a) = 0;
};

class cITickTarget
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void T3(uint32_t unused) = 0;
};

// the element of the two lists
template <class T> class cRefA
{
public:
	~cRefA()
	{
		if (p)
			p->Release();
	}
	T *p;
};

// the table of registered objects (key to a reference)
struct HashTblA
{
	void Clear();                        // 0x00879ECC
	uint8_t data[0x14];
};
// the targets per message id
struct HashTblB
{
	void Clear();                        // 0x0097C1A2
	uint8_t data[0x14];
};
struct TreeD
{
	void Clear();                        // 0x00968D5F
	uint8_t data[0xc];
};

class cClass7AF85B98 : public cRZSystemService, public cIDisp, public cITickTarget
{
public:
	cClass7AF85B98();   // 0x00969AF1
	virtual ~cClass7AF85B98();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Init();
	virtual bool Shutdown();

	virtual bool S3(uint32_t a, uint32_t b, uint32_t c);
	virtual bool S4();
	virtual uint32_t S5();
	virtual void *S6(uint32_t key);
	virtual void S7(uint32_t key, void *value);
	virtual bool S8(uint32_t v);
	virtual bool S9(uint32_t *v);
	virtual bool S10(uint32_t v);
	virtual bool S11(uint32_t *v);
	virtual void S12(cIGZUnknown *obj, uint32_t key);
	virtual void S13(uint32_t key);
	virtual void S14(cIGZUnknown *obj);
	virtual bool S15(cIGZUnknown *obj);
	virtual bool S16(cIGZUnknown *obj);
	virtual bool S17(cIGZUnknown *a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);
	virtual bool S18(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);
	virtual bool S19(uint32_t a);
	virtual bool S20(uint32_t a, uint32_t b);
	virtual bool S21(uint32_t a);
	virtual bool S22(int a, uint32_t b);
	virtual bool S23(cIGZUnknown *obj);
	virtual bool S24(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);
	virtual bool S25(cIGZUnknown *obj, uint32_t key);
	virtual bool S26(uint32_t a);
	virtual bool S27(uint32_t x);
	virtual bool S28(uint32_t a, uint32_t b, uint32_t c);
	virtual void S29(cIGZUnknown *obj, uint32_t key);
	virtual void S30(uint32_t a);
	virtual void S31(uint32_t a);

	virtual void T3(uint32_t unused);

	typedef std::list<cRefA<cIGZUnknown> > tRefList;
	typedef std::map<uint32_t, int32_t> tMap5;   // (element types not known)

	bool inited;                       // +0x24
	cRefHand<cIGZUnknown> svc;         // +0x28, the sound service 0x23CECBA0
	cRefHand<cIGZUnknown> res;         // +0x2C, the target that messages are forwarded to
	uint32_t limit;                    // +0x30
	HashTblA hashA;                    // +0x34
	int cntA;                          // +0x48
	HashTblB hashB;                    // +0x4C
	cRZCriticalSection *lock;          // +0x60
	tRefList list1;                     // +0x64
	int cnt1;                          // +0x68
	tRefList list2;                     // +0x6C
	int cnt2;                          // +0x70
	TreeD map3;                        // +0x74
	int cnt3;                          // +0x80
	uint8_t map4[0xc];                 // +0x84, another tree
	int cnt4;                          // +0x90
	tMap5 map5;                        // +0x94
	uint32_t valA;                     // +0xA0
	uint32_t valB;                     // +0xA4
};

// Sets first to the first element; false if there is none.
// codegen-only: the container comes in as a reference; known only from the bytes.
template <class Container> inline bool GetFirst(Container &container, typename Container::iterator &first)
{
	first = container.begin();
	return first != container.end();
}

// Empties the two lists, the two hash tables, map3 and map5 under the lock; map4 stays as it is. The two walks do nothing with the elements.
#pragma code_seg(".text$0096966C")
bool cClass7AF85B98::Shutdown()
{
	cLockHolder holder(*lock);

	tRefList::iterator listEnd = list2.end();
	for (tRefList::iterator node = list2.begin(); node != listEnd; ++node)
	{
	}
	cnt2++;
	list2.clear();
	cnt2--;

	hashB.Clear();
	cntA++;
	hashA.Clear();
	cntA--;
	cnt1++;
	list1.clear();
	cnt1--;
	cnt3++;
	map3.Clear();
	cnt3--;

	if (!map5.empty())
	{
		tMap5::iterator entry;
		if (GetFirst(map5, entry))
		{
			tMap5::iterator last = map5.end();
			do
				++entry;
			while (entry != last);
		}
		map5.clear();
	}
	inited = false;
	return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
