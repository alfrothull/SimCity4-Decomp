#include <vector>
#include <map>
#include <hash_set>

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct cISC4NetworkOccupant_006340D0
{
	virtual void vfn_0x00_006340D0(); virtual void vfn_0x04_006340D0(); virtual void vfn_0x08_006340D0(); virtual void vfn_0x0c_006340D0(); virtual void vfn_0x10_006340D0();
	virtual void vfn_0x14_006340D0(); virtual void vfn_0x18_006340D0(); virtual void vfn_0x1c_006340D0(); virtual void vfn_0x20_006340D0(); virtual void vfn_0x24_006340D0();
	virtual void vfn_0x28_006340D0(); virtual void vfn_0x2c_006340D0();
	virtual uint32_t GetNetworkFlag();                               // +0x30
	virtual bool GetConnectionNodeEdgeTypes(uint32_t *first, uint32_t *second);      // +0x34
};

bool PiecesAreCompatible_006340D0(uint32_t first, uint32_t second);            // 0x00729EC0
extern const uint32_t gNetworkFlags_006340D0[13];                              // 0x00AA89C4

struct tCellInfo_006340D0
{
	int x, z;
	uint32_t networkFlags;            // +0x08
	cISC4NetworkOccupant_006340D0 *occupant;   // +0x0c
	char pad_0x10[8];
	uint32_t edgeFlags[13];           // +0x18
	char pad_0x4c[0x56 - 0x4c];
	bool raised;                      // +0x56
	char pad_0x57[0xb8 - 0x57];
	uint32_t solvedIndex;             // +0xb8
};

struct tTileInfo_006340D0
{
	uint32_t pieceId;
	uint8_t b0x4;
	uint8_t rotation;
	uint8_t b0x6, b0x7;
	void GetCell(int x, int z, int *cellX, int *cellZ);               // 0x00620DA0
};

class cSC4NetworkTool_006340D0;

struct tCellPattern_006340D0                   // vtable 0x00AA8700
{
	tCellPattern_006340D0(int x, int z, cSC4NetworkTool_006340D0 *tool, int network, bool anyNetwork);   // 0x00627080
	virtual void vfn_0x00_006340D0();

	uint32_t edgeFlags;               // +0x04
	std::vector<uint32_t> matches;    // +0x08
	int x, z;                         // +0x14
	cSC4NetworkTool_006340D0 *tool;
	int network;
	uint32_t mask;
};

struct tSolutionTable_006340D0
{
	bool Find(const tCellPattern_006340D0 &pattern, std::vector<tTileInfo_006340D0> **tiles);   // 0x006220D0
};

struct tSolvedCell_006340D0 { uint32_t pieceId; uint8_t rotation; uint32_t cellKey; };

typedef std::hash_set<unsigned long> CellSet_006340D0;

class cSC4NetworkTool_006340D0
{
public:
	tCellInfo_006340D0 *GetCell(uint32_t cellKey);                             // 0x00633220
	void SolveCells(CellSet_006340D0 &open, CellSet_006340D0 &targets, CellSet_006340D0 &closed, tSolutionTable_006340D0 &solutions, int unused, int network);

	char pad_0x00[0x98];
	std::vector<tSolvedCell_006340D0> solvedCells;                             // +0x98
};

#pragma code_seg(".text$006340D0")
void cSC4NetworkTool_006340D0::SolveCells(CellSet_006340D0 &open, CellSet_006340D0 &targets, CellSet_006340D0 &closed, tSolutionTable_006340D0 &solutions, int unused, int network)
{
	while (targets.size() && open.size())
	{
		CellSet_006340D0::iterator first = open.begin();
		unsigned long key = *first;
		int x = key & 0xffff;
		int z = key >> 16;
		std::vector<tTileInfo_006340D0> *tiles;
		bool solved = false;
		tCellInfo_006340D0 *info = GetCell(key);
		if (info)
		{
			tCellPattern_006340D0 pattern(x, z, this, network, false);
			if ((info->networkFlags & 0x1fff) == gNetworkFlags_006340D0[network])
			{
				bool fits = true;
				if (info->raised)
				{
					uint32_t firstPiece, secondPiece;
					if ((info->occupant->GetNetworkFlag() & 0x1fff) != info->networkFlags)
						fits = false;
					else if (info->occupant->GetConnectionNodeEdgeTypes(&firstPiece, &secondPiece))
					{
						uint32_t edges = info->edgeFlags[network];
						if ((edges & 0xf8f8f8f8) || !PiecesAreCompatible_006340D0(firstPiece, edges) || !PiecesAreCompatible_006340D0(edges, secondPiece))
							fits = false;
					}
				}
				solved = fits && solutions.Find(pattern, &tiles);
			}
		}
		if (!solved)
		{
			closed.insert(key);
			open.erase(first);
		}
		else
		{
			bool coversSelf = false;
			for (std::vector<tTileInfo_006340D0>::iterator tile = tiles->begin(), last = tiles->end(); tile != last; ++tile)
			{
				int cellX, cellZ;
				tile->GetCell(x, z, &cellX, &cellZ);
				if (x == cellX && z == cellZ)
					coversSelf = true;
				tSolvedCell_006340D0 cell;
				CellSet_006340D0::iterator found;
				cell.cellKey = (cellZ << 16) + cellX;
				found = open.find(cell.cellKey);
				if (found != open.end())
					open.erase(found);
				else
				{
					found = closed.find(cell.cellKey);
					if (found == closed.end())
						continue;
					closed.erase(found);
				}
				found = targets.find(cell.cellKey);
				// tested twice: the binary keeps the bool (setne al; test al,al); where the block is divided is not visible
				bool isTarget = found != targets.end();
				if (isTarget)
				{
					targets.erase(found);
				}
				if (isTarget)
				{
					cell.pieceId = tile->pieceId;
					cell.rotation = tile->rotation;
					tCellInfo_006340D0 *solvedInfo = GetCell(cell.cellKey);
					if (solvedInfo)
						solvedInfo->solvedIndex = solvedCells.size();
					solvedCells.push_back(cell);
				}
			}
			if (!coversSelf)
			{
				open.erase(key);
				closed.insert(key);
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
