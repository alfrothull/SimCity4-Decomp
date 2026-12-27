#include <algorithm>
#include <hash_set>
#include <map>
#include <vector>
#include "gzcom.h"

struct cISC4NetworkOccupant_00634D70
{
#define SLOTS4_00634D70(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
	SLOTS4_00634D70(slot0) SLOTS4_00634D70(slot1) SLOTS4_00634D70(slot2) SLOTS4_00634D70(slot3) SLOTS4_00634D70(slot4)
	virtual void vfn_0x50_00634D70(); virtual void vfn_0x54_00634D70(); virtual void vfn_0x58_00634D70();
	virtual uint32_t PieceId();        // +0x5C
	virtual void vfn_0x60_00634D70(); virtual void vfn_0x64_00634D70();
	virtual uint8_t GetRotationAndFlip();        // +0x68
};
struct tCellInfo_00634D70
{
	char pad_0x00[0x0C];
	cISC4NetworkOccupant_00634D70 *occupant;       // +0x0C
	char pad_0x10[0x53 - 0x10];
	bool field_0x53;
	char pad_0x54[2];
	bool raised;                          // +0x56
	char pad_0x57[0xB8 - 0x57];
	int32_t solvedIndex;                  // +0xB8, below 0: not in the solved cells
};
class cNetworkWorldCache_00634D70
{
public:
	tCellInfo_00634D70 *GetCell(uint32_t cellKey);   // 0x00647A20
	char pad_0x00[0x68];
};
struct tSolvedCell_00634D70
{
	uint32_t pieceId;
	uint8_t rotation;
	unsigned long cellKey;                // z << 16 | x; its address goes to hash_set<unsigned long>::insert
};
struct tPiece_00634D70
{
	uint32_t id;
	uint8_t rotation;                     // bits 0-1 quarter turns, bit 7 mirrored
};
struct tOverrideRule_00634D70
{
	tPiece_00634D70 from[2];                       // the piece of the cell (its id is the key) and the piece of the neighbour
	tPiece_00634D70 to[2];                         // to[0].id 0: the pair is not allowed
};
typedef std::multimap<uint32_t, tOverrideRule_00634D70> tOverrideRules_00634D70;
typedef std::pair<tOverrideRules_00634D70::iterator, tOverrideRules_00634D70::iterator> tRuleRange_00634D70;
extern tOverrideRules_00634D70 gOverrideRules_00B466D0_00634D70;

extern const int32_t kEdgeStepX_00AA89F8_00634D70[4];
extern const int32_t kEdgeStepZ_00AA8A08_00634D70[4];

class cSC4NetworkTool_00634D70
{
public:
	bool ApplyOverrideRules(std::vector<tSolvedCell_00634D70> &cells, bool dropBlockedCells);

private:
	enum { kNoRule, kReplaced, kBlocked };
	int32_t ApplyRules(const tRuleRange_00634D70 &rules, tSolvedCell_00634D70 &cell, tSolvedCell_00634D70 &neighbor, int32_t edge);   // 0x006337E0

	char pad_0x00[0x1C];
	cNetworkWorldCache_00634D70 mCells;            // +0x1C
	std::hash_set<unsigned long> mBlockedCells;   // +0x84
};

