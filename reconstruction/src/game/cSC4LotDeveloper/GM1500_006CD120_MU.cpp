//@@block 006CD120
#include <deque>
#include "cIGZIStream.h"
struct Occ_6CD120_006CD120;
bool __cdecl SC4ReadGZSerializable_6CD120_006CD120(cIGZIStream *s, unsigned long clsid, void *out, int flag);
cIGZIStream *__cdecl ReadBool_6CD120_006CD120(cIGZIStream *s, bool *b);
struct Sim_6CD120_006CD120 {
    bool Read(cIGZIStream *s);
    char pad_0xad0[0x38];
    int a;
    float b;
    float c;
    char pad_0x44[0x5c - 0x44];
    std::deque<Occ_6CD120_006CD120 *> occ;
    std::deque<Occ_6CD120_006CD120 *>::iterator cursor;
    unsigned int flag;
    char pad_0xad98[4];
    int count;
    bool active;
};
#pragma code_seg(".text$006CD120")
bool Sim_6CD120_006CD120::Read(cIGZIStream *s)
{
    unsigned short version;
    s->GetUint16(version);
    if (version != 1)
        return false;
    s->GetSint32(a);
    s->GetFloat32(b);
    s->GetFloat32(c);
    uint32_t n;
    s->GetUint32(n);
    {
        Occ_6CD120_006CD120 *none = 0;
        occ.assign(n, none);
    }
    std::deque<Occ_6CD120_006CD120 *>::iterator it = occ.begin();
    std::deque<Occ_6CD120_006CD120 *>::iterator end = occ.end();
    for (; it != end; ++it)
        SC4ReadGZSerializable_6CD120_006CD120(s, 0x87dda3a9, &*it, 0);
    {
    uint32_t pos;
    s->GetUint32(pos);
    it = occ.begin();
    it += pos;
    cursor = it;
    }
    {
    unsigned char f;
    s->GetUint8(f);
    flag = f;
    }
    ReadBool_6CD120_006CD120(s, &active);
    count = 0;
    return !s->GetError();
}
#pragma code_seg()


