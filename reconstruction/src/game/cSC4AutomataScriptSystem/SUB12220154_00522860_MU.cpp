#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

#include <list>
#include <vector>
#include <stdlib.h>
#include "cRZString.h"
// cSC4AutomataScriptSystem_00522860::ImportBehaviorTable (00522860)
struct cIGZLua5Thread_00522860
{
    virtual void vfn_0x00_00522860(); virtual void vfn_0x04_00522860(); virtual void vfn_0x08_00522860(); virtual void vfn_0x0c_00522860();
    virtual void vfn_0x10_00522860(); virtual void vfn_0x14_00522860(); virtual int GetTop_00522860(); virtual void vfn_0x1c_00522860();
    virtual void vfn_0x20_00522860(); virtual void vfn_0x24_00522860(); virtual void vfn_0x28_00522860(); virtual void Pop(int count);
    virtual void vfn_0x30_00522860(); virtual void vfn_0x34_00522860(); virtual bool IsNumber(int index); virtual void vfn_0x3c_00522860();
    virtual void vfn_0x40_00522860(); virtual void vfn_0x44_00522860(); virtual void vfn_0x48_00522860(); virtual void vfn_0x4c_00522860();
    virtual void vfn_0x50_00522860(); virtual void vfn_0x54_00522860(); virtual void vfn_0x58_00522860(); virtual float ToNumber(int index);
    virtual void vfn_0x60_00522860(); virtual void vfn_0x64_00522860(); virtual void vfn_0x68_00522860(); virtual void vfn_0x6c_00522860();
    virtual void vfn_0x70_00522860(); virtual void vfn_0x74_00522860(); virtual void vfn_0x78_00522860(); virtual void vfn_0x7c_00522860();
    virtual void vfn_0x80_00522860(); virtual void vfn_0x84_00522860(); virtual void vfn_0x88_00522860(); virtual void vfn_0x8c_00522860();
    virtual void vfn_0x90_00522860(); virtual void vfn_0x94_00522860(); virtual void vfn_0x98_00522860(); virtual void vfn_0x9c_00522860();
    virtual void vfn_0xa0_00522860(); virtual void vfn_0xa4_00522860(); virtual void vfn_0xa8_00522860(); virtual void vfn_0xac_00522860();
    virtual void vfn_0xb0_00522860(); virtual void vfn_0xb4_00522860(); virtual void vfn_0xb8_00522860(); virtual void vfn_0xbc_00522860();
    virtual void vfn_0xc0_00522860(); virtual void vfn_0xc4_00522860(); virtual void vfn_0xc8_00522860(); virtual void vfn_0xcc_00522860();
    virtual void vfn_0xd0_00522860(); virtual void vfn_0xd4_00522860(); virtual void vfn_0xd8_00522860(); virtual void vfn_0xdc_00522860();
    virtual void vfn_0xe0_00522860(); virtual void vfn_0xe4_00522860(); virtual void vfn_0xe8_00522860(); virtual void vfn_0xec_00522860();
    virtual void vfn_0xf0_00522860(); virtual void vfn_0xf4_00522860(); virtual void vfn_0xf8_00522860(); virtual void vfn_0xfc_00522860();
    virtual void vfn_0x100_00522860(); virtual void vfn_0x104_00522860(); virtual void vfn_0x108_00522860(); virtual void vfn_0x10c_00522860();
    virtual void vfn_0x110_00522860(); virtual void vfn_0x114_00522860(); virtual void vfn_0x118_00522860(); virtual void vfn_0x11c_00522860();
    virtual bool IsTable(int index);
};
template <class T> struct Range
{
    T first, second;
    Range() {}
    Range(T a, T b) : first(a), second(b) {}
};
class SCLuaTableRef_00522860
{
public:
    SCLuaTableRef_00522860(cIGZLua5Thread_00522860 *thread, int index);   // 0x5FB9C0
    bool Begin();                                       // 0x5FB730
    bool Next();                                        // 0x5FB770

    cIGZLua5Thread_00522860 *thread;
    cRZString key;
    int index;
    bool done;
};
bool PushField_00522860(cIGZLua5Thread_00522860 *thread, const char *name, int index);                             // 0x5FB6A0
bool GetNumber_00522860(cIGZLua5Thread_00522860 *thread, const char *name, int &value, int index);                 // 0x5FB550
bool GetNumber_00522860(cIGZLua5Thread_00522860 *thread, const char *name, float &value, int index);               // 0x5FB4E0
bool GetBool_00522860(cIGZLua5Thread_00522860 *thread, const char *name, bool &value, int index);                  // 0x5FB630
bool GetRange_00522860(cIGZLua5Thread_00522860 *thread, const char *name, Range<float> &value, int index);         // 0x5FC330
bool GetRange_00522860(cIGZLua5Thread_00522860 *thread, const char *name, Range<int> &value, int index);           // 0x5FC420
bool GetStrings_00522860(cIGZLua5Thread_00522860 *thread, std::vector<cRZString> &strings, int index);             // 0x5FCE90
bool GetStrings_00522860(cIGZLua5Thread_00522860 *thread, std::list<cRZString> &strings, int index);               // 0x5FCB70
bool GetNumbers_00522860(cIGZLua5Thread_00522860 *thread, std::vector<float> &numbers, int index);                 // 0x5FC100
struct BehaviorState_00522860
{
    BehaviorState_00522860();                      // 0x50BD40
    BehaviorState_00522860(const BehaviorState_00522860 &); // 0x5205D0
    BehaviorState_00522860 &operator=(const BehaviorState_00522860 &); // 0x521470

