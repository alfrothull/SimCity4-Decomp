#define SC4_MODEL_RZSTRING_INLINE_CTOR
#define SC4_MODEL_RZSTRING_NV
#include "models/RZString.h"
#include <map>
#include "cIGZCOM.h"
#include "cISCLua.h"

class cTablePropertyReader
{
public:
    // codegen-only: body of the integrated constructor 0x4084E0 visible (out of line) so cl knows
    // the reader does not escape and may keep mLua in a register; not byte-verified here
    __declspec(noinline) cTablePropertyReader(cISCLua *lua, const char *table, int row)
        : mTop(lua->GetTop()), mRow(row), mLua(lua), mValid(false)
    {
        lua->GetGlobal(table);
        int count = lua->GetN(-1);
        mValid = mRow <= count && mRow >= 0;
        if (mValid && row)
        {
            lua->PushNumber((double)row);
            lua->GetTable(-2);
            mValid = lua->IsTable(-1);
        }
    }
    uint32_t GetNumber(const char *field)
    {
        mLua->PushString(field);
        mLua->GetTable(-2);
        uint32_t value = mLua->ToSint32(-1);
        mLua->Pop(1);
        return value;
    }
    int mTop;
    int mRow;
    cISCLua *mLua;
    bool mValid;
    cRZString mName;
};

class cIGZUnknownA
{
public:
    virtual bool QueryInterface(uint32_t iid, void **out);
    virtual uint32_t AddRef();
    virtual uint32_t Release();
};

class cISC4Advisor : public cIGZUnknownA
{
public:
    virtual bool Init(int index);                           // 0x0c
};

template <class T> class cRZAdvisorRef
{
public:
    cRZAdvisorRef() : mObj(0) {}
    ~cRZAdvisorRef() { if (mObj) mObj->Release(); }
    cRZAdvisorRef &operator=(const cRZAdvisorRef &other);
    inline void **AsPPVoid()
    {
        if (mObj) { T *old = mObj; mObj = 0; old->Release(); }
        return (void **)&mObj;
    }
    T *operator->() const { return mObj; }
    operator T *() const { return mObj; }
    T *mObj;
};

cIGZCOM *GZCOM();

typedef std::map<long, cRZAdvisorRef<cISC4Advisor> > tAdvisorMap;

extern const char *DAT_00b07d08;

struct G142Msg_00418A80 {
    virtual void v0();
    virtual void AddRef();
    virtual void Release();
    virtual void v0c();
    virtual void v10();
    virtual void SetType(unsigned t);
    virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80();
    virtual void SetB(void *p);
    G142Msg_00418A80 *Ctor_009134d6();
};
struct G142Srv_00418A80 {
    virtual void v0(); virtual void v4(); virtual void v8();
    virtual void Send(G142Msg_00418A80 *m);
    virtual void Post(G142Msg_00418A80 *m, int a);
};
struct G142Out_00418A80 { virtual void v0(); virtual void v1(); virtual void Release(); };
extern G142Srv_00418A80 *DAT_00b43ccc;
struct G142M2_00418A80 : G142Msg_00418A80 {
    char pad_00418A80[0x28];
    G142M2_00418A80();
    static void *operator new(unsigned n);
};
struct G142Ref_00418A80 {
    G142Out_00418A80 *p;
    G142Ref_00418A80() : p(0) {}
    ~G142Ref_00418A80() { if (p) p->Release(); }
};
#pragma code_seg(".text$00418A80")
static __declspec(noinline) void SendAdvisorMessage(bool post, cIGZUnknownA *self, uint32_t t)
{
    G142Ref_00418A80 out;
    if (self && !self->QueryInterface(1, (void **)&out.p))
        return;
    {
        G142Msg_00418A80 *msg = new G142M2_00418A80;
        if (msg)
        {
            msg->AddRef();
        }
        msg->SetType(t);
        msg->SetB(out.p);
        if (post)
        {
            DAT_00b43ccc->Post(msg, 0);
        }
        else
        {
            DAT_00b43ccc->Send(msg);
        }
        msg->Release();
    }
}
#pragma code_seg()

class cSC4AdvisorSystem
{
public:
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void RemoveAdvisor(long id);                    // 0x18
    bool load_advisor(int index);
    char pad_0x04[0x4c - 0x04];
    tAdvisorMap mAdvisors;                                  // 0x4c
    cISCLua *mLua;                                          // 0x58
};

