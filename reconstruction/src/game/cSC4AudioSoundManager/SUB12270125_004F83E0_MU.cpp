// 004F83E0: cSC4AudioSoundManager_004F83E0::_HandleEnumerateSounds (Mac name). Names of the message payload classes and of the
// enumerator call are descriptive. The bodies of 0x4F20C0 (constructor) and 0x4F20A0 (AsPPVoid) are visible in the original:
// the source pointer stays in ebx over the calls (not byte-verified here).
#include <list>
struct cISC4AudioSoundVisitor_004F83E0 { virtual bool QueryInterface(unsigned, void**); virtual unsigned AddRef(); virtual unsigned Release(); virtual bool OnSound(unsigned); };
template <class T> struct cRZAutoRefCount {
    cRZAutoRefCount() : p(0) {}
    cRZAutoRefCount(T* q) : p(q) { if (p) p->AddRef(); }
    ~cRZAutoRefCount() { if (p) p->Release(); }
    void** AsPPVoid()
    {
        if (p)
        {
            T* old = p;
            p = 0;
            old->Release();
        }
        return (void**)&p;
    }
    T* operator->() const { return p; }
    T* p;
};
struct cSoundRequest_004F83E0 { virtual void v00_004F83E0(); virtual void v01_004F83E0(); virtual void v02_004F83E0(); virtual void v03_004F83E0(); virtual void v04_004F83E0(); virtual void v05_004F83E0(); virtual void v06_004F83E0(); virtual void v07_004F83E0();
  virtual void v08_004F83E0(); virtual void v09_004F83E0(); virtual void v10_004F83E0(); virtual void v11_004F83E0(); virtual void v12_004F83E0(); virtual void v13_004F83E0(); virtual void v14_004F83E0(); virtual void v15_004F83E0();
  virtual void v16_004F83E0(); virtual void v17_004F83E0(); virtual void v18_004F83E0(); virtual void v19_004F83E0(); virtual void v20_004F83E0(); virtual void v21_004F83E0(); virtual void v22_004F83E0(); virtual void v23_004F83E0();
  virtual void v24_004F83E0(); virtual void v25_004F83E0(); virtual void v26_004F83E0(); virtual void v27_004F83E0(); virtual void v28_004F83E0(); virtual void v29_004F83E0(); virtual void v30_004F83E0(); virtual void v31_004F83E0();
  virtual cISC4AudioSoundVisitor_004F83E0* GetEnumerator(); };
struct cIGZMessage2_004F83E0 { virtual void v0_004F83E0(); virtual void v1_004F83E0(); virtual void v2_004F83E0(); virtual void v3(); virtual void v4(); virtual void v5_004F83E0(); virtual cSoundRequest_004F83E0* GetVoid1(); };
struct cSC4AudioSoundManager_004F83E0 { char pad_0x0[0x48]; std::list<unsigned long> sounds; bool _HandleEnumerateSounds(cIGZMessage2_004F83E0*); };
#pragma code_seg(".text$004F83E0")
bool cSC4AudioSoundManager_004F83E0::_HandleEnumerateSounds(cIGZMessage2_004F83E0* msg)
{
    try
    {
        cRZAutoRefCount<cISC4AudioSoundVisitor_004F83E0> source(msg->GetVoid1()->GetEnumerator());
        cRZAutoRefCount<cISC4AudioSoundVisitor_004F83E0> enumerator;
        if (!source->QueryInterface(0xea4fc425, enumerator.AsPPVoid()))
            return false;
        for (std::list<unsigned long>::iterator it = sounds.begin(), end = sounds.end(); it != end; ++it)
        {
            if (!enumerator->OnSound(*it))
                return true;
        }
    }
    catch (...)
    {
        return false;
    }
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
