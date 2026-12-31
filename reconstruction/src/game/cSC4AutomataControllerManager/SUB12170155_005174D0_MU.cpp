#include <hash_map>
#include <list>
#include "cS3DVector3.h"
#include "cIGZOStream.h"

bool __cdecl WriteGZSerializable_005174D0(cIGZOStream &stream, cIGZUnknown *object);
cIGZOStream &__cdecl operator<<(cIGZOStream &stream, const cS3DVector3 &value);
cIGZOStream &__cdecl operator<<(cIGZOStream &stream, bool value);

class cISC4Automaton_005174D0
{
public:
    virtual void vfn_0x00_005174D0(); virtual void vfn_0x04_005174D0(); virtual void vfn_0x08_005174D0(); virtual void vfn_0x0c_005174D0();
    virtual void vfn_0x10_005174D0(); virtual void vfn_0x14_005174D0(); virtual void vfn_0x18_005174D0(); virtual void vfn_0x1c_005174D0();
    virtual void vfn_0x20_005174D0(); virtual void vfn_0x24_005174D0(); virtual void vfn_0x28_005174D0(); virtual void vfn_0x2c_005174D0();
    virtual bool GetFlag(unsigned flag);                // +0x30
};

typedef std::list<cISC4Automaton_005174D0 *> AutomatonList_005174D0;

struct sControllerInfo_005174D0
{
    AutomatonList_005174D0 automata;
    int pad_0x04;
    cS3DVector3 minPos;         // +0x08
    cS3DVector3 maxPos;         // +0x14
    bool active;                // +0x20
};

typedef std::hash_map<unsigned long, AutomatonList_005174D0> AutomatonMap_005174D0;
typedef std::hash_map<unsigned long, sControllerInfo_005174D0> ControllerMap_005174D0;

enum { kAutomatonFlagTransient = 8 };

class cSC4AutomataControllerManager_005174D0
{
public:
    int Write(cIGZOStream &stream);

    char pad_0x00[0xc];
    cIGZUnknown *simulator;     // +0x0c
    char pad_0x10[0x18];
    float rate0;                // +0x28
    short count0;      // +0x2c
    float rate1;                // +0x30
    short count1;      // +0x34
    char pad_0x36[0x16];
    AutomatonMap_005174D0 automataByKey; // +0x4c
    ControllerMap_005174D0 controllers;  // +0x60
};

#pragma code_seg(".text$005174D0")

int cSC4AutomataControllerManager_005174D0::Write(cIGZOStream &stream)
{
    stream.SetUint16(1);
    WriteGZSerializable_005174D0(stream, simulator);
    stream.SetFloat32(rate0);
    stream.SetSint16(count0);
    stream.SetFloat32(rate1);
    stream.SetSint16(count1);

    unsigned long count = 0;
    AutomatonMap_005174D0::iterator it;
    for (it = automataByKey.begin(); it != automataByKey.end(); ++it)
    {
        AutomatonList_005174D0 &list = (*it).second;
        AutomatonList_005174D0::iterator li;
        for (li = list.begin(); li != list.end(); ++li)
        {
            if (!(*li)->GetFlag(kAutomatonFlagTransient))
                break;
        }
        if (li != list.end())
            ++count;
    }
    stream.SetUint32(count);

    for (it = automataByKey.begin(); it != automataByKey.end(); ++it)
    {
        unsigned long key = (*it).first;
        AutomatonList_005174D0 &list = (*it).second;
        count = 0;
        AutomatonList_005174D0::iterator li;
        for (li = list.begin(); li != list.end(); ++li)
        {
            if (!(*li)->GetFlag(kAutomatonFlagTransient))
                ++count;
        }
        if (count > 0)
        {
            WriteGZSerializable_005174D0(stream, reinterpret_cast<cIGZUnknown *>(key));
            stream.SetUint32(count);
            for (li = list.begin(); li != list.end(); ++li)
            {
                cISC4Automaton_005174D0 *automaton = *li;
                if (!automaton->GetFlag(kAutomatonFlagTransient))
                    WriteGZSerializable_005174D0(stream, reinterpret_cast<cIGZUnknown *>(automaton));
            }
        }
    }

    stream.SetUint32(controllers.size());
    ControllerMap_005174D0::iterator cit;
    for (cit = controllers.begin(); cit != controllers.end(); ++cit)
    {
        WriteGZSerializable_005174D0(stream, reinterpret_cast<cIGZUnknown *>((*cit).first));
        sControllerInfo_005174D0 &info = (*cit).second;
        stream.SetUint32(info.automata.size());
        for (AutomatonList_005174D0::iterator li = info.automata.begin(); li != info.automata.end(); ++li)
            WriteGZSerializable_005174D0(stream, reinterpret_cast<cIGZUnknown *>(*li));
        stream << info.minPos;
        stream << info.maxPos;
        stream << info.active;
    }

    return !stream.GetError();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
