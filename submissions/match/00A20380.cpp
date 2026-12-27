// flags: icl
typedef unsigned int size_t;
extern "C" void *memcpy(void *, const void *, size_t);
bool __stdcall Gimex_Free_90CD4A(void *memory);
// Rearranges one plane of plain rows into its storage layout, in a new buffer (0 when that fails).
unsigned char *lib_A1EDC0(unsigned char *src, int width, int height, int bpp, int code, int storage,
	int rowBytes);

__forceinline void FreePlane(unsigned char *plane)
{
	if (plane)
		Gimex_Free_90CD4A(plane);
}

#pragma code_seg(".text$00A20380")
// Converts a YUV 4:2:0 image (Y plane, then the quarter-size U and V planes) in place from plain rows
// to its storage layout. The image stays as it is when one of the planes cannot be converted.
void lib_A20380(unsigned char *image, int width, int height, int code, int storage)
{
	unsigned char *planeY = lib_A1EDC0(image, width, height, 8, code, storage, width);
	if (planeY == 0)
		return;

	int planeSize = width * height;
	unsigned char *imageU = image + planeSize;
	int halfWidth = width / 2;
	int halfHeight = height / 2;
	unsigned char *planeU = lib_A1EDC0(imageU, halfWidth, halfHeight, 8, code, storage, halfWidth);
	if (planeU == 0) {
		FreePlane(planeY);
		return;
	}

	int chromaSize = planeSize / 4;
	unsigned char *imageV = imageU + chromaSize;
	unsigned char *planeV = lib_A1EDC0(imageV, halfWidth, halfHeight, 8, code, storage, halfWidth);
	if (planeV == 0) {
		FreePlane(planeY);
		FreePlane(planeU);
		return;
	}

	memcpy(image, planeY, planeSize);
	memcpy(imageU, planeU, chromaSize);
	memcpy(imageV, planeV, chromaSize);
	FreePlane(planeY);
	FreePlane(planeU);
	FreePlane(planeV);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
