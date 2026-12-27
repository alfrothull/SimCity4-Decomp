#include <vector>
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct cSC4Point_00628BD0
{
	cSC4Point_00628BD0() {}
	cSC4Point_00628BD0(const cSC4Point_00628BD0 &o) : x(o.x), y(o.y) {}
	int x, y;
};
struct sCellRange_00628BD0 { uint32_t first, last; int field_0x08; };       // a stretch of the dragged cells
struct sNetworkTypeInfo_00628BD0                                            // 0x114 bytes each, table at 0xB452C8
{
	char pad_0x00[0x1c];
	int width;                                                 // +0x1c
	int length;                                                // +0x20
	char pad_0x24[0xd8];
	uint32_t crossableNetworks;                                // +0xfc
	char pad_0x100[0x14];
};
class cSC4TileEdges_00628BD0 { public: uint8_t GetEdgeCondition(int side); uint32_t edges; };   // 0x00620DE0
class cSC4NetworkTileInfo_00628BD0
{
public:
	char pad_0x00[8];
	uint32_t networkFlags;                                     // +0x08
	char pad_0x0c[0xc];
	cSC4TileEdges_00628BD0 networkEdges[13];                            // +0x18
	cSC4TileEdges_00628BD0 combinedEdges;                               // +0x4c
};
struct sNeighborConnection_00628BD0
{
	int cell;                                                  // z << 16 | x
	uint32_t edgeMask;
	int outsideX, outsideZ;
	int connectionType;
	bool isSecondary;
};
class cISC4NeighborsSimulator_00628BD0
{
public:
	virtual void vfn_0x00_00628BD0(); virtual void vfn_0x04_00628BD0(); virtual void vfn_0x08_00628BD0(); virtual void vfn_0x0c_00628BD0(); virtual void vfn_0x10_00628BD0(); virtual void vfn_0x14_00628BD0(); virtual void vfn_0x18_00628BD0(); virtual void vfn_0x1c_00628BD0(); virtual void vfn_0x20_00628BD0(); virtual void vfn_0x24_00628BD0(); virtual void vfn_0x28_00628BD0();
	virtual int FindConnection(int connectionType, int x, int z);   // +0x2c
	virtual int FindCityOnOtherSideOfConnection(int x, int z);                 // +0x30
};
class cIGZLanguageUtility_00628BD0 { public: virtual void vfn_0x00_00628BD0(); virtual void vfn_0x04_00628BD0(); virtual void vfn_0x08_00628BD0(); virtual void vfn_0x0c_00628BD0(); virtual void vfn_0x10_00628BD0(); virtual void vfn_0x14_00628BD0(); virtual void vfn_0x18_00628BD0(); virtual void vfn_0x1c_00628BD0(); virtual void vfn_0x20_00628BD0(); virtual void vfn_0x24_00628BD0(); virtual void vfn_0x28_00628BD0(); virtual void vfn_0x2c_00628BD0(); virtual void vfn_0x30_00628BD0(); virtual void vfn_0x34_00628BD0(); virtual void vfn_0x38_00628BD0(); virtual void vfn_0x3c_00628BD0(); virtual void vfn_0x40_00628BD0(); virtual void vfn_0x44_00628BD0(); virtual void vfn_0x48_00628BD0(); virtual void vfn_0x4c_00628BD0(); virtual void vfn_0x50_00628BD0(); virtual void vfn_0x54_00628BD0(); virtual void vfn_0x58_00628BD0(); virtual void vfn_0x5c_00628BD0(); virtual void vfn_0x60_00628BD0(); virtual bool GetLanguageRoadDrivingSide(); };   // +0x64
class cIGZLanguageManager_00628BD0 { public: virtual void vfn_0x00_00628BD0(); virtual void vfn_0x04_00628BD0(); virtual void vfn_0x08_00628BD0(); virtual void vfn_0x0c_00628BD0(); virtual void vfn_0x10_00628BD0(); virtual void vfn_0x14_00628BD0(); virtual void vfn_0x18_00628BD0(); virtual void vfn_0x1c_00628BD0(); virtual void vfn_0x20_00628BD0(); virtual void vfn_0x24_00628BD0(); virtual void vfn_0x28_00628BD0(); virtual void vfn_0x2c_00628BD0(); virtual void vfn_0x30_00628BD0(); virtual void vfn_0x34_00628BD0(); virtual void vfn_0x38_00628BD0(); virtual void vfn_0x3c_00628BD0(); virtual void vfn_0x40_00628BD0(); virtual void vfn_0x44_00628BD0(); virtual void vfn_0x48_00628BD0(); virtual void vfn_0x4c_00628BD0(); virtual void vfn_0x50_00628BD0(); virtual void vfn_0x54_00628BD0(); virtual void vfn_0x58_00628BD0(); virtual void vfn_0x5c_00628BD0(); virtual void vfn_0x60_00628BD0(); virtual void vfn_0x64_00628BD0(); virtual void vfn_0x68_00628BD0(); virtual void vfn_0x6c_00628BD0(); virtual void vfn_0x70_00628BD0(); virtual void vfn_0x74_00628BD0(); virtual void vfn_0x78_00628BD0(); virtual void vfn_0x7c_00628BD0(); virtual void vfn_0x80_00628BD0(); virtual void vfn_0x84_00628BD0(); virtual void vfn_0x88_00628BD0(); virtual void vfn_0x8c_00628BD0(); virtual void vfn_0x90_00628BD0(); virtual void vfn_0x94_00628BD0(); virtual cIGZLanguageUtility_00628BD0 *GetLanguageUtility(int); };   // +0x98
class cLanguageManagerPtr_00628BD0                                                  // lock holder
{
public:
	cLanguageManagerPtr_00628BD0();                                             // 0x00610800
	~cLanguageManagerPtr_00628BD0();                                            // 0x00610830
	operator cIGZLanguageManager_00628BD0 *() const { return object; }
	cIGZLanguageManager_00628BD0 *object;
};
extern cISC4NeighborsSimulator_00628BD0 *gNeighborsSimulator_00628BD0;                           // 0xB43D8C
extern sNetworkTypeInfo_00628BD0 gNetworkTypes_00628BD0[];                           // 0xB452C8
extern const int kSideOffsetX_00628BD0[4];                                  // 0xAA8390
extern const int kSideOffsetZ_00628BD0[4];                                  // 0xAA83A0
extern const uint32_t kNetworkFlags_00628BD0[13];                           // 0xAA835C
extern const int kNetworkRank_00628BD0[13];                                 // 0xAA83B0
extern const int kNeighborConnectionTypes_00628BD0[13];                     // 0xAA84C4

