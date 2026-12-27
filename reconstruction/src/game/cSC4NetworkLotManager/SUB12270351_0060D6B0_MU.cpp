// cSC4NetworkLotManager_0060D6B0::Write: saves the two maps of network lots (by cell key), the first with each lot's configuration id.
#include <hash_map>

struct cIGZOStream_0060D6B0 {
    virtual void vfn_0x00_0060D6B0(); virtual void vfn_0x04_0060D6B0(); virtual void vfn_0x08_0060D6B0(); virtual void vfn_0x0c_0060D6B0();
    virtual void vfn_0x10_0060D6B0(); virtual void vfn_0x14_0060D6B0(); virtual void vfn_0x18_0060D6B0();
    virtual void SetUint16(unsigned short value);                       // +0x1c
    virtual void vfn_0x20_0060D6B0();
    virtual void SetUint32(unsigned long value);                        // +0x24
    virtual void vfn_0x28_0060D6B0(); virtual void vfn_0x2c_0060D6B0(); virtual void vfn_0x30_0060D6B0(); virtual void vfn_0x34_0060D6B0();
    virtual void vfn_0x38_0060D6B0(); virtual void vfn_0x3c_0060D6B0(); virtual void vfn_0x40_0060D6B0(); virtual void vfn_0x44_0060D6B0();
    virtual bool GetError();                                            // +0x48
};

struct cISC4Lot_0060D6B0;
struct cISC4NetworkLotConfiguration_0060D6B0 {
    virtual void vfn_0x00_0060D6B0(); virtual void vfn_0x04_0060D6B0(); virtual void vfn_0x08_0060D6B0(); virtual void vfn_0x0c_0060D6B0();
    virtual unsigned long GetID();                                      // +0x10
};
struct cSC4NetworkLot_0060D6B0 {
    void *field_0x00;
    cISC4Lot_0060D6B0 *lot;                                                      // +0x04
    cISC4NetworkLotConfiguration_0060D6B0 *configuration;                        // +0x08
};

bool WriteLot_0060D6B0(cIGZOStream_0060D6B0 *stream, cISC4Lot_0060D6B0 *lot);                      // 005D99A0

struct cISC4NetworkLotManager_0060D6B0 { virtual bool vfn_0x00_0060D6B0(); };
struct cIGZMessageTarget2_0060D6B0 { virtual bool DoMessage(void *message); };
struct cIGZSerializable_0060D6B0 { virtual bool Write(cIGZOStream_0060D6B0 *stream); };

class cSC4NetworkLotManager_0060D6B0 : public cISC4NetworkLotManager_0060D6B0, public cIGZMessageTarget2_0060D6B0, public cIGZSerializable_0060D6B0 {
public:
    virtual bool Write(cIGZOStream_0060D6B0 *stream);

private:
    std::hash_map<unsigned short, cSC4NetworkLot_0060D6B0 *> networkLots;        // +0x0c
    char pad_0x20[0x58 - 0x20];
    std::hash_map<unsigned short, cISC4Lot_0060D6B0 *> lots;                     // +0x58
};

#pragma code_seg(".text$0060D6B0")
bool cSC4NetworkLotManager_0060D6B0::Write(cIGZOStream_0060D6B0 *stream)
{
    stream->SetUint16(2);

    stream->SetUint32(networkLots.size());
    for (std::hash_map<unsigned short, cSC4NetworkLot_0060D6B0 *>::iterator it = networkLots.begin(); it != networkLots.end(); ++it)
    {
        cSC4NetworkLot_0060D6B0 *networkLot = (*it).second;
        stream->SetUint16((*it).first);
        WriteLot_0060D6B0(stream, networkLot->lot);
        unsigned long configurationId = networkLot->configuration->GetID();
        stream->SetUint32(configurationId);
    }

    stream->SetUint32(lots.size());
    for (std::hash_map<unsigned short, cISC4Lot_0060D6B0 *>::iterator lotIt = lots.begin(); lotIt != lots.end(); ++lotIt)
    {
        cISC4Lot_0060D6B0 *lot = (*lotIt).second;
        stream->SetUint16((*lotIt).first);
        WriteLot_0060D6B0(stream, lot);
    }

    return !stream->GetError();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
