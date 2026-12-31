// cSC4NetworkLotManager_0060D6B0::Write: saves the two maps of network lots (by cell key), the first with each lot's configuration id.
#include <hash_map>
#include "cIGZMessageTarget2.h"
#include "cIGZOStream.h"
#include "cISC4NetworkLotConfiguration.h"
#include "cISC4NetworkLotManager.h"

struct cISC4Lot_0060D6B0;
struct cSC4NetworkLot_0060D6B0 {
    void *field_0x00;
    cISC4Lot_0060D6B0 *lot;                                                      // +0x04
    cISC4NetworkLotConfiguration *configuration;                        // +0x08
};

bool WriteLot_0060D6B0(cIGZOStream *stream, cISC4Lot_0060D6B0 *lot);                      // 005D99A0

struct cIGZSerializable_0060D6B0 { virtual bool Write(cIGZOStream *stream); };

class cSC4NetworkLotManager_0060D6B0 : public cISC4NetworkLotManager, public cIGZMessageTarget2, public cIGZSerializable_0060D6B0 {
public:
    virtual bool Write(cIGZOStream *stream);

private:
    std::hash_map<unsigned short, cSC4NetworkLot_0060D6B0 *> networkLots;        // +0x0c
    char pad_0x20[0x58 - 0x20];
    std::hash_map<unsigned short, cISC4Lot_0060D6B0 *> lots;                     // +0x58
};

#pragma code_seg(".text$0060D6B0")
bool cSC4NetworkLotManager_0060D6B0::Write(cIGZOStream *stream)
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
