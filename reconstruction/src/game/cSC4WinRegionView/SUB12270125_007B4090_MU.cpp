// cSC4WinRegionView_007B4090::cSC4WinRegionView_007B4090
#include <vector>
#include "cRZAutoRefCount.h"

class cIGZBuffer
{
public:
	virtual bool QueryInterface(unsigned int riid, void **ppvObj);
	virtual unsigned int AddRef();
	virtual unsigned int Release();
};

class cRegionTile_007B4090;

class cGZWin
{
public:
	cGZWin();   // 0x0099D938
	virtual bool QueryInterface(unsigned int riid, void **ppvObj);
	virtual unsigned int AddRef();
	virtual unsigned int Release();

	char pad_0x04[0xd8 - 0x04];
};

class cISC4TiledScrollingCanvasSource_007B4090
{
public:
	virtual bool QueryInterface(unsigned int riid, void **ppvObj);
	virtual unsigned int AddRef();
	virtual unsigned int Release();
	virtual void RenderTile_007B4090(cIGZBuffer *target, int x, int y);   // +0x0c
};

class cSC4WinRegionView_007B4090 : public cGZWin, public cISC4TiledScrollingCanvasSource_007B4090
{
public:
	cSC4WinRegionView_007B4090();
	virtual bool QueryInterface(unsigned int riid, void **ppvObj);
	virtual unsigned int AddRef();
	virtual unsigned int Release();
	virtual void RenderTile_007B4090(cIGZBuffer *target, int x, int y);

	int region;                               // +0xdc, set later
	cRZAutoRefCount<cIGZBuffer> background;   // +0xe0
	cRegionTile_007B4090 *selectedTile_007B4090;                // +0xe4
	int originX_007B4090, originY_007B4090;                     // +0xe8
	int field_0xf0_007B4090, field_0xf4_007B4090;
	unsigned int tintColor;                   // +0xf8, set later
	unsigned int outlineColor;                // +0xfc, set later
	std::vector<cRegionTile_007B4090 *> tiles;         // +0x100
	cRZAutoRefCount<cIGZBuffer> field_0x10c;  // (the class is not known here)
	bool field_0x110_007B4090, field_0x111_007B4090, field_0x112_007B4090;
	bool showTint_007B4090;                            // +0x113
	bool showNames_007B4090;                           // +0x114
	bool showSelectedName_007B4090;                    // +0x115
	bool field_0x116_007B4090;
	int displayMode_007B4090;                          // +0x118
	std::vector<void *> field_0x11c;          // (the element type is not known here)
};

#pragma code_seg(".text$007B4090")
cSC4WinRegionView_007B4090::cSC4WinRegionView_007B4090()
	: selectedTile_007B4090(0), originX_007B4090(0), originY_007B4090(0), field_0xf0_007B4090(0), field_0xf4_007B4090(0),
	  field_0x110_007B4090(false), field_0x111_007B4090(true), field_0x112_007B4090(false), showTint_007B4090(true), showNames_007B4090(false),
	  showSelectedName_007B4090(false), field_0x116_007B4090(true), displayMode_007B4090(0)
{
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