class cSC4NetworkTool_00628BD0
{
public:
	virtual void vfn_0x00_00628BD0(); virtual void vfn_0x04_00628BD0(); virtual void vfn_0x08_00628BD0(); virtual void vfn_0x0c_00628BD0(); virtual void vfn_0x10_00628BD0(); virtual void vfn_0x14_00628BD0(); virtual void vfn_0x18_00628BD0(); virtual void vfn_0x1c_00628BD0(); virtual void vfn_0x20_00628BD0(); virtual void vfn_0x24_00628BD0(); virtual void vfn_0x28_00628BD0(); virtual void vfn_0x2c_00628BD0(); virtual void vfn_0x30_00628BD0(); virtual void vfn_0x34_00628BD0(); virtual void vfn_0x38_00628BD0(); virtual void vfn_0x3c_00628BD0(); virtual void vfn_0x40_00628BD0(); virtual void vfn_0x44_00628BD0();
	virtual void DrawNetworkLine_00628BD0(cSC4Point_00628BD0 &from, cSC4Point_00628BD0 &to, int flags, int networkType);   // +0x48
	char pad_0x04[0x50];
	std::vector<sCellRange_00628BD0> ranges;                            // +0x54
	std::vector<cSC4Point_00628BD0> cells;                              // +0x60
	char pad_0x6c[4];
	int field_0x70, field_0x74, field_0x78;
	int direction;                                             // +0x7c, in eighths
	int previousDirection;                                     // +0x80
	char pad_0x84[0x7c];
	std::vector<sNeighborConnection_00628BD0> newConnections;                    // +0x100
	std::vector<sNeighborConnection_00628BD0> allConnections;                    // +0x10c
	std::vector<cSC4Point_00628BD0> dragPoints;                         // +0x118
	char pad_0x124[0x11c];
	uint32_t cityWidth, cityDepth;                             // +0x240
	char pad_0x248[0x114];
	int networkType;                                           // +0x35c
	cSC4NetworkTileInfo_00628BD0 *GetTileInfo_00628BD0(int cell);                // 0x00633220
	bool AttemptNeighborConnections(int flags, int type);
};
#pragma code_seg(".text$00628BD0")
bool cSC4NetworkTool_00628BD0::AttemptNeighborConnections(int flags, int type)
{
	cISC4NeighborsSimulator_00628BD0 *region = gNeighborsSimulator_00628BD0;
	const sNetworkTypeInfo_00628BD0 &info = gNetworkTypes_00628BD0[type];
	int width = info.width;
	int length = info.length;
	int lastPoint = dragPoints.size() - 2;
	cSC4Point_00628BD0 from(dragPoints[lastPoint]);
	cSC4Point_00628BD0 to(dragPoints[lastPoint + 1]);
	DrawNetworkLine_00628BD0(from, to, flags, type);
	if (from.x != to.x || from.y != to.y)
	{
		int side = direction >> 1;
		int x, z;
		uint32_t edgeMask;
		int shift;
		if (field_0x74 >= field_0x70)
		{
			x = kSideOffsetX_00628BD0[side] + to.x;
			z = kSideOffsetZ_00628BD0[side] + to.y;
			if (x < cityWidth && z < cityDepth)
				return false;
			shift = side * 8;
			edgeMask = 2 << shift;
			if (width > 1)
			{
				if (side & 1)
				{
					const cSC4Point_00628BD0 &lastCell = cells[ranges.back().last];
					if (region->FindCityOnOtherSideOfConnection(cells[ranges.back().first].x, z) != region->FindCityOnOtherSideOfConnection(lastCell.x, z))
						return false;
				}
				else
				{
					const cSC4Point_00628BD0 &lastCell = cells[ranges.back().last];
					if (region->FindCityOnOtherSideOfConnection(x, cells[ranges.back().first].y) != region->FindCityOnOtherSideOfConnection(x, lastCell.y))
						return false;
				}
			}
		}
		else
		{
			if (length != 1)
				return false;
			const sCellRange_00628BD0 &range = ranges.back();
			if (range.last - range.first + 1 <= 1)
				side = (previousDirection - direction + side) & 3;
			x = kSideOffsetX_00628BD0[side] + to.x;
			z = kSideOffsetZ_00628BD0[side] + to.y;
			if (x < cityWidth && z < cityDepth)
				return false;
			int turn = previousDirection - side * 2;
			int edge;
			if (turn >= 0 && turn <= 4)
				edge = 3;
			else
				edge = 1;
			shift = side * 8;
			edgeMask = edge << shift;
			if (width > 1)
			{
				const cSC4Point_00628BD0 &lastCell = cells[ranges.back().last];
				if (region->FindCityOnOtherSideOfConnection(cells[ranges.back().first].x, z) != region->FindCityOnOtherSideOfConnection(lastCell.x, z))
					return false;
			}
		}

		uint32_t diagonalMask = edgeMask & 0x1010101;
		if (!diagonalMask || length <= 1)
		{
			int connectionType = kNeighborConnectionTypes_00628BD0[networkType];
			region = gNeighborsSimulator_00628BD0;
			if (region && connectionType)
			{
				bool isSecondary = false;
				if (connectionType == 3 || connectionType == 12 || connectionType == 8)
				{
					cIGZLanguageManager_00628BD0 *languageManager = cLanguageManagerPtr_00628BD0();
					isSecondary = x == cityWidth || z == -1;
					if (!languageManager->GetLanguageUtility(0)->GetLanguageRoadDrivingSide())
						isSecondary = !isSecondary;
				}

				for (uint32_t i = ranges.back().first; i <= ranges.back().last; ++i)
				{
					int cellZ = cells[i].y;
					int cellX = cells[i].x;
					cSC4NetworkTileInfo_00628BD0 *tile = GetTileInfo_00628BD0((cellZ << 16) + cellX);
					if (tile)
					{
						if (!(tile->networkFlags & kNetworkFlags_00628BD0[networkType]))
							return false;
						if (tile->combinedEdges.GetEdgeCondition(side))
						{
							uint8_t wanted = edgeMask >> shift;
							for (int network = 0; network < 13; ++network)
							{
								uint32_t present = tile->networkEdges[network].GetEdgeCondition(side);
								if (present)
								{
									if (present != wanted
										|| (network != networkType && kNetworkRank_00628BD0[networkType] < kNetworkRank_00628BD0[network]
											&& !(gNetworkTypes_00628BD0[networkType].crossableNetworks & (1 << network))))
										return false;
								}
							}
						}
					}
					if (x == -1 || x == cityWidth)
					{
						if (region->FindConnection(connectionType, x, cells[i].y))
							return false;
					}
					else if (z == -1 || z == cityDepth)
					{
						if (region->FindConnection(connectionType, cells[i].x, z))
							return false;
					}
				}

				sNeighborConnection_00628BD0 connection;
				if (!diagonalMask)
				{
					int first = ranges.back().first;
					int last = ranges.back().last;
					for (int i = first; i <= last; ++i)
					{
						int outsideX = x;
						int outsideZ = z;
						if (x == -1 || x == cityWidth)
							outsideZ = cells[i].y;
						else if (z == -1 || z == cityDepth)
							outsideX = cells[i].x;
						connection.cell = (cells[i].y << 16) + cells[i].x;
						connection.edgeMask = edgeMask;
						connection.outsideX = outsideX;
						connection.outsideZ = outsideZ;
						connection.connectionType = connectionType;
						connection.isSecondary = i == first ? isSecondary : !isSecondary;
						newConnections.push_back(connection);
						allConnections.push_back(connection);
					}
					return true;
				}
				if (length != 1)
					return false;
				int cellX, cellZ;
				if (x < 0)
					cellX = 0;
				else if (x == cityWidth)
					cellX = cityWidth - 1;
				else
					cellX = x;
				if (z < 0)
					cellZ = 0;
				else if (z == cityDepth)
					cellZ = cityDepth - 1;
				else
					cellZ = z;
				connection.cell = (cellZ << 16) + cellX;
				connection.edgeMask = edgeMask;
				connection.outsideX = x;
				connection.outsideZ = z;
				connection.connectionType = connectionType;
				connection.isSecondary = false;
				newConnections.push_back(connection);
				allConnections.push_back(connection);
				return true;
			}
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
