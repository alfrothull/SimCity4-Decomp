// flags: icl
bool __stdcall Gimex_Free_90CD4A(void *memory);
// Returns a new buffer with the YUV 4:2:0 planes in plain rows, or 0.
unsigned char *lib_A29BF0(unsigned char *src, int clearRowBytes, int code, int storage,
	int width, int height);
// Converts one YUV pixel and stores it as 32-bit colour.
void lib_A29BA0(unsigned char *dst, int y, unsigned char u, unsigned char v);

// Returns the planes in plain rows: a new buffer (then *unpacked is set), or src itself.
__forceinline unsigned char *Unpacked(unsigned char *src, int dstRowBytes, int code, int storage,
	int width, int height, int unpack, bool *unpacked)
{
	unsigned char *yuv;
	if (!unpack || (yuv = lib_A29BF0(src, dstRowBytes, code, storage, width, height)) == 0)
		return src;
	*unpacked = true;
	return yuv;
}
#pragma code_seg(".text$00A29D90")
// Converts a YUV 4:2:0 image (Y plane, then the quarter-size U and V planes) to 32-bit pixels, two rows
// and two columns at a time. With unpack set, the planes are first rearranged into plain rows; if that
// fails, src is read as it is.
void lib_A29D90(unsigned char *dst, int dstRowBytes, unsigned char *src, int width, int height,
	int code, int storage, int unpack)
{
	unsigned char *yuv;
	unsigned char *out, *luma, *u, *v;
	bool unpacked = false;
	int x, y;

	yuv = Unpacked(src, dstRowBytes, code, storage, width, height, unpack, &unpacked);
	for (y = 0; y < height; y += 2) {
		out = dst + dstRowBytes * y;
		luma = yuv + width * y;
		u = yuv + width * height + (width / 2) * y / 2;
		v = yuv + width * 5 * height / 4 + (width / 2) * y / 2;
		for (x = 0; x < width; x += 2) {
			lib_A29BA0(out, luma[0], *u, *v);
			lib_A29BA0(out + 4, luma[1], *u, *v);
			// The original reads the second pixel of the lower row twice, and never the first.
			lib_A29BA0(out + width * 4, luma[width + 1], *u, *v);
			lib_A29BA0(out + width * 4 + 4, luma[width + 1], *u, *v);
			out += 8;
			luma += 2;
			u++;
			v++;
		}
	}
	if (unpack && unpacked && yuv)
		Gimex_Free_90CD4A(yuv);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