// Turns an orientation; a mirrored one turns the other way.
inline uint8_t TurnRotation_00634D70(uint8_t rotation, uint8_t turns)
{
	return ((rotation & 0x80) ? rotation - turns + 8 : turns + rotation) & 0x83;
}
// Applies the first override rule in the range that fits the two neighbouring pieces, seen from this edge.
// (not byte-verified here; 0x006337E0, the function just ahead of the caller in the binary)
inline int32_t cSC4NetworkTool_00634D70::ApplyRules(const tRuleRange_00634D70 &rules, tSolvedCell_00634D70 &cell, tSolvedCell_00634D70 &neighbor, int32_t edge)
{
	uint8_t turns = static_cast<uint8_t>(edge + 2);
	uint8_t cellRotation = cell.rotation;
	uint8_t neighborRotation = neighbor.rotation;
	cellRotation = TurnRotation_00634D70(cellRotation, 8 - turns);
	neighborRotation = TurnRotation_00634D70(neighborRotation, 8 - turns);
	for (tOverrideRules_00634D70::iterator it = rules.first; it != rules.second; ++it)
	{
		const tOverrideRule_00634D70 &rule = it->second;
		if (neighbor.pieceId == rule.from[1].id)
		{
			bool mirrored = false;
			uint8_t cellTurned = cellRotation;
			uint8_t neighborTurned = neighborRotation;
			if ((rule.from[0].rotation ^ cellRotation) & 0x80)
			{
				mirrored = true;
				cellTurned ^= 0x82;
				neighborTurned ^= 0x82;
			}
			if (cellTurned == rule.from[0].rotation && (neighbor.pieceId == 0 || neighborTurned == rule.from[1].rotation))
			{
				if (rule.to[0].id == 0)
					return kBlocked;
				cell.pieceId = rule.to[0].id;
				neighbor.pieceId = rule.to[1].id;
				cell.rotation = rule.to[0].rotation;
				neighbor.rotation = rule.to[1].rotation;
				if (mirrored)
				{
					cell.rotation ^= 0x82;
					neighbor.rotation ^= 0x82;
				}
				cell.rotation = TurnRotation_00634D70(cell.rotation, turns);
				neighbor.rotation = TurnRotation_00634D70(neighbor.rotation, turns);
				return kReplaced;
			}
		}
	}
	return kNoRule;
}
#pragma code_seg(".text$00634D70")
// Replaces the pieces of neighbouring cells by the override rules until nothing changes.
bool cSC4NetworkTool_00634D70::ApplyOverrideRules(std::vector<tSolvedCell_00634D70> &cells, bool dropBlockedCells)
{
	if (gOverrideRules_00B466D0_00634D70.empty())
		return true;
	int32_t replacementsLeft = std::max(100, static_cast<int>(cells.size() * 8));
	bool changed;
	do
	{
		changed = false;
		for (std::vector<tSolvedCell_00634D70>::iterator cell = cells.begin(); cell != cells.end(); ++cell)
		{
			int32_t replacements = 0;
nextRound:
			tRuleRange_00634D70 rules = gOverrideRules_00B466D0_00634D70.equal_range(cell->pieceId);
			uint32_t x = cell->cellKey & 0xFFFF;
			uint32_t z = cell->cellKey >> 16;
			if (replacements > 100)
				continue;
			for (int32_t edge = 0; edge < 4; edge++)
			{
				uint32_t neighborKey = ((kEdgeStepZ_00AA8A08_00634D70[edge] + z) << 16) + kEdgeStepX_00AA89F8_00634D70[edge] + x;
				bool isCopy = false;
				tCellInfo_00634D70 *info = mCells.GetCell(neighborKey);
				if (info)
				{
					tSolvedCell_00634D70 copy;
					tSolvedCell_00634D70 *neighbor = 0;
					if (info->solvedIndex >= 0)
						neighbor = &cells[info->solvedIndex];
					else if (info->occupant)
					{
						neighbor = &copy;
						copy.cellKey = neighborKey;
						copy.pieceId = info->occupant->PieceId();
						copy.rotation = info->occupant->GetRotationAndFlip();
						isCopy = true;
					}
					if (neighbor && (info->field_0x53 || info->raised))
					{
						if (!isCopy)
						{
							copy = *neighbor;
							neighbor = &copy;
						}
						copy.pieceId = 0;
						isCopy = true;
					}
					if (neighbor)
					{
						int32_t result = ApplyRules(rules, *cell, *neighbor, edge);
						bool reversed = false;
						for (;;)
						{
							if (result == kBlocked)
							{
								if (!dropBlockedCells)
									return false;
								mBlockedCells.insert(cell->cellKey);
								for (std::vector<tSolvedCell_00634D70>::iterator later = cell + 1, end = cells.end(); later != end; ++later)
								{
									tCellInfo_00634D70 *laterInfo = mCells.GetCell(later->cellKey);
									if (laterInfo)
										--laterInfo->solvedIndex;
								}
								cells.erase(cell);
								changed = true;
								goto endOfPass;
							}
							if (result == kReplaced)
							{
								if (--replacementsLeft < 0)
									return false;
								changed = true;
								if (isCopy)
								{
									int32_t index = cell - cells.begin();
									info->solvedIndex = cells.size();
									cells.push_back(*neighbor);
									cell = cells.begin() + index;
								}
								++replacements;
								goto nextRound;
							}
							if (reversed || !isCopy)
								break;
							// the neighbour is not in the list, so its own rules are tried from here
							result = ApplyRules(gOverrideRules_00B466D0_00634D70.equal_range(neighbor->pieceId), *neighbor, *cell, (edge - 2) & 3);
							reversed = true;
						}
					}
				}
			}
		}
endOfPass:;
	} while (changed);
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
