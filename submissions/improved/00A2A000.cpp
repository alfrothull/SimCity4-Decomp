// flags: icl
#include <string.h>
void *__stdcall Gimex_Alloc_0090CD3D_00A2A000(unsigned int size);
bool __stdcall Gimex_Free_0090CD4A_00A2A000(void *block);
int __stdcall lib_A59880_00A2A000(unsigned char *data);
int __stdcall lib_A598B0_00A2A000(unsigned char *dst, unsigned char *src, int *blockBytes);
void lib_A27820_00A2A000(int w, int h, int stride, unsigned char *src, unsigned char *dst);
void lib_A27950_00A2A000(int w, int h, int stride, unsigned int *src, unsigned char *dst);
void lib_A29FA0_00A2A000(int *src, int *dst, int srcW, int srcH, int w, int h);
#pragma code_seg(".text$00A2A000")
void decodeTexture_A2A000(unsigned char *data, int format, unsigned char *dst, int noHeader, int stride, int w, int h)
{
	unsigned char *header = 0;
	unsigned char *pixels;
	int tileW, tileH, size;
	unsigned int rowBytes, imageBytes;
	bool pairedTiles, bigFile;

	tileW = (w + 3) & ~3;
	tileH = (h + 3) & ~3;
	pairedTiles = false;
	if (lib_A59880_00A2A000(data) || format == 0x1e) {
		tileW = (w + 7) & ~7;
		tileH = (h + 7) & ~7;
		pairedTiles = true;
	}
	size = tileW * 4 * tileH;
	if (size > 16000000)
		bigFile = true;
	else
		bigFile = false;
	if (noHeader) {
		int dataBytes;
		if (format == 0x60 || format == 0x1e)
			dataBytes = 8;
		else
			dataBytes = 16;
		dataBytes *= (tileW >> 2) * (tileH >> 2);
		header = (unsigned char *)Gimex_Alloc_0090CD3D_00A2A000(dataBytes + 8);
		memcpy(header + 8, data, dataBytes);
	}
	rowBytes = tileW * sizeof(unsigned int);
	imageBytes = rowBytes * tileH;
	pixels = (unsigned char *)Gimex_Alloc_0090CD3D_00A2A000(imageBytes);
	if (pixels) {
		memset(pixels, 0, imageBytes);
		if (noHeader) {
			if (bigFile) {
				header[2] = (unsigned char)((unsigned int)size >> 24);
				header[3] = (unsigned char)((unsigned int)size >> 16);
				header[4] = (unsigned char)((unsigned int)size >> 8);
				header[5] = (unsigned char)size;
			} else {
				header[2] = (unsigned char)((unsigned int)size >> 16);
				header[3] = (unsigned char)((unsigned int)size >> 8);
				header[4] = (unsigned char)size;
			}
			if (format == 0x61) {
				if (bigFile) {
					header[0] = 0x9a;
					header[1] = 0xfb;
					header[6] = 0;
					header[7] = (unsigned char)(tileW >> 2);
				} else {
					header[0] = 0x1a;
					header[1] = 0xfb;
					header[5] = 0;
					header[6] = (unsigned char)(tileW >> 2);
					header[7] = (unsigned char)(tileH >> 2);
				}
			} else if (format == 0x62) {
				if (bigFile) {
					header[0] = 0x9c;
					header[1] = 0xfb;
					header[6] = 0;
					header[7] = (unsigned char)(tileW >> 2);
				} else {
					header[0] = 0x1c;
					header[1] = 0xfb;
					header[5] = 0;
					header[6] = (unsigned char)(tileW >> 2);
					header[7] = (unsigned char)(tileH >> 2);
				}
			} else if (format == 0x1e) {
				if (bigFile) {
					header[0] = 0xa8;
					header[1] = 0xfb;
					header[6] = 0;
					header[7] = (unsigned char)(tileW >> 2);
				} else {
					header[0] = 0x28;
					header[1] = 0xfb;
					header[5] = 0;
					header[6] = (unsigned char)(tileW >> 2);
					header[7] = (unsigned char)(tileH >> 2);
				}
			} else {
				if (bigFile) {
					header[0] = 0x98;
					header[1] = 0xfb;
					header[6] = 0;
					header[7] = (unsigned char)(tileW >> 2);
				} else {
					header[0] = 0x18;
					header[1] = 0xfb;
					header[5] = 0;
					header[6] = (unsigned char)(tileW >> 2);
					header[7] = (unsigned char)(tileH >> 2);
				}
			}
			lib_A598B0_00A2A000(pixels, header, 0);
		} else {
			if (bigFile) {
				data[2] = (unsigned char)((unsigned int)size >> 24);
				data[3] = (unsigned char)((unsigned int)size >> 16);
				data[4] = (unsigned char)((unsigned int)size >> 8);
				data[5] = (unsigned char)size;
			} else {
				data[2] = (unsigned char)((unsigned int)size >> 16);
				data[3] = (unsigned char)((unsigned int)size >> 8);
				data[4] = (unsigned char)size;
			}
			lib_A598B0_00A2A000(pixels, data, 0);
		}
		if (pairedTiles) {
			if (header)
				Gimex_Free_0090CD4A_00A2A000(header);
			header = (unsigned char *)Gimex_Alloc_0090CD3D_00A2A000(imageBytes);
			lib_A27820_00A2A000(tileW, tileH, rowBytes, pixels, header);
			lib_A29FA0_00A2A000((int *)header, (int *)dst, tileW, tileH, w, h);
		} else {
			lib_A27950_00A2A000(w, h, stride, (unsigned int *)pixels, dst);
		}
		Gimex_Free_0090CD4A_00A2A000(pixels);
	}
	if (header)
		Gimex_Free_0090CD4A_00A2A000(header);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00A2A000