    int state;
    float radius;
    float percentage;
    int priority;
    std::vector<cRZString> animations;    // +0x10
    std::vector<unsigned> effects;        // +0x1C
    float timeout;                        // +0x28
    bool isFinal;
    Range<float> speedFactor;             // +0x30
    Range<int> speed;                     // +0x38
    float acceleration;                   // +0x40
    bool ignorePaths, ignoreRoads, ignoreTerrain, ignoreAttractors, avoidLots, avoidRoads;
    float pathOffset;                     // +0x4C
    Range<float> walkDelay;               // +0x50
    float turnFirst, turnSecond;          // +0x58
    Range<float> walkStrength;            // +0x60
    Range<float> idleDelay;               // +0x68
    Range<float> idleTime;                // +0x70
    float deceleration;                   // +0x78
};
void SortStates_00522860(BehaviorState_00522860 *first, BehaviorState_00522860 *last); // 0x522800
struct BehaviorTemplate_00522860
{
    char pad_0x00[0x38];
    std::vector<BehaviorState_00522860> states;    // +0x38
};
class cSC4AutomataScriptSystem_00522860
{
public:
    bool ImportBehaviorTable(int index, BehaviorTemplate_00522860 *behavior);

    char pad_0x00[0x18];
    cRZAutoRefCount<cIGZLua5Thread_00522860> mThread;              // +0x18
};
#pragma code_seg(".text$00522860")
bool cSC4AutomataScriptSystem_00522860::ImportBehaviorTable(int index, BehaviorTemplate_00522860 *behavior)
{
    std::vector<BehaviorState_00522860> &states = behavior->states;
    states.clear();
    if (PushField_00522860(mThread, "behavior", index))
    {
        SCLuaTableRef_00522860 table(mThread, -1);
        for (table.Begin(); !table.done; table.Next())
        {
            SCLuaTableRef_00522860 entry(mThread, -1);
            BehaviorState_00522860 item;
            int state;
            GetNumber_00522860(mThread, "state", state, entry.index);
            item.state = state;
            if (PushField_00522860(mThread, "anims", entry.index))
            {
                GetStrings_00522860(mThread, item.animations, -1);
                mThread->Pop(1);
            }
            if (PushField_00522860(mThread, "sfx", entry.index))
            {
                std::list<cRZString> names;
                GetStrings_00522860(mThread, names, -1);
                for (std::list<cRZString>::iterator it = names.begin(); it != names.end(); ++it)
                    item.effects.push_back(strtoul((*it).ToChar(), 0, 16));
                mThread->Pop(1);
            }
            if (!GetNumber_00522860(mThread, "radius", item.radius, entry.index))
                item.radius = 3.402823466e+38f;
            GetNumber_00522860(mThread, "priority", item.priority, entry.index);
            float percentage;
            if (!GetNumber_00522860(mThread, "percentage", percentage, entry.index))
                percentage = 1.0f;
            item.percentage = percentage;
            GetNumber_00522860(mThread, "timeout", item.timeout, entry.index);
            GetBool_00522860(mThread, "final", item.isFinal, entry.index);
            GetBool_00522860(mThread, "ignore_paths", item.ignorePaths, entry.index);
            GetBool_00522860(mThread, "ignore_roads", item.ignoreRoads, entry.index);
            GetBool_00522860(mThread, "ignore_terrain", item.ignoreTerrain, entry.index);
            GetBool_00522860(mThread, "ignore_attractors", item.ignoreAttractors, entry.index);
            GetBool_00522860(mThread, "avoid_lots", item.avoidLots, entry.index);
            GetBool_00522860(mThread, "avoid_roads", item.avoidRoads, entry.index);
            item.speedFactor.first = 1.0f;
            item.speedFactor.second = 1.0f;
            GetRange_00522860(mThread, "kph_multiply", item.speedFactor, entry.index);
            GetRange_00522860(mThread, "kph", item.speed, entry.index);
            GetNumber_00522860(mThread, "acceleration", item.acceleration, entry.index);
            item.pathOffset = 0.0f;
            GetNumber_00522860(mThread, "path_offset", item.pathOffset, entry.index);
            if (PushField_00522860(mThread, "random_walk", entry.index))
            {
                SCLuaTableRef_00522860 walk_00522860(mThread, -1);
                GetRange_00522860(mThread, "delay", item.walkDelay, walk_00522860.index);
                if (PushField_00522860(mThread, "turn", walk_00522860.index))
                {
                    item.turnFirst = 0.0f;
                    item.turnSecond = 0.0f;
                    if (mThread->IsTable(-1))
                    {
                        std::vector<float> turns;
                        GetNumbers_00522860(mThread, turns, -1);
                        if (!turns.empty())
                            item.turnFirst = turns[0];
                        if (turns.size() > 1)
                            item.turnSecond = turns[1];
                    }
                    else if (mThread->IsNumber(-1))
                        item.turnFirst = mThread->ToNumber(-1);
                    mThread->Pop(1);
                }
                GetRange_00522860(mThread, "strength", item.walkStrength, walk_00522860.index);
                GetRange_00522860(mThread, "idle_delay", item.idleDelay, walk_00522860.index);
                GetRange_00522860(mThread, "idle_time", item.idleTime, walk_00522860.index);
                GetNumber_00522860(mThread, "deceleration", item.deceleration, walk_00522860.index);
                GetRange_00522860(mThread, "kph", item.speed, walk_00522860.index);
                GetNumber_00522860(mThread, "acceleration", item.acceleration, walk_00522860.index);
                mThread->Pop(1);
            }
            states.push_back(item);
        }
        mThread->Pop(1);
        SortStates_00522860(behavior->states.begin(), behavior->states.end());
    }
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
