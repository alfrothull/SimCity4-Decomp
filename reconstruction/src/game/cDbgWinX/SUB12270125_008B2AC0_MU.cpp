#include <list>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
struct cWinInterface0_008B2AC0 { virtual void a0_008B2AC0() = 0; };
struct cWinInterface1_008B2AC0 { virtual void b0_008B2AC0() = 0; };
struct cWindowBase_008B2AC0 : cWinInterface0_008B2AC0          // size 0x128, constructor 0x0099B6A5
{
	char pad_0x4[0xd8 - 0x4];
};
struct cScriptWindowBase_008B2AC0 : cWindowBase_008B2AC0, cWinInterface1_008B2AC0
{
	char pad_0xdc[0x128 - 0xdc];
	cScriptWindowBase_008B2AC0();                     // 0x0099B6A5
	virtual void a0_008B2AC0();
	virtual void b0_008B2AC0();
};
struct cIListener_008B2AC0                            // vtable 0x00A81174
{
	virtual void c0_008B2AC0() = 0;
	virtual void c1_008B2AC0() = 0;
	virtual void c2_008B2AC0() = 0;
	virtual void c3_008B2AC0() = 0;
};
struct sBreakpoint_008B2AC0 { int field[0x44 / 4]; };
struct cDebugWindow_008B2AC0 : cScriptWindowBase_008B2AC0, cIListener_008B2AC0
{
	cRZAutoRefCount<cIGZUnknown> manager;                           // +0x12c
	cRZAutoRefCount<cIGZUnknown> source;
	cRZAutoRefCount<cIGZUnknown> listBox;
	int level;                               // +0x138
	cRZAutoRefCount<cIGZUnknown> field_0x13c;
	cRZAutoRefCount<cIGZUnknown> field_0x140;
	cRZAutoRefCount<cIGZUnknown> field_0x144;
	cRZAutoRefCount<cIGZUnknown> field_0x148;
	int field_0x14c;
	std::list<sBreakpoint_008B2AC0> breakpoints;      // +0x150
	int field_0x154_008B2AC0;
	int field_0x158_008B2AC0;
	int field_0x15c;
	bool field_0x160_008B2AC0;
	bool field_0x161_008B2AC0;
	int field_0x164_008B2AC0;
	cDebugWindow_008B2AC0();
	virtual void a0_008B2AC0();
	virtual void b0_008B2AC0();
	virtual void c0_008B2AC0();
	virtual void c1_008B2AC0();
	virtual void c2_008B2AC0();
	virtual void c3_008B2AC0();
};
#pragma code_seg(".text$008B2AC0")
cDebugWindow_008B2AC0::cDebugWindow_008B2AC0()
	: level(-1),
	  field_0x154_008B2AC0(0), field_0x158_008B2AC0(-1), field_0x160_008B2AC0(true), field_0x161_008B2AC0(false), field_0x164_008B2AC0(0)
{
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
