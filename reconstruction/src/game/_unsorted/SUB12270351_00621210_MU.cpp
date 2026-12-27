// Mirrors a tile info set: its edge flags, its network tiles and its tile instances, appended to another set.
#include <vector>
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

extern const char DAT_00b0b3c8_00621210[];          // piece index by group * 5 - offset
extern const signed char DAT_00b0b3d8_00621210[];   // offset of each piece in its group
extern const signed char DAT_00b0b3f4_00621210[];   // group of each piece

// Edges 0 and 2 change places, 1 and 3 stay.
inline int MirrorEdge_00621210(int edge)
{
	return edge & 1 ? edge : 2 - edge;
}

// Turns 1 and 3 change places; for turn 2 bits 4 and 5 do.
inline uint8_t MirrorFlags_00621210(uint8_t flags)
{
	uint8_t high = flags & 4;
	uint8_t turn = flags & 7;
	uint8_t minor = flags & 0xf8;
	if (turn == 1)
		turn = 3;
	else if (turn == 3)
		turn = 1;
	else if (turn == 2)
		minor = (minor & 8) | (((minor >> 1) & 0x10) | ((minor & 0x10) << 1));
	return minor | turn | high;
}

inline uint8_t MirrorPiece_00621210(uint8_t piece)
{
	return DAT_00b0b3c8_00621210[DAT_00b0b3f4_00621210[piece] * 5 - DAT_00b0b3d8_00621210[piece]];
}

struct sEdgeFlags_00621210
{
	uint32_t value;   // one byte per edge
	sEdgeFlags_00621210() : value(0) {}
	sEdgeFlags_00621210(const sEdgeFlags_00621210 &o) : value(o.value) {}
	uint8_t Get(int edge) const { return (uint8_t)(value >> (edge * 8)); }
	void Set(int edge, uint8_t flags)
	{
		int shift = edge * 8;
		value &= ~(0xffu << shift);
		value |= (uint32_t)flags << shift;
	}
	void Mirror(sEdgeFlags_00621210 *out) const;
};

struct sPieceIndex_00621210
{
	uint8_t value;
	sPieceIndex_00621210() : value(0) {}
	sPieceIndex_00621210(const sPieceIndex_00621210 &o) : value(o.value) {}
};

struct sNetworkTile_00621210
{
	sPieceIndex_00621210 piece;
	sEdgeFlags_00621210 edges, mask;
	void Mirror(sNetworkTile_00621210 *out) const
	{
		out->piece.value = MirrorPiece_00621210(piece.value);
		edges.Mirror(&out->edges);
		mask.Mirror(&out->mask);
	}
};

struct sTileInstance_00621210
{
	int id;
	uint8_t piece, orientation;
	sTileInstance_00621210() : id(0), piece(0), orientation(0) {}
	// piece before id, the order of the copies in the integrated insert overflow 0x621B40 of this element
	sTileInstance_00621210(const sTileInstance_00621210 &o)
	{
		piece = o.piece;
		id = o.id;
		orientation = o.orientation;
	}
	void Mirror(sTileInstance_00621210 *out) const
	{
		out->piece = MirrorPiece_00621210(piece);
		out->id = id;
		out->orientation = orientation ^ 0x80;
	}
};

struct cSC4TileInfoSet_00621210
{
	sEdgeFlags_00621210 edges;                         // +0x00
	std::vector<sNetworkTile_00621210> networkTiles;   // +0x04
	std::vector<sTileInstance_00621210> tiles;         // +0x10
	void Mirror(cSC4TileInfoSet_00621210 *out) const;
};

#pragma code_seg(".text$00621210")
void sEdgeFlags_00621210::Mirror(sEdgeFlags_00621210 *out) const
{
	out->value = 0;
	for (int edge = 0; edge < 4; ++edge)
	{
		uint8_t flags = MirrorFlags_00621210(Get(edge));
		out->Set(MirrorEdge_00621210(edge), flags);
	}
}
#pragma code_seg()

#pragma code_seg(".text$00621DF0")
void cSC4TileInfoSet_00621210::Mirror(cSC4TileInfoSet_00621210 *out) const
{
	edges.Mirror(&out->edges);
	std::vector<sNetworkTile_00621210>::const_iterator network = networkTiles.begin(), lastNetwork = networkTiles.end();
	for (; network != lastNetwork; ++network)
	{
		sNetworkTile_00621210 mirrored;
		network->Mirror(&mirrored);
		out->networkTiles.push_back(mirrored);
	}
	std::vector<sTileInstance_00621210>::const_iterator tile = tiles.begin(), lastTile = tiles.end();
	for (; tile != lastTile; ++tile)
	{
		sTileInstance_00621210 mirrored;
		tile->Mirror(&mirrored);
		out->tiles.push_back(mirrored);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
