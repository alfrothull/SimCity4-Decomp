
#include <hash_map>
#include <vector>
typedef unsigned char uint8_t;

struct cCell_0062C3A0
{
	int x, z;
};
struct cNetworkTileInfo_0062C3A0;
struct cIntersectionPiece_0062C3A0
{
	int id;              // 0x00
	uint8_t rotation;    // 0x04
};

// (names from the matched reader of the rules, 0x006416B0; members seen here only)
class IntersectionRule_0062C3A0
{
public:
	IntersectionRule_0062C3A0();
	IntersectionRule_0062C3A0(const IntersectionRule_0062C3A0 &src);
	~IntersectionRule_0062C3A0();
	cIntersectionPiece_0062C3A0 *GetPiece(int x, int z);   // 0x00624F00

	char pad_0x00[0x4c];
	std::vector<cCell_0062C3A0> cells;                     // 0x4c
	char pad_0x58[0xc8 - 0x58];
	int firstPieceID;                             // 0xc8
	int firstModelID;                             // 0xcc, 0 = none
	char pad_0xd0[0xfc - 0xd0];
};

extern std::hash_map<unsigned long, IntersectionRule_0062C3A0> gIntersectionRules_0062C3A0;   // 0x00B452B0

class cSC4NetworkTool_0062C3A0
{
public:
	void PlaceIntersection(int x, int z, unsigned long ruleID, int orientation, bool preview, int flags);

private:
	cNetworkTileInfo_0062C3A0 *GetTileInfo_0062C3A0(unsigned int packedCell);   // 0x00633220
	void PlacePiece_0062C3A0(cNetworkTileInfo_0062C3A0 *tile, int orientation, int flags, int pieceID, int rotation, int x, int z, int modelID);   // 0x006276D0

	char pad_0x00[0x50];
	bool isPreview;                               // 0x50
};

#pragma code_seg(".text$0062C3A0")
void cSC4NetworkTool_0062C3A0::PlaceIntersection(int x, int z, unsigned long ruleID, int orientation, bool preview, int flags)
{
	IntersectionRule_0062C3A0 &rule = gIntersectionRules_0062C3A0[ruleID];
	bool wasPreview = isPreview;
	isPreview = preview;
	if (preview)
	{
		for (std::vector<cCell_0062C3A0>::iterator it = rule.cells.begin(), end = rule.cells.end(); it != end; ++it)
		{
			int cellX = it->x + x;
			int cellZ = it->z + z;
			cNetworkTileInfo_0062C3A0 *tile = GetTileInfo_0062C3A0((cellZ << 16) + cellX);
			if (tile)
			{
				cIntersectionPiece_0062C3A0 *piece = rule.GetPiece(cellX - x, cellZ - z);
				if (piece)
					PlacePiece_0062C3A0(tile, orientation, flags, rule.firstPieceID + piece->id, piece->rotation, x, z,
					           rule.firstModelID ? piece->id + rule.firstModelID : 0);
			}
		}
	}
	isPreview = wasPreview;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
