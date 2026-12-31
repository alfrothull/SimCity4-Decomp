#include "cGZPersistResourceKey.h"
#include "cIGZPersistDBSegment.h"
#pragma code_seg(".text$005DBFA0")
void FUN_005dbfa0_005DBFA0(cIGZPersistDBSegment *db)
{
    unsigned version = 0x41;
    cGZPersistResourceKey key(0xea3ff4f5, 0xea3ff506, 0xea3ff4f5);
    db->WriteRecord(key, &version, sizeof(version));
}
#pragma code_seg()
// submitted: wave4-b; model claude-opus-5-5
