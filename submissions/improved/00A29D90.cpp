// flags: icl
bool __stdcall Gimex_Free_90CD4A(void *memory);
// Returns a new buffer with the YUV 4:2:0 planes in plain rows, or 0.
unsigned char *lib_A29BF0_00A29D90(unsigned char *src, int clearRowBytes, int code, int storage,
	int width, int height);
// Converts one YUV pixel and stores it as 32-bit colour.
void lib_A29BA0_00A29D90(unsigned char *dst, int y, unsigned char u, unsigned char v);

#pragma code_seg(".text$00A29D90")
// Converts a YUV 4:2:0 image (Y plane, then the quarter-size U and V planes) to 32-bit pixels, two rows
// and two columns at a time. With unpack set, the planes are first rearranged into plain rows; if that
// fails, src is read as it is.
void Yuv420ToRgb32_00A29D90(unsigned char *dst, int dstRowBytes, unsigned char *src, int width, int height,
	int code, int storage, int unpack)
{
	unsigned char *yuv, *planeU, *planeV;
	unsigned char *out, *luma, *u, *v;
	bool unpacked = false;
	int x, y, chromaPos;

	if (!unpack || (yuv = lib_A29BF0_00A29D90(src, dstRowBytes, code, storage, width, height)) == 0)
		yuv = src;
	else
		unpacked = true;

	for (y = 0; y < height; y += 2) {
		out = dst + dstRowBytes * y;
		luma = yuv + width * y;
		planeU = yuv + width * height;
		planeV = yuv + width * 5 * height / 4;
		chromaPos = (width / 2) * y / 2;
		u = planeU + chromaPos;
		v = planeV + chromaPos;
		for (x = 0; x < width; x += 2) {
			lib_A29BA0_00A29D90(out, luma[0], *u, *v);
			lib_A29BA0_00A29D90(out + 4, luma[1], *u, *v);
			// The original reads the second pixel of the lower row twice, and never the first.
			lib_A29BA0_00A29D90(out + width * 4, luma[width + 1], *u, *v);
			lib_A29BA0_00A29D90(out + width * 4 + 4, luma[width + 1], *u, *v);
			out += 8;
			luma += 2;
			u++;
			v++;
		}
	}
	if (unpack && unpacked && yuv)
		Gimex_Free_90CD4A(yuv);
}
// submitted: alfrothull; model claude-opus-5-6
// improves: 00A29D90
