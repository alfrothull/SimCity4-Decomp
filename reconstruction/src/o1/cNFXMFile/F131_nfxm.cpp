// flags: o1
// cGZDBSegmentPackedFile: a database segment stored in one packed file (a
// cRZFile member), guarded by a critical section. Method set follows Scion;
// the class is declared here only as far as these methods need, with the
// original's layout.
#include <vector>
#include <set>
#include <utility>
#include "cRZFile.h"

typedef void *HANDLE;

#include <algorithm>

// NFXM file (inferred): a cRZFile with an XOR-obfuscated body: a 4-byte "NFXM" tag,
// a big-endian size and a key byte, then the data. Used as the read callback source
// of the font loader. No virtual methods of its own: the cRZFile is its first member
// and is driven through a base pointer.
struct cNFXMFile
{
	cNFXMFile(const cIGZString *path);
	bool ReadAt(uint8_t *buf, uint32_t pos, uint32_t n);   // 0x00896DDD

	cRZFile file;          // +0
	uint32_t headerSize;   // +0x80
	uint32_t dataSize;     // +0x84
	uint8_t key;           // +0x88
};

#pragma code_seg(".text$00896DDD")
bool cNFXMFile::ReadAt(uint8_t *buf, uint32_t pos, uint32_t n)
{
	cIGZFile *f = &file;
	f->SeekToPosition(headerSize + pos);
	if (f->Read(buf, n))
	{
		if (pos < dataSize)
		{
			uint32_t want = n;
			uint32_t rem = dataSize - pos;
			uint32_t cnt = std::min(rem, want);
			for (uint32_t i = 0; i < cnt; i++)
				buf[i] ^= key;
		}
		return true;
	}
	return false;
}
#pragma code_seg()
