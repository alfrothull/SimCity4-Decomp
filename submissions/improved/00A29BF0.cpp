// flags: icl
#include <string.h>

void *__stdcall Gimex_Alloc_90CD3D(unsigned int size);
bool __stdcall Gimex_Free_90CD4A(void *memory);
// Rearranges one plane from its storage layout into plain rows, in a new buffer.
unsigned char *lib_A29130_00A29BF0(unsigned char *src, int clearRowBytes, int rowBytes, int bpp, int code,
	int storage, int width, int height);

#pragma code_seg(".text$00A29BF0")
// Rearranges a YUV 4:2:0 image (Y plane, then the quarter-size U and V planes) into plain rows.
// Returns a new buffer, or 0 when there is no memory.
unsigned char *UnpackYuv420_00A29BF0(unsigned char *src, int clearRowBytes, int code, int storage,
	int width, int height)
{
	unsigned char *out, *planeY, *planeU, *planeV;
	int planeSize, chromaSize;
	int halfRow, halfWidth, halfHeight;

	out = planeY = lib_A29130_00A29BF0(src, clearRowBytes, width, 8, code, storage, width, height);
	if (planeY) {
		planeSize = width * height;
		src += planeSize;
		halfRow = clearRowBytes / 2;
		halfWidth = width / 2;
		halfHeight = height / 2;
		planeU = lib_A29130_00A29BF0(src, halfRow, halfWidth, 8, code, storage, halfWidth, halfHeight);
		if (planeU) {
			chromaSize = planeSize / 4;
			src += chromaSize;
			planeV = lib_A29130_00A29BF0(src, halfRow, halfWidth, 8, code, storage, halfWidth, halfHeight);
			if (planeV) {
				out = (unsigned char *)Gimex_Alloc_90CD3D(width * 3 * height / 2);
				if (out) {
					memcpy(out, planeY, planeSize);
					memcpy(out + planeSize, planeU, chromaSize);
					memcpy(out + planeSize + chromaSize, planeV, chromaSize);
					Gimex_Free_90CD4A(planeY);
					Gimex_Free_90CD4A(planeU);
					Gimex_Free_90CD4A(planeV);
				} else {
					Gimex_Free_90CD4A(planeY);
					Gimex_Free_90CD4A(planeU);
					Gimex_Free_90CD4A(planeV);
					out = 0;
				}
			} else {
				Gimex_Free_90CD4A(planeY);
				Gimex_Free_90CD4A(planeU);
				out = 0;
			}
		} else {
			Gimex_Free_90CD4A(planeY);
			out = 0;
		}
	}
	return out;
}
// submitted: alfrothull; model claude-opus-5-6
// improves: 00A29BF0
