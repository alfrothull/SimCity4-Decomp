#include <vector>
typedef unsigned int uint32_t;

struct cPoint_0062EB80
{
	int x, z;
};

// One row across the network being drawn: the range of its cells in mCells.
struct cSegment_0062EB80
{
	uint32_t first;
	uint32_t last;
	int field_0x08;
};

struct tNetworkCellInfo_0062EB80
{
	char pad_0x00[8];
	uint32_t networks;          // +0x08, one bit per network type
	char pad_0x0c[0xc];
	uint32_t edges[16];         // +0x18, per network type: one byte per cell side
};

extern const uint32_t kCrossableNetworks_0062EB80[];        // 0xaa88b8, one mask per network type (name inferred)

class cSC4NetworkTool_0062EB80
{
public:
	bool IsStraightRow(int row, int networkType);

private:
	tNetworkCellInfo_0062EB80 *GetCellInfo_0062EB80(int cellKey);     // 0x633220

	char pad_0x000[0x54];
	std::vector<cSegment_0062EB80> mSegments;                // +0x054
	std::vector<cPoint_0062EB80> mCells;                     // +0x060
	char pad_0x06c[0x7c - 0x6c];
	uint32_t mOrientation;                          // +0x07c, bit 1: which axis the network follows
};

#pragma code_seg(".text$0062EB80")
// True when every network already lying in the row can be crossed at a right angle.
bool cSC4NetworkTool_0062EB80::IsStraightRow(int row, int networkType)
{
	const cSegment_0062EB80 &segment = mSegments[row];
	for (uint32_t cell = segment.first; cell <= segment.last; ++cell)
	{
		int z = mCells[cell].z;
		int x = mCells[cell].x;
		tNetworkCellInfo_0062EB80 *info = GetCellInfo_0062EB80((z << 16) + x);
		if (info)
		{
			if (info->networks & ~kCrossableNetworks_0062EB80[networkType] & 0x1fff)
				return false;
			uint32_t allowedEdges;
			if (mOrientation & 2)
			{
				allowedEdges = 0x02000200;
				if (segment.last != segment.first)
				{
					if (cell == segment.first)
						allowedEdges = 0x02040200;
					else
						allowedEdges = cell == segment.last ? 0x02000204 : 0x02040204;
				}
			}
			else
			{
				allowedEdges = 0x00020002;
				if (segment.last != segment.first)
				{
					if (cell == segment.first)
						allowedEdges = 0x04020002;
					else
						allowedEdges = cell == segment.last ? 0x00020402 : 0x04020402;
				}
			}
			if (info->edges[networkType] & ~allowedEdges)
				return false;
		}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
