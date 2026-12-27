#include <hash_map>
#include <hash_set>
#include <vector>
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
struct cISC4NetworkOccupant_00635290
{
	virtual void vfn_0x00_00635290(); virtual void vfn_0x04_00635290(); virtual void vfn_0x08_00635290(); virtual void vfn_0x0c_00635290(); virtual void vfn_0x10_00635290(); virtual void vfn_0x14_00635290(); virtual void vfn_0x18_00635290(); virtual void vfn_0x1c_00635290(); virtual void vfn_0x20_00635290(); virtual void vfn_0x24_00635290(); virtual void vfn_0x28_00635290(); virtual void vfn_0x2c_00635290(); virtual void vfn_0x30_00635290(); virtual void vfn_0x34_00635290(); virtual void vfn_0x38_00635290(); virtual void vfn_0x3c_00635290(); virtual void vfn_0x40_00635290(); virtual void vfn_0x44_00635290(); virtual void vfn_0x48_00635290(); virtual void vfn_0x4c_00635290(); virtual void vfn_0x50_00635290(); virtual void vfn_0x54_00635290(); virtual void vfn_0x58_00635290();
	virtual uint32_t PieceId();   // +0x5c
	virtual void vfn_0x60_00635290(); virtual void vfn_0x64_00635290();
	virtual uint8_t GetRotationAndFlip();   // +0x68
};
struct sPlacedPiece_00635290
{
	unsigned long id;
	uint8_t orientation;                   // bits 0-1 rotation, bit 7 mirrored
	unsigned long cell;                    // z << 16 | x
};
struct sRequiredNeighbor_00635290
{
	uint32_t id;
	uint8_t orientation;
	uint8_t packedOffset;
};
struct sNetworkCell_00635290
{
	char pad_0x00[0xc];
	cISC4NetworkOccupant_00635290 *occupant;        // +0x0c
	char pad_0x10[0xa8];
	int pieceIndex;                        // +0xb8, index into the placed pieces, negative if none
};
struct cSC4NetworkWorldCache_00635290
{
	char pad_0x00[0x68];
	sNetworkCell_00635290 *GetCell(unsigned long cell);                       // 0x647A20
};
typedef std::hash_multimap<unsigned long, std::vector<sRequiredNeighbor_00635290> > RequiredNeighborMap_00635290;
extern RequiredNeighborMap_00635290 gRequiredNeighbors_00635290;                           // 0xB466DC
void UnpackOffset_00635290(uint8_t packedOffset, signed char *x, signed char *z);  // 0x620D80
// Orientation of one piece as seen from another one.
inline int GetRelativeOrientation_00635290(int orientation, int reference)
{
	if ((orientation ^ reference) & 0x80)
		return (orientation + reference) & 0x83;
	return (orientation - reference + 8) & 0x83;
}
struct cSC4NetworkTool_00635290
{
	char pad_0x00[0x1c];
	cSC4NetworkWorldCache_00635290 worldCache;      // +0x1c
	std::hash_set<unsigned long> rejectedCells;  // +0x84
	char pad_0x98[0x1a8];
	uint32_t cellCountX, cellCountZ;       // +0x240
	bool RemoveUnsupportedPieces(std::vector<sPlacedPiece_00635290> &pieces);
};
#pragma code_seg(".text$00635290")
bool cSC4NetworkTool_00635290::RemoveUnsupportedPieces(std::vector<sPlacedPiece_00635290> &pieces)
{
	if (gRequiredNeighbors_00635290.empty())
		return true;
	bool removedAny = false;
	std::vector<sPlacedPiece_00635290>::iterator piece = pieces.begin();
	while (piece != pieces.end())
	{
		std::pair<RequiredNeighborMap_00635290::iterator, RequiredNeighborMap_00635290::iterator> range = gRequiredNeighbors_00635290.equal_range(piece->id);
		if (range.first != range.second)
		{
			uint32_t pieceX = piece->cell & 0xffff;
			uint32_t pieceZ = piece->cell >> 16;
			uint8_t orientation = piece->orientation;
			bool supported = false;
			for (; range.first != range.second; ++range.first)
			{
				bool present = true;
				std::vector<sRequiredNeighbor_00635290>::iterator neighbor = range.first->second.begin();
				std::vector<sRequiredNeighbor_00635290>::iterator last = range.first->second.end();
				for (; neighbor != last; ++neighbor)
				{
					signed char offsetX, offsetZ;
					UnpackOffset_00635290(neighbor->packedOffset, &offsetX, &offsetZ);
					if (orientation & 1)
					{
						signed char rotated = -offsetZ;
						offsetZ = offsetX;
						offsetX = rotated;
					}
					if (orientation & 2)
					{
						offsetX = -offsetX;
						offsetZ = -offsetZ;
					}
					if (orientation & 0x80)
						offsetX = -offsetX;
					uint32_t x = pieceX + offsetX;
					uint32_t z = pieceZ + offsetZ;
					if (x >= cellCountX || z >= cellCountZ)
					{
						present = false;
						break;
					}
					sNetworkCell_00635290 *cell = worldCache.GetCell((z << 16) + x);
					if (!cell)
					{
						present = false;
						break;
					}
					uint32_t foundId = 0;
					int foundOrientation = 0;
					if (cell->pieceIndex >= 0)
					{
						foundId = pieces[cell->pieceIndex].id;
						foundOrientation = pieces[cell->pieceIndex].orientation;
					}
					else if (cell->occupant)
					{
						foundId = cell->occupant->PieceId();
						foundOrientation = cell->occupant->GetRotationAndFlip();
					}
					int relative = GetRelativeOrientation_00635290(foundOrientation, orientation);
					if (foundId != neighbor->id || relative != neighbor->orientation)
					{
						present = false;
						break;
					}
				}
				if (present)
				{
					supported = true;
					break;
				}
			}
			if (!supported)
			{
				rejectedCells.insert(piece->cell);
				for (std::vector<sPlacedPiece_00635290>::iterator end = pieces.end(), later = piece + 1; later != end; ++later)
				{
					sNetworkCell_00635290 *cell = worldCache.GetCell(later->cell);
					if (cell)
						--cell->pieceIndex;
				}
				pieces.erase(piece);
				removedAny = true;
			}
			else
				++piece;
		}
		else
			++piece;
	}
	return !removedAny;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
