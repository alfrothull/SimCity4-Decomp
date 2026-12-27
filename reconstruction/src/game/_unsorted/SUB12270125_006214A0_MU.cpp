// Compares two tile info sets: same edge flags, and each set holds every network tile of the other.
#include <vector>
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
struct sEdgeFlags_006214A0
{
	uint32_t value;   // one byte per edge
	sEdgeFlags_006214A0() : value(0) {}
	sEdgeFlags_006214A0(const sEdgeFlags_006214A0 &o) : value(o.value) {}
};
struct sPieceIndex_006214A0
{
	uint8_t value;
	sPieceIndex_006214A0() : value(0) {}
	sPieceIndex_006214A0(const sPieceIndex_006214A0 &o) : value(o.value) {}
};
struct sNetworkTile_006214A0
{
	sPieceIndex_006214A0 piece;
	sEdgeFlags_006214A0 edges, mask;
	// by value: both fields of the wanted tile are loaded before the first compare (0x6214D8); the mask is not compared
	bool operator==(sNetworkTile_006214A0 other) const { return piece.value == other.piece.value && other.edges.value == edges.value; }
};
struct sTileInstance_006214A0
{
	int id;
	uint8_t piece, orientation;
	sTileInstance_006214A0() : id(0), piece(0), orientation(0) {}
	// piece before id, the order of the copies in the integrated insert overflow 0x621B40 of this element
	sTileInstance_006214A0(const sTileInstance_006214A0 &o)
	{
		piece = o.piece;
		id = o.id;
		orientation = o.orientation;
	}
};
typedef std::vector<sNetworkTile_006214A0> NetworkTiles_006214A0;
inline bool Contains(const NetworkTiles_006214A0 &tiles, const sNetworkTile_006214A0 &wanted)
{
	for (NetworkTiles_006214A0::const_iterator it = tiles.begin(); it != tiles.end(); ++it)
		if (*it == wanted)
			return true;
	return false;
}
struct cSC4TileInfoSet_006214A0
{
	sEdgeFlags_006214A0 edges;                         // +0x00
	std::vector<sNetworkTile_006214A0> networkTiles;   // +0x04
	std::vector<sTileInstance_006214A0> tiles;         // +0x10
	void Mirror_006214A0(cSC4TileInfoSet_006214A0 *out) const;                  // 0x00621DF0
	void Rotate_006214A0(int rotation, cSC4TileInfoSet_006214A0 *out) const;    // 0x00621F30
	bool IsSameAs(const cSC4TileInfoSet_006214A0 *other) const;        // 0x006214A0
};
#pragma code_seg(".text$006214A0")
bool cSC4TileInfoSet_006214A0::IsSameAs(const cSC4TileInfoSet_006214A0 *other) const   // 0x006214A0
{
	if (other->edges.value != edges.value)
		return false;
	for (std::vector<sNetworkTile_006214A0>::const_iterator tile = networkTiles.begin(); tile != networkTiles.end(); ++tile)
		if (!Contains(other->networkTiles, *tile))
			return false;
	for (std::vector<sNetworkTile_006214A0>::const_iterator tile = other->networkTiles.begin(); tile != other->networkTiles.end(); ++tile)
		if (!Contains(networkTiles, *tile))
			return false;
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
