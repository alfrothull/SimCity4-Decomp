#include <list>
#include <string>
#include "cRZString.h"
#include "cISC4App.h"
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }
//@@block 004DF0A0
extern cISC4App* DAT_00b43c94_004F2B70;
struct tSoundEntry_004F2B70 {
    int enabled;          // +0x00
    unsigned instance;    // +0x04
    char pad_0x8[0xc];
    unsigned group;       // +0x14
    char pad_0x18[4];
    cRZString path;       // +0x1c
};
extern tSoundEntry_004F2B70 DAT_00b21a88_004F2B70;
extern tSoundEntry_004F2B70 DAT_00b21ab8_004F2B70;
extern cRZString DAT_00b21a48_004F2B70;
extern cRZString DAT_00b21a5c_004F2B70;
extern cRZString DAT_00b21a70_004F2B70;
void StaticInit887_004F2B70();
#pragma code_seg(".text$004F2B70")
void StaticInit887_004F2B70()
{
    cRZString dir;
    DAT_00b43c94_004F2B70->GetDataDirectory(dir, -1);
    DAT_00b21ab8_004F2B70.enabled = 1;
    DAT_00b21ab8_004F2B70.group = 0x2a5e5855;
    DAT_00b21ab8_004F2B70.instance = 0x2a5fc8dd;
    DAT_00b21ab8_004F2B70.path = dir + DAT_00b21a48_004F2B70 + DAT_00b21a70_004F2B70;
    DAT_00b21a88_004F2B70.enabled = 0;
    DAT_00b21a88_004F2B70.group = 0x2a5e5854;
    DAT_00b21a88_004F2B70.instance = 0xaa5fc8d5;
    DAT_00b21a88_004F2B70.path = dir + DAT_00b21a48_004F2B70 + DAT_00b21a5c_004F2B70;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
