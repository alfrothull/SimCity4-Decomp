#include <algorithm>
#include <list>

#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vfn_,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4

class cISC4NetworkOccupant_004B1C00;

// TODO(layout): only the members used here are named.
class cSC4TrafficAutomaton_004B1C00
{
public:
    V1
    virtual void AddRef();                          // +0x04
    V16 V16 V16 V16 V16 V16 V16 V16 V1 V1 V1 V1 V1 V1
    virtual unsigned int GetPathKey();                 // +0x220
    char pad_0x4[0x1e4 - 4];
    int mTravelDirection;                           // +0x1e4
};

struct cTrafficTileInfo_004B1C00
{
    char pad_0x0[0x1c];
    std::list<cSC4TrafficAutomaton_004B1C00*> automata;      // +0x1c
};

class cSC4TrafficNetworkMap_004B1C00
{
public:
    V16
    virtual cTrafficTileInfo_004B1C00* GetTileInfoByNetwork_004B1C00(cISC4NetworkOccupant_004B1C00* occupant);                                     // +0x40
    V4 V1
    virtual unsigned short* vfn_0x58_004B1C00(cISC4NetworkOccupant_004B1C00* occupant, unsigned int kind);                    // +0x58
    virtual unsigned short* GetAutomataCount_004B1C00(cISC4NetworkOccupant_004B1C00* occupant, int direction, unsigned int type);     // +0x5c
    bool EnterNetwork(cSC4TrafficAutomaton_004B1C00* automaton, cISC4NetworkOccupant_004B1C00* occupant);
};

#pragma code_seg(".text$004B1C00")
bool cSC4TrafficNetworkMap_004B1C00::EnterNetwork(cSC4TrafficAutomaton_004B1C00* automaton, cISC4NetworkOccupant_004B1C00* occupant)
{
    bool entered = false;
    if (automaton && occupant) {
        cTrafficTileInfo_004B1C00* tile = GetTileInfoByNetwork_004B1C00(occupant);
        if (tile) {
            std::list<cSC4TrafficAutomaton_004B1C00*>& automata = tile->automata;
            if (std::find(automata.begin(), automata.end(), automaton) == automata.end()) {
                automata.push_front(automaton);
                automaton->AddRef();
                unsigned int type = automaton->GetPathKey();
                int direction = automaton->mTravelDirection;
                unsigned short* count = GetAutomataCount_004B1C00(occupant, direction, type);
                if (*count < 0xffff)
                    ++*count;
                count = vfn_0x58_004B1C00(occupant, (type >> 24) & 0xf);
                if (*count < 0xffff)
                    ++*count;
                entered = true;
            }
        }
    }
    return entered;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
