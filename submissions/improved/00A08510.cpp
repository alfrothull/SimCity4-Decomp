// flags: icl
// TGA_write (cmn\tgawrite.cpp): writes the header, the colour map and the rows (bottom up) of one TGA image.
typedef struct { unsigned char b, g, r, a; } ARGB;
typedef struct {
	int signature, size, version, framenum, width, height, bpp, originalbpp, startcolour, numcolours;
	ARGB colourtbl[256];
	int subtype, packed, quality, framesize, alphabits, redbits, greenbits, bluebits;
	int centerx, centery, defaultx, defaulty, numhotspots;
	char framename[512];
	char comment[1024];
	int hotspottbl[1024][2];
	float dpi, fps;
	int reserved[3];
} GINFO;
typedef struct { int signature, size, frames, framenum; void *gstream; void *gref; } GINSTANCE;
#pragma pack(push, 1)
struct TgaHeader {
	unsigned char idLength, hasColourMap, imageType;
	unsigned short firstColour, numColours;
	unsigned char colourBits;
	short left, top;
	unsigned short width, height;
	unsigned char bits, descriptor;
};
#pragma pack(pop)
extern "C" {
void *__stdcall Gimex_Alloc_90CD3D(unsigned int size);
bool __stdcall Gimex_Free_90CD4A(void *block);
int __stdcall Gimex_Write_90CD8C(void *stream, const void *data, int size);
int TGA_PackRow_A08C50(const unsigned char *src, unsigned char *dst, int width, int bits, const unsigned char *remap,
                        int packed, int alphabits);
}
// Maps each palette index to its green value; isGrey tells whether all entries are opaque greys.
__forceinline void BuildGreyRemap(const GINFO *info, unsigned char *remap, int numcolours, int &isGrey)
{
	isGrey = 1;
	for (int i = 0; i < numcolours; i++) {
		if (info->colourtbl[i].a != 0xff || info->colourtbl[i].r != info->colourtbl[i].g ||
		    info->colourtbl[i].r != info->colourtbl[i].b)
			isGrey = 0;
		remap[i] = info->colourtbl[i].g;
	}
}
// Maps each palette index to itself.
__forceinline void FillIdentity(unsigned char *remap, int count)
{
	for (int i = 0; i < count; i++)
		remap[i] = i;
}

#pragma code_seg(".text$00A08510")
int __stdcall TGA_write_A08510(GINSTANCE *gx, const GINFO *info, void *image, int rowbytes)
{
	int startcolour = info->startcolour;
	int numcolours = info->numcolours;
	int width = info->width;
	int height = info->height;
	int alphabits = info->alphabits;
	int bits, colourBits;
	int hasColourMap, imageType, isGrey;
	unsigned char remap[256];
	unsigned char colours[1024];
	TgaHeader header;

	if (info->originalbpp <= 8)
		bits = 8;
	else if (info->alphabits <= 1 && info->redbits <= 5 && info->greenbits <= 5 && info->bluebits <= 5)
		bits = 16;
	else if (info->alphabits == 0) {
		bits = 24;
		alphabits = 0;
	} else
		bits = 32;
	int packedRow = bits * width / 8;
	if (numcolours) hasColourMap = 1;
	else hasColourMap = 0;
	colourBits = 32;
	if (bits <= 8) imageType = 1;
	else imageType = 2;
	isGrey = 0;
	if (bits <= 8) {
		BuildGreyRemap(info, remap, numcolours, isGrey);
		if (!isGrey)
			FillIdentity(remap, numcolours);
		if (isGrey) {
			imageType = 3;
			hasColourMap = 0;
		}
	}
	if (info->packed) imageType |= 8;
	if (hasColourMap) {
		if (info->redbits == 5 && info->greenbits == 5 && info->bluebits == 5 && info->alphabits <= 1) {
			colourBits = 16;
			for (int i = 0; i < numcolours; i++) {
				int a = 0xff;
				if (alphabits) a = info->colourtbl[startcolour + i].r >> 7;
				int r = info->colourtbl[startcolour + i].r >> 3;
				int g = (info->colourtbl[startcolour + i].g >> 3) << 5;
				int b = info->colourtbl[startcolour + i].b >> 3;
				((unsigned short *)colours)[i] = (a << 15) | (r << 10) | g | b;
			}
		} else if (info->alphabits == 8) {
			colourBits = 32;
			for (int i = 0; i < numcolours; i++) {
				colours[i * 4] = info->colourtbl[startcolour + i].b;
				colours[i * 4 + 1] = info->colourtbl[startcolour + i].g;
				colours[i * 4 + 2] = info->colourtbl[startcolour + i].r;
				colours[i * 4 + 3] = info->colourtbl[startcolour + i].a;
			}
		} else {
			colourBits = 24;
			for (int i = 0; i < numcolours; i++) {
				colours[i * 3] = info->colourtbl[startcolour + i].b;
				colours[i * 3 + 1] = info->colourtbl[startcolour + i].g;
				colours[i * 3 + 2] = info->colourtbl[startcolour + i].r;
			}
		}
	}
	header.idLength = 0;
	header.hasColourMap = hasColourMap;
	header.imageType = imageType;
	header.firstColour = startcolour;
	header.numColours = numcolours;
	header.colourBits = colourBits;
	header.left = info->defaultx;
	header.top = -info->defaulty;
	header.width = width;
	header.height = height;
	header.bits = bits;
	header.descriptor = alphabits;
	int ok = Gimex_Write_90CD8C(gx->gstream, &header, sizeof(header));
	if (ok && !isGrey) {
		int size = colourBits * numcolours / 8;
		if (size) ok = Gimex_Write_90CD8C(gx->gstream, colours, size);
	}
	unsigned char *line = (unsigned char *)Gimex_Alloc_90CD3D(packedRow * 3 + 16);
	if (line) {
		for (int y = 0; y < height && ok; y++) {
			int size = TGA_PackRow_A08C50((unsigned char *)image + (height - y - 1) * rowbytes, line, width, bits,
			                               remap, info->packed, alphabits);
			ok = Gimex_Write_90CD8C(gx->gstream, line, size);
		}
		Gimex_Free_90CD4A(line);
	}
	return ok > 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00A08510
