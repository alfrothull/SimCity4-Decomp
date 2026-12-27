struct cIGZUnknown { virtual bool QueryInterface(unsigned long iid, void** out); virtual unsigned long AddRef(); virtual unsigned long Release(); };
struct cIGZMessage2_006677B0 : public cIGZUnknown {};
struct cIGZMessage2Standard_006677B0 : public cIGZMessage2_006677B0
{
    virtual void vfn_0x0c_006677B0();
    virtual unsigned long GetType();            // +0x10
    virtual void SetType_006677B0(unsigned long type);   // +0x14
    virtual void vfn_0x18_006677B0(); virtual void vfn_0x1c_006677B0(); virtual void vfn_0x20_006677B0();
    virtual unsigned long GetData1();           // +0x24
    virtual void vfn_0x28_006677B0();
    virtual void SetData1_006677B0(unsigned long data);  // +0x2c
    virtual void vfn_0x30_006677B0(); virtual void vfn_0x34_006677B0();
    virtual unsigned long GetData2();           // +0x38
};
struct cSCExemplarCacheBase_006677B0
{
    virtual void vfn_0x00_006677B0(); virtual void vfn_0x04_006677B0(); virtual void vfn_0x08_006677B0(); virtual void vfn_0x0c_006677B0();
    virtual void vfn_0x10_006677B0(); virtual void vfn_0x14_006677B0(); virtual void vfn_0x18_006677B0(); virtual void vfn_0x1c_006677B0();
    virtual void vfn_0x20_006677B0(); virtual void vfn_0x24_006677B0(); virtual void vfn_0x28_006677B0(); virtual void vfn_0x2c_006677B0();
    virtual void vfn_0x30_006677B0(); virtual void vfn_0x34_006677B0(); virtual void vfn_0x38_006677B0();
    virtual bool vfn_0x3c_006677B0(unsigned long instance, bool flag);
    virtual bool vfn_0x40_006677B0(unsigned long instance, unsigned long group);
    char pad_0x04[0x24];
};
struct cIGZMessageTarget2_006677B0 : public cIGZUnknown { virtual bool DoMessage(cIGZMessage2_006677B0* message); };
struct cSCExemplarCache_006677B0 : public cSCExemplarCacheBase_006677B0, public cIGZMessageTarget2_006677B0 { virtual bool DoMessage(cIGZMessage2_006677B0* message); };
#pragma code_seg(".text$006677B0")
bool cSCExemplarCache_006677B0::DoMessage(cIGZMessage2_006677B0* message)
{
    bool handled = false;
    cIGZMessage2Standard_006677B0* standard = 0;
    if (!message->QueryInterface(0x65297976, reinterpret_cast<void**>(&standard)))
        return false;
    switch (standard->GetType())
    {
    case 0x853d11f1:
        handled = vfn_0x40_006677B0(standard->GetData1(), standard->GetData2());
        break;
    case 0x2537d4ed:
        handled = vfn_0x3c_006677B0(standard->GetData1(), standard->GetData2() != 0);
        break;
    }
    standard->Release();
    return handled;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
