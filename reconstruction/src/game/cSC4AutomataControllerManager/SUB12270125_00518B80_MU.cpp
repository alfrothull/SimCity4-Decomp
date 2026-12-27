//@@block 00518B80
// Class and member names are inferred; tControllerTime_00518B80 is the class of the integrated 0x00514FC0 and 0x00515100.
#include <list>
#include <hash_map>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
// Simulation time of the animation controllers: seconds plus the number of wraps of the seconds.
struct tControllerTime_00518B80
{
    float seconds;
    short wraps;

    tControllerTime_00518B80() {}
    tControllerTime_00518B80(const tControllerTime_00518B80 &other) : seconds(other.seconds), wraps(other.wraps) {}
    void Set(unsigned secs, unsigned ticks)
    {
        float now = (float)secs + (float)ticks * 0.016666668f;
        if (now < seconds)
            wraps++;
        seconds = now;
    }
    tControllerTime_00518B80 &operator-=(float amount);   // 0x00515100
    tControllerTime_00518B80 operator-(const tControllerTime_00518B80 &other) const
    {
        tControllerTime_00518B80 result(*this);
        result -= other.seconds;
        result.wraps -= other.wraps;
        return result;
    }
    void Normalize();                            // 0x00514FC0
};
struct cAnimController_00518B80 { V1 V1 virtual void Release(); V1 virtual void Stop(); V16 V4 V4 V4 V1 V1 virtual char Done(); virtual char Dead(); virtual char Active(); virtual void Tick(int, int, tControllerTime_00518B80*); };
typedef std::list<cAnimController_00518B80*> tControllerList_00518B80;
typedef std::hash_map<int, tControllerList_00518B80> tControllerMap_00518B80;
struct cControllerSet_00518B80 { void Remove(cAnimController_00518B80*); };
struct cGZMessage {
    virtual void v0_00518B80(); virtual void AddRef(); virtual void Release(); V1 V1 virtual void SetType(unsigned); V4 V1 V1 virtual void Set12(void*);
    cGZMessage();
    char pad[0x28];
    static void* operator new(unsigned);
};
struct cMessageServer_00518B80 { V1 V1 V1 virtual void Post(cGZMessage*); };
struct cViewTool_00518B80 { V4 V1 V1 virtual char On(); };
struct cISC4City_00518B80 { V16 V16 V4 V4 V1 V1 V1 virtual cViewTool_00518B80* A(); virtual cViewTool_00518B80* B(); };
struct cSimClock_00518B80 { V4 V4 V1 V1 virtual unsigned Secs(); V1 V1 virtual unsigned Ticks(); };
extern cISC4City_00518B80* DAT_00b43cec_00518B80;
extern cMessageServer_00518B80* DAT_00b43ccc_00518B80;
struct cAnimControllerManager_00518B80 {
    char pad0[0x18]; cSimClock_00518B80* mClock; cControllerSet_00518B80 mControllers; char pad1[0x34 - 0x1d]; tControllerTime_00518B80 mNow; tControllerTime_00518B80 mLast;
    char pad2[0x55 - 0x44]; char mRunning; char pad3[2]; tControllerMap_00518B80 mControllersByType;
    void UpdateControllers_00518B80();
    void DoAnimationTick(int a1, int a2);
};
#pragma code_seg(".text$00518B80")
void cAnimControllerManager_00518B80::DoAnimationTick(int a1, int a2)
{
    mNow.Set(mClock->Secs(), mClock->Ticks());
    tControllerTime_00518B80 dt = mNow - mLast;
    mNow.Normalize();
    cViewTool_00518B80* tool = DAT_00b43cec_00518B80->A();
    cViewTool_00518B80* subTool = DAT_00b43cec_00518B80->B();
    if (mRunning != 0)
    {
        if (((tool && tool->On()) || (subTool && subTool->On())))
        {
            UpdateControllers_00518B80();
            for (tControllerMap_00518B80::const_iterator it = mControllersByType.begin(); it != mControllersByType.end(); ++it)
            {
                tControllerList_00518B80& controllers = const_cast<tControllerList_00518B80&>((*it).second);
                for (tControllerList_00518B80::iterator n = controllers.begin(); n != controllers.end(); )
                {
                    cAnimController_00518B80* controller = *n;
                    if (controller->Active())
                    {
                        controller->Tick(a2, a1, &dt);
                    }
                    if (controller->Done() && controller->Dead())
                    {
                        n = controllers.erase(n);
                        cMessageServer_00518B80* server = DAT_00b43ccc_00518B80;
                        cGZMessage* message = new cGZMessage;
                        message->AddRef();
                        message->SetType(0xea298d50);
                        message->Set12(controller);
                        server->Post(message);
                        message->Release();
                        mControllers.Remove(controller);
                        controller->Stop();
                        controller->Release();
                    }
                    else
                    {
                        ++n;
                    }
                }
            }
        }
    }
    mLast = mNow;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
