// flags: icl
// Gimex cmn\bmpread.cpp: reads the pixels of a BMP into the caller's buffer, top row first.
struct ARGB { unsigned char b, g, r, a; };
struct GINFO {
	int signature, size, version, framenum, width, height, bpp, originalbpp, startcolour, numcolours;
	ARGB colourtbl[256];
	int subtype, packed, quality, framesize, alphabits, redbits, greenbits, bluebits;
	int centerx, centery, defaultx, defaulty, numhotspots;
	char framename[512];
	char comment[1024];
	int hotspottbl[1024][2];
	float dpi, fps;
	int reserved[3];
};
struct GINSTANCE { int signature, size, frames, framenum; void *gstream; void *gref; };

#pragma pack(push, 1)
// BITMAPFILEHEADER followed by BITMAPV4HEADER, as stored in the file.
struct BMPHEADER {
	unsigned short type;
	unsigned int filesize;
	unsigned short reserved1, reserved2;
	int dataoffset;
	unsigned int headersize;
	int width, height;
	unsigned short planes, bitcount;
	unsigned int compression, imagesize;
	int xpelspermeter, ypelspermeter;
	unsigned int coloursused, coloursimportant;
	int redmask, greenmask, bluemask, alphamask;
	unsigned int colourspace;
	int endpoints[9];
	unsigned int gammared, gammagreen, gammablue;
};
#pragma pack(pop)

#define SC4_ASSERT(c) typedef char sc4_assert_[(c) ? 1 : -1]
SC4_ASSERT(sizeof(BMPHEADER) == 0x7a);

// GINFO::subtype of a BMP
enum { BMP_OS2 = 1, BMP_WIN95 = 2, BMP_BITFIELDS = 3 };

extern "C" {
void *__stdcall Gimex_Alloc_90CD3D(int size);
bool __stdcall Gimex_Free_90CD4A(void *block);
int __stdcall Gimex_Read_90CD65(void *stream, void *dst, int size);
bool __stdcall Gimex_Seek_90CDB3(void *stream, __int64 offset);
int BMP_ReadRow_A0C120(void *stream, unsigned char *dst, unsigned char *rowbuf, int bpp, const GINFO *info,
	int alphamask, int redmask, int greenmask, int bluemask);
}
#pragma code_seg(".text$00A0D4F0")
// The colour masks stored behind the 40-byte part of the header (subtype BMP_WIN95 and up); only the subtype BMP_WIN95 stores one for alpha.
__forceinline void BMP_GetMasks(const BMPHEADER &header, int bpp, int subtype,
	int &alphamask, int &redmask, int &greenmask, int &bluemask)
{
	redmask = header.redmask;
	greenmask = header.greenmask;
	bluemask = header.bluemask;
	if (bpp == 32 && subtype == BMP_WIN95)
		alphamask = header.alphamask;
	else
		alphamask = 0;
}

int __stdcall BMP_read_00A0D4F0(GINSTANCE *instance, const GINFO *info, unsigned char *dst, int rowbytes)
{
	BMPHEADER header;
	int ok;
	int redmask = 0;
	int greenmask = 0;
	int bluemask = 0;
	int alphamask = 0;
	int subtype = info->subtype;
	int numcolours = info->numcolours;
	int width = info->width;
	int height = info->height;

	Gimex_Seek_90CDB3(instance->gstream, 0);
	// up to and including the colour masks, or the 26 bytes that every subtype has
	if (subtype >= BMP_WIN95)
		ok = Gimex_Read_90CD65(instance->gstream, &header, 0x46);
	else
		ok = Gimex_Read_90CD65(instance->gstream, &header, 0x1a);
	if (ok) {
		int bpp = info->originalbpp;
		if (subtype >= BMP_WIN95) {
			BMP_GetMasks(header, bpp, subtype, alphamask, redmask, greenmask, bluemask);
		} else if (bpp == 15) {
			redmask = 0x7c00;
			greenmask = 0x3e0;
			bluemask = 0x1f;
			alphamask = 0;
		} else if (bpp == 32) {
			redmask = 0xff0000;
			greenmask = 0xff00;
			bluemask = 0xff;
			alphamask = 0;
		}
		int offset = header.dataoffset;
		if (offset == 0) {
			if (subtype == BMP_OS2) {
				offset = 0x1a;
				if (bpp <= 8)
					offset += numcolours * 3;
			} else if (subtype == BMP_WIN95) {
				offset = 0x7a;
			} else if (subtype == BMP_BITFIELDS) {
				offset = 0x42;
			} else {
				offset = 0x36;
				if (bpp <= 8)
					offset += numcolours * 4;
			}
		}
		ok = Gimex_Seek_90CDB3(instance->gstream, offset);
		int filebpp = bpp;
		if (filebpp == 15)
			filebpp = 16;
		unsigned char *rowbuf = static_cast<unsigned char *>(Gimex_Alloc_90CD3D(((filebpp * width + 31) & ~31) >> 3));
		if (rowbuf) {
			if (header.height >= 0) {
				// stored bottom row first
				dst += (height - 1) * rowbytes;
				for (int row = 0; row < height; row++) {
					if (ok)
						ok = BMP_ReadRow_A0C120(instance->gstream, dst, rowbuf, bpp, info, alphamask, redmask, greenmask, bluemask);
					dst -= rowbytes;
				}
			} else {
				for (int row = height; row > 0; row--) {
					if (ok)
						ok = BMP_ReadRow_A0C120(instance->gstream, dst, rowbuf, bpp, info, alphamask, redmask, greenmask, bluemask);
					dst += rowbytes;
				}
			}
			Gimex_Free_90CD4A(rowbuf);
		}
	}
	return ok;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