#pragma code_seg(".text$004199B0")
bool cSC4AdvisorSystem::load_advisor(int index)
{
    cTablePropertyReader reader(mLua, DAT_00b07d08, index);
    if (reader.mValid) {
        uint32_t clsid = reader.GetNumber("class_id");
        long id = reader.GetNumber("id");
        if (id) {
            cRZAdvisorRef<cISC4Advisor> advisor;
            GZCOM()->GetClassObject(clsid, 0xca09f544, advisor.AsPPVoid());
            if (advisor) {
                mAdvisors[id] = advisor;
                if (advisor->Init(index))
                    SendAdvisorMessage(true, advisor, 0x8a09fa6a);
                else
                    RemoveAdvisor(id);
            }
        }
        reader.mLua->SetTop(reader.mTop);
    }
    return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/cSC4AdvisorSystem/SUB12161643_00418A80_MU.cpp
// merge-vas: 004199B0

//@@block 00418A80
#pragma code_seg()
//@@block 004197E0
struct G87_A_004197E0_00418A80 {
	virtual void v0_00418A80(); virtual void AddRef_004197E0(); virtual void Release_004197E0(); virtual void v3(); virtual void v4();
	virtual int GetId_004197E0();
};
struct G87_Map_004197E0_00418A80 { G87_A_004197E0_00418A80 **Op_00419640(int *key); };
struct G87_Mgr_004197E0_00418A80 {
	char pad[0x4c];
	G87_Map_004197E0_00418A80 map;
	bool AddAdvisor(G87_A_004197E0_00418A80 *a);
};
#pragma code_seg(".text$004197E0")
bool G87_Mgr_004197E0_00418A80::AddAdvisor(G87_A_004197E0_00418A80 *a)
{
	if (a) {
		int id = a->GetId_004197E0();
		G87_A_004197E0_00418A80 **slot = map.Op_00419640(&id);
		G87_A_004197E0_00418A80 *o = *slot;
		if (a != o) {
			a->AddRef_004197E0();
			*slot = a;
			if (o) o->Release_004197E0();
		}
		SendAdvisorMessage(true, reinterpret_cast<cIGZUnknownA *>(a), 0x8a09fa6a);
	}
	return true;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
//@@block 00418A80
#pragma code_seg()
//@@block 004197E0
#pragma code_seg()
//@@block 00419BC0
#include <set>
#include <vector>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
struct L419_00419EB0_00419BC0 : std::less<unsigned int> {};
struct cISC4Advisor_00419BC0 : cIGZUnknown {};
typedef std::map<long, cRZAutoRefCount<cISC4Advisor_00419BC0> > AdvisorMap_00419BC0;
typedef std::set<unsigned int> SubscriberSet_00419BC0;
typedef std::map<unsigned int, SubscriberSet_00419BC0, L419_00419EB0_00419BC0> EventMap_00419BC0;
struct EventSub_00419BC0 {
    EventMap_00419BC0::iterator event;
    SubscriberSet_00419BC0::iterator subscriber;
    EventSub_00419BC0(EventMap_00419BC0::iterator e, SubscriberSet_00419BC0::iterator s) : event(e), subscriber(s) {}
};
struct cSC4AdvisorSystem_00419BC0 {
    char pad_0x0[0x4c];
    AdvisorMap_00419BC0 advisors;     // +0x4c
    char pad_0x58[0x68 - 0x58];
    EventMap_00419BC0 events;         // +0x68
    bool RemoveAdvisor(long id);
    void Purge(std::vector<EventSub_00419BC0> &found);
    void Collect(cISC4Advisor_00419BC0 *advisor, std::vector<EventSub_00419BC0> &found);
};
__forceinline void cSC4AdvisorSystem_00419BC0::Collect(cISC4Advisor_00419BC0 *advisor, std::vector<EventSub_00419BC0> &found)
{
    for (EventMap_00419BC0::iterator e = events.begin(); e != events.end(); ++e) {
        SubscriberSet_00419BC0 &subs = (*e).second;
        SubscriberSet_00419BC0::iterator s = subs.find((unsigned int)advisor);
        if (s != subs.end())
            found.push_back(EventSub_00419BC0(e, s));
    }
}
__forceinline void cSC4AdvisorSystem_00419BC0::Purge(std::vector<EventSub_00419BC0> &found)
{
    while (!found.empty()) {
        EventSub_00419BC0 &b = found.back();
        SubscriberSet_00419BC0 &subs = (*b.event).second;
        subs.erase(b.subscriber);
        if (subs.empty())
            events.erase(b.event);
        found.pop_back();
    }
}
#pragma code_seg(".text$00419BC0")
bool cSC4AdvisorSystem_00419BC0::RemoveAdvisor(long id)
{
    AdvisorMap_00419BC0::iterator it = advisors.find(id);
    if (it != advisors.end()) {
        cISC4Advisor_00419BC0 *advisor = (*it).second;
        SendAdvisorMessage(false, reinterpret_cast<cIGZUnknownA *>(advisor), 0x8a09fa69);
        std::vector<EventSub_00419BC0> found;
        Collect(advisor, found);
        Purge(found);
        advisors.erase(it);
        return true;
    }
    return false;
}
#pragma code_seg()
// merge-vas: 00419BC0
