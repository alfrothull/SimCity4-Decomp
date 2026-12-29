#include <vector>

typedef unsigned int uint32_t;

extern uint32_t DAT_00aa835c[];                      // flag bits of each of the 13 networks

struct tCellInfo
{
	char pad_0x00[0x18];
	uint32_t edgeFlags[13];                          // +0x18, by network
};

class cSC4NetworkTool
{
public:
	tCellInfo *GetCell(uint32_t cellKey);            // 0x00633220
};

// flags of the four edges of a cell
struct tEdgeFlags
{
	uint32_t bits;

	tEdgeFlags() : bits(0) {}
	tEdgeFlags &operator=(uint32_t newBits) { bits = newBits; return *this; }
};

struct tPatternBase
{
	tEdgeFlags edgeFlags;                            // +0x04 in tCellPattern
	std::vector<uint32_t> matches;                   // +0x08
};

struct tCellPattern : tPatternBase                   // vtable 0x00AA8700, class as in 0x006340D0
{
	tCellPattern(int cellX, int cellZ, cSC4NetworkTool *owner, int type, bool anyNetwork);
	virtual void vfn_0x00();

	int x, z;                                        // +0x14
	cSC4NetworkTool *tool;                           // +0x1c
	int network;                                     // +0x20
	uint32_t mask;                                   // +0x24, flags of the other networks
};

// Pattern of the network edges in one cell. The mask stays empty when any network will do.
#pragma code_seg(".text$00627080")
tCellPattern::tCellPattern(int cellX, int cellZ, cSC4NetworkTool *owner, int type, bool anyNetwork)
	: x(cellX), z(cellZ), tool(owner), network(type), mask(anyNetwork ? 0 : DAT_00aa835c[type] ^ 0x1fff)
{
	edgeFlags = 0;
	tCellInfo *cell = tool->GetCell(cellX + (cellZ << 16));
	if (cell)
		edgeFlags = cell->edgeFlags[network];
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
