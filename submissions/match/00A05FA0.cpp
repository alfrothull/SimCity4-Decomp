// flags: icl
// Gimex cmn\gifwrite.cpp: opens a GIF for writing on a stream. Origin: Gimex, the EA image library that is linked into the
// game; the records follow giflib (gif_lib.h), which Gimex adapts.
#include <string.h>
struct GifWriter {
	unsigned int flags;
	int field_0x04;
	int bitsPerPixel, clearCode, eofCode, runningCode, runningBits, maxCode1, currentCode, shiftState;
	unsigned int shiftDword;
	int pixelCount;
	void *stream;
	unsigned char buffer[256];
	void *hashTable;
	unsigned char codeMask[9];
};
struct GifFile {
	int width, height, colorRes, bpp, background;
	int left, top, imageWidth, imageHeight, interlace, imageBpp;
	int transparent, delay, disposal, streamPos;
	void *colorMap, *imageColorMap;
	int frames;
	GifWriter *writer;
};
extern "C" {
void *__stdcall Gimex_Alloc_90CD3D(int size);
bool __stdcall Gimex_Free_90CD4A(void *block);
int __stdcall Gimex_Write_90CD8C(void *stream, const void *src, int size);
}
#define HASH_TABLE_BYTES 0x8000
#define GIF_SIGNATURE    "GIF87a"

// Allocates the LZW hash table and marks every entry as free.
__forceinline void *NewHashTable()
{
	void *table = Gimex_Alloc_90CD3D(HASH_TABLE_BYTES);
	if (table == 0)
		return 0;
	memset(table, 0xff, HASH_TABLE_BYTES);
	return table;
}

#pragma code_seg(".text$00A05FA0")
// Allocates the file record and the encoder state and writes the signature. Returns 0 on failure; when the encoder state or
// its hash table cannot be allocated, the original leaks what it has allocated so far.
GifFile *GIF_OpenWrite_A05FA0(void *stream)
{
	GifFile *gif;
	GifWriter *writer;

	gif = static_cast<GifFile *>(Gimex_Alloc_90CD3D(sizeof(GifFile)));
	if (gif == 0)
		return 0;
	gif->imageBpp = 0;
	gif->interlace = 0;
	gif->imageHeight = 0;
	gif->imageWidth = 0;
	gif->top = 0;
	gif->left = 0;
	gif->background = 0;
	gif->bpp = 0;
	gif->colorRes = 0;
	gif->height = 0;
	gif->width = 0;
	gif->imageColorMap = 0;
	gif->colorMap = 0;
	if (Gimex_Write_90CD8C(stream, GIF_SIGNATURE, strlen(GIF_SIGNATURE)) == 0) {
		Gimex_Free_90CD4A(gif);
		return 0;
	}
	writer = static_cast<GifWriter *>(Gimex_Alloc_90CD3D(sizeof(GifWriter)));
	if (writer == 0)
		goto fail;
	gif->writer = writer;
	writer->field_0x04 = 0;
	writer->stream = stream;
	writer->flags = 1;
	writer->codeMask[0] = 0;
	writer->codeMask[1] = 1;
	writer->codeMask[2] = 3;
	writer->codeMask[3] = 7;
	writer->codeMask[4] = 0xf;
	writer->codeMask[5] = 0x1f;
	writer->codeMask[6] = 0x3f;
	writer->codeMask[7] = 0x7f;
	writer->codeMask[8] = 0xff;
	writer->hashTable = NewHashTable();
	if (writer->hashTable == 0)
		return 0;
	return gif;
fail:
	return 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
