#include "cIGZIStream.h"

bool __cdecl ReadClassObject_005D9730_00505E50(cIGZIStream& s, unsigned int iid, unsigned int& out, int flags);
bool __cdecl ReadVector_005D9FA0_00505E50(cIGZIStream& s, void* v);

struct cSC4StateRecord_00505E50 {
    void* vtable;
    int pad_0x4;
    unsigned int mObject;               // 0x08
    unsigned int mID;                   // 0x0c
    float mValue;                       // 0x10
    int mVector;                        // 0x14
    unsigned int mFlags;                // 0x18
    unsigned int mType;                 // 0x1c
    unsigned int mExtra;                // 0x20
    int mRuntime;                       // 0x24

    bool Read(cIGZIStream& s);
};

#pragma code_seg(".text$00505E50")
bool cSC4StateRecord_00505E50::Read(cIGZIStream& s)
{
    unsigned short version;
    s.GetUint16(version);
    if (version > 3)
        return false;
    unsigned int object = 0;
    ReadClassObject_005D9730_00505E50(s, 0x6a1857f8, object, 0);
    mObject = object;
    s.GetUint32(mID);
    s.GetFloat32(mValue);
    ReadVector_005D9FA0_00505E50(s, &mVector);
    s.GetUint32(mFlags);
    s.GetUint32(mType);
    if (version >= 3)
        s.GetUint32(mExtra);
    mRuntime = 0;
    return !s.GetError();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
