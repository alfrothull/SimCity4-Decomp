//@@block 00747EC0
#include "cRZRandom.h"

struct Brush_00747EC0 { int p0; char on; char pad_u1[3]; float ang; char pad_0xc[0x18]; unsigned int c[5]; char pad_0x38[0x28]; int i60; int i64; float rnd; int i6c; };
struct UVec_00747EC0 { unsigned int* b; unsigned int* e; unsigned int* c; };
char __cdecl FUN_005fd4f0_00747EC0(void* p, unsigned int id, float* out);
char __cdecl FUN_005ffcc0_00747EC0(void* p, unsigned int id, UVec_00747EC0* out);
char __cdecl FUN_005fd480_00747EC0(void* p, unsigned int id, int* out);
extern cRZRandom DAT_00b4bc78_00747EC0;
void __cdecl FUN_0090cf63_00747EC0(void*);
#pragma code_seg(".text$00747EC0")
char __cdecl ReadBrushWholeProperties_00747EC0(void* props, Brush_00747EC0* b)
{
    float* pa = &b->ang;
    if (!FUN_005fd4f0_00747EC0(props, 0x8a020102, pa))
    {
        *pa = 0.5f;
    }
    int on = b->ang != 0.0f;
    b->ang = b->ang * 0.017453292f;
    b->on = on;
    if (b->on)
    {
        b->rnd = (float)DAT_00b4bc78_00747EC0.RandomDoubleRangeUniform(0.0, 6.2831855f);
    }
    else
    {
        *(int*)&b->rnd = 0;
    }
    b->i6c = 0;
    UVec_00747EC0 v;
    v.b = 0;
    v.e = 0;
    v.c = 0;
    if (FUN_005ffcc0_00747EC0(props, 0x8a020101, &v))
    {
        b->c[0] = v.b[0];
        b->c[1] = v.b[1];
        b->c[2] = v.b[2];
        b->c[3] = v.b[3];
        b->c[4] = v.b[4];
    }
    else
    {
        b->c[0] = 0;
        b->c[1] = 0;
        b->c[2] = 0;
        b->c[3] = 0;
        b->c[4] = 0;
    }
    if (!FUN_005fd480_00747EC0(props, 0x8a020103, &b->i60))
    {
        b->i60 = 0;
    }
    if (!FUN_005fd480_00747EC0(props, 0x8a020104, &b->i64))
    {
        b->i64 = 0;
    }
    if (v.b)
    {
        FUN_0090cf63_00747EC0(v.b);
    }
    return 1;
}
#pragma code_seg()


