#include <string.h>
#include <string>
#include <list>
#include "cRZString.h"
#include "cIGZWinGrid.h"

#include <new>
#include "cRZAutoRefCount.h"

struct lua_State_008B4980;
// activation record of the script language; field order from the reads at 0x8B3C7B..0x8B3D71 (name +4,
// source +0x10, current line +0x14, line of definition +0x1c)
struct lua_Debug_008B4980
{
	int event;
	const char *name;
	const char *namewhat;
	const char *what;
	const char *source;
	int currentline;
	int nups;
	int linedefined;
	char pad_0x20[0x40];
};
extern "C"
{
int lua_getstack_008B4980(lua_State_008B4980 *L, int level, lua_Debug_008B4980 *ar);
int lua_getinfo_008B4980(lua_State_008B4980 *L, const char *what, lua_Debug_008B4980 *ar);
}

// One line of the debugger's call stack (0x30 bytes). Both constructors are defined in the class: the original
// moves a load of the frame's string across the store that links the list node, so it knew that the frame's
// address does not escape.
struct Obj21_008B4980
{
	cRZString source;      // +0x00
	int currentLine;       // +0x14
	cRZString name;        // +0x18
	int definitionLine;    // +0x2c
	Obj21_008B4980() : currentLine(-1), definitionLine(-1) {}   // 0x8B0590
	// implicit copy constructor: 0x8B18F0
};

struct cIGZLuaThread_008B4980
{
	virtual void vfn_0x00_008B4980() = 0;
	virtual void vfn_0x04_008B4980() = 0;
	virtual void vfn_0x08_008B4980() = 0;
	virtual void vfn_0x0c_008B4980() = 0;
	virtual lua_State_008B4980 *GetState() = 0;   // +0x10
};

// member of the call stack window at +0x138; reads the frames of a script thread
class cLuaCallStackReader_008B4980
{
public:
	// 0x8B3C00, the matched body: the original keeps the list head in a register across this call, so it saw the body
	bool GetCallStack(cIGZLuaThread_008B4980 *thread, std::list<Obj21_008B4980> &frames)
	{
		bool found = false;
		lua_State_008B4980 *L = thread->GetState();
		frames.clear();
		int level = 0;
		int valid;
		do
		{
			lua_Debug_008B4980 record;
			valid = lua_getstack_008B4980(L, level, &record);
			if (valid)
			{
				lua_getinfo_008B4980(L, "nSl", &record);
				Obj21_008B4980 frame;
				frame.source = record.source;
				frame.currentLine = record.currentline;
				frame.name = record.name;
				frame.definitionLine = record.linedefined;
				frames.push_back(frame);
				found = true;
			}
			++level;
		} while (valid);
		return found;
	}
};

// the debugger window that owns the views
class cGZWinLuaDebugger_008B4980
{
public:
	char pad_0x00[0x164];
	int currentLevel;   // +0x164, the selected line of the call stack
};

void RZStringSprintf_008B4980(cRZString *text, const char *format, ...);   // 0x90F574
void GetScriptDisplayName_008B4980(cRZString *name);                       // 0x8B28B0

