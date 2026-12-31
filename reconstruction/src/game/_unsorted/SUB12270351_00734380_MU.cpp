// cSC4LotManager_00734380::Read: reads the grid of lots; the list of lots gets each lot of the grid once.
#include <hash_set>
#include <list>
#include <vector>
#include "cIGZIStream.h"
#include "cISC4Lot.h"

typedef std::vector<cISC4Lot *> LotRow_00734380;
// the hash of the integrated 0x0072BA50
struct cLotHash_00734380
{
	size_t operator()(cISC4Lot *lot) const { return reinterpret_cast<size_t>(lot) >> 2; }
};
// the empty row that fills the grid: three zero words, the binary runs no destructor for it
struct tEmptyRow_00734380
{
	cISC4Lot **first, **last, **capacity;
};
struct tLotGrid_00734380
{
	LotRow_00734380 *first, *last, *capacity;
	void resize(uint32_t count, const LotRow_00734380 &value);     // 0x005D1290
	LotRow_00734380 &operator[](uint32_t index) { return first[index]; }
};
bool ReadObject_00734380(cIGZIStream *stream, uint32_t clsid, cISC4Lot **object, int flags);   // 0x005D9730

// `this` is the serializable base, 12 bytes into the lot manager
class cSC4LotManager_00734380
{
public:
	bool Read(cIGZIStream *stream);
private:
	char pad_0x00[5];
	bool loaded;                                          // +0x05
	char pad_0x06[0x48 - 0x06];
	tLotGrid_00734380 grid;                                        // +0x48
	std::list<cISC4Lot *> lots;                           // +0x54
	int field_0x58;
	int lotCount;                                         // +0x5c
};

#pragma code_seg(".text$00734380")
bool cSC4LotManager_00734380::Read(cIGZIStream *stream)
{
	loaded = true;
	uint16_t version;
	stream->GetUint16(version);
	if (version != 1)
		return false;
	std::hash_set<cISC4Lot *, cLotHash_00734380> known(100);
	uint32_t rows, columns;
	stream->GetUint32(rows);
	stream->GetUint32(columns);
	{
		tEmptyRow_00734380 empty;
		empty.first = 0;
		empty.last = 0;
		empty.capacity = 0;
		grid.resize(rows, reinterpret_cast<const LotRow_00734380 &>(empty));
	}
	for (uint32_t i = 0; i < rows; i++)
	{
		LotRow_00734380 &row = grid[i];
		row.resize(columns);
		for (uint32_t j = 0; j < columns; j++)
		{
			cISC4Lot *lot = 0;
			ReadObject_00734380(stream, 0xe818fced, &lot, 0);
			row[j] = lot;
			if (lot)
			{
				if (!known.insert(lot).second)
					lot->Release();
				else
				{
					lots.push_back(lot);
					lotCount++;
				}
			}
		}
	}
	return stream->GetError() == 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
