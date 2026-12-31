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
#include "sc4_asm.h"

// NFXM file (inferred): a cRZFile with an XOR-obfuscated body: a 4-byte "NFXM" tag,
// a big-endian size and a key byte, then the data. Used as the read callback source
// of the font loader. No virtual methods of its own: the cRZFile is its first member
// and is driven through a base pointer.
struct cNFXMFile
{
	cNFXMFile(const cIGZString *path);                  // 0x00896D2F
	bool ReadAt(uint8_t *buf, uint32_t pos, uint32_t n);   // 0x00896DDD

	cRZFile file;          // +0
	uint32_t headerSize;   // +0x80
	uint32_t dataSize;     // +0x84
	uint8_t key;           // +0x88
};

#define SWAP32(x) (x) = RZSwap32(x)

#pragma code_seg(".text$00896D2F")
cNFXMFile::cNFXMFile(const cIGZString *path) : file(*path)
{
	cIGZFile *f = &file;
	headerSize = 0;
	dataSize = 0;
	key = 0;
	if (f->Open(1, 2, 1))
	{
		if ((uint32_t)f->Length() > 9)
		{
			f->SeekToBegin();
			uint32_t &magic = *(uint32_t *)&path;  // (the original reuses the parameter slot)
			f->Read(&magic, 4);
			SWAP32(magic);
			if (magic == 0x4d58464e)
			{
				headerSize = 9;
				f->Read(&dataSize, 4);
				SWAP32(dataSize);
				f->Read(&key, 1);
			}
		}
	}
}

#pragma code_seg(".text$00896E4A")
int __cdecl NFXMReadCallback(cNFXMFile *file, void *buf, uint32_t pos, uint32_t n)
{
	return file->ReadAt((uint8_t *)buf, pos, n);
}
#pragma code_seg()