class cGZWinLuaScriptViewCallStack_008B4980
{
public:
	virtual void vfn_0x00_008B4980();
	virtual void vfn_0x04_008B4980();
	virtual void vfn_0x08_008B4980();
	virtual void vfn_0x0c_008B4980();
	virtual void vfn_0x10_008B4980();
	virtual void vfn_0x14_008B4980();
	virtual void vfn_0x18_008B4980();
	virtual void vfn_0x1c_008B4980();
	virtual void vfn_0x20_008B4980();
	virtual void vfn_0x24_008B4980();
	virtual void vfn_0x28_008B4980();
	virtual void vfn_0x2c_008B4980();
	virtual void vfn_0x30_008B4980();
	virtual void vfn_0x34_008B4980();
	virtual void vfn_0x38_008B4980();
	virtual void vfn_0x3c_008B4980();
	virtual void vfn_0x40_008B4980();
	virtual void vfn_0x44_008B4980();
	virtual void vfn_0x48_008B4980();
	virtual void vfn_0x4c_008B4980();
	virtual void vfn_0x50_008B4980();
	virtual void vfn_0x54_008B4980();
	virtual void vfn_0x58_008B4980();
	virtual void vfn_0x5c_008B4980();
	virtual void vfn_0x60_008B4980();
	virtual void vfn_0x64_008B4980();
	virtual void vfn_0x68_008B4980();
	virtual void vfn_0x6c_008B4980();
	virtual void vfn_0x70_008B4980();
	virtual void vfn_0x74_008B4980();
	virtual void vfn_0x78_008B4980();
	virtual void vfn_0x7c_008B4980();
	virtual void vfn_0x80_008B4980();
	virtual void vfn_0x84_008B4980();
	virtual void vfn_0x88_008B4980();
	virtual void vfn_0x8c_008B4980();
	virtual void vfn_0x90_008B4980();
	virtual void vfn_0x94_008B4980();
	virtual void vfn_0x98_008B4980();
	virtual void vfn_0x9c_008B4980();
	virtual void vfn_0xa0_008B4980();
	virtual void vfn_0xa4_008B4980();
	virtual void vfn_0xa8_008B4980();
	virtual void vfn_0xac_008B4980();
	virtual void vfn_0xb0_008B4980();
	virtual void vfn_0xb4_008B4980();
	virtual void vfn_0xb8_008B4980();
	virtual void vfn_0xbc_008B4980();
	virtual void vfn_0xc0_008B4980();
	virtual void vfn_0xc4_008B4980();
	virtual void vfn_0xc8_008B4980();
	virtual void vfn_0xcc_008B4980();
	virtual void vfn_0xd0_008B4980();
	virtual void vfn_0xd4_008B4980();
	virtual void vfn_0xd8_008B4980();
	virtual void vfn_0xdc_008B4980();
	virtual void vfn_0xe0_008B4980();
	virtual void vfn_0xe4_008B4980();
	virtual void vfn_0xe8_008B4980();
	virtual void vfn_0xec_008B4980();
	virtual void vfn_0xf0_008B4980();
	virtual void vfn_0xf4_008B4980();
	virtual void vfn_0xf8_008B4980();
	virtual void vfn_0xfc_008B4980();
	virtual void vfn_0x100_008B4980();
	virtual void vfn_0x104_008B4980();
	virtual void vfn_0x108_008B4980();
	virtual void vfn_0x10c_008B4980();
	virtual void vfn_0x110_008B4980();
	virtual void vfn_0x114_008B4980();
	virtual void vfn_0x118_008B4980();
	virtual void vfn_0x11c_008B4980();
	virtual void vfn_0x120_008B4980();
	virtual void vfn_0x124_008B4980();
	virtual void vfn_0x128_008B4980();
	virtual void vfn_0x12c_008B4980();
	virtual void vfn_0x130_008B4980();
	virtual void vfn_0x134_008B4980();
	virtual void vfn_0x138_008B4980();
	virtual void vfn_0x13c_008B4980();
	virtual void vfn_0x140_008B4980();
	virtual void vfn_0x144_008B4980();
	virtual void vfn_0x148_008B4980();
	virtual void vfn_0x14c_008B4980();
	virtual void vfn_0x150_008B4980();
	virtual void vfn_0x154_008B4980();
	virtual void vfn_0x158_008B4980();
	virtual void vfn_0x15c_008B4980();
	virtual void vfn_0x160_008B4980();
	virtual void vfn_0x164_008B4980();
	virtual void vfn_0x168_008B4980();
	virtual void vfn_0x16c_008B4980();
	virtual void vfn_0x170_008B4980();
	virtual void vfn_0x174_008B4980();
	virtual void vfn_0x178_008B4980();
	virtual void vfn_0x17c_008B4980();
	virtual void vfn_0x180_008B4980();
	virtual void vfn_0x184_008B4980();
	virtual void vfn_0x188_008B4980();
	virtual void vfn_0x18c_008B4980();
	virtual void vfn_0x190_008B4980();
	virtual void vfn_0x194_008B4980();
	virtual void vfn_0x198_008B4980();
	virtual void vfn_0x19c_008B4980();
	virtual void vfn_0x1a0_008B4980();
	virtual void vfn_0x1a4_008B4980();
	virtual void vfn_0x1a8_008B4980();
	virtual void vfn_0x1ac_008B4980();
	virtual uint32_t MakeFillColor_008B4980(int red, int green, int blue);   // 0x1b0
	virtual void vfn_0x1b4_008B4980();
	virtual void vfn_0x1b8_008B4980();
	virtual void vfn_0x1bc_008B4980();
	virtual void vfn_0x1c0_008B4980();
	virtual void vfn_0x1c4_008B4980();
	virtual void vfn_0x1c8_008B4980();
	virtual void vfn_0x1cc_008B4980();
	virtual void vfn_0x1d0_008B4980();
	virtual void vfn_0x1d4_008B4980();
	virtual void vfn_0x1d8_008B4980();
	virtual void vfn_0x1dc_008B4980();
	virtual void vfn_0x1e0_008B4980();
	virtual void vfn_0x1e4_008B4980();
	virtual void vfn_0x1e8_008B4980();
	virtual void vfn_0x1ec_008B4980();
	virtual void vfn_0x1f0_008B4980();
	virtual void vfn_0x1f4_008B4980();
	virtual void vfn_0x1f8_008B4980();
	virtual void vfn_0x1fc_008B4980();
	virtual void vfn_0x200_008B4980();
	virtual void vfn_0x204_008B4980();
	virtual void vfn_0x208_008B4980();
	virtual void vfn_0x20c_008B4980();
	virtual void vfn_0x210_008B4980();
	virtual void vfn_0x214_008B4980();
	virtual void vfn_0x218_008B4980();
	virtual void vfn_0x21c_008B4980();
	virtual void vfn_0x220_008B4980();
	virtual void vfn_0x224_008B4980();
	virtual void vfn_0x228_008B4980();
	virtual void vfn_0x22c_008B4980();
	virtual void vfn_0x230_008B4980();
	virtual void vfn_0x234_008B4980();
	virtual void vfn_0x238_008B4980();
	virtual void vfn_0x23c_008B4980();
	virtual void vfn_0x240_008B4980();
	virtual void vfn_0x244_008B4980();
	virtual void vfn_0x248_008B4980();
	virtual void vfn_0x24c_008B4980();
	virtual void vfn_0x250_008B4980();
	virtual void vfn_0x254_008B4980();
	virtual void vfn_0x258_008B4980();
	virtual void vfn_0x25c_008B4980();
	virtual void vfn_0x260_008B4980();
	virtual void vfn_0x264_008B4980();
	virtual void vfn_0x268_008B4980();
	virtual void RefreshView();   // 0x26c
private:
	char pad_0x04[0x128];
	cGZWinLuaDebugger_008B4980 *debugger;   // +0x12c
	cRZAutoRefCount<cIGZLuaThread_008B4980> thread;         // +0x130
	cRZAutoRefCount<cIGZWinGrid> grid;             // +0x134
	cLuaCallStackReader_008B4980 reader;    // +0x138
};

#pragma code_seg(".text$008B4980")
// Fills the call stack grid with one line per frame and marks the selected one.
void cGZWinLuaScriptViewCallStack_008B4980::RefreshView()
{
	if (!grid)
		return;
	std::list<Obj21_008B4980> frames;
	if (reader.GetCallStack(thread, frames))
	{
		int selected = debugger ? debugger->currentLevel : 0;
		int row = 0;
		for (std::list<Obj21_008B4980>::iterator it = frames.begin(); it != frames.end(); ++it, ++row)
		{
			const Obj21_008B4980 &frame = *it;   // (the original keeps this address, node + 8, in ebx)
			cRZString text;
			cRZString source(frame.source);
			GetScriptDisplayName_008B4980(&source);
			// (the binary compares the text that is still empty here, not the source name)
			if (frame.currentLine >= 0 && !(text == "<internal>"))
				RZStringSprintf_008B4980(&text, "[%s, line %d] %s()", source.c_str(), frame.currentLine, frame.name.c_str());
			else
				RZStringSprintf_008B4980(&text, "[%s] %s()", source.c_str(), frame.name.c_str());
			grid->SetCellTextValue(0, row, text.c_str(), text.size(), true, 0);
			// the colour is a value of its own: the binary loads the grid only after the colour call
			if (row == selected)
			{
				uint32_t color = MakeFillColor_008B4980(0, 0x88, 0xff);
				grid->SetCellColors(0, row, true, color);
			}
			else
			{
				uint32_t color = MakeFillColor_008B4980(0xff, 0xff, 0xff);
				grid->SetCellColors(0, row, true, color);
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
